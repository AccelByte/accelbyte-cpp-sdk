// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// project
#include <accelbyte/wrappers/iam/OAuth2Wrapper.h>

// AccelByte SDK — services
#include <accelbyte/services/Iam/Oauth2Resource.h>
#include <accelbyte/services/Iam/models/IamModels.h>
#include <accelbyte/services/LoginQueue/QueueResource.h>
#include <accelbyte/SDK/Auth/JwtValidator.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>

// AccelByte SDK — core
#include <accelbyte/SDK/Interfaces/ICredentialManager.h>
#include <accelbyte/SDK/Types/TokenData.h>

// STL
#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdint>
#include <exception>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

namespace accelbyte::wrappers {

namespace {

// The canonical v4 grant answers a token (200) or a login-queue ticket (202).
using TokenModel = iam::models::OauthmodelTokenWithDeviceCookieResponse;

constexpr auto kQueueTicketGrantType = "urn:ietf:params:oauth:grant-type:login_queue_ticket";
constexpr int  kDefaultPollSeconds   = 5;

// Porting Guide section 19: every login validates the access token before it is stored.
auto validate_access_token(IAccelByteInstance* sdk_ptr, bool enabled, std::string const& access_token)
    -> Expected<void, Error>
{
    if (!enabled) {
        return Expected<void, Error>{};
    }
    auto const base_url = sdk_ptr->get_config()->get_base_url();
    auto const jwks_url = base_url + "/iam/v3/oauth/jwks";
    JwksFetcher fetch = [sdk_ptr, jwks_url]() -> Expected<std::vector<JsonWebKey>, Error> {
        auto result = sdk_ptr->raw().get(jwks_url).accepts("application/json").execute().get();
        if (auto* err = std::get_if<Error>(&result)) {
            return unexpected(*err);
        }
        auto& resp = std::get<HttpResponse>(result);
        if (resp.status_code < 200 || resp.status_code >= 300) {
            Error err;
            err.status_code = resp.status_code;
            err.message     = "JWKS fetch failed with HTTP " + std::to_string(resp.status_code);
            return unexpected(err);
        }
        return parse_jwks(resp.body);
    };
    JwtValidator validator{JwksCache::for_base_url(base_url), std::move(fetch)};
    auto verdict = validator.validate(access_token);
    if (verdict.has_error()) {
        Error err;
        err.message = verdict.error().message();
        return unexpected(err);
    }
    return Expected<void, Error>{};
}

// "2030-01-02T03:04:05Z" or with fractional seconds, to epoch seconds. Anything else: empty (permanent).
auto parse_end_date(std::string const& text) -> std::optional<int64_t>
{
    int year = 0;
    unsigned month = 0;
    unsigned day = 0;
    int hour = 0;
    int minute = 0;
    int second = 0;
    if (std::sscanf(text.c_str(), "%d-%u-%uT%d:%d:%d", &year, &month, &day, &hour, &minute, &second) != 6) {
        return std::nullopt;
    }
    if (month < 1 || month > 12 || day < 1 || day > 31) {
        return std::nullopt;
    }
    // Days since 1970-01-01 of a proleptic Gregorian date (C++17 has no calendar types).
    int64_t const y   = (month <= 2) ? year - 1 : year;
    int64_t const era = (y >= 0 ? y : y - 399) / 400;
    int64_t const yoe = y - era * 400;
    int64_t const doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    int64_t const doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    int64_t const days = era * 146097 + doe - 719468;
    return days * 86400 + hour * 3600 + minute * 60 + second;
}

template <typename Bans>
auto token_bans_of(Bans const& bans) -> std::vector<TokenBan>
{
    std::vector<TokenBan> out;
    if (!bans.has_value()) {
        return out;
    }
    for (auto const& entry : *bans) {
        if (entry.ban.empty()) {
            continue;
        }
        out.push_back(TokenBan{entry.ban, parse_end_date(entry.end_date), entry.enabled});
    }
    return out;
}

auto make_error(int status, std::string const& message) -> Error {
    Error err;
    err.status_code = status;
    err.message     = message;
    return err;
}

// Refresh path: a refresh grant is never queued; a ticket there is an error.
auto token_only(iam::Oauth2GrantTokenResult const& grant) -> Expected<TokenModel, Error>
{
    if (grant.ok.has_value()) {
        return *grant.ok;
    }
    return unexpected(make_error(202, "login queue ticket received on a refresh grant"));
}

// What a canonical grant answered: a token (200) or a login-queue ticket (202).
struct GrantAnswer {
    std::optional<TokenData>                                       token{};
    std::optional<iam::models::OauthmodelLoginQueueTicketResponse> accepted{};
};

// Every canonical login operation answers `ok` (a token) or `accepted` (a login-queue ticket).
template <typename Result>
auto answer_of(Result const& grant) -> GrantAnswer
{
    GrantAnswer answer;
    if (grant.ok.has_value()) {
        answer.token = OAuth2Wrapper::to_token_data(*grant.ok);
    }
    answer.accepted = grant.accepted;
    return answer;
}

// Login path (Porting Guide section 10): when the grant answers 202, poll the ticket until its
// position is 0 (the generated loginqueue service sends the ticket as the bearer), then claim
// the token with the login_queue_ticket grant. The claim may queue again: keep waiting. A poll
// failure cancels the ticket. Runs on the caller's worker thread, so it blocks.
auto await_token(
    IAccelByteInstance* sdk_ptr,
    GrantAnswer grant,
    QueueUpdateCallback const& on_update) -> Expected<TokenData, Error>
{
    auto notify = [&on_update](std::string const& ticket_id, int32_t position, int32_t wait) {
        if (!on_update) {
            return;
        }
        try {
            on_update(QueueUpdate{position, wait, ticket_id});
        } catch (...) {
            // A faulty callback must not abort the login.
        }
    };
    auto const ns = sdk_ptr->get_config()->get_namespace();

    while (!grant.token.has_value()) {
        if (!grant.accepted.has_value() || grant.accepted->ticket.empty()) {
            return unexpected(make_error(202, "login queue answered 202 without a usable ticket"));
        }
        auto const ticket = *grant.accepted;
        int32_t position  = ticket.position;
        int32_t wait      = ticket.estimated_waiting_time_in_seconds;
        int32_t poll      = ticket.player_polling_time_in_seconds;
        notify(ticket.ticket, position, wait);

        while (position > 0) {
            std::this_thread::sleep_for(std::chrono::seconds(poll > 0 ? poll : kDefaultPollSeconds));
            login_queue::QueueRefreshTicketRequest refresh(ticket.ticket);
            refresh.namespace_ = ns;
            auto polled = sdk_ptr->get<login_queue::QueueResource>().refresh_ticket(refresh).get();
            if (polled.has_error()) {
                login_queue::QueueCancelTicketRequest cancel(ticket.ticket);
                cancel.namespace_ = ns;
                static_cast<void>(sdk_ptr->get<login_queue::QueueResource>().cancel_ticket(cancel).get());
                return unexpected(polled.error());
            }
            position = polled.value().position;
            wait     = polled.value().estimated_waiting_time_in_seconds;
            poll     = polled.value().player_polling_time_in_seconds;
            notify(ticket.ticket, position, wait);
        }

        iam::Oauth2GrantTokenRequest claim(kQueueTicketGrantType);
        claim.login_queue_ticket = ticket.ticket;
        auto claimed = sdk_ptr->get<iam::Oauth2Resource>().grant_token(claim).get();
        if (claimed.has_error()) {
            return unexpected(claimed.error());
        }
        grant = answer_of(claimed.value());
    }
    return *grant.token;
}

// Porting guide section 20: server time syncs after every token grant. The
// callers already run on a worker thread, so the sync runs inline. A failed
// sync is not a login failure: the clock logs/falls back to local time itself.
auto sync_server_time(IAccelByteInstance* sdk_ptr) -> void {
    auto* clock  = sdk_ptr->get_server_time_clock();
    auto* config = sdk_ptr->get_config();
    if (!clock || !config) {
        return;
    }
    try {
        static_cast<void>(clock->sync(config->get_base_url()));
    } catch (...) {
        // Never fail a login because the time endpoint misbehaved.
    }
}

// A grant that finishes after logout is discarded; its refresh token would stay valid on the server, so
// revoke it. Best-effort: no refresh token = nothing to do, every error is ignored, never throws.
auto revoke_discarded_refresh_token(IAccelByteInstance* sdk_ptr, std::string const& refresh_token) -> void
{
    if (refresh_token.empty()) {
        return;
    }
    try {
        iam::Oauth2RevokeTokenRequest req(refresh_token);
        static_cast<void>(sdk_ptr->get<iam::Oauth2Resource>().revoke_token(req).get());
    } catch (...) {
        // Best-effort only.
    }
}

constexpr auto    kSessionEndedMessage = "session ended by logout";
constexpr int64_t kExpirySkewSeconds   = 30;

using LoginResult = Expected<TokenData, Error>;

auto session_ended_error() -> Error {
    Error err;
    err.message = kSessionEndedMessage;
    err.kind    = ErrorKind::Cancelled;
    return err;
}

auto rotate_right(uint32_t value, unsigned count) -> uint32_t {
    return (value >> count) | (value << (32U - count));
}

// SHA-256 as lowercase hex. Only the digest of a login's credentials is ever kept, never the secrets.
auto sha256_hex(std::string const& data) -> std::string
{
    static constexpr std::array<uint32_t, 64> k{
        0x428a2f98U, 0x71374491U, 0xb5c0fbcfU, 0xe9b5dba5U, 0x3956c25bU, 0x59f111f1U, 0x923f82a4U, 0xab1c5ed5U,
        0xd807aa98U, 0x12835b01U, 0x243185beU, 0x550c7dc3U, 0x72be5d74U, 0x80deb1feU, 0x9bdc06a7U, 0xc19bf174U,
        0xe49b69c1U, 0xefbe4786U, 0x0fc19dc6U, 0x240ca1ccU, 0x2de92c6fU, 0x4a7484aaU, 0x5cb0a9dcU, 0x76f988daU,
        0x983e5152U, 0xa831c66dU, 0xb00327c8U, 0xbf597fc7U, 0xc6e00bf3U, 0xd5a79147U, 0x06ca6351U, 0x14292967U,
        0x27b70a85U, 0x2e1b2138U, 0x4d2c6dfcU, 0x53380d13U, 0x650a7354U, 0x766a0abbU, 0x81c2c92eU, 0x92722c85U,
        0xa2bfe8a1U, 0xa81a664bU, 0xc24b8b70U, 0xc76c51a3U, 0xd192e819U, 0xd6990624U, 0xf40e3585U, 0x106aa070U,
        0x19a4c116U, 0x1e376c08U, 0x2748774cU, 0x34b0bcb5U, 0x391c0cb3U, 0x4ed8aa4aU, 0x5b9cca4fU, 0x682e6ff3U,
        0x748f82eeU, 0x78a5636fU, 0x84c87814U, 0x8cc70208U, 0x90befffaU, 0xa4506cebU, 0xbef9a3f7U, 0xc67178f2U};
    std::array<uint32_t, 8> h{
        0x6a09e667U, 0xbb67ae85U, 0x3c6ef372U, 0xa54ff53aU, 0x510e527fU, 0x9b05688cU, 0x1f83d9abU, 0x5be0cd19U};

    std::string message = data;
    uint64_t const bit_length = static_cast<uint64_t>(data.size()) * 8U;
    message.push_back(static_cast<char>(0x80));
    while (message.size() % 64U != 56U) {
        message.push_back('\0');
    }
    for (int shift = 56; shift >= 0; shift -= 8) {
        message.push_back(static_cast<char>((bit_length >> shift) & 0xffU));
    }

    for (std::size_t offset = 0; offset < message.size(); offset += 64U) {
        std::array<uint32_t, 64> w{};
        for (std::size_t i = 0; i < 16U; ++i) {
            auto const at = [&](std::size_t n) { return static_cast<uint32_t>(static_cast<unsigned char>(message[offset + i * 4U + n])); };
            w[i] = (at(0) << 24U) | (at(1) << 16U) | (at(2) << 8U) | at(3);
        }
        for (std::size_t i = 16U; i < 64U; ++i) {
            uint32_t const s0 = rotate_right(w[i - 15U], 7U) ^ rotate_right(w[i - 15U], 18U) ^ (w[i - 15U] >> 3U);
            uint32_t const s1 = rotate_right(w[i - 2U], 17U) ^ rotate_right(w[i - 2U], 19U) ^ (w[i - 2U] >> 10U);
            w[i] = w[i - 16U] + s0 + w[i - 7U] + s1;
        }
        auto v = h;
        for (std::size_t i = 0; i < 64U; ++i) {
            uint32_t const big_s1 = rotate_right(v[4], 6U) ^ rotate_right(v[4], 11U) ^ rotate_right(v[4], 25U);
            uint32_t const ch     = (v[4] & v[5]) ^ (~v[4] & v[6]);
            uint32_t const t1     = v[7] + big_s1 + ch + k[i] + w[i];
            uint32_t const big_s0 = rotate_right(v[0], 2U) ^ rotate_right(v[0], 13U) ^ rotate_right(v[0], 22U);
            uint32_t const maj    = (v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]);
            uint32_t const t2     = big_s0 + maj;
            v[7] = v[6];
            v[6] = v[5];
            v[5] = v[4];
            v[4] = v[3] + t1;
            v[3] = v[2];
            v[2] = v[1];
            v[1] = v[0];
            v[0] = t1 + t2;
        }
        for (std::size_t i = 0; i < 8U; ++i) {
            h[i] += v[i];
        }
    }

    static constexpr char digits[] = "0123456789abcdef";
    std::string hex;
    hex.reserve(64U);
    for (auto const word : h) {
        for (int shift = 28; shift >= 0; shift -= 4) {
            hex.push_back(digits[(word >> shift) & 0xfU]);
        }
    }
    return hex;
}

// Login state of one instance, shared by every OAuth2Wrapper made over it (the wrapper itself is a
// temporary: Iam::oauth2() returns a new one per call). Rules (login idempotency contract):
//  - the identity key of the login that produced the held token is remembered (never the secrets);
//  - same key + valid for 30 s more + not forced: the held token is returned, no grant;
//  - same key while a login is in flight: join it; any other login waits for it, then re-evaluates;
//  - end_session() (logout) bumps the generation: logins and refreshes started before it discard their result.
// A waiting login blocks only its own worker thread (every login runs on a std::async thread), never the
// thread that completes the flight and never the caller's.
class LoginCoordinator {
public:
    explicit LoginCoordinator(ICredentialManager* owner)
        : owner_{owner}
    {
    }

    [[nodiscard]] auto owner() const -> ICredentialManager* { return owner_; }
    [[nodiscard]] auto generation() const -> uint64_t { return generation_.load(); }

    auto end_session() -> void
    {
        std::lock_guard<std::mutex> lock{mutex_};
        generation_.fetch_add(1U);
        held_key_.clear();
    }

    // Stores the granted token and records its identity, unless the session ended since `epoch`.
    // Holding the mutex makes the check and the store atomic with respect to end_session().
    [[nodiscard]] auto commit(uint64_t epoch, std::string const& key, std::function<void()> const& store) -> bool
    {
        std::lock_guard<std::mutex> lock{mutex_};
        if (generation_.load() != epoch) {
            return false;
        }
        store();
        held_key_ = key;
        return true;
    }

    // `run` performs the grant and the commit; it is called at most once, by the flight owner.
    [[nodiscard]] auto login(
        IAccelByteInstance* sdk,
        std::string const& key,
        bool force,
        uint64_t epoch,
        std::function<LoginResult()> const& run) -> LoginResult
    {
        for (;;) {
            std::promise<LoginResult>        promise;
            std::shared_future<LoginResult>  running;
            bool is_owner = false;
            bool joins    = false;
            {
                std::lock_guard<std::mutex> lock{mutex_};
                if (generation_.load() != epoch) {
                    return unexpected(session_ended_error());
                }
                if (!force) {
                    if (auto held = held_token(sdk, key)) {
                        return *held;
                    }
                }
                if (!in_flight_.has_value()) {
                    in_flight_ = Flight{key, promise.get_future().share()};
                    is_owner   = true;
                } else {
                    running = in_flight_->future;
                    joins   = !force && in_flight_->key == key;
                }
            }
            if (is_owner) {
                auto result = run_guarded(run);
                {
                    // A failed login releases the slot like a successful one.
                    std::lock_guard<std::mutex> lock{mutex_};
                    in_flight_.reset();
                }
                promise.set_value(result);
                return result;
            }
            if (joins) {
                return running.get();
            }
            running.wait();
        }
    }

private:
    struct Flight {
        std::string                     key;
        std::shared_future<LoginResult> future;
    };

    [[nodiscard]] static auto run_guarded(std::function<LoginResult()> const& run) -> LoginResult
    {
        try {
            return run();
        } catch (std::exception const& ex) {
            Error err;
            err.message = ex.what();
            return unexpected(err);
        } catch (...) {
            Error err;
            err.message = "login failed with an unknown exception";
            return unexpected(err);
        }
    }

    // Caller holds mutex_.
    [[nodiscard]] auto held_token(IAccelByteInstance* sdk, std::string const& key) const -> std::optional<TokenData>
    {
        if (held_key_.empty() || held_key_ != key) {
            return std::nullopt;
        }
        auto* creds = sdk->get_credentials();
        if (!creds) {
            return std::nullopt;
        }
        auto token = creds->get_current_token();
        if (!token.has_value()) {
            return std::nullopt;
        }
        int64_t const now = std::chrono::duration_cast<std::chrono::seconds>(
                                std::chrono::system_clock::now().time_since_epoch()).count();
        if (token->expires_in > 0 && now + kExpirySkewSeconds < token->issued_at + token->expires_in) {
            return token;
        }
        return std::nullopt;
    }

    ICredentialManager*   owner_{nullptr};
    std::mutex            mutex_{};
    std::atomic<uint64_t> generation_{0U};
    std::string           held_key_{};
    std::optional<Flight> in_flight_{};
};

// One coordinator per instance. A wrapper is a temporary, so the state is looked up by instance; an entry is
// replaced when its credential manager differs (instance destroyed and its address reused).
auto coordinator_for(IAccelByteInstance* sdk) -> std::shared_ptr<LoginCoordinator>
{
    static std::mutex registry_mutex;
    static std::unordered_map<IAccelByteInstance*, std::shared_ptr<LoginCoordinator>> registry;
    std::lock_guard<std::mutex> lock{registry_mutex};
    auto* creds = sdk->get_credentials();
    auto& entry = registry[sdk];
    if (!entry || entry->owner() != creds) {
        entry = std::make_shared<LoginCoordinator>(creds);
    }
    return entry;
}

// A refresh started in a session that logout has since ended discards its result.
auto guard_refresh(IAccelByteInstance* sdk_ptr, RefreshFunc inner) -> RefreshFunc
{
    auto coordinator = coordinator_for(sdk_ptr);
    auto const epoch = coordinator->generation();
    return [sdk_ptr, coordinator, epoch, inner = std::move(inner)](
        std::string const& refresh_token,
        std::function<void(TokenData const&)> on_success,
        std::function<void(std::string const&)> on_error)
    {
        if (coordinator->generation() != epoch) {
            on_error(kSessionEndedMessage);
            return;
        }
        inner(
            refresh_token,
            [sdk_ptr, coordinator, epoch, on_success, on_error](TokenData const& token) {
                if (coordinator->generation() != epoch) {
                    revoke_discarded_refresh_token(sdk_ptr, token.refresh_token);
                    on_error(kSessionEndedMessage);
                    return;
                }
                on_success(token);
            },
            on_error);
    };
}

// One login, whatever the grant: single-flight and held-token shortcut through the coordinator,
// the login queue, JWT validation, then store the token and wire its refresh (the canonical refresh
// grant, or a repeated client_credentials grant when the session has no refresh token).
auto run_login(
    IAccelByteInstance* sdk_ptr,
    QueueUpdateCallback on_update,
    bool jwt,
    std::string key,
    bool force,
    bool client_credentials,
    std::function<Expected<GrantAnswer, Error>()> do_grant) -> std::future<Expected<TokenData, Error>>
{
    auto coordinator = coordinator_for(sdk_ptr);
    auto const epoch = coordinator->generation();
    return std::async(std::launch::async, [sdk_ptr, on_update = std::move(on_update), jwt, key = std::move(key), force, client_credentials, do_grant = std::move(do_grant), coordinator, epoch]() -> Expected<TokenData, Error> {
        return coordinator->login(sdk_ptr, key, force, epoch, [&]() -> LoginResult {
            auto answered = do_grant();
            if (answered.has_error()) {
                return unexpected(answered.error());
            }
            auto token = await_token(sdk_ptr, answered.value(), on_update);
            if (token.has_error()) {
                return unexpected(token.error());
            }
            auto checked = validate_access_token(sdk_ptr, jwt, token.value().access_token);
            if (checked.has_error()) {
                return unexpected(checked.error());
            }
            auto td = token.value();
            bool const stored = coordinator->commit(epoch, key, [&]() {
                sdk_ptr->get_credentials()->store_token(td);
                sdk_ptr->get_credentials()->set_refresh_fn(
                    client_credentials
                        ? OAuth2Wrapper::make_refresh_fn_client_credentials(sdk_ptr)
                        : OAuth2Wrapper::make_refresh_fn(sdk_ptr));
            });
            if (!stored) {
                revoke_discarded_refresh_token(sdk_ptr, td.refresh_token);
                return unexpected(session_ended_error());
            }
            sync_server_time(sdk_ptr);
            return td;
        });
    });
}

// A login through one generated operation that answers a token or a queue ticket: `call` runs the
// operation on the Oauth2Resource, the shared login path does the rest.
template <typename Call>
auto login_via(
    IAccelByteInstance* sdk_ptr,
    QueueUpdateCallback const& on_update,
    bool jwt,
    std::string key,
    bool force,
    Call call) -> std::future<Expected<TokenData, Error>>
{
    return run_login(sdk_ptr, on_update, jwt, std::move(key), force, false,
        [sdk_ptr, call = std::move(call)]() -> Expected<GrantAnswer, Error> {
            auto oauth2 = sdk_ptr->get<iam::Oauth2Resource>();  // a named lvalue: the operations take Oauth2Resource&
            auto result = call(oauth2).get();
            if (result.has_error()) {
                return unexpected(result.error());
            }
            return answer_of(result.value());
        });
}

} // namespace

OAuth2Wrapper::OAuth2Wrapper(IAccelByteInstance* sdk)
    : sdk{sdk}
{
}

OAuth2Wrapper::~OAuth2Wrapper() = default;

// ---------------------------------------------------------------------------
// Public
// ---------------------------------------------------------------------------

auto OAuth2Wrapper::set_on_queue_update(QueueUpdateCallback callback) -> void
{
    on_queue_update = std::move(callback);
}

auto OAuth2Wrapper::set_jwt_validation(bool enabled) -> void
{
    jwt_validation = enabled;
}

// Every login calls the canonical (latest) generated operation: the wrapper follows the generated
// service, never a pinned version. The canonical grant also carries the login queue (202).
auto OAuth2Wrapper::login_with_password(
    std::string const& email,
    std::string const& password,
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2GrantTokenRequest req("password");
    req.username = email;
    req.password = password;
    return grant(req, identity_key("password", {email, password}), options.force, false);
}

auto OAuth2Wrapper::login_with_device_id(
    LoginOptions const& options)
    -> std::future<Expected<TokenData, Error>>
{
    std::string device_id;
    if (auto* provider = sdk->get_device_id_provider()) {
        device_id = provider->get_device_id();
    }
    if (device_id.empty()) {
        // A made-up id would create a new anonymous account on every login.
        Error err;
        err.message = "device id unavailable";
        err.kind    = ErrorKind::ConfigError;
        std::promise<Expected<TokenData, Error>> promise;
        promise.set_value(unexpected(std::move(err)));
        return promise.get_future();
    }
    iam::Oauth2GrantByPlatformRequest req("device");
    req.device_id = device_id;
    return grant_by_platform(req, identity_key("platform", {"device", device_id}), options.force);
}

auto OAuth2Wrapper::login_with_platform(
    std::string const& platform_id,
    std::string const& platform_token,
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2GrantByPlatformRequest req(platform_id);
    req.platform_token = platform_token;
    return grant_by_platform(req, identity_key("platform", {platform_id, platform_token}), options.force);
}

auto OAuth2Wrapper::login_client_credentials(
    LoginOptions const& options)
    -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2GrantTokenRequest req("client_credentials");
    return grant(req, identity_key("client_credentials", {}), options.force, true);
}

auto OAuth2Wrapper::login_with_refresh_token(
    std::string const& refresh_token,
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2GrantTokenRequest req("refresh_token");
    req.refresh_token = refresh_token;
    return grant(req, identity_key("refresh_token", {refresh_token}), options.force, false);
}

auto OAuth2Wrapper::login_with_stored_refresh_token(
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    std::optional<std::string> stored;
    if (auto* credentials = sdk->get_credentials()) {
        stored = credentials->load_stored_refresh_token();
    }
    if (!stored.has_value() || stored->empty()) {
        Error err;
        err.message = "no stored refresh token";
        err.kind    = ErrorKind::AuthError;
        std::promise<Expected<TokenData, Error>> promise;
        promise.set_value(unexpected(std::move(err)));
        return promise.get_future();
    }
    return login_with_refresh_token(*stored, options);
}

auto OAuth2Wrapper::login_with_authorization_code(
    std::string const& code,
    std::string const& code_verifier,
    std::string const& redirect_uri,
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2GrantTokenRequest req("authorization_code");
    req.code = code;
    if (!code_verifier.empty()) {
        req.code_verifier = code_verifier;
    }
    if (!redirect_uri.empty()) {
        req.redirect_uri = redirect_uri;
    }
    return grant(
        req, identity_key("authorization_code", {code, code_verifier, redirect_uri}), options.force, false);
}

auto OAuth2Wrapper::generate_token_for_headless_account(
    std::string const& linking_token,
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2GenerateTokenForHeadlessAccountRequest req(linking_token);
    req.namespace_ = sdk->get_config()->get_namespace();
    return login_via(sdk, on_queue_update, jwt_validation,
        identity_key("headless_token", {linking_token}), options.force,
        [req](iam::Oauth2Resource& service) { return service.generate_token_for_headless_account(req); });
}

auto OAuth2Wrapper::verify_mfa_code(
    std::string const& code,
    std::string const& factor,
    std::string const& mfa_token,
    bool remember_device,
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2VerifyMfaCodeRequest req(code, factor, mfa_token, remember_device);
    req.namespace_ = sdk->get_config()->get_namespace();
    return login_via(sdk, on_queue_update, jwt_validation,
        identity_key("mfa_verify", {code, factor, mfa_token, remember_device ? "true" : "false"}), options.force,
        [req](iam::Oauth2Resource& service) { return service.verify_mfa_code(req); });
}

auto OAuth2Wrapper::authenticate_with_link(
    std::string const& linking_token,
    std::string const& username,
    std::string const& password,
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2AuthenticateWithLinkRequest req(sdk->get_config()->get_client_id(), linking_token, password, username);
    req.namespace_ = sdk->get_config()->get_namespace();
    return login_via(sdk, on_queue_update, jwt_validation,
        identity_key("authenticate_with_link", {linking_token, username, password}), options.force,
        [req](iam::Oauth2Resource& service) { return service.authenticate_with_link(req); });
}

auto OAuth2Wrapper::login_simultaneous(
    std::string const& native_platform,
    std::string const& native_platform_ticket,
    std::string const& simultaneous_platform,
    std::string const& simultaneous_ticket,
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2LoginSimultaneousRequest req(native_platform, native_platform_ticket);
    req.namespace_            = sdk->get_config()->get_namespace();
    req.simultaneous_platform = simultaneous_platform;
    req.simultaneous_ticket   = simultaneous_ticket;
    return login_via(sdk, on_queue_update, jwt_validation,
        identity_key("simultaneous", {native_platform, native_platform_ticket, simultaneous_platform, simultaneous_ticket}),
        options.force,
        [req](iam::Oauth2Resource& service) { return service.login_simultaneous(req); });
}

auto OAuth2Wrapper::exchange_token(
    std::string const& code,
    LoginOptions const& options) -> std::future<Expected<TokenData, Error>>
{
    iam::Oauth2ExchangeTokenRequest req(code);
    req.namespace_ = sdk->get_config()->get_namespace();
    return login_via(sdk, on_queue_update, jwt_validation,
        identity_key("token_exchange", {code}), options.force,
        [req](iam::Oauth2Resource& service) { return service.exchange_token(req); });
}

auto OAuth2Wrapper::logout() -> std::future<Expected<void, Error>>
{
    IAccelByteInstance* sdk_ptr = sdk;
    // Synchronous: a login or refresh in flight discards its result from here on.
    coordinator_for(sdk_ptr)->end_session();
    return std::async(std::launch::async, [sdk_ptr]() -> Expected<void, Error> {
        // The server logout needs a user token; a client-credentials token gets 401.
        // Then revoke refresh and access tokens (a client token is really revoked server-side). All best-effort.
        auto const token = sdk_ptr->get_credentials()->get_current_token();
        if (token.has_value()) {
            if (!token->user_id.empty()) {
                try {
                    iam::Oauth2LogoutRequest req;
                    static_cast<void>(sdk_ptr->get<iam::Oauth2Resource>().logout(req).get());
                } catch (...) {
                    // Best-effort only.
                }
            }
            revoke_discarded_refresh_token(sdk_ptr, token->refresh_token);
            revoke_discarded_refresh_token(sdk_ptr, token->access_token);
        }
        sdk_ptr->get_credentials()->clear_token();
        // The Namespace header reverts to the configured namespace.
        if (auto* instance = dynamic_cast<AccelByteInstance*>(sdk_ptr)) {
            if (auto* config = sdk_ptr->get_config()) {
                instance->set_namespace_header(config->get_namespace());
            }
        }
        return Expected<void, Error>{};
    });
}

// ---------------------------------------------------------------------------
// Public static
// ---------------------------------------------------------------------------

auto OAuth2Wrapper::to_token_data(
    iam::models::OauthmodelTokenWithDeviceCookieResponse const& resp) -> TokenData
{
    TokenData td;
    td.access_token  = resp.access_token;
    td.refresh_token = resp.refresh_token.value_or("");
    td.expires_in    = resp.expires_in;
    td.token_type    = resp.token_type;
    td.user_id       = resp.user_id.value_or("");
    td.namespace_    = resp.namespace_;
    td.refresh_expires_in = resp.refresh_expires_in.value_or(0);
    td.bans          = token_bans_of(resp.bans);
    td.issued_at     = std::chrono::duration_cast<std::chrono::seconds>(
                           std::chrono::system_clock::now().time_since_epoch()).count();
    return td;
}

auto OAuth2Wrapper::to_token_data(
    iam::models::OauthmodelTokenResponse const& resp) -> TokenData
{
    TokenData td;
    td.access_token  = resp.access_token;
    td.refresh_token = resp.refresh_token.value_or("");
    td.expires_in    = resp.expires_in;
    td.token_type    = resp.token_type;
    td.user_id       = resp.user_id.value_or("");
    td.namespace_    = resp.namespace_;
    td.refresh_expires_in = resp.refresh_expires_in.value_or(0);
    td.bans          = token_bans_of(resp.bans);
    td.issued_at     = std::chrono::duration_cast<std::chrono::seconds>(
                           std::chrono::system_clock::now().time_since_epoch()).count();
    return td;
}

// ---------------------------------------------------------------------------
// Private
// ---------------------------------------------------------------------------

auto OAuth2Wrapper::identity_key(
    std::string const& grant_type,
    std::vector<std::string> const& credentials) const -> std::string
{
    // Length-prefixed parts: no two parameter lists collide by concatenation.
    std::string material;
    auto const append = [&material](std::string const& part) {
        material += std::to_string(part.size());
        material += ':';
        material += part;
    };
    append(grant_type);
    auto const* config = sdk->get_config();
    append(config ? config->get_client_id() : std::string{});
    append(config ? config->get_client_secret() : std::string{});
    for (auto const& credential : credentials) {
        append(credential);
    }
    return sha256_hex(material);
}

auto OAuth2Wrapper::make_refresh_fn_client_credentials(IAccelByteInstance* sdk_ptr) -> RefreshFunc
{
    return guard_refresh(sdk_ptr, [sdk_ptr](
        std::string const&,
        std::function<void(TokenData const&)> on_success,
        std::function<void(std::string const&)> on_error)
    {
        iam::Oauth2GrantTokenRequest req("client_credentials");
        auto result = sdk_ptr->get<iam::Oauth2Resource>().grant_token(req).get();
        if (result.has_error()) {
            on_error(result.error().message);
            return;
        }
        auto token = token_only(result.value());
        if (token.has_error()) {
            on_error(token.error().message);
            return;
        }
        on_success(OAuth2Wrapper::to_token_data(token.value()));
        sync_server_time(sdk_ptr);
    });
}

auto OAuth2Wrapper::make_refresh_fn(IAccelByteInstance* sdk_ptr) -> RefreshFunc
{
    return guard_refresh(sdk_ptr, [sdk_ptr](
        std::string const& refresh_token,
        std::function<void(TokenData const&)> on_success,
        std::function<void(std::string const&)> on_error)
    {
        if (refresh_token.empty()) {
            on_error("no refresh token available");
            return;
        }
        iam::Oauth2GrantTokenRequest req("refresh_token");
        req.refresh_token = refresh_token;
        auto result = sdk_ptr->get<iam::Oauth2Resource>().grant_token(req).get();
        if (result.has_error()) {
            on_error(result.error().message);
            return;
        }
        auto token = token_only(result.value());
        if (token.has_error()) {
            on_error(token.error().message);
            return;
        }
        auto td = OAuth2Wrapper::to_token_data(token.value());
        on_success(td);
        // Every successful token grant re-syncs server time, refresh included (best-effort, never throws).
        sync_server_time(sdk_ptr);
    });
}

auto OAuth2Wrapper::grant(
    iam::Oauth2GrantTokenRequest const& req,
    std::string const& key,
    bool force,
    bool client_credentials) -> std::future<Expected<TokenData, Error>>
{
    IAccelByteInstance* sdk_ptr = sdk;
    return run_login(sdk_ptr, on_queue_update, jwt_validation, key, force, client_credentials,
        [sdk_ptr, req]() -> Expected<GrantAnswer, Error> {
            auto result = sdk_ptr->get<iam::Oauth2Resource>().grant_token(req).get();
            if (result.has_error()) {
                return unexpected(result.error());
            }
            return answer_of(result.value());
        });
}

auto OAuth2Wrapper::grant_by_platform(
    iam::Oauth2GrantByPlatformRequest const& req,
    std::string const& key,
    bool force) -> std::future<Expected<TokenData, Error>>
{
    IAccelByteInstance* sdk_ptr = sdk;
    return run_login(sdk_ptr, on_queue_update, jwt_validation, key, force, false,
        [sdk_ptr, req]() -> Expected<GrantAnswer, Error> {
            auto result = sdk_ptr->get<iam::Oauth2Resource>().grant_by_platform(req).get();
            if (result.has_error()) {
                return unexpected(result.error());
            }
            return answer_of(result.value());
        });
}

} // namespace accelbyte::wrappers
