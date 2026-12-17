// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/wrappers/iam/IamTokenValidator.h>

// wrappers
#include <accelbyte/wrappers/iam/OAuth2Wrapper.h>

// third-party
#include <nlohmann/json.hpp>

// AccelByte SDK
#include <accelbyte/SDK/Auth/JwtValidator.h>
#include <accelbyte/SDK/Auth/Providers.h>
#include <accelbyte/SDK/Types/HttpResponse.h>

// STL
#include <algorithm>
#include <chrono>
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace accelbyte::wrappers {

namespace {

using Json = nlohmann::json;

// A provider response body larger than this is an error (the whole body is parsed as JSON).
constexpr std::size_t kMaxResponseBytes = 16U * 1024U * 1024U;

// Every provider request, the JWKS one included, has its own transport timeout (the validator additionally bounds
// each provider call with TokenValidatorOptions::fetch_timeout).
constexpr auto kRequestTimeout = std::chrono::seconds{30};

constexpr auto kJwksPath       = "/iam/v3/oauth/jwks";
constexpr auto kRevocationPath = "/iam/v3/oauth/revocationlist";
constexpr auto kRolePath       = "/iam/v3/admin/roles/{roleId}";
constexpr auto kOverridePath   = "/iam/v3/admin/namespaces/{namespace}/roleoverride/{roleId}/permissions";
constexpr auto kContextPath    = "/basic/v1/admin/namespaces/{namespace}/context";

auto make_error(std::string message, int const status = 0, ErrorKind const kind = ErrorKind::Unknown) -> Error {
    Error err;
    err.message     = std::move(message);
    err.status_code = status;
    err.kind        = kind;
    return err;
}

auto ascii_lower(std::string text) -> std::string {
    std::transform(text.begin(), text.end(), text.begin(), [](char c) {
        return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    });
    return text;
}

// Headers of the validation in progress: the JWKS fetcher of the core takes no arguments, and the core runs it
// on the thread that called validate().
thread_local std::map<std::string, std::string> const* g_current_headers = nullptr;

class HeaderScope {
public:
    explicit HeaderScope(std::map<std::string, std::string> const* headers) { g_current_headers = headers; }
    HeaderScope(HeaderScope const&)                    = delete;
    HeaderScope(HeaderScope&&)                         = delete;
    auto operator=(HeaderScope const&) -> HeaderScope& = delete;
    auto operator=(HeaderScope&&) -> HeaderScope&      = delete;
    ~HeaderScope() { g_current_headers = nullptr; }
};

// Sends the validator's GET requests.
class Api {
public:
    enum class Auth { None, Basic, Bearer };

    Api(IAccelByteInstance* sdk, IamTokenValidator::AdminLogin login) : sdk_(sdk), login_(std::move(login)) {}

    [[nodiscard]] auto base_url() const -> std::string {
        auto base = sdk_->get_config()->get_base_url();
        while (!base.empty() && base.back() == '/') {
            base.pop_back();
        }
        return base;
    }

    [[nodiscard]] auto fetch_jwks() -> Expected<std::vector<JsonWebKey>, Error> {
        auto const body = get(g_current_headers, kJwksPath, {}, Auth::None);
        if (body.has_error()) {
            return unexpected(body.error());
        }
        return parse_jwks(body.value());
    }

    // GET one path and return the 2xx body. Any other status, a transport failure, an oversized body or a missing
    // admin token is an error.
    [[nodiscard]] auto get(std::map<std::string, std::string> const* additional, std::string const& path,
        std::vector<std::pair<std::string, std::string>> const& path_params, Auth const auth)
        -> Expected<std::string, Error> {
        if (auth == Auth::Bearer) {
            auto ready = ensure_token();
            if (ready.has_error()) {
                return unexpected(ready.error());
            }
        }
        auto builder = sdk_->raw();
        (void)builder.get(base_url() + path).accepts("application/json").with_no_cache().with_timeout(
            std::chrono::duration_cast<std::chrono::milliseconds>(kRequestTimeout));
        for (auto const& [key, value] : path_params) {
            (void)builder.with_path_param(key, value);
        }
        if (additional != nullptr) {
            for (auto const& [key, value] : *additional) {
                if (ascii_lower(key) != "authorization") {
                    (void)builder.with_header(key, value);
                }
            }
        }
        if (auth == Auth::Basic) {
            auto const* config = sdk_->get_config();
            (void)builder.with_basic_auth(config->get_client_id(), config->get_client_secret());
        } else if (auth == Auth::Bearer) {
            (void)builder.with_bearer_token();
        }
        auto result = builder.execute().get();
        if (auto* err = std::get_if<Error>(&result)) {
            return unexpected(*err);
        }
        auto& response = std::get<HttpResponse>(result);
        if (response.status_code < 200 || response.status_code >= 300) {
            return unexpected(make_error("token validator: GET " + path + " returned HTTP "
                + std::to_string(response.status_code), response.status_code, ErrorKind::ServerError));
        }
        if (response.body.size() > kMaxResponseBytes) {
            return unexpected(make_error("token validator: GET " + path + ": response body exceeds "
                + std::to_string(kMaxResponseBytes) + " bytes", response.status_code, ErrorKind::ParseError));
        }
        return std::move(response.body);
    }

    // GET and parse the JSON body.
    [[nodiscard]] auto get_json(ProviderContext const& context, std::string const& path,
        std::vector<std::pair<std::string, std::string>> const& path_params, Auth const auth)
        -> Expected<Json, Error> {
        auto body = get(&context.additional_headers, path, path_params, auth);
        if (body.has_error()) {
            return unexpected(body.error());
        }
        auto parsed = Json::parse(body.value(), nullptr, false);
        if (parsed.is_discarded()) {
            return unexpected(make_error("token validator: GET " + path + ": response is not JSON",
                0, ErrorKind::ParseError));
        }
        return parsed;
    }

private:
    // Makes sure the instance holds a token, logging in once only when it holds none at all. A stored token, even
    // an expired one, is never replaced: the bearer request then fails through the normal credential path.
    [[nodiscard]] auto ensure_token() -> Expected<void, Error> {
        auto* creds = sdk_->get_credentials();
        if (creds == nullptr) {
            return unexpected(make_error("token validator: the SDK instance has no credential manager",
                0, ErrorKind::ConfigError));
        }
        if (creds->get_current_token().has_value()) {
            return {};
        }
        std::lock_guard<std::mutex> lock(login_mutex_);
        if (creds->get_current_token().has_value()) {
            return {};  // another caller logged in while this one waited
        }
        if (!login_) {
            return unexpected(make_error("token validator: no admin token available and no login configured",
                0, ErrorKind::AuthError));
        }
        auto logged_in = login_();
        if (logged_in.has_error()) {
            auto err    = logged_in.error();
            err.message = "token validator: admin token login failed: " + err.message;
            return unexpected(std::move(err));
        }
        if (!creds->get_current_token().has_value()) {
            return unexpected(make_error("token validator: admin token unavailable after login",
                0, ErrorKind::AuthError));
        }
        return {};
    }

    IAccelByteInstance*           sdk_;
    IamTokenValidator::AdminLogin login_;
    std::mutex                    login_mutex_{};
};

// ---- JSON helpers ----

// Exact key first, then the first case-insensitive match. Null counts as absent.
auto find_key(Json const& object, std::string const& name) -> Json const* {
    auto const exact = object.find(name);
    if (exact != object.end()) {
        return exact->is_null() ? nullptr : &*exact;
    }
    auto const folded = ascii_lower(name);
    for (auto it = object.begin(); it != object.end(); ++it) {
        if (ascii_lower(it.key()) == folded) {
            return it->is_null() ? nullptr : &*it;
        }
    }
    return nullptr;
}

auto bad(std::string message) -> Error {
    return make_error("token validator: " + std::move(message), 0, ErrorKind::ParseError);
}

// An exact unsigned integer: nlohmann keeps integers up to 2^64-1 exact, never through a double.
auto as_u64(Json const& value, std::string const& what) -> Expected<std::uint64_t, Error> {
    if (!value.is_number_unsigned()) {
        return unexpected(bad(what + " is not an unsigned integer"));
    }
    return value.get<std::uint64_t>();
}

// ---- revoked_at ----

// Days since 1970-01-01 of a proleptic Gregorian date.
auto days_from_civil(std::int64_t year, unsigned const month, unsigned const day) -> std::int64_t {
    year -= month <= 2 ? 1 : 0;
    auto const era = (year >= 0 ? year : year - 399) / 400;
    auto const yoe = static_cast<unsigned>(year - era * 400);
    auto const doy = (153U * (month > 2 ? month - 3 : month + 9) + 2U) / 5U + day - 1U;
    auto const doe = yoe * 365U + yoe / 4U - yoe / 100U + doy;
    return era * 146097 + static_cast<std::int64_t>(doe) - 719468;
}

auto digits(std::string const& text, std::size_t const pos, std::size_t const count, int& out) -> bool {
    if (pos + count > text.size()) {
        return false;
    }
    int value = 0;
    for (std::size_t i = 0; i < count; ++i) {
        auto const c = text[pos + i];
        if (c < '0' || c > '9') {
            return false;
        }
        value = value * 10 + (c - '0');
    }
    out = value;
    return true;
}

// Epoch seconds of an RFC 3339 timestamp (fraction ignored, floored); nullopt when it is not one.
auto parse_rfc3339(std::string const& text) -> std::optional<std::int64_t> {
    int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0;
    if (text.size() < 20 || !digits(text, 0, 4, year) || text[4] != '-' || !digits(text, 5, 2, month)
        || text[7] != '-' || !digits(text, 8, 2, day) || (text[10] != 'T' && text[10] != 't' && text[10] != ' ')
        || !digits(text, 11, 2, hour) || text[13] != ':' || !digits(text, 14, 2, minute) || text[16] != ':'
        || !digits(text, 17, 2, second)) {
        return std::nullopt;
    }
    std::size_t pos = 19;
    if (pos < text.size() && text[pos] == '.') {
        ++pos;
        auto const start = pos;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') {
            ++pos;
        }
        if (pos == start) {
            return std::nullopt;
        }
    }
    std::int64_t offset_seconds = 0;
    if (pos < text.size() && (text[pos] == 'Z' || text[pos] == 'z')) {
        ++pos;
    } else if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) {
        auto const sign = text[pos] == '-' ? -1 : 1;
        int offset_hour = 0, offset_minute = 0;
        if (!digits(text, pos + 1, 2, offset_hour)) {
            return std::nullopt;
        }
        pos += 3;
        if (pos < text.size() && text[pos] == ':') {
            ++pos;
        }
        if (!digits(text, pos, 2, offset_minute)) {
            return std::nullopt;
        }
        pos += 2;
        if (offset_hour > 23 || offset_minute > 59) {
            return std::nullopt;
        }
        offset_seconds = sign * (offset_hour * 3600 + offset_minute * 60);
    } else {
        return std::nullopt;
    }
    if (pos != text.size() || month < 1 || month > 12 || day < 1 || day > 31 || hour > 23 || minute > 59
        || second > 60) {
        return std::nullopt;
    }
    auto const days = days_from_civil(year, static_cast<unsigned>(month), static_cast<unsigned>(day));
    return days * 86400 + hour * 3600 + minute * 60 + second - offset_seconds;
}

auto floor_to_seconds(double const value) -> std::optional<std::int64_t> {
    auto const floored = std::floor(value);
    if (!(floored >= -9.0e18 && floored <= 9.0e18)) {
        return std::nullopt;
    }
    return static_cast<std::int64_t>(floored);
}

// Epoch seconds (floored) from a JSON number, a numeric string or an RFC 3339 string.
auto parse_revoked_at(Json const* raw) -> Expected<std::int64_t, Error> {
    if (raw == nullptr || raw->is_null()) {
        return unexpected(bad("missing revoked_at"));
    }
    if (raw->is_number_unsigned()) {
        auto const value = raw->get<std::uint64_t>();
        if (value > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
            return unexpected(bad("revoked_at is out of range"));
        }
        return static_cast<std::int64_t>(value);
    }
    if (raw->is_number_integer()) {
        return raw->get<std::int64_t>();
    }
    if (raw->is_number_float()) {
        auto const seconds = floor_to_seconds(raw->get<double>());
        if (!seconds) {
            return unexpected(bad("revoked_at is out of range"));
        }
        return *seconds;
    }
    if (!raw->is_string()) {
        return unexpected(bad("bad revoked_at type"));
    }
    auto text        = raw->get<std::string>();
    auto const first = text.find_first_not_of(" \t\r\n");
    auto const last  = text.find_last_not_of(" \t\r\n");
    text             = first == std::string::npos ? std::string{} : text.substr(first, last - first + 1);
    if (text.empty()) {
        return unexpected(bad("empty revoked_at"));
    }
    if (auto const stamp = parse_rfc3339(text)) {
        return *stamp;
    }
    char* end = nullptr;
    errno     = 0;
    auto const whole = std::strtoll(text.c_str(), &end, 10);
    if (errno == 0 && end == text.c_str() + text.size()) {
        return static_cast<std::int64_t>(whole);
    }
    errno              = 0;
    auto const decimal = std::strtod(text.c_str(), &end);
    if (errno == 0 && end == text.c_str() + text.size()) {
        if (auto const seconds = floor_to_seconds(decimal)) {
            return *seconds;
        }
    }
    return unexpected(bad("bad revoked_at '" + text + "'"));
}

// ---- decoding ----

auto decode_revocation(Json const& body) -> Expected<RevocationList, Error> {
    if (!body.is_object()) {
        return unexpected(bad("decode revocation list: not a JSON object"));
    }
    RevocationList list{};
    auto const tokens = body.find("revoked_tokens");
    if (tokens != body.end() && !tokens->is_null()) {
        if (!tokens->is_object()) {
            return unexpected(bad("decode revocation list: revoked_tokens is not an object"));
        }
        auto const m = tokens->find("m");
        if (m != tokens->end() && !m->is_null()) {
            auto value = as_u64(*m, "revoked_tokens.m");
            if (value.has_error()) {
                return unexpected(value.error());
            }
            list.filter.m = value.value();
        }
        auto const k = tokens->find("k");
        if (k == tokens->end()) {
            return unexpected(bad("revoked_tokens.k is missing"));
        }
        auto k_value = as_u64(*k, "revoked_tokens.k");
        if (k_value.has_error()) {
            return unexpected(k_value.error());
        }
        list.filter.k = k_value.value();
        auto const bits = tokens->find("bits");
        if (bits != tokens->end() && !bits->is_null()) {
            if (!bits->is_array()) {
                return unexpected(bad("revoked_tokens.bits is not a list"));
            }
            list.filter.bits.reserve(bits->size());
            for (auto const& word : *bits) {
                auto value = as_u64(word, "revoked_tokens.bits[]");
                if (value.has_error()) {
                    return unexpected(value.error());
                }
                list.filter.bits.push_back(value.value());
            }
        }
    }
    auto const users = body.find("revoked_users");
    if (users != body.end() && !users->is_null()) {
        if (!users->is_array()) {
            return unexpected(bad("decode revocation list: revoked_users is not a list"));
        }
        for (auto const& user : *users) {
            auto const id = user.is_object() ? user.find("id") : user.end();
            if (!user.is_object() || id == user.end() || !id->is_string() || id->get<std::string>().empty()) {
                return unexpected(bad("revoked user without id"));
            }
            auto const at   = user.find("revoked_at");
            auto revoked_at = parse_revoked_at(at == user.end() ? nullptr : &*at);
            if (revoked_at.has_error()) {
                return unexpected(revoked_at.error());
            }
            list.revoked_users.push_back(RevokedUser{id->get<std::string>(), revoked_at.value()});
        }
    }
    return list;
}

auto decode_permissions(Json const& body, std::string const& what) -> Expected<std::vector<Permission>, Error> {
    if (!body.is_object()) {
        return unexpected(bad("decode " + what + ": not a JSON object"));
    }
    std::vector<Permission> out;
    auto const* items = find_key(body, "permissions");
    if (items == nullptr) {
        return out;
    }
    if (!items->is_array()) {
        return unexpected(bad("decode " + what + ": permissions is not a list"));
    }
    for (auto const& item : *items) {
        if (!item.is_object()) {
            return unexpected(bad("decode " + what + ": permission is not an object"));
        }
        auto const* resource = find_key(item, "resource");
        auto const* action   = find_key(item, "action");
        if (resource == nullptr || !resource->is_string() || resource->get<std::string>().empty()) {
            return unexpected(bad("decode " + what + ": permission without resource"));
        }
        // A range-checked int64: no 32-bit truncation, no wrap of an unsigned above the int64 maximum.
        if (action == nullptr || !(action->is_number_integer() || action->is_number_unsigned())) {
            return unexpected(bad("decode " + what + ": permission action is not an integer"));
        }
        if (action->is_number_unsigned()
            && action->get<std::uint64_t>() > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
            return unexpected(bad("decode " + what + ": permission action is out of range"));
        }
        out.push_back(Permission{resource->get<std::string>(), action->get<std::int64_t>()});
    }
    return out;
}

// ---- providers ----

class RevocationProvider final : public RevocationListProvider {
public:
    explicit RevocationProvider(std::shared_ptr<Api> api) : api_(std::move(api)) {}

    [[nodiscard]] auto get(ProviderContext const& context) -> Expected<RevocationList, Error> override {
        auto body = api_->get_json(context, kRevocationPath, {}, Api::Auth::Basic);
        if (body.has_error()) {
            return unexpected(body.error());
        }
        return decode_revocation(body.value());
    }

private:
    std::shared_ptr<Api> api_;
};

class RoleProvider final : public RolePermissionProvider {
public:
    explicit RoleProvider(std::shared_ptr<Api> api) : api_(std::move(api)) {}

    [[nodiscard]] auto get_role(ProviderContext const& context, std::string const& role_id)
        -> Expected<std::vector<Permission>, Error> override {
        auto body = api_->get_json(context, kRolePath, {{"roleId", role_id}}, Api::Auth::Bearer);
        if (body.has_error()) {
            return unexpected(body.error());
        }
        return decode_permissions(body.value(), "role '" + role_id + "'");
    }

    // The BE answers 200 with the role's own permissions when the namespace has no override.
    [[nodiscard]] auto get_role_override(
        ProviderContext const& context, std::string const& namespace_name, std::string const& role_id)
        -> Expected<std::vector<Permission>, Error> override {
        auto body = api_->get_json(context, kOverridePath, {{"namespace", namespace_name}, {"roleId", role_id}},
            Api::Auth::Bearer);
        if (body.has_error()) {
            return unexpected(body.error());
        }
        return decode_permissions(body.value(), "role override '" + namespace_name + "'/'" + role_id + "'");
    }

private:
    std::shared_ptr<Api> api_;
};

class ContextProvider final : public NamespaceContextProvider {
public:
    explicit ContextProvider(std::shared_ptr<Api> api) : api_(std::move(api)) {}

    [[nodiscard]] auto get(ProviderContext const& context, std::string const& namespace_name)
        -> Expected<NamespaceContext, Error> override {
        auto body = api_->get_json(context, kContextPath, {{"namespace", namespace_name}}, Api::Auth::Bearer);
        if (body.has_error()) {
            return unexpected(body.error());
        }
        auto const& json = body.value();
        if (!json.is_object()) {
            return unexpected(bad("decode namespace context '" + namespace_name + "': not a JSON object"));
        }
        auto const text = [&json](char const* name) {
            auto const* value = find_key(json, name);
            return value != nullptr && value->is_string() ? value->get<std::string>() : std::string{};
        };
        NamespaceContext out{};
        out.namespace_name      = text("namespace");
        out.type                = text("type");
        out.publisher_namespace = text("publisherNamespace");
        out.studio_namespace    = text("studioNamespace");
        return out;
    }

private:
    std::shared_ptr<Api> api_;
};

// The default lazy login: client_credentials through the IAM wrapper.
auto client_credentials_login(IAccelByteInstance* sdk) -> IamTokenValidator::AdminLogin {
    return [sdk]() -> Expected<void, Error> {
        OAuth2Wrapper wrapper{sdk};
        auto token = wrapper.login_client_credentials().get();
        if (token.has_error()) {
            return unexpected(token.error());
        }
        return {};
    };
}

} // namespace

struct IamTokenValidator::State {
    explicit State(TokenValidator validator_in) : validator(std::move(validator_in)) {}
    TokenValidator validator;
};

IamTokenValidator::IamTokenValidator(std::unique_ptr<State> state) : state_(std::move(state)) {}
IamTokenValidator::IamTokenValidator(IamTokenValidator&&) noexcept                    = default;
auto IamTokenValidator::operator=(IamTokenValidator&&) noexcept -> IamTokenValidator& = default;
IamTokenValidator::~IamTokenValidator()                                               = default;

auto IamTokenValidator::create(IAccelByteInstance& sdk, TokenValidatorOptions options)
    -> Expected<IamTokenValidator, Error> {
    return create(sdk, std::move(options), client_credentials_login(&sdk));
}

auto IamTokenValidator::create(IAccelByteInstance& sdk, TokenValidatorOptions options, AdminLogin login)
    -> Expected<IamTokenValidator, Error> {
    if (sdk.get_http_client() == nullptr || sdk.get_config() == nullptr) {
        return unexpected(make_error("token validator: the SDK instance has no HTTP client or config",
            0, ErrorKind::ConfigError));
    }
    // IAM refresh and ID tokens share the access token signing key and carry no permissions claim: always reject them.
    // TokenValidatorOptions is a plain bool, so a caller cannot opt out here (no unset state to detect).
    options.require_permissions_claim = true;
    auto api = std::make_shared<Api>(&sdk, std::move(login));
    JwtValidator jwt{std::make_shared<JwksCache>(), [api]() { return api->fetch_jwks(); }};
    Providers providers{
        std::make_shared<RevocationProvider>(api),
        std::make_shared<RoleProvider>(api),
        std::make_shared<ContextProvider>(api)};
    // The instance owns the debugger and outlives the validator: a non-owning handle.
    std::shared_ptr<IDebugger> log{sdk.get_debugger(), [](IDebugger*) {}};
    return IamTokenValidator{std::make_unique<State>(
        TokenValidator{std::move(jwt), std::move(providers), std::move(options), std::move(log)})};
}

auto IamTokenValidator::validate(std::string const& token, ValidateOptions const& options) const
    -> Expected<Claims, ValidationError> {
    // The JWKS fetch runs inline on this thread; the providers get the headers through their context.
    HeaderScope const scope{&options.additional_headers};
    return state_->validator.validate(token, options);
}

} // namespace accelbyte::wrappers
