// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// project
#include "TestSdkFactory.h"

// wrappers
#include <accelbyte/wrappers/iam/Iam.h>
#include <accelbyte/wrappers/iam/OAuth2Wrapper.h>

// third-party
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

// AccelByte SDK
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Interfaces/ServerTimeClock.h>
#include <accelbyte/services/Iam/models/IamModels.h>

// STL
#include <chrono>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace testing;

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

// The fixtures return opaque access tokens, so the wrapper under test does not validate them.
template <typename Fixture>
static auto oauth2_without_jwt(Fixture& f) -> wrappers::OAuth2Wrapper
{
    auto wrapper = f.sdk->template get<wrappers::Iam>().oauth2();
    wrapper.set_jwt_validation(false);
    return wrapper;
}

static auto make_grant_v3_json(
    std::string const& access_token,
    std::string const& refresh_token = "refresh-tok",
    std::string const& user_id = "uid-123",
    int32_t            expires = 3600) -> std::string
{
    return nlohmann::json{
        {"access_token",  access_token},
        {"refresh_token", refresh_token},
        {"expires_in",    expires},
        {"token_type",    "Bearer"},
        {"user_id",       user_id},
        {"namespace",     "test-ns"},
        {"scope",         "account"},
        {"permissions",   nlohmann::json::array()}
    }.dump();
}

// ---------------------------------------------------------------------------
// OAuth2WrapperTest
// ---------------------------------------------------------------------------

struct OAuth2WrapperTest : ::testing::Test {
    TestSdkFixture f;

    void SetUp() override
    {
        f = make_test_sdk();
        ON_CALL(*f.creds, store_token(_)).WillByDefault(Return());
        ON_CALL(*f.creds, set_refresh_fn(_)).WillByDefault(Return());
        ON_CALL(*f.creds, clear_token()).WillByDefault(Return());
        TokenData user_token;
        user_token.access_token = "user-tok";
        user_token.user_id      = "uid-123";
        ON_CALL(*f.creds, get_current_token()).WillByDefault(Return(user_token));
    }
};

TEST_F(OAuth2WrapperTest, LoginWithPassword_ReturnsTokenData)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_grant_v3_json("access-tok") };
        });

    auto wrapper = oauth2_without_jwt(f);
    auto result  = wrapper.login_with_password("user@test.com", "pass123").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "access-tok");
    EXPECT_EQ(result.value().refresh_token, "refresh-tok");
    EXPECT_EQ(result.value().user_id, "uid-123");
    EXPECT_EQ(result.value().expires_in, 3600);
}

// ---------------------------------------------------------------------------
// login_with_password — stores token in credential manager
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginWithPassword_StoresToken)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_grant_v3_json("tok") };
        });
    EXPECT_CALL(*f.creds, store_token(_)).Times(1);

    oauth2_without_jwt(f).login_with_password("a@b.com", "pw").get();
}

// ---------------------------------------------------------------------------
// login_with_password — wires refresh function after login
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginWithPassword_WiresRefreshFn)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_grant_v3_json("tok") };
        });
    EXPECT_CALL(*f.creds, set_refresh_fn(_)).Times(1);

    oauth2_without_jwt(f).login_with_password("a@b.com", "pw").get();
}

// ---------------------------------------------------------------------------
// login_with_password — propagates HTTP error
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginWithPassword_PropagatesError)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 401, {}, R"({"errorCode":20006,"errorMessage":"Unauthorized"})" };
        });

    auto result = oauth2_without_jwt(f)
        .login_with_password("a@b.com", "wrong").get();

    ASSERT_TRUE(result.has_error());
    EXPECT_EQ(result.error().status_code, 401);
}

// ---------------------------------------------------------------------------
// login_with_password — does NOT store token on error
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginWithPassword_DoesNotStoreTokenOnError)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 401, {}, R"({"errorCode":20006,"errorMessage":"Unauthorized"})" };
        });
    EXPECT_CALL(*f.creds, store_token(_)).Times(0);

    oauth2_without_jwt(f).login_with_password("a@b.com", "bad").get();
}

// ---------------------------------------------------------------------------
// login_with_password on error — does NOT wire refresh
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginWithPassword_OnError_DoesNotWireRefreshFn)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 401, {}, R"({"errorCode":20006,"errorMessage":"Unauthorized"})" };
        });
    EXPECT_CALL(*f.creds, set_refresh_fn(_)).Times(0);

    auto result = oauth2_without_jwt(f)
        .login_with_password("a@b.com", "bad").get();

    ASSERT_TRUE(result.has_error());
}

// ---------------------------------------------------------------------------
// login_client_credentials — registers a re-grant refresh function
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginClientCredentials_WiresRegrantRefresh)
{
    int sends = 0;
    std::string last_body;
    EXPECT_CALL(*f.http, send(_))
        .WillRepeatedly([&](HttpRequest const& req) -> HttpResult {
            ++sends;
            last_body = req.body;
            return HttpResponse{ 200, {}, make_grant_v3_json(sends == 1 ? "srv-tok" : "srv-tok-2", "", "", 3600) };
        });
    RefreshFunc captured;
    EXPECT_CALL(*f.creds, set_refresh_fn(_)).WillOnce(SaveArg<0>(&captured));

    auto result = oauth2_without_jwt(f)
        .login_client_credentials().get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "srv-tok");
    ASSERT_TRUE(static_cast<bool>(captured));

    // No refresh token exists for client credentials: the function must re-grant anyway.
    std::string refreshed;
    std::string failure;
    captured("", [&](TokenData const& td) { refreshed = td.access_token; },
                 [&](std::string const& m) { failure = m; });
    EXPECT_EQ(refreshed, "srv-tok-2");
    EXPECT_TRUE(failure.empty());
    EXPECT_THAT(last_body, HasSubstr("grant_type=client_credentials"));
}

// ---------------------------------------------------------------------------
// login_client_credentials — stores token
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginClientCredentials_StoresToken)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_grant_v3_json("srv-tok") };
        });
    EXPECT_CALL(*f.creds, store_token(_)).Times(1);

    oauth2_without_jwt(f).login_client_credentials().get();
}

// ---------------------------------------------------------------------------
// login_with_device_id — wires refresh
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginWithDeviceId_WiresRefresh)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_grant_v3_json("device-tok") };
        });
    EXPECT_CALL(*f.creds, set_refresh_fn(_)).Times(1);

    auto result = oauth2_without_jwt(f).login_with_device_id().get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "device-tok");
}

// ---------------------------------------------------------------------------
// login_with_platform — wires refresh
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginWithPlatform_WiresRefresh)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_grant_v3_json("platform-tok") };
        });
    EXPECT_CALL(*f.creds, set_refresh_fn(_)).Times(1);

    auto result = oauth2_without_jwt(f)
        .login_with_platform("steam", "steam-ticket-xyz").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "platform-tok");
}

// ---------------------------------------------------------------------------
// login_with_refresh_token / login_with_stored_refresh_token / login_with_authorization_code
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginWithRefreshToken_SendsTheRefreshGrantAndWiresRefresh)
{
    std::string body;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&body](HttpRequest const& req) -> HttpResult {
            body = req.body;
            return HttpResponse{ 200, {}, make_grant_v3_json("refreshed-tok") };
        });
    EXPECT_CALL(*f.creds, set_refresh_fn(_)).Times(1);

    auto result = oauth2_without_jwt(f).login_with_refresh_token("old-refresh").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "refreshed-tok");
    EXPECT_THAT(body, HasSubstr("grant_type=refresh_token"));
    EXPECT_THAT(body, HasSubstr("refresh_token=old-refresh"));
}

TEST_F(OAuth2WrapperTest, LoginWithStoredRefreshToken_UsesTheStoredToken)
{
    std::string body;
    EXPECT_CALL(*f.creds, load_stored_refresh_token())
        .WillOnce(Return(std::optional<std::string>{"stored-refresh"}));
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&body](HttpRequest const& req) -> HttpResult {
            body = req.body;
            return HttpResponse{ 200, {}, make_grant_v3_json("tok") };
        });

    auto result = oauth2_without_jwt(f).login_with_stored_refresh_token().get();

    ASSERT_TRUE(result.has_value());
    EXPECT_THAT(body, HasSubstr("refresh_token=stored-refresh"));
}

TEST_F(OAuth2WrapperTest, LoginWithStoredRefreshToken_FailsWithAuthErrorWhenNothingIsStored)
{
    EXPECT_CALL(*f.creds, load_stored_refresh_token())
        .WillOnce(Return(std::optional<std::string>{}));
    EXPECT_CALL(*f.http, send(_)).Times(0);

    auto result = oauth2_without_jwt(f).login_with_stored_refresh_token().get();

    ASSERT_TRUE(result.has_error());
    EXPECT_EQ(result.error().kind, ErrorKind::AuthError);
}

TEST_F(OAuth2WrapperTest, LoginWithAuthorizationCode_SendsCodeVerifierAndRedirectUri)
{
    std::string body;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&body](HttpRequest const& req) -> HttpResult {
            body = req.body;
            return HttpResponse{ 200, {}, make_grant_v3_json("code-tok") };
        });
    EXPECT_CALL(*f.creds, set_refresh_fn(_)).Times(1);

    auto result = oauth2_without_jwt(f)
        .login_with_authorization_code("code-1", "verifier-1", "https://app/cb").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_THAT(body, HasSubstr("grant_type=authorization_code"));
    EXPECT_THAT(body, HasSubstr("code=code-1"));
    EXPECT_THAT(body, HasSubstr("code_verifier=verifier-1"));
    EXPECT_THAT(body, HasSubstr("redirect_uri="));
}

TEST_F(OAuth2WrapperTest, LoginWithAuthorizationCode_OmitsAbsentVerifierAndRedirectUri)
{
    std::string body;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&body](HttpRequest const& req) -> HttpResult {
            body = req.body;
            return HttpResponse{ 200, {}, make_grant_v3_json("code-tok") };
        });

    auto result = oauth2_without_jwt(f).login_with_authorization_code("code-1").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_THAT(body, Not(HasSubstr("code_verifier")));
    EXPECT_THAT(body, Not(HasSubstr("redirect_uri")));
}

// ---------------------------------------------------------------------------
// logout — clears local token regardless of HTTP result
// ---------------------------------------------------------------------------

// Records every request url (in order) and answers with `status`.
static auto record_urls(std::vector<std::string>& urls, int status = 200)
{
    return [&urls, status](HttpRequest const& req) -> HttpResult {
        urls.push_back(req.url);
        return HttpResponse{ status, {}, status == 200 ? "" : R"({"errorCode":20000,"errorMessage":"Internal error"})" };
    };
}

static auto contains_all(std::vector<std::string> const& urls, std::vector<std::string> const& parts) -> bool
{
    if (urls.size() != parts.size()) {
        return false;
    }
    for (std::size_t i = 0; i < parts.size(); ++i) {
        if (urls[i].find(parts[i]) == std::string::npos) {
            return false;
        }
    }
    return true;
}

TEST_F(OAuth2WrapperTest, Logout_UserToken_LogsOutThenRevokesRefreshAndAccess)
{
    TokenData user_token;
    user_token.access_token  = "user-tok";
    user_token.refresh_token = "refresh-tok";
    user_token.user_id       = "uid-123";
    ON_CALL(*f.creds, get_current_token()).WillByDefault(Return(user_token));
    std::vector<std::string> urls;
    std::vector<std::string> bodies;
    EXPECT_CALL(*f.http, send(_))
        .WillRepeatedly([&](HttpRequest const& req) -> HttpResult {
            urls.push_back(req.url);
            bodies.push_back(req.body);
            return HttpResponse{ 200, {}, "" };
        });
    EXPECT_CALL(*f.creds, clear_token()).Times(1);

    auto result = oauth2_without_jwt(f).logout().get();

    ASSERT_TRUE(result.has_value());
    ASSERT_TRUE(contains_all(urls, {"/iam/v3/logout", "/iam/v3/oauth/revoke", "/iam/v3/oauth/revoke"}));
    EXPECT_NE(bodies[1].find("refresh-tok"), std::string::npos);
    EXPECT_NE(bodies[2].find("user-tok"), std::string::npos);
}

TEST_F(OAuth2WrapperTest, Logout_ClientToken_OnlyRevokesAccessAndClearsToken)
{
    TokenData client_token;
    client_token.access_token = "client-tok";   // client credentials: no user id, no refresh token
    ON_CALL(*f.creds, get_current_token()).WillByDefault(Return(client_token));
    std::vector<std::string> urls;
    EXPECT_CALL(*f.http, send(_)).WillRepeatedly(record_urls(urls));
    EXPECT_CALL(*f.creds, clear_token()).Times(1);

    auto result = oauth2_without_jwt(f).logout().get();

    ASSERT_TRUE(result.has_value());
    EXPECT_TRUE(contains_all(urls, {"/iam/v3/oauth/revoke"}));
}

TEST_F(OAuth2WrapperTest, Logout_ClearsTokenEvenOnHttpError)
{
    TokenData user_token;
    user_token.access_token  = "user-tok";
    user_token.refresh_token = "refresh-tok";
    user_token.user_id       = "uid-123";
    ON_CALL(*f.creds, get_current_token()).WillByDefault(Return(user_token));
    std::vector<std::string> urls;
    EXPECT_CALL(*f.http, send(_)).WillRepeatedly(record_urls(urls, 500));
    EXPECT_CALL(*f.creds, clear_token()).Times(1);

    auto result = oauth2_without_jwt(f).logout().get();

    // every server call failed, still tried in order, logout succeeds locally
    ASSERT_TRUE(result.has_value());
    EXPECT_TRUE(contains_all(urls, {"/iam/v3/logout", "/iam/v3/oauth/revoke", "/iam/v3/oauth/revoke"}));
}

TEST_F(OAuth2WrapperTest, Logout_RevertsNamespaceHeaderToConfiguredNamespace)
{
    std::vector<HttpRequest> seen;
    EXPECT_CALL(*f.http, send(_))
        .WillRepeatedly([&seen](HttpRequest const& req) -> HttpResult {
            seen.push_back(req);
            return HttpResponse{ 200, {}, "" };
        });

    // As if a login stored a token carrying another namespace.
    f.sdk->set_namespace_header("other-ns");
    EXPECT_EQ(f.sdk->get_namespace_header(), "other-ns");

    auto result = oauth2_without_jwt(f).logout().get();
    ASSERT_TRUE(result.has_value());

    EXPECT_EQ(f.sdk->get_namespace_header(), "test-namespace");
    ASSERT_FALSE(seen.empty());
    auto it = seen.front().headers.find("Namespace");
    ASSERT_NE(it, seen.front().headers.end());
    EXPECT_EQ(it->second, "other-ns");   // the logout call itself still ran under the token namespace

    seen.clear();
    static_cast<void>(HttpRequestBuilder(f.sdk->get_http_client(), f.sdk->get_credentials())
        .get("https://test.accelbyte.io/x")
        .execute()
        .get());
    ASSERT_EQ(seen.size(), 1U);
    auto after = seen.front().headers.find("Namespace");
    ASSERT_NE(after, seen.front().headers.end());
    EXPECT_EQ(after->second, "test-namespace");
}

// ---------------------------------------------------------------------------
// IamWrapperTest — sdk->get<wrappers::Iam>() constructs correctly
// ---------------------------------------------------------------------------

struct IamWrapperTest : ::testing::Test {
    TestSdkFixture f;

    void SetUp() override
    {
        f = make_test_sdk();
        ON_CALL(*f.creds, store_token(_)).WillByDefault(Return());
        ON_CALL(*f.creds, set_refresh_fn(_)).WillByDefault(Return());
    }
};

TEST_F(IamWrapperTest, GetIam_ReturnsUsableOAuth2Wrapper)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_grant_v3_json("access-tok") };
        });

    // Verify the full call chain compiles and works
    auto result = oauth2_without_jwt(f)
        .login_with_password("user@test.com", "pass").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "access-tok");
}

// ---------------------------------------------------------------------------
// JWT validation: every login checks the access token before it is stored
// ---------------------------------------------------------------------------

// A real RS256 token for the fixed test key kid-1 (exp in 2100).
static constexpr char const* kSignedToken = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTEifQ.eyJleHAiOiA0MTAyNDQ0ODAwLCAiaWF0IjogMTcwMDAwMDAwMH0.fdl2urKG4BgCI-Q1oXVTi3h6putvC7PLSzQN1T7NAPPVFCdoCWsaTauZNNyIgo_jEqDZCcaJHMayFhMocVYqSrUEMMcJDUFJlbGK6Auh1IYgBMDXUUKbKFkTVA58_tsrbcu6NpJkEvOcYI_YhqKbEwM1ZIP1ie4wdyyk6s4pNFaD1Xbr3qr6PFn-bWAsiabQYp2WldNia23gvbYcy7LSSCVA-OFKn2-ErKJ7tsub5Z3uLV1RPlG8fZtZzRX8pmjsQBX-mOVVcQ7cQTUtHaOYuJHSxg3frCZ68VrOvc9a3Ilpv2-2TXAVB8JV-M9gGfAoYBaLLJmWyOIK-GIw3i2rNA";
static constexpr char const* kJwksBody =
    R"({"keys":[{"kty":"RSA","use":"sig","kid":"kid-1","n":"ibWLcY2cC89FWFxGnCdXKYJxGCGTzcbQY_oReurvWfSelFHBUt3-9rHFQ7vjm8OceUZj1LzJR_xkRo8to7bGule4n96_hL-gNIQxnnWT-ghR_rMqyaqUzJFz7GxOcYnmQbFaqLIB4YcZiaS1nktlDVT60ogBw0zew0QFBsssDOfDY6y1sIgJSWx5gj9raizwxkEmCTvUYrVaV9_tCSGWBJpDA52VVXAEEtwPEjWhJLgXrK8wFyDD39FeZKugeJ_caRs6geXbxyHSz0mnO9ckdS-FQVCyBF-EKbBml7lsaBxdK8fBfI6bDAe9ErPnSq6p7XGmggr5acv3YffJXgJ8lQ","e":"AQAB"}]})";

TEST_F(OAuth2WrapperTest, LoginWithPassword_RejectsAnOpaqueTokenAndStoresNothing)
{
    EXPECT_CALL(*f.creds, store_token(_)).Times(0);
    // An opaque token fails at the format step: no key set is fetched.
    EXPECT_CALL(*f.http, send(_)).WillOnce([](HttpRequest const&) -> HttpResult {
        return HttpResponse{ 200, {}, make_grant_v3_json("opaque-token") };
    });

    auto wrapper = f.sdk->get<wrappers::Iam>().oauth2();
    auto result  = wrapper.login_with_password("user@test.com", "pass123").get();

    ASSERT_FALSE(result.has_value());
    EXPECT_THAT(result.error().message, HasSubstr("JWT validation"));
}

TEST_F(OAuth2WrapperTest, LoginWithPassword_AcceptsASignedTokenAndStoresIt)
{
    EXPECT_CALL(*f.creds, store_token(_)).Times(1);
    {
        InSequence order;
        EXPECT_CALL(*f.http, send(_))
            .WillOnce([](HttpRequest const&) -> HttpResult {
                return HttpResponse{ 200, {}, make_grant_v3_json(kSignedToken) };
            });
        // The key set of this base URL may already be cached by an earlier test in the process.
        EXPECT_CALL(*f.http, send(_)).Times(AtMost(1))
            .WillRepeatedly([](HttpRequest const&) -> HttpResult {
                return HttpResponse{ 200, {}, kJwksBody };
            });
    }

    auto wrapper = f.sdk->get<wrappers::Iam>().oauth2();
    auto result  = wrapper.login_with_password("user@test.com", "pass123").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, kSignedToken);
}

// ---------------------------------------------------------------------------
// Login queue: a 202 ticket is polled (ticket as bearer) and then claimed
// ---------------------------------------------------------------------------

static auto make_ticket_json(int32_t position) -> std::string
{
    return nlohmann::json{
        {"ticket", "q-1"},
        {"position", position},
        {"estimatedWaitingTimeInSeconds", position * 10},
        {"playerPollingTimeInSeconds", 1},
        {"reconnectExpiredAt", 0},
        {"cancel",  {{"action", "DELETE"}, {"href", "/x"}}},
        {"refresh", {{"action", "GET"},    {"href", "/x"}}}
    }.dump();
}

static auto make_refresh_json(int32_t position) -> std::string
{
    return nlohmann::json{
        {"position", position},
        {"estimatedWaitingTimeInSeconds", position * 10},
        {"playerPollingTimeInSeconds", 1},
        {"reconnectExpiredAt", 0},
        {"namespace", "test-ns"},
        {"cancel", {{"action", "DELETE"}, {"href", "/x"}}}
    }.dump();
}

TEST_F(OAuth2WrapperTest, LoginWithPassword_WaitsInTheLoginQueueThenClaims)
{
    std::vector<HttpRequest> seen;
    {
        InSequence order;
        EXPECT_CALL(*f.http, send(_))
            .WillOnce([&](HttpRequest const& req) -> HttpResult {
                seen.push_back(req);
                return HttpResponse{ 202, {}, make_ticket_json(1) };
            })
            .WillOnce([&](HttpRequest const& req) -> HttpResult {
                seen.push_back(req);
                return HttpResponse{ 200, {}, make_refresh_json(0) };
            })
            .WillOnce([&](HttpRequest const& req) -> HttpResult {
                seen.push_back(req);
                return HttpResponse{ 200, {}, make_grant_v3_json("queued-tok") };
            });
    }

    std::vector<int32_t> positions;
    auto wrapper = oauth2_without_jwt(f);
    wrapper.set_on_queue_update([&](wrappers::QueueUpdate const& u) { positions.push_back(u.position); });

    auto result = wrapper.login_with_password("user@test.com", "pass123").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "queued-tok");
    ASSERT_EQ(seen.size(), 3u);
    EXPECT_THAT(seen[1].url, HasSubstr("/login-queue/v1/namespaces/"));
    ASSERT_TRUE(seen[1].headers.count("Authorization") > 0);
    EXPECT_EQ(seen[1].headers.at("Authorization"), "Bearer q-1");
    EXPECT_THAT(seen[2].body, HasSubstr("login_queue_ticket=q-1"));
    EXPECT_EQ(positions, (std::vector<int32_t>{1, 0}));
}

TEST_F(OAuth2WrapperTest, LoginWithPassword_QueuePollFailureCancelsTheTicketAndFails)
{
    std::vector<std::string> methods;
    {
        InSequence order;
        EXPECT_CALL(*f.http, send(_))
            .WillOnce([&](HttpRequest const& req) -> HttpResult {
                methods.push_back(req.method);
                return HttpResponse{ 202, {}, make_ticket_json(3) };
            })
            .WillOnce([&](HttpRequest const& req) -> HttpResult {
                methods.push_back(req.method);
                return HttpResponse{ 401, {}, "{}" };
            })
            .WillOnce([&](HttpRequest const& req) -> HttpResult {
                methods.push_back(req.method);
                return HttpResponse{ 204, {}, "" };
            });
    }

    auto result = oauth2_without_jwt(f).login_with_password("a@b.com", "pw").get();

    EXPECT_FALSE(result.has_value());
    EXPECT_EQ(methods, (std::vector<std::string>{"POST", "GET", "DELETE"}));
}

// ---------------------------------------------------------------------------
// login_with_password is the canonical v4 grant; v3 is opt-in
// ---------------------------------------------------------------------------

TEST_F(OAuth2WrapperTest, LoginWithPassword_UsesV4TokenEndpoint)
{
    HttpRequest captured;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&](HttpRequest const& req) -> HttpResult {
            captured = req;
            return HttpResponse{ 200, {}, make_grant_v3_json("tok") };
        });

    oauth2_without_jwt(f).login_with_password("a@b.com", "pw").get();
    EXPECT_THAT(captured.url, HasSubstr("/iam/v4/oauth/token"));
    EXPECT_THAT(captured.body, HasSubstr("grant_type=password"));
}

// ---------------------------------------------------------------------------
// headless / MFA / link / simultaneous / token-exchange logins (canonical v4 operations)
// ---------------------------------------------------------------------------

namespace {

struct SeenLogin {
    std::string url;
    std::string body;
};

} // namespace

TEST_F(OAuth2WrapperTest, GenerateTokenForHeadlessAccount_SendsLinkingTokenAndStoresToken)
{
    SeenLogin seen;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&seen](HttpRequest const& req) -> HttpResult {
            seen = {req.url, req.body};
            return HttpResponse{ 200, {}, make_grant_v3_json("headless-tok") };
        });
    EXPECT_CALL(*f.creds, store_token(_)).Times(1);
    EXPECT_CALL(*f.creds, set_refresh_fn(_)).Times(1);

    auto result = oauth2_without_jwt(f).generate_token_for_headless_account("link-1").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "headless-tok");
    EXPECT_THAT(seen.url, HasSubstr("/iam/v4/oauth/headless/token"));
    EXPECT_THAT(seen.body, HasSubstr("linkingToken=link-1"));
}

TEST_F(OAuth2WrapperTest, VerifyMfaCode_SendsCodeFactorMfaTokenAndRememberDevice)
{
    SeenLogin seen;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&seen](HttpRequest const& req) -> HttpResult {
            seen = {req.url, req.body};
            return HttpResponse{ 200, {}, make_grant_v3_json("mfa-tok") };
        });
    EXPECT_CALL(*f.creds, store_token(_)).Times(1);

    auto result = oauth2_without_jwt(f).verify_mfa_code("123456", "authenticator", "mfa-1", true).get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "mfa-tok");
    EXPECT_THAT(seen.url, HasSubstr("/iam/v4/oauth/mfa/verify"));
    EXPECT_THAT(seen.body, HasSubstr("code=123456"));
    EXPECT_THAT(seen.body, HasSubstr("factor=authenticator"));
    EXPECT_THAT(seen.body, HasSubstr("mfaToken=mfa-1"));
    EXPECT_THAT(seen.body, HasSubstr("rememberDevice=true"));
}

TEST_F(OAuth2WrapperTest, AuthenticateWithLink_SendsClientIdLinkingTokenAndCredentials)
{
    SeenLogin seen;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&seen](HttpRequest const& req) -> HttpResult {
            seen = {req.url, req.body};
            return HttpResponse{ 200, {}, make_grant_v3_json("link-tok") };
        });
    EXPECT_CALL(*f.creds, store_token(_)).Times(1);

    auto result = oauth2_without_jwt(f).authenticate_with_link("link-1", "user", "pw").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "link-tok");
    EXPECT_THAT(seen.url, HasSubstr("/iam/v4/oauth/authenticateWithLink"));
    EXPECT_THAT(seen.body, HasSubstr("client_id="));
    EXPECT_THAT(seen.body, HasSubstr("linkingToken=link-1"));
    EXPECT_THAT(seen.body, HasSubstr("username=user"));
    EXPECT_THAT(seen.body, HasSubstr("password=pw"));
}

TEST_F(OAuth2WrapperTest, LoginSimultaneous_SendsBothPlatformTickets)
{
    SeenLogin seen;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&seen](HttpRequest const& req) -> HttpResult {
            seen = {req.url, req.body};
            return HttpResponse{ 200, {}, make_grant_v3_json("sim-tok") };
        });
    EXPECT_CALL(*f.creds, store_token(_)).Times(1);

    auto result = oauth2_without_jwt(f).login_simultaneous("steam", "steam-ticket", "psn", "psn-ticket").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "sim-tok");
    EXPECT_THAT(seen.url, HasSubstr("/iam/v4/oauth/simultaneousLogin"));
    EXPECT_THAT(seen.body, HasSubstr("steam-ticket"));
    EXPECT_THAT(seen.body, HasSubstr("simultaneousPlatform=psn"));
    EXPECT_THAT(seen.body, HasSubstr("simultaneousTicket=psn-ticket"));
}

TEST_F(OAuth2WrapperTest, ExchangeToken_SendsCodeAndStoresToken)
{
    SeenLogin seen;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&seen](HttpRequest const& req) -> HttpResult {
            seen = {req.url, req.body};
            return HttpResponse{ 200, {}, make_grant_v3_json("exchanged-tok") };
        });
    EXPECT_CALL(*f.creds, store_token(_)).Times(1);

    auto result = oauth2_without_jwt(f).exchange_token("one-time-code").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "exchanged-tok");
    EXPECT_THAT(seen.url, HasSubstr("/iam/v4/oauth/token/exchange"));
    EXPECT_THAT(seen.body, HasSubstr("code=one-time-code"));
}

TEST_F(OAuth2WrapperTest, ExchangeToken_WaitsInTheLoginQueueThenClaims)
{
    std::vector<HttpRequest> seen;
    {
        InSequence order;
        EXPECT_CALL(*f.http, send(_))
            .WillOnce([&](HttpRequest const& req) -> HttpResult {
                seen.push_back(req);
                return HttpResponse{ 202, {}, make_ticket_json(1) };
            })
            .WillOnce([&](HttpRequest const& req) -> HttpResult {
                seen.push_back(req);
                return HttpResponse{ 200, {}, make_refresh_json(0) };
            })
            .WillOnce([&](HttpRequest const& req) -> HttpResult {
                seen.push_back(req);
                return HttpResponse{ 200, {}, make_grant_v3_json("queued-exchange-tok") };
            });
    }
    EXPECT_CALL(*f.creds, store_token(_)).Times(1);

    auto result = oauth2_without_jwt(f).exchange_token("one-time-code").get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "queued-exchange-tok");
    ASSERT_EQ(seen.size(), 3u);
    EXPECT_THAT(seen[0].url, HasSubstr("/iam/v4/oauth/token/exchange"));
    EXPECT_THAT(seen[1].url, HasSubstr("/login-queue/v1/namespaces/"));
    EXPECT_THAT(seen[2].body, HasSubstr("login_queue_ticket=q-1"));
}

TEST_F(OAuth2WrapperTest, NewLogins_UseDistinctIdentities)
{
    int sends = 0;
    EXPECT_CALL(*f.http, send(_))
        .WillRepeatedly([&sends](HttpRequest const&) -> HttpResult {
            ++sends;
            return HttpResponse{ 200, {}, make_grant_v3_json("tok") };
        });

    auto oauth2 = oauth2_without_jwt(f);
    ASSERT_TRUE(oauth2.exchange_token("same").get().has_value());
    ASSERT_TRUE(oauth2.generate_token_for_headless_account("same").get().has_value());
    EXPECT_EQ(sends, 2);
}

// The wrapper follows the canonical (latest) operations: no login ever calls a versioned v3 endpoint.
TEST_F(OAuth2WrapperTest, EveryLoginCallsTheCanonicalEndpoint)
{
    std::vector<std::string> urls;
    EXPECT_CALL(*f.http, send(_))
        .WillRepeatedly([&urls](HttpRequest const& req) -> HttpResult {
            urls.push_back(req.url);
            return HttpResponse{ 200, {}, make_grant_v3_json("tok") };
        });
    EXPECT_CALL(*f.creds, load_stored_refresh_token())
        .WillRepeatedly(Return(std::optional<std::string>{"stored"}));

    auto oauth2 = oauth2_without_jwt(f);
    wrappers::LoginOptions force;
    force.force = true;
    ASSERT_TRUE(oauth2.login_with_password("a@b.com", "pw", force).get().has_value());
    ASSERT_TRUE(oauth2.login_client_credentials(force).get().has_value());
    ASSERT_TRUE(oauth2.login_with_refresh_token("rt", force).get().has_value());
    ASSERT_TRUE(oauth2.login_with_stored_refresh_token(force).get().has_value());
    ASSERT_TRUE(oauth2.login_with_authorization_code("code", {}, {}, force).get().has_value());
    ASSERT_TRUE(oauth2.login_with_platform("steam", "ticket", force).get().has_value());
    ASSERT_TRUE(oauth2.login_with_device_id(force).get().has_value());

    ASSERT_EQ(urls.size(), 7U);
    for (auto const& url : urls) {
        EXPECT_THAT(url, HasSubstr("/iam/v4/oauth/")) << url;
        EXPECT_THAT(url, Not(HasSubstr("/iam/v3/"))) << url;
    }
}

namespace {
struct EmptyDeviceIdProvider : DeviceIdProvider {
    auto get_device_id() -> std::string override { return {}; }
};
} // namespace

TEST(OAuth2WrapperDevice, LoginWithoutADeviceIdIsAConfigErrorAndSendsNothing)
{
    auto http = std::make_unique<MockHttpClient>();
    auto* raw = http.get();
    EXPECT_CALL(*raw, send(_)).Times(0);
    auto sdk = AccelByteConfig{}
        .with_base_url("https://test.accelbyte.io")
        .with_client_id("id")
        .with_client_secret("secret")
        .with_namespace("ns")
        .with_http_client(std::move(http))
        .with_device_id_provider(std::make_unique<EmptyDeviceIdProvider>())
        .build();

    auto oauth2 = sdk->get<wrappers::Iam>().oauth2();
    oauth2.set_jwt_validation(false);
    auto result = oauth2.login_with_device_id().get();

    ASSERT_TRUE(result.has_error());
    EXPECT_EQ(result.error().kind, ErrorKind::ConfigError);
}

TEST(OAuth2WrapperTokenBans, MapTheIamBanClaimWithEndDateAndEnabled)
{
    iam::models::OauthmodelTokenResponse resp{};
    resp.access_token = "at";
    iam::models::AccountcommonJWTBan dated{};
    dated.ban      = "CHAT_SEND";
    dated.end_date = "2030-01-02T03:04:05.250Z";
    dated.enabled  = true;
    iam::models::AccountcommonJWTBan permanent{};
    permanent.ban      = "LOGIN";
    permanent.end_date = "";
    permanent.enabled  = false;
    iam::models::AccountcommonJWTBan unnamed{};
    resp.bans = std::vector<iam::models::AccountcommonJWTBan>{dated, permanent, unnamed};

    auto const td = wrappers::OAuth2Wrapper::to_token_data(resp);

    ASSERT_EQ(td.bans.size(), 2U);
    EXPECT_EQ(td.bans[0].ban, "CHAT_SEND");
    EXPECT_EQ(td.bans[0].end_date, std::optional<int64_t>{1893553445});   // 2030-01-02T03:04:05Z
    EXPECT_TRUE(td.bans[0].enabled);
    EXPECT_EQ(td.bans[1].ban, "LOGIN");
    EXPECT_FALSE(td.bans[1].end_date.has_value());
    EXPECT_FALSE(td.bans[1].enabled);
}

TEST_F(OAuth2WrapperTest, ClientCredentialsLoginWaitsOutALoginQueueTicket)
{
    int token_calls = 0;
    EXPECT_CALL(*f.http, send(_))
        .WillRepeatedly([&token_calls](HttpRequest const& req) -> HttpResult {
            if (req.url.find("/queue/") != std::string::npos) {
                return HttpResponse{ 200, {}, R"({"position":0,"estimatedWaitingTimeInSeconds":0,"playerPollingTimeInSeconds":1})" };
            }
            if (++token_calls == 1) {
                return HttpResponse{ 202, {}, R"({"ticket":"t-1","position":0,"estimatedWaitingTimeInSeconds":0,"playerPollingTimeInSeconds":1})" };
            }
            return HttpResponse{ 200, {}, make_grant_v3_json("queued-tok") };
        });

    auto result = oauth2_without_jwt(f).login_client_credentials().get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "queued-tok");
    EXPECT_EQ(token_calls, 2);
}

// ---------------------------------------------------------------------------
// Server time sync after a token grant (porting guide section 20)
// ---------------------------------------------------------------------------

namespace {

struct RecordingClock : ServerTimeClock {
    std::vector<std::string> synced_with{};
    auto now() -> std::chrono::system_clock::time_point override { return std::chrono::system_clock::now(); }
    auto sync(std::string const& base_url) -> bool override {
        synced_with.push_back(base_url);
        return true;
    }
    auto is_synced() const -> bool override { return !synced_with.empty(); }
    auto last_synced_at() const -> std::optional<std::chrono::system_clock::time_point> override {
        return std::nullopt;
    }
};

struct TimeSyncFixture {
    MockHttpClient* http{nullptr};
    RecordingClock* clock{nullptr};
    std::unique_ptr<AccelByteInstance> sdk{};
};

auto make_time_sync_sdk() -> TimeSyncFixture {
    auto http  = std::make_unique<MockHttpClient>();
    auto clock = std::make_unique<RecordingClock>();
    TimeSyncFixture out;
    out.http  = http.get();
    out.clock = clock.get();
    out.sdk   = AccelByteConfig{}
        .with_base_url("https://test.accelbyte.io")
        .with_client_id("cid")
        .with_client_secret("csec")
        .with_namespace("ns")
        .with_http_client(std::move(http))
        .with_server_time_clock(std::move(clock))
        .build();
    return out;
}

} // namespace

TEST(OAuth2WrapperTimeSync, SyncsAfterSuccessfulGrant)
{
    auto f = make_time_sync_sdk();
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_grant_v3_json("tok") };
        });

    auto result = oauth2_without_jwt(f).login_with_password("a@b.com", "pw").get();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(f.clock->synced_with.size(), 1U);
    EXPECT_EQ(f.clock->synced_with[0], "https://test.accelbyte.io");
}

TEST(OAuth2WrapperTimeSync, DoesNotSyncWhenGrantFails)
{
    auto f = make_time_sync_sdk();
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 401, {}, R"({"errorCode":20006,"errorMessage":"Unauthorized"})" };
        });

    auto result = oauth2_without_jwt(f).login_with_password("a@b.com", "bad").get();
    ASSERT_TRUE(result.has_error());
    EXPECT_TRUE(f.clock->synced_with.empty());
}

TEST(OAuth2WrapperTimeSync, SyncsAfterRefreshTokenGrant)
{
    auto f = make_time_sync_sdk();
    std::string body;
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&](HttpRequest const& req) -> HttpResult {
            body = req.body;
            return HttpResponse{ 200, {}, make_grant_v3_json("refreshed-tok") };
        });

    // The refresh function the login would have wired into the credential manager.
    auto refresh = wrappers::OAuth2Wrapper::make_refresh_fn(f.sdk.get());
    std::string refreshed;
    refresh("old-refresh",
            [&](TokenData const& td) { refreshed = td.access_token; },
            [](std::string const&) {});

    EXPECT_EQ(refreshed, "refreshed-tok");
    EXPECT_THAT(body, HasSubstr("grant_type=refresh_token"));
    ASSERT_EQ(f.clock->synced_with.size(), 1U);
    EXPECT_EQ(f.clock->synced_with[0], "https://test.accelbyte.io");
}

TEST(OAuth2WrapperTimeSync, SyncsAfterPasswordAndClientCredentialsGrant)
{
    auto f = make_time_sync_sdk();
    EXPECT_CALL(*f.http, send(_))
        .WillRepeatedly([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_grant_v3_json("tok") };
        });

    auto oauth2 = oauth2_without_jwt(f);
    wrappers::LoginOptions force;
    force.force = true;
    ASSERT_TRUE(oauth2.login_with_password("a@b.com", "pw", force).get().has_value());
    ASSERT_TRUE(oauth2.login_client_credentials(force).get().has_value());
    EXPECT_EQ(f.clock->synced_with.size(), 2U);
}
