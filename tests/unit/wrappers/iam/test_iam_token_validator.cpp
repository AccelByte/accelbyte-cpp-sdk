// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// project
#include "../../core/token_fixtures.h"
#include "TestSdkFactory.h"

// wrappers
#include <accelbyte/wrappers/iam/IamTokenValidator.h>

// third-party
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

// AccelByte SDK
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Time/NoOpServerTimeClock.h>

// STL
#include <algorithm>
#include <atomic>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <string>
#include <vector>

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace accelbyte::wrappers;
using namespace testing;

namespace {

using Json = nlohmann::json;

struct Seen {
    std::string                        method{};
    std::string                        url{};
    std::unordered_map<std::string, std::string> headers{};
};

// A fake IAM + Basic backend answering from one fixture token (the data the Go and Java tests serve), recording
// every request. Providers run on background threads, hence the mutex.
class Backend {
public:
    explicit Backend(Json const* token) : token_(token) {}

    int  revocation_status{200};
    int  role_status{200};
    std::string revocation_body_override{};
    std::string role_body_override{};
    std::string cache_control{};

    auto handle(HttpRequest const& req) -> HttpResult {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            seen_.push_back(Seen{req.method, req.url, req.headers});
        }
        HttpResponse resp{};
        resp.status_code = 200;
        if (!cache_control.empty()) {
            resp.headers["Cache-Control"] = cache_control;
        }
        auto const& url = req.url;
        if (url.find("/iam/v3/oauth/jwks") != std::string::npos) {
            resp.body = token_fixtures::fixtures().at("jwks").dump();
        } else if (url.find("/iam/v3/oauth/revocationlist") != std::string::npos) {
            resp.status_code = revocation_status;
            resp.body = !revocation_body_override.empty() ? revocation_body_override : revocation_json();
        } else if (url.find("/basic/v1/admin/namespaces/") != std::string::npos) {
            resp.body = context_json(url);
        } else if (url.find("/iam/v3/admin/") != std::string::npos) {
            resp.status_code = role_status;
            resp.body = !role_body_override.empty() ? role_body_override : role_json(url);
        } else {
            resp.status_code = 404;
        }
        return resp;
    }

    auto seen() const -> std::vector<Seen> {
        std::lock_guard<std::mutex> lock(mutex_);
        return seen_;
    }

    auto count(std::string const& part) const -> int {
        int n = 0;
        for (auto const& s : seen()) {
            if (s.url.find(part) != std::string::npos) {
                ++n;
            }
        }
        return n;
    }

private:
    auto revocation_json() const -> std::string {
        auto const& list = token_->at("revocationList");
        Json body;
        body["revoked_tokens"] = {{"m", list.at("bloom").at("m")}, {"k", list.at("bloom").at("k")},
            {"bits", list.at("bloom").at("bits")}};
        body["revoked_users"] = Json::array();
        for (auto const& u : list.at("revokedUsers")) {
            body["revoked_users"].push_back({{"id", u.at("id")}, {"revoked_at", u.at("revokedAt")}});
        }
        return body.dump();
    }

    auto role_json(std::string const& url) const -> std::string {
        for (auto const& rp : token_->at("rolePermissions")) {
            auto const role = rp.at("roleId").get<std::string>();
            bool const is_override = rp.at("kind").get<std::string>() == "override";
            bool const hit = is_override
                ? url.find("/namespaces/" + rp.at("namespace").get<std::string>() + "/roleoverride/" + role + "/")
                    != std::string::npos
                : url.find("/iam/v3/admin/roles/" + role) != std::string::npos;
            if (hit) {
                return Json{{"roleId", role}, {"permissions", rp.at("permissions")}}.dump();
            }
        }
        return Json{{"permissions", Json::array()}}.dump();
    }

    auto context_json(std::string const& url) const -> std::string {
        for (auto const& c : token_->at("namespaceContexts")) {
            if (url.find("/namespaces/" + c.at("namespace").get<std::string>() + "/context") != std::string::npos) {
                return c.dump();
            }
        }
        return "{}";
    }

    Json const*       token_;
    mutable std::mutex mutex_{};
    std::vector<Seen> seen_{};
};

// How the instance's credential manager looks.
enum class Held { Usable, ExpiredUnusable, None };

struct Env {
    TestSdkFixture            f{};
    std::shared_ptr<Backend>  backend{};
    std::atomic<int>          logins{0};
    std::atomic<bool>         logged_in{false};
};

auto make_env(Json const& token, Held const held, std::shared_ptr<Env> env = nullptr) -> std::shared_ptr<Env> {
    if (!env) {
        env = std::make_shared<Env>();
    }
    env->f       = make_test_sdk();
    env->backend = std::make_shared<Backend>(&token);
    auto backend = env->backend;
    ON_CALL(*env->f.http, send(_)).WillByDefault([backend](HttpRequest const& req) { return backend->handle(req); });
    EXPECT_CALL(*env->f.http, send(_)).Times(AnyNumber());

    TokenData stored;
    stored.access_token = "admin-token";
    stored.expires_in   = 3600;
    stored.issued_at    = 1;  // long expired
    auto* raw           = env.get();
    ON_CALL(*env->f.creds, get_current_token()).WillByDefault([raw, held, stored]() -> std::optional<TokenData> {
        if (held == Held::None && !raw->logged_in) {
            return std::nullopt;
        }
        return stored;
    });
    ON_CALL(*env->f.creds, get_valid_token()).WillByDefault([held]() -> std::string {
        return held == Held::ExpiredUnusable ? std::string{} : std::string{"test-token"};
    });
    return env;
}

auto validate_options_of(Json const& token) -> ValidateOptions {
    ValidateOptions o;
    auto const& opts = token.at("options");
    if (!opts.at("namespace").is_null()) {
        o.namespace_name = opts.at("namespace").get<std::string>();
    }
    if (!opts.at("userId").is_null()) {
        o.user_id = opts.at("userId").get<std::string>();
    }
    if (!opts.at("permission").is_null()) {
        o.permission = Permission{opts.at("permission").at("resource").get<std::string>(),
            opts.at("permission").at("action").get<std::int64_t>()};
    }
    return o;
}

auto options_of(Json const& token) -> TokenValidatorOptions {
    TokenValidatorOptions o;
    if (!token.at("validatorOptions").at("expectedIssuer").is_null()) {
        o.expected_issuer = token.at("validatorOptions").at("expectedIssuer").get<std::string>();
    }
    if (!token.at("validatorOptions").at("expectedAudience").is_null()) {
        o.expected_audience = token.at("validatorOptions").at("expectedAudience").get<std::string>();
    }
    o.require_permissions_claim = token.at("validatorOptions").value("requirePermissionsClaim", false);
    return o;
}

auto make_validator(Env& env, TokenValidatorOptions options, IamTokenValidator::AdminLogin login = {})
    -> IamTokenValidator {
    auto created = login ? IamTokenValidator::create(*env.f.sdk, std::move(options), std::move(login))
                         : IamTokenValidator::create(*env.f.sdk, std::move(options));
    EXPECT_TRUE(created.has_value());
    return std::move(created.value());
}

auto outcome_str(Expected<Claims, ValidationError> const& r) -> std::string {
    return std::string{outcome_name(outcome_of(r))};
}

} // namespace

TEST(IamTokenValidator, EveryFixtureTokenGivesItsOutcomeThroughTheHttpProviders) {
    for (auto const& tok : token_fixtures::fixtures().at("tokens")) {
        auto const name = tok.at("name").get<std::string>();
        auto env        = make_env(tok, Held::Usable);
        auto validator  = make_validator(*env, options_of(tok));
        auto const r    = validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
        EXPECT_EQ(outcome_str(r), tok.at("expected").get<std::string>()) << name;
    }
}

TEST(IamTokenValidator, ARevokedTokenIsTokenRevoked) {
    auto const& tok = token_fixtures::token("revoked_token");
    auto env        = make_env(tok, Held::Usable);
    auto validator  = make_validator(*env, options_of(tok));
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
        "TokenRevoked");
    EXPECT_EQ(env->backend->count("/iam/v3/oauth/revocationlist"), 1);
}

TEST(IamTokenValidator, RevokedAtAsRfc3339OrNumberRevokesTheUser) {
    auto const& tok = token_fixtures::token("revoked_user");  // revokedAt 1700000100 is after iat 1700000000
    for (std::string const revoked_at : {R"("2023-11-14T22:15:00Z")", R"("2023-11-15T00:15:00+02:00")",
             R"("2023-11-14T22:15:00.999Z")", "1700000100", R"("1700000100")", "1700000100.5"}) {
        auto env = make_env(tok, Held::Usable);
        env->backend->revocation_body_override =
            R"({"revoked_tokens":{"m":1024,"k":13,"bits":[0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0]},)"
            R"("revoked_users":[{"id":"user-0001","revoked_at":)" + revoked_at + "}]}";
        auto validator = make_validator(*env, options_of(tok));
        EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
            "UserRevoked") << revoked_at;
    }
}

TEST(IamTokenValidator, ARevokedAtBeforeTheIssueTimeLeavesTheTokenValid) {
    auto const& tok = token_fixtures::token("revoked_user");
    auto env        = make_env(tok, Held::Usable);
    env->backend->revocation_body_override =
        R"({"revoked_tokens":{"m":1024,"k":13,"bits":[0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0]},)"
        R"("revoked_users":[{"id":"user-0001","revoked_at":"2023-11-14T22:13:19Z"}]})";
    auto validator = make_validator(*env, options_of(tok));
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
}

TEST(IamTokenValidator, BloomWordsAboveTwoToThe53AreReadExactly) {
    // Every bit set: any token is "revoked". A word read through a double would be 2^64, out of range, and the
    // validator would answer Unavailable instead.
    auto const& tok = token_fixtures::token("valid");
    auto env        = make_env(tok, Held::Usable);
    Json bits       = Json::array();
    for (int i = 0; i < 16; ++i) {
        bits.push_back(18446744073709551615ULL);
    }
    env->backend->revocation_body_override =
        Json{{"revoked_tokens", {{"m", 1024}, {"k", 13}, {"bits", bits}}}, {"revoked_users", Json::array()}}.dump();
    auto validator = make_validator(*env, options_of(tok));
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
        "TokenRevoked");
}

TEST(IamTokenValidator, ARoleAndItsNamespaceOverrideGrantThePermission) {
    auto const& tok = token_fixtures::token("namespace_role_grant");
    auto env        = make_env(tok, Held::Usable);
    auto validator  = make_validator(*env, options_of(tok));
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
    EXPECT_EQ(env->backend->count("/iam/v3/admin/namespaces/testns/roleoverride/role-ns-1/permissions"), 1);
    EXPECT_EQ(env->backend->count("/basic/v1/admin/namespaces/testns/context"), 1);
    for (auto const& s : env->backend->seen()) {
        if (s.url.find("/iam/v3/admin/") != std::string::npos) {
            EXPECT_EQ(s.headers.at("Authorization"), "Bearer test-token");
        }
    }
}

TEST(IamTokenValidator, AWildcardNamespaceRoleIsReadFromTheRoleEndpoint) {
    auto const& tok = token_fixtures::token("namespace_role_grant_wildcard_namespace");
    auto env        = make_env(tok, Held::Usable);
    auto validator  = make_validator(*env, options_of(tok));
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
    EXPECT_EQ(env->backend->count("/iam/v3/admin/roles/role-global-1"), 1);
    EXPECT_EQ(env->backend->count("/roleoverride/"), 0);
}

TEST(IamTokenValidator, ANamespaceContextMismatchIsNamespaceMismatch) {
    auto const& tok = token_fixtures::token("extend_namespace_mismatch");
    auto env        = make_env(tok, Held::Usable);
    auto validator  = make_validator(*env, options_of(tok));
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
        "NamespaceMismatch");
}

TEST(IamTokenValidator, ARevocationOutageIsUnavailableUnlessFailOpen) {
    auto const& tok = token_fixtures::token("valid");
    {
        auto env = make_env(tok, Held::Usable);
        env->backend->revocation_status = 503;
        auto validator = make_validator(*env, options_of(tok));
        EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
            "Unavailable");
    }
    {
        auto env = make_env(tok, Held::Usable);
        env->backend->revocation_status = 503;
        auto o = options_of(tok);
        o.failure_policy = FailurePolicy::FailOpen;
        auto validator = make_validator(*env, o);
        EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
    }
}

TEST(IamTokenValidator, ARoleOutageIsUnavailable) {
    auto const& tok = token_fixtures::token("role_claim_grant");
    auto env        = make_env(tok, Held::Usable);
    env->backend->role_status = 500;
    auto validator = make_validator(*env, options_of(tok));
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
        "Unavailable");
}

TEST(IamTokenValidator, AHeldButUnusableTokenIsNeverReplacedAndMakesAdminCallsFail) {
    auto const& tok = token_fixtures::token("role_claim_grant");
    auto env        = make_env(tok, Held::ExpiredUnusable);
    auto validator  = make_validator(*env, options_of(tok), [raw = env.get()]() -> Expected<void, Error> {
        ++raw->logins;
        return {};
    });
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
        "Unavailable");
    EXPECT_EQ(env->logins.load(), 0);
    EXPECT_EQ(env->backend->count("/iam/v3/admin/"), 0);
}

TEST(IamTokenValidator, WithNoTokenAtAllTheFirstAdminCallLogsInOnce) {
    auto const& tok = token_fixtures::token("role_claim_grant");
    auto env        = make_env(tok, Held::None);
    auto validator  = make_validator(*env, options_of(tok), [raw = env.get()]() -> Expected<void, Error> {
        ++raw->logins;
        raw->logged_in = true;
        return {};
    });
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))), "Ok");
    EXPECT_EQ(env->logins.load(), 1);
}

TEST(IamTokenValidator, AFailedLazyLoginSendsNoAdminRequestAndIsUnavailable) {
    auto const& tok = token_fixtures::token("role_claim_grant");
    auto env        = make_env(tok, Held::None);
    auto validator  = make_validator(*env, options_of(tok), [raw = env.get()]() -> Expected<void, Error> {
        ++raw->logins;
        Error err;
        err.message = "no";
        return unexpected(err);
    });
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
        "Unavailable");
    EXPECT_GE(env->logins.load(), 1);
    EXPECT_EQ(env->backend->count("/iam/v3/admin/"), 0);
}

TEST(IamTokenValidator, AdditionalHeadersGoOnEveryCallButNeverOverrideAuthorization) {
    auto const& tok = token_fixtures::token("role_claim_grant");
    auto env        = make_env(tok, Held::Usable);
    auto validator  = make_validator(*env, options_of(tok));
    auto options    = validate_options_of(tok);
    options.additional_headers = {{"X-Trace-Id", "trace-1"}, {"Authorization", "Bearer evil"},
        {"authorization", "Bearer evil-lower"}};
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), options)), "Ok");

    int jwks = 0, revocation = 0, admin = 0;
    for (auto const& s : env->backend->seen()) {
        EXPECT_EQ(s.headers.count("X-Trace-Id"), 1U) << s.url;
        if (s.headers.count("X-Trace-Id") != 0) {
            EXPECT_EQ(s.headers.at("X-Trace-Id"), "trace-1");
        }
        for (auto const& [key, value] : s.headers) {
            EXPECT_EQ(value.find("evil"), std::string::npos) << key << " on " << s.url;
        }
        if (s.url.find("/oauth/jwks") != std::string::npos) {
            ++jwks;
            EXPECT_EQ(s.headers.count("Authorization"), 0U);
        } else if (s.url.find("/oauth/revocationlist") != std::string::npos) {
            ++revocation;
            EXPECT_EQ(s.headers.at("Authorization").rfind("Basic ", 0), 0U);
        } else {
            ++admin;
            EXPECT_EQ(s.headers.at("Authorization"), "Bearer test-token");
        }
    }
    EXPECT_EQ(jwks, 1);
    EXPECT_EQ(revocation, 1);
    EXPECT_GE(admin, 2);
}

TEST(IamTokenValidator, ProviderCallsBypassTheHttpResponseCache) {
    auto const& tok = token_fixtures::token("valid");
    auto http_owned  = std::make_unique<MockHttpClient>();
    auto* http       = http_owned.get();
    auto creds_owned = std::make_unique<MockCredentialManager>();
    ON_CALL(*creds_owned, get_valid_token()).WillByDefault(Return("test-token"));
    ON_CALL(*creds_owned, get_current_token()).WillByDefault(Return(std::optional<TokenData>{TokenData{}}));
    ON_CALL(*creds_owned, set_refresh_fn(_)).WillByDefault(Return());
    ON_CALL(*creds_owned, add_token_listener(_, _)).WillByDefault(Return());
    ON_CALL(*creds_owned, remove_token_listener(_)).WillByDefault(Return());
    ON_CALL(*creds_owned, load_stored_refresh_token()).WillByDefault(Return(std::nullopt));

    SdkOptions sdk_options;
    sdk_options.http_retry_max     = 0;
    sdk_options.http_enable_cache = true;
    auto sdk = AccelByteConfig{}
        .with_base_url("https://test.accelbyte.io")
        .with_client_id("test-client-id")
        .with_client_secret("test-client-secret")
        .with_namespace("test-namespace")
        .with_options(sdk_options)
        .with_http_client(std::move(http_owned))
        .with_credential_manager(std::move(creds_owned))
        .with_server_time_clock(std::make_unique<NoOpServerTimeClock>())
        .build();

    Backend backend{&tok};
    backend.cache_control = "public, max-age=600";
    ON_CALL(*http, send(_)).WillByDefault([&backend](HttpRequest const& req) { return backend.handle(req); });
    EXPECT_CALL(*http, send(_)).Times(AnyNumber());

    // Two validators: each fetches its own revocation list and JWKS. A cached answer would make the second fetch
    // vanish.
    for (int i = 0; i < 2; ++i) {
        auto created = IamTokenValidator::create(*sdk, options_of(tok));
        ASSERT_TRUE(created.has_value());
        EXPECT_EQ(outcome_str(created.value().validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
            "Ok");
    }
    EXPECT_EQ(backend.count("/iam/v3/oauth/revocationlist"), 2);
    EXPECT_EQ(backend.count("/iam/v3/oauth/jwks"), 2);
}

TEST(IamTokenValidator, AResponseBodyOverSixteenMebibytesIsAnError) {
    auto const& tok = token_fixtures::token("valid");
    auto env        = make_env(tok, Held::Usable);
    env->backend->revocation_body_override = std::string(16U * 1024U * 1024U + 1U, ' ');
    auto validator = make_validator(*env, options_of(tok));
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
        "Unavailable");
}

TEST(IamTokenValidator, ABodyThatIsNotJsonIsAnError) {
    auto const& tok = token_fixtures::token("valid");
    auto env        = make_env(tok, Held::Usable);
    env->backend->revocation_body_override = "not json";
    auto validator = make_validator(*env, options_of(tok));
    EXPECT_EQ(outcome_str(validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok))),
        "Unavailable");
}

TEST(IamTokenValidator, APermissionActionIsAnExactInt64) {
    auto const& tok = token_fixtures::token("role_claim_grant");
    // Read as an exact int64: an unsigned above the int64 maximum must not wrap, a float or a string is no action.
    for (std::string const action : {"4294967298", "9223372036854775808", "18446744073709551615", "-1.5", "\"2\""}) {
        auto env = make_env(tok, Held::Usable);
        env->backend->role_body_override =
            R"({"permissions":[{"resource":"ADMIN:NAMESPACE:{namespace}:USER:{userId}","action":)" + action + "}]}";
        auto validator = make_validator(*env, options_of(tok));
        auto const r   = validator.validate(tok.at("jwt").get<std::string>(), validate_options_of(tok));
        // 2^32+2 is an exact int64 that holds bit 2; an unsigned above the int64 maximum, a float and a string do
        // not decode at all (they must not wrap into a grant).
        EXPECT_EQ(outcome_str(r), action == "4294967298" ? "Ok" : "Unavailable") << action;
    }
}
