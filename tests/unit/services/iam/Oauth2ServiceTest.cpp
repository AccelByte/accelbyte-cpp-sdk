// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// project
#include "TestSdkFactory.h"

// AccelByte SDK — services
#include <accelbyte/services/Iam/Iam.h>

// third-party
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

// STL
#include <future>
#include <string>

// The v3 token grant is kept as a deprecated older version; these tests still cover its wire format.
#if defined(_MSC_VER)
#pragma warning(disable : 4996)
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace accelbyte::iam;
using namespace testing;

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

static auto make_token_json(
    std::string const& access_token,
    std::string const& user_id = "user-123",
    int32_t            expires = 3600) -> std::string
{
    return nlohmann::json{
        {"access_token", access_token},
        {"expires_in",   expires},
        {"namespace",    "test-namespace"},
        {"token_type",   "Bearer"},
        {"user_id",      user_id},
        {"scope",        "account"}
    }.dump();
}

// ---------------------------------------------------------------------------
// Oauth2ResourceTest
//
// Developer usage pattern:
//
//   auto iam = sdk->get<iam::Iam>();  // get IAM service from sdk
//   iam.oauth2().grant_token_v3(...);     // public scope: user login
//   iam.admin().oauth2().revoke_user_v1(...)  // admin scope
//
// Iam is a thin value type — cheap to construct, no ownership.
// ---------------------------------------------------------------------------

struct Oauth2ResourceTest : ::testing::Test {
    TestSdkFixture f;

    void SetUp() override
    {
        f = make_test_sdk();
        ON_CALL(*f.creds, store_token(_)).WillByDefault(Return());
    }
};

// ---------------------------------------------------------------------------
// grant_token_v3 — user login (password grant)
//
// Flow a developer implements after the user enters their credentials:
//
//   Iam iam(sdk.get());
//   Oauth2GrantTokenV3Request req("password");
//   req.username = email;
//   req.password = password;
//   auto result = iam.oauth2().grant_token_v3(req).get();
//   if (result) { use result.value(); }
//
// Service must POST to /iam/v3/oauth/token with Basic auth (client_id:secret).
// ---------------------------------------------------------------------------

TEST_F(Oauth2ResourceTest, GrantTokenV3PasswordGrant_UsesBasicAuth)
{
    HttpRequest captured_req;

    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&](HttpRequest const& req) -> HttpResult {
            captured_req = req;
            return HttpResponse{ 200, {}, make_token_json("user-access-token") };
        });

    Oauth2GrantTokenV3Request req("password");
    req.username = "testuser@example.com";
    req.password = "hunter2";

    auto sdk_iam = f.sdk->get<iam::Iam>();
    auto result = sdk_iam.oauth2().grant_token_v3(req).get();

    EXPECT_EQ(captured_req.method, "POST");
    EXPECT_THAT(captured_req.url, HasSubstr("/iam/v3/oauth/token"));
    ASSERT_TRUE(captured_req.headers.count("Authorization") > 0);
    EXPECT_THAT(captured_req.headers.at("Authorization"), StartsWith("Basic "));
    EXPECT_THAT(captured_req.body, HasSubstr("grant_type=password"));
    EXPECT_THAT(captured_req.body, HasSubstr("username=testuser%40example.com"));
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "user-access-token");
}

TEST_F(Oauth2ResourceTest, GrantTokenV3PasswordGrant_OnSuccessReceivesAccessToken)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_token_json("returned-access-token") };
        });

    Oauth2GrantTokenV3Request req("password");
    req.username = "user@example.com";
    req.password = "pass";

    auto sdk_iam = f.sdk->get<iam::Iam>();
    auto result = sdk_iam.oauth2().grant_token_v3(req).get();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().access_token, "returned-access-token");
}

TEST_F(Oauth2ResourceTest, GrantTokenV3PasswordGrant_OnErrorReturnsError)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 401, {}, R"({"errorCode":20006,"errorMessage":"Unauthorized"})" };
        });

    Oauth2GrantTokenV3Request req("password");
    req.username = "user@example.com";
    req.password = "wrong-pass";

    auto sdk_iam = f.sdk->get<iam::Iam>();
    auto result = sdk_iam.oauth2().grant_token_v3(req).get();

    ASSERT_TRUE(result.has_error());
    EXPECT_EQ(result.error().status_code, 401);
}

// ---------------------------------------------------------------------------
// grant_token — client credentials grant (server-to-server / headless)
//
// Flow a developer implements for a dedicated game server or backend service:
//
//   Iam iam(sdk.get());
//   Oauth2GrantTokenRequest req("client_credentials");
//   auto result = iam.oauth2().grant_token(req).get();
//   if (result) { use result.value(); }
//
// No username/password — identity is the client_id/secret from config.
// Service must POST to /iam/v4/oauth/token with Basic auth.
// ---------------------------------------------------------------------------

TEST_F(Oauth2ResourceTest, GrantTokenV4ClientCredentials_UsesBasicAuth)
{
    HttpRequest captured_req;

    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&](HttpRequest const& req) -> HttpResult {
            captured_req = req;
            return HttpResponse{ 200, {}, make_token_json("client-access-token", "", 3600) };
        });

    Oauth2GrantTokenRequest req("client_credentials");

    auto sdk_iam = f.sdk->get<iam::Iam>();
    auto result = sdk_iam.oauth2().grant_token(req).get();

    EXPECT_EQ(captured_req.method, "POST");
    EXPECT_THAT(captured_req.url, HasSubstr("/iam/v4/oauth/token"));
    ASSERT_TRUE(captured_req.headers.count("Authorization") > 0);
    EXPECT_THAT(captured_req.headers.at("Authorization"), StartsWith("Basic "));
    EXPECT_THAT(captured_req.body, HasSubstr("grant_type=client_credentials"));
    ASSERT_TRUE(result.has_value());
    ASSERT_TRUE(result.value().ok.has_value());
    EXPECT_EQ(result.value().ok->access_token, "client-access-token");
}

TEST_F(Oauth2ResourceTest, GrantTokenV4ClientCredentials_OnSuccessReceivesToken)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 200, {}, make_token_json("srv-token") };
        });

    Oauth2GrantTokenRequest req("client_credentials");

    auto sdk_iam = f.sdk->get<iam::Iam>();
    auto result = sdk_iam.oauth2().grant_token(req).get();

    ASSERT_TRUE(result.has_value());
    ASSERT_TRUE(result.value().ok.has_value());
    EXPECT_EQ(result.value().ok->access_token, "srv-token");
}

TEST_F(Oauth2ResourceTest, GrantTokenV4_202ReturnsTheLoginQueueTicket)
{
    EXPECT_CALL(*f.http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return HttpResponse{ 202, {}, nlohmann::json{
                {"ticket", "q-1"},
                {"position", 3},
                {"estimatedWaitingTimeInSeconds", 30},
                {"playerPollingTimeInSeconds", 2},
                {"reconnectExpiredAt", 0},
                {"cancel", {{"action", "DELETE"}, {"href", "/x"}}},
                {"refresh", {{"action", "GET"}, {"href", "/x"}}}
            }.dump() };
        });

    auto sdk_iam = f.sdk->get<iam::Iam>();
    auto result = sdk_iam.oauth2().grant_token(Oauth2GrantTokenRequest("password")).get();

    ASSERT_TRUE(result.has_value());
    EXPECT_FALSE(result.value().ok.has_value());
    ASSERT_TRUE(result.value().accepted.has_value());
    EXPECT_EQ(result.value().accepted->ticket, "q-1");
    EXPECT_EQ(result.value().accepted->position, 3);
}

// ---------------------------------------------------------------------------
// exchange_token — bearer-authenticated call (post-login)
//
// After login, the developer stores the token via sdk credentials and makes
// subsequent calls that require Authorization: Bearer. This test verifies the
// full chain: sdk credential manager -> bearer header on the outgoing request.
//
//   Iam iam(sdk.get());
//   Oauth2ExchangeTokenRequest req(one_time_code);
//   auto result = iam.oauth2().exchange_token(req).get();
//   if (result) { use result.value(); }
// ---------------------------------------------------------------------------

TEST_F(Oauth2ResourceTest, ExchangeToken_UsesBearerTokenFromCredentialManager)
{
    ON_CALL(*f.creds, get_valid_token()).WillByDefault(Return("stored-bearer-token"));

    HttpRequest captured_req;

    EXPECT_CALL(*f.http, send(_))
        .WillOnce([&](HttpRequest const& req) -> HttpResult {
            captured_req = req;
            return HttpResponse{ 200, {}, nlohmann::json{
                {"access_token", "exchanged-token"},
                {"expires_in",   3600},
                {"namespace",    "test-namespace"},
                {"token_type",   "Bearer"},
                {"scope",        "account"},
                {"display_name", "Test User"},
                {"bans",         nlohmann::json::array()},
                {"permissions",  nlohmann::json::array()},
                {"roles",        nlohmann::json::array()},
                {"platform_id",  ""},
                {"user_id",      "user-123"}
            }.dump() };
        });

    Oauth2ExchangeTokenRequest req("one-time-code-xyz");

    auto sdk_iam = f.sdk->get<iam::Iam>();
    auto result = sdk_iam.oauth2().exchange_token(req).get();

    EXPECT_EQ(captured_req.method, "POST");
    EXPECT_THAT(captured_req.url, HasSubstr("/iam/v4/oauth/token/exchange"));
    ASSERT_TRUE(captured_req.headers.count("Authorization") > 0);
    EXPECT_EQ(captured_req.headers.at("Authorization"), "Bearer stored-bearer-token");
    ASSERT_TRUE(result.has_value());
    ASSERT_TRUE(result.value().ok.has_value());
    EXPECT_EQ(result.value().ok->access_token, "exchanged-token");
}
