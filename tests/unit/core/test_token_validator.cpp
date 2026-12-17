// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/TokenValidator.h>

#include "token_fixtures.h"

#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>

using namespace accelbyte;
using namespace std::chrono_literals;
using nlohmann::json;

namespace {

auto make_error(std::string message) -> Error {
    Error err;
    err.message = std::move(message);
    return err;
}

auto string_or_empty(json const& j) -> std::string {
    return j.is_null() ? std::string{} : j.get<std::string>();
}

// A monotonic clock the test moves by hand.
class FakeClock {
public:
    auto now() const -> std::chrono::steady_clock::time_point {
        std::lock_guard<std::mutex> lock{mutex_};
        return base_ + offset_;
    }
    void set(std::chrono::seconds offset) {
        std::lock_guard<std::mutex> lock{mutex_};
        offset_ = offset;
    }

private:
    mutable std::mutex                    mutex_{};
    std::chrono::steady_clock::time_point base_{std::chrono::steady_clock::time_point{} + std::chrono::hours{1}};
    std::chrono::seconds                  offset_{0};
};

// All three providers, answering from a fixture token; counts calls. One class implements the three interfaces (their
// get() overloads differ in arity).
class FakeEnv final : public RevocationListProvider, public RolePermissionProvider, public NamespaceContextProvider {
public:
    explicit FakeEnv(json const* token) : token_{token} {}

    void set(json const* token, std::string revocation = "ok", std::string role = "ok", std::string context = "ok") {
        std::lock_guard<std::mutex> lock{mutex_};
        token_      = token;
        revocation_ = std::move(revocation);
        role_       = std::move(role);
        context_    = std::move(context);
    }

    std::atomic<int> revocation_calls{0};
    std::atomic<int> role_calls{0};
    std::atomic<int> context_calls{0};

    // When set, every call blocks until opened.
    std::mutex              gate_mutex{};
    std::condition_variable gate_cv{};
    bool                    gate_closed{false};
    std::function<Expected<std::vector<Permission>, Error>()> role_override{};
    std::mutex                                                 headers_mutex{};
    std::map<std::string, std::string>                         last_headers{};

    void close_gate() {
        std::lock_guard<std::mutex> lock{gate_mutex};
        gate_closed = true;
    }
    void open_gate() {
        {
            std::lock_guard<std::mutex> lock{gate_mutex};
            gate_closed = false;
        }
        gate_cv.notify_all();
    }

    auto get(ProviderContext const& context) -> Expected<RevocationList, Error> override {
        ++revocation_calls;
        {
            std::lock_guard<std::mutex> lock{headers_mutex};
            last_headers = context.additional_headers;
        }
        wait_gate();
        auto [token, state] = snapshot();
        if (state.revocation != "ok") {
            return unexpected(make_error("revocation down"));
        }
        auto const& rl = token->at("revocationList");
        RevocationList out;
        auto const&    bloom = rl.at("bloom");
        if (bloom.contains("m") && !bloom.at("m").is_null()) {
            out.filter.m = bloom.at("m").get<std::uint64_t>();
        }
        out.filter.k = bloom.at("k").get<std::uint64_t>();
        for (auto const& w : bloom.at("bits")) {
            out.filter.bits.push_back(w.get<std::uint64_t>());
        }
        for (auto const& u : rl.at("revokedUsers")) {
            out.revoked_users.push_back(RevokedUser{u.at("id").get<std::string>(), u.at("revokedAt").get<std::int64_t>()});
        }
        return out;
    }

    auto get_role(ProviderContext const&, std::string const& role_id) -> Expected<std::vector<Permission>, Error> override {
        return role("role", "", role_id);
    }
    auto get_role_override(ProviderContext const&, std::string const& namespace_name, std::string const& role_id)
        -> Expected<std::vector<Permission>, Error> override {
        return role("override", namespace_name, role_id);
    }

    auto get(ProviderContext const&, std::string const& namespace_name) -> Expected<NamespaceContext, Error> override {
        ++context_calls;
        wait_gate();
        auto [token, state] = snapshot();
        if (state.context != "ok") {
            return unexpected(make_error("namespace context down"));
        }
        for (auto const& c : token->at("namespaceContexts")) {
            if (c.at("namespace").get<std::string>() == namespace_name) {
                return NamespaceContext{namespace_name, c.at("type").get<std::string>(),
                    c.at("publisherNamespace").get<std::string>(), c.at("studioNamespace").get<std::string>()};
            }
        }
        return unexpected(make_error("namespace " + namespace_name + " not in fixture"));
    }

private:
    struct State {
        std::string revocation;
        std::string role;
        std::string context;
    };

    auto snapshot() -> std::pair<json const*, State> {
        std::lock_guard<std::mutex> lock{mutex_};
        return {token_, State{revocation_, role_, context_}};
    }

    void wait_gate() {
        std::unique_lock<std::mutex> lock{gate_mutex};
        gate_cv.wait(lock, [this]() { return !gate_closed; });
    }

    auto role(std::string const& kind, std::string const& namespace_name, std::string const& role_id)
        -> Expected<std::vector<Permission>, Error> {
        ++role_calls;
        wait_gate();
        if (role_override) {
            return role_override();
        }
        auto [token, state] = snapshot();
        if (state.role != "ok") {
            return unexpected(make_error("role down"));
        }
        for (auto const& r : token->at("rolePermissions")) {
            if (r.at("kind").get<std::string>() == kind && r.at("roleId").get<std::string>() == role_id
                && (kind == "role" || string_or_empty(r.at("namespace")) == namespace_name)) {
                std::vector<Permission> perms;
                for (auto const& p : r.at("permissions")) {
                    perms.push_back(Permission{p.at("resource").get<std::string>(), p.at("action").get<std::int64_t>()});
                }
                return perms;
            }
        }
        return unexpected(make_error("role " + namespace_name + "/" + role_id + " not in fixture"));
    }

    std::mutex   mutex_{};
    json const*  token_;
    std::string  revocation_{"ok"};
    std::string  role_{"ok"};
    std::string  context_{"ok"};
};

auto jwt_validator() -> JwtValidator {
    auto const& k = token_fixtures::fixtures().at("jwks").at("keys").at(0);
    JsonWebKey const key{k.at("kid").get<std::string>(), k.at("n").get<std::string>(), k.at("e").get<std::string>()};
    return JwtValidator{std::make_shared<JwksCache>(), [key]() -> Expected<std::vector<JsonWebKey>, Error> {
        return std::vector<JsonWebKey>{key};
    }};
}

auto validate_options_of(json const& token) -> ValidateOptions {
    ValidateOptions o;
    auto const&     opts = token.at("options");
    o.namespace_name     = string_or_empty(opts.at("namespace"));
    o.user_id            = string_or_empty(opts.at("userId"));
    if (!opts.at("permission").is_null()) {
        o.permission = Permission{opts.at("permission").at("resource").get<std::string>(),
            opts.at("permission").at("action").get<std::int64_t>()};
    }
    return o;
}

auto outcome_string(Expected<Claims, ValidationError> const& r) -> std::string {
    return std::string{outcome_name(outcome_of(r))};
}

auto new_env(json const& token) -> std::shared_ptr<FakeEnv> {
    return std::make_shared<FakeEnv>(&token);
}

// The env is shared with the providers through shared_ptr.
auto providers_of(std::shared_ptr<FakeEnv> const& env) -> Providers {
    return Providers{env, env, env};
}

} // namespace

TEST(TokenValidator, EveryFixtureTokenGivesItsExpectedOutcome) {
    for (auto const& tok : token_fixtures::fixtures().at("tokens")) {
        auto const name = tok.at("name").get<std::string>();
        auto env        = new_env(tok);
        TokenValidatorOptions o;
        if (!tok.at("validatorOptions").at("expectedIssuer").is_null()) {
            o.expected_issuer = tok.at("validatorOptions").at("expectedIssuer").get<std::string>();
        }
        if (!tok.at("validatorOptions").at("expectedAudience").is_null()) {
            o.expected_audience = tok.at("validatorOptions").at("expectedAudience").get<std::string>();
        }
        o.require_permissions_claim = tok.at("validatorOptions").value("requirePermissionsClaim", false);
        TokenValidator v{jwt_validator(), providers_of(env), o};
        auto const     r = v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
        EXPECT_EQ(outcome_string(r), tok.at("expected").get<std::string>()) << name;
        if (r.has_value()) {
            EXPECT_EQ(r.value().namespace_name, "testns") << name;
        }
    }
}

TEST(TokenValidator, FailureMatrixFollowsTheFixtureTimelines) {
    for (auto const& fc : token_fixtures::fixtures().at("failureCases")) {
        auto const name   = fc.at("name").get<std::string>();
        auto const& cfg   = fc.at("config");
        FakeClock   clock;
        auto const& first = token_fixtures::token(fc.at("steps").at(0).at("token").get<std::string>());
        auto        env   = new_env(first);

        TokenValidatorOptions o;
        o.revocation_ttl         = std::chrono::seconds{cfg.at("revocationTtlSeconds").get<int>()};
        o.role_permission_ttl    = std::chrono::seconds{cfg.at("rolePermissionTtlSeconds").get<int>()};
        o.namespace_context_ttl  = std::chrono::seconds{cfg.at("namespaceContextTtlSeconds").get<int>()};
        o.stale_grace            = std::chrono::seconds{cfg.at("staleGraceSeconds").get<int>()};
        o.failure_policy         = cfg.at("failurePolicy").get<std::string>() == "FailOpen" ? FailurePolicy::FailOpen
                                                                                            : FailurePolicy::FailClosed;
        o.now = [&clock]() { return clock.now(); };
        TokenValidator v{jwt_validator(), providers_of(env), o};

        int step_no = 0;
        for (auto const& st : fc.at("steps")) {
            auto const& tok = token_fixtures::token(st.at("token").get<std::string>());
            auto const& p   = st.at("providers");
            env->set(&tok, p.at("revocation").get<std::string>(), p.at("role").get<std::string>(),
                p.at("namespaceContext").get<std::string>());
            clock.set(std::chrono::seconds{st.at("atSeconds").get<int>()});
            auto const r = v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
            EXPECT_EQ(outcome_string(r), st.at("expected").get<std::string>())
                << name << " step " << step_no << " (t=" << st.at("atSeconds").get<int>() << "s)";
            if (!st.at("cumulativeCallCounts").is_null()) {
                auto const& c = st.at("cumulativeCallCounts");
                EXPECT_EQ(env->revocation_calls.load(), c.at("revocation").get<int>()) << name << " step " << step_no;
                EXPECT_EQ(env->role_calls.load(), c.at("role").get<int>()) << name << " step " << step_no;
                EXPECT_EQ(env->context_calls.load(), c.at("namespaceContext").get<int>()) << name << " step " << step_no;
            }
            ++step_no;
        }
    }
}

TEST(TokenValidator, SingleFlightUnderConcurrencyMakesOneCallPerSource) {
    auto const& tok = token_fixtures::token("role_claim_grant");
    auto        env = new_env(tok);
    env->close_gate();
    TokenValidator v{jwt_validator(), providers_of(env)};

    constexpr int n = 50;
    std::atomic<int> ok{0};
    std::vector<std::thread> threads;
    for (int i = 0; i < n; ++i) {
        threads.emplace_back([&]() {
            if (v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok)).has_value()) {
                ++ok;
            }
        });
    }
    // Open the gate only once every caller is blocked on the one shared revocation fetch.
    auto const deadline = std::chrono::steady_clock::now() + 10s;
    while (v.revocation_joined_for_testing() < static_cast<std::size_t>(n)) {
        ASSERT_LT(std::chrono::steady_clock::now(), deadline) << "only " << v.revocation_joined_for_testing() << " joined";
        std::this_thread::sleep_for(1ms);
    }
    while (env->revocation_calls.load() < 1) {
        ASSERT_LT(std::chrono::steady_clock::now(), deadline);
        std::this_thread::sleep_for(1ms);
    }
    env->open_gate();
    for (auto& t : threads) {
        t.join();
    }
    EXPECT_EQ(ok.load(), n);
    EXPECT_EQ(env->revocation_calls.load(), 1);
    EXPECT_EQ(env->role_calls.load(), 1);
    EXPECT_EQ(env->context_calls.load(), 1);
}

TEST(TokenValidator, AFailingRoleProviderIsNeverCachedAsAnEmptyRole) {
    auto const& tok = token_fixtures::token("role_claim_grant");
    FakeClock   clock;
    auto        env = new_env(tok);
    TokenValidatorOptions o;
    o.failure_policy = FailurePolicy::FailOpen;
    o.now            = [&clock]() { return clock.now(); };
    TokenValidator v{jwt_validator(), providers_of(env), o};

    env->set(&tok, "ok", "error", "ok");
    EXPECT_EQ(outcome_string(v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "InsufficientPermissions");
    env->set(&tok, "ok", "ok", "ok");
    EXPECT_EQ(outcome_string(v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
    EXPECT_EQ(env->role_calls.load(), 2);

    // A successful empty answer lives for the TTL only, not for ever.
    auto env2 = new_env(tok);
    env2->role_override = []() -> Expected<std::vector<Permission>, Error> { return std::vector<Permission>{}; };
    TokenValidatorOptions o2;
    o2.now = [&clock]() { return clock.now(); };
    TokenValidator v2{jwt_validator(), providers_of(env2), o2};
    EXPECT_EQ(outcome_string(v2.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "InsufficientPermissions");
    env2->role_override = nullptr;
    clock.set(2h);
    EXPECT_EQ(outcome_string(v2.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
}

TEST(TokenValidator, AdditionalHeadersReachTheProviders) {
    auto const& tok = token_fixtures::token("valid");
    auto        env = new_env(tok);
    TokenValidator v{jwt_validator(), providers_of(env)};
    auto o = validate_options_of(tok);
    o.additional_headers["traceparent"] = "00-abc";
    ASSERT_TRUE(v.validate(tok.at("jwt").get<std::string>(), o).has_value());
    std::lock_guard<std::mutex> lock{env->headers_mutex};
    EXPECT_EQ(env->last_headers["traceparent"], "00-abc");
}

TEST(TokenValidator, AHungProviderTimesOutAndTheSlotRecovers) {
    auto const& tok = token_fixtures::token("valid");
    auto        env = new_env(tok);
    env->close_gate();
    TokenValidatorOptions o;
    o.fetch_timeout = 50ms;
    TokenValidator v{jwt_validator(), providers_of(env), o};

    auto const start = std::chrono::steady_clock::now();
    auto const r     = v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
    EXPECT_EQ(outcome_string(r), "Unavailable");
    EXPECT_LT(std::chrono::steady_clock::now() - start, 5s);

    // The slot was cleared: with the provider back, the next call reaches it and succeeds.
    env->open_gate();
    EXPECT_EQ(outcome_string(v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
    EXPECT_EQ(env->revocation_calls.load(), 2);
}

TEST(TokenValidator, ConcurrentValidationsWithAnExpiredTtlAndAnOutageDoNotDeadlockOrServeStaleForEver) {
    auto const& tok = token_fixtures::token("valid");
    FakeClock   clock;
    auto        env = new_env(tok);
    TokenValidatorOptions o;
    o.now = [&clock]() { return clock.now(); };
    TokenValidator v{jwt_validator(), providers_of(env), o};
    ASSERT_TRUE(v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok)).has_value());

    // TTL (300) over, outage: still served from the stale value within the grace, with one failing fetch.
    env->set(&tok, "error", "ok", "ok");
    clock.set(400s);
    std::vector<std::thread> threads;
    std::atomic<int>         ok{0};
    for (int i = 0; i < 16; ++i) {
        threads.emplace_back([&]() {
            if (v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok)).has_value()) {
                ++ok;
            }
        });
    }
    for (auto& t : threads) {
        t.join();
    }
    EXPECT_EQ(ok.load(), 16);
    // Past TTL + grace the stale value is gone.
    clock.set(901s);
    EXPECT_EQ(outcome_string(v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Unavailable");
}

TEST(TokenValidator, BadTokensAreUnauthenticatedNeverOkAndNeverACrash) {
    auto const& valid = token_fixtures::token("valid");
    auto        env   = new_env(valid);
    TokenValidator v{jwt_validator(), providers_of(env)};
    auto const good = valid.at("jwt").get<std::string>();

    auto flip_signature_byte = [&good]() {
        auto const dot = good.rfind('.');
        std::string t  = good;
        auto const pos = dot + 1 + 40;  // inside the signature, away from the last (partial) base64 char
        t[pos]         = t[pos] == 'A' ? 'B' : 'A';
        return t;
    };
    std::string const header_none = token_fixtures::b64url(R"({"alg":"none","typ":"JWT"})");
    std::string const header_hs   = token_fixtures::b64url(R"({"alg":"HS256","typ":"JWT","kid":"test-key-1"})");
    std::string const header_nokid = token_fixtures::b64url(R"({"alg":"RS256","typ":"JWT"})");
    std::string const payload     = token_fixtures::b64url(R"({"namespace":"testns","exp":4102444800,"iat":1700000000})");

    std::map<std::string, std::string> cases{
        {"two_segments", token_fixtures::jwt("malformed_two_parts")},
        {"empty", ""},
        {"dots_only", ".."},
        {"four_segments", good + ".x"},
        {"alg_none_unsigned", header_none + "." + payload + "."},
        {"alg_none_with_signature", header_none + "." + payload + ".c2ln"},
        {"alg_hs256_signed_with_the_public_key", header_hs + "." + payload + ".c2lnbmVkLXdpdGgtdGhlLXB1YmxpYy1rZXk"},
        {"no_kid", header_nokid + "." + payload + ".c2ln"},
        {"wrong_kid", token_fixtures::jwt("unknown_kid")},
        {"flipped_signature_byte", flip_signature_byte()},
        {"bad_signature", token_fixtures::jwt("bad_signature")},
        {"garbage", "not a token at all"},
        {"very_long_kid", token_fixtures::b64url(R"({"alg":"RS256","kid":")" + std::string(300, 'k') + R"("})") + "." + payload + ".c2ln"},
        {"non_json_payload", token_fixtures::b64url(R"({"alg":"RS256","kid":"test-key-1"})") + "." + token_fixtures::b64url("zzz") + ".c2ln"},
    };
    for (auto const& [name, token] : cases) {
        auto const r = v.validate(token, validate_options_of(valid));
        EXPECT_EQ(outcome_string(r), "Unauthenticated") << name;
        if (r.has_error()) {
            // The raw token is never in the message.
            EXPECT_TRUE(token.empty() || r.error().message.find(token) == std::string::npos) << name;
        }
    }
}

TEST(TokenValidator, ANonCanonicalSpellingOfTheSignatureIsUnauthenticated) {
    // A 2048-bit signature is 256 bytes: the last base64url character carries 2 data bits and 4 spare bits, so 16
    // spellings decode to the same bytes. Revocation hashes the raw token text, so a re-spelled copy of a revoked token
    // must not validate.
    static constexpr char kAlphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    auto const& valid = token_fixtures::token("valid");
    auto        env   = new_env(valid);
    TokenValidator v{jwt_validator(), providers_of(env)};
    auto const     good = valid.at("jwt").get<std::string>();

    EXPECT_EQ(outcome_string(v.validate(good, validate_options_of(valid))), "Ok");

    auto const last = std::string{kAlphabet}.find(good.back());
    ASSERT_NE(last, std::string::npos);
    int respelled = 0;
    for (std::size_t i = 0; i < 64; ++i) {
        if (i == last || (i >> 4) != (last >> 4)) {
            continue;  // same data bits, different spare bits
        }
        auto t = good;
        t.back() = kAlphabet[i];
        auto const r = v.validate(t, validate_options_of(valid));
        EXPECT_EQ(outcome_string(r), "Unauthenticated") << "spelling " << kAlphabet[i];
        if (r.has_error()) {
            EXPECT_EQ(r.error().message.find(t), std::string::npos);
        }
        ++respelled;
    }
    EXPECT_EQ(respelled, 15);

    // Padding after the signature is ignored by a lenient decoder; it must not validate either.
    EXPECT_EQ(outcome_string(v.validate(good + "=", validate_options_of(valid))), "Unauthenticated");
    EXPECT_EQ(outcome_string(v.validate(good + "==", validate_options_of(valid))), "Unauthenticated");
}

TEST(TokenValidator, AThrowingProviderIsUnavailableNotAnException) {
    class Throwing final : public RevocationListProvider {
    public:
        auto get(ProviderContext const&) -> Expected<RevocationList, Error> override { throw std::runtime_error("kaboom"); }
    };
    auto const& tok = token_fixtures::token("valid");
    Providers   p;
    p.revocation = std::make_shared<Throwing>();
    TokenValidator v{jwt_validator(), p};
    auto const     r = v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
    EXPECT_EQ(outcome_string(r), "Unavailable");
}

TEST(TokenValidator, AnUnexpectedInternalFailureIsUnavailable) {
    // The cache clock throws inside validate: not a provider failure, not a token problem.
    auto const& tok = token_fixtures::token("valid");
    auto        env = new_env(tok);
    TokenValidatorOptions o;
    o.now = []() -> std::chrono::steady_clock::time_point { throw std::runtime_error("clock broke"); };
    TokenValidator v{jwt_validator(), providers_of(env), o};
    auto const     r = v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
    ASSERT_TRUE(r.has_error());
    EXPECT_EQ(r.error().outcome, Outcome::Unavailable);
}

TEST(TokenValidator, AnInvalidBloomFilterIsAProviderFailure) {
    class BadBloom final : public RevocationListProvider {
    public:
        auto get(ProviderContext const&) -> Expected<RevocationList, Error> override {
            RevocationList rl;
            rl.filter.m    = 1000;  // != 6 * 64
            rl.filter.k    = 13;
            rl.filter.bits = std::vector<std::uint64_t>(6, 0);
            return rl;
        }
    };
    auto const& tok = token_fixtures::token("valid");
    Providers   p;
    p.revocation = std::make_shared<BadBloom>();
    TokenValidator closed{jwt_validator(), p};
    EXPECT_EQ(outcome_string(closed.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Unavailable");
    TokenValidatorOptions open;
    open.failure_policy = FailurePolicy::FailOpen;
    TokenValidator opened{jwt_validator(), p, open};
    EXPECT_EQ(outcome_string(opened.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
}

TEST(TokenValidator, MissingProvidersCountAsFailedProviders) {
    auto const& tok = token_fixtures::token("valid");
    TokenValidator none{jwt_validator(), Providers{}};
    EXPECT_EQ(outcome_string(none.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Unavailable");
}

TEST(TokenValidator, ATokenWithoutPermissionsClaimIsUnauthenticatedWhenRequired) {
    auto const& tok = token_fixtures::token("refresh_token_shape");  // fixture payload has no permissions key
    auto env        = new_env(tok);
    TokenValidatorOptions o;
    o.require_permissions_claim = true;
    TokenValidator v{jwt_validator(), providers_of(env), o};
    auto const r = v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
    EXPECT_EQ(outcome_string(r), "Unauthenticated");
    if (!r.has_value()) {
        EXPECT_EQ(r.error().message, "token is not an access token (no permissions claim)");
    }
    // Rejected before the revocation check: no provider call.
    EXPECT_EQ(env->revocation_calls.load(), 0);
}

TEST(TokenValidator, ATokenWithoutPermissionsClaimIsNotCheckedByDefault) {
    auto const& tok = token_fixtures::token("valid");
    auto env        = new_env(tok);
    TokenValidator v{jwt_validator(), providers_of(env)};
    auto const r = v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
    EXPECT_EQ(outcome_string(r), "Ok");
}

TEST(TokenValidator, APermissionsClaimPresentPassesTheRequiredCheck) {
    auto const& tok = token_fixtures::token("wildcard_grant");  // carries a non-null permissions array
    auto env        = new_env(tok);
    TokenValidatorOptions o;
    o.require_permissions_claim = true;
    TokenValidator v{jwt_validator(), providers_of(env), o};
    auto const r = v.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
    EXPECT_NE(r.has_value() ? std::string{} : r.error().message,
        "token is not an access token (no permissions claim)");
}
TEST(TokenValidator, OutcomeNamesArePinned) {
    EXPECT_EQ(outcome_name(Outcome::Ok), "Ok");
    EXPECT_EQ(outcome_name(Outcome::Unauthenticated), "Unauthenticated");
    EXPECT_EQ(outcome_name(Outcome::NamespaceMismatch), "NamespaceMismatch");
    EXPECT_EQ(outcome_name(Outcome::InsufficientPermissions), "InsufficientPermissions");
    EXPECT_EQ(outcome_name(Outcome::TokenRevoked), "TokenRevoked");
    EXPECT_EQ(outcome_name(Outcome::UserRevoked), "UserRevoked");
    EXPECT_EQ(outcome_name(Outcome::Unavailable), "Unavailable");
}

TEST(TokenValidator, TheMessageNeverCarriesTheTokenOrItsSegments) {
    auto const& tok = token_fixtures::token("wrong_issuer");
    auto        env = new_env(tok);
    TokenValidatorOptions o;
    o.expected_issuer = "https://someone-else.example";
    TokenValidator v{jwt_validator(), providers_of(env), o};
    auto const     jwt = tok.at("jwt").get<std::string>();
    auto const     r   = v.validate(jwt, validate_options_of(tok));
    ASSERT_TRUE(r.has_error());
    EXPECT_EQ(r.error().outcome, Outcome::Unauthenticated);
    EXPECT_EQ(r.error().message.find(jwt), std::string::npos);
    EXPECT_EQ(r.error().message.find(jwt.substr(0, 20)), std::string::npos);
}
