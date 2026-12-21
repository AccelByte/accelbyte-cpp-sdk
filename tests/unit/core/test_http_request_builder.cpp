// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <MockHttpClient.h>
#include <MockCredentialManager.h>
#include <accelbyte/SDK/HttpUtil/HttpRequestBuilder.h>
#include <accelbyte/SDK/Types/HttpRequest.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/HttpResponse.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <future>
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <limits>

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace testing;
using namespace std::string_literals;

struct HttpRequestBuilderTest : ::testing::Test {
    MockHttpClient        http;
    MockCredentialManager creds;

    void SetUp() override {
        ON_CALL(creds, get_valid_token()).WillByDefault(Return("bearer-tok"));
    }
};

namespace {

struct RecordingDebugger : IDebugger {
    std::vector<std::string> traces{};
    auto trace(std::string const& msg, std::vector<LogField> const& = {}) -> void override { traces.push_back(msg); }
    auto debug(std::string const&, std::vector<LogField> const& = {}) -> void override {}
    auto info(std::string const&, std::vector<LogField> const& = {}) -> void override {}
    auto warn(std::string const&, std::vector<LogField> const& = {}) -> void override {}
    auto error(std::string const&, std::vector<LogField> const& = {}) -> void override {}
    auto set_level(LogLevel) -> void override {}
    [[nodiscard]] auto get_level() const -> LogLevel override { return LogLevel::Trace; }
};

} // namespace

TEST_F(HttpRequestBuilderTest, LogSquelchSuppressesLoggingAndIsNeverSent) {
    HttpRequest captured;
    EXPECT_CALL(http, send(_)).WillRepeatedly([&](HttpRequest const& req) -> HttpResult {
        captured = req;
        return HttpResponse{200, {}, ""};
    });
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .get("https://example.com/noisy").with_header("x-ab-logsquelch", "true").execute().get());
    EXPECT_TRUE(dbg.traces.empty());
    EXPECT_EQ(captured.headers.count("x-ab-logsquelch"), 0U);

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .get("https://example.com/normal").execute().get());
    EXPECT_FALSE(dbg.traces.empty());

    dbg.traces.clear();
    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .get("https://example.com/x").with_header("X-AB-LogSquelch", "false").execute().get());
    EXPECT_FALSE(dbg.traces.empty());
    EXPECT_EQ(captured.headers.count("X-AB-LogSquelch"), 0U);
}

TEST_F(HttpRequestBuilderTest, GetSetsMethodAndUrl) {
    std::promise<HttpRequest> p;
    auto f = p.get_future();

    EXPECT_CALL(http, send(_))
        .WillOnce([&](HttpRequest const& req) -> HttpResult {
            p.set_value(req);
            return HttpResponse{200, {}, ""};
        });

    auto result = HttpRequestBuilder(&http, &creds)
        .get("https://example.com/v1/resource")
        .execute()
        .get();

    auto captured = f.get();
    EXPECT_EQ(captured.method, "GET");
    EXPECT_EQ(captured.url,    "https://example.com/v1/resource");
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 200);
}

TEST_F(HttpRequestBuilderTest, PostSetsMethodAndUrl) {
    std::promise<HttpRequest> p;
    auto f = p.get_future();

    EXPECT_CALL(http, send(_))
        .WillOnce([&](HttpRequest const& req) -> HttpResult {
            p.set_value(req);
            return HttpResponse{201, {}, ""};
        });

    auto result = HttpRequestBuilder(&http, &creds)
        .post("https://example.com/v1/resource")
        .execute()
        .get();

    EXPECT_EQ(f.get().method, "POST");
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 201);
}

TEST_F(HttpRequestBuilderTest, WithBearerTokenAddsAuthorizationHeader) {
    std::promise<HttpRequest> p;
    auto f = p.get_future();

    EXPECT_CALL(http, send(_))
        .WillOnce([&](HttpRequest const& req) -> HttpResult {
            p.set_value(req);
            return HttpResponse{200, {}, ""};
        });

    HttpRequestBuilder(&http, &creds)
        .get("https://example.com/v1/me")
        .with_bearer_token()
        .execute()
        .get();

    auto captured = f.get();
    ASSERT_TRUE(captured.headers.count("Authorization") > 0);
    EXPECT_EQ(captured.headers.at("Authorization"), "Bearer bearer-tok");
}

TEST_F(HttpRequestBuilderTest, WithQueryParamAppendsToUrl) {
    std::promise<HttpRequest> p;
    auto f = p.get_future();

    EXPECT_CALL(http, send(_))
        .WillOnce([&](HttpRequest const& req) -> HttpResult {
            p.set_value(req);
            return HttpResponse{200, {}, ""};
        });

    HttpRequestBuilder(&http, &creds)
        .get("https://example.com/v1/items")
        .with_query_param("offset", "0")
        .with_query_param("limit", "20")
        .execute()
        .get();

    auto captured = f.get();
    EXPECT_THAT(captured.url, HasSubstr("offset=0"));
    EXPECT_THAT(captured.url, HasSubstr("limit=20"));
}

TEST_F(HttpRequestBuilderTest, MissingBearerTokenFailsRequestInsteadOfSendingUnauthenticated) {
    ON_CALL(creds, get_valid_token()).WillByDefault(Return(""));
    EXPECT_CALL(http, send(_)).Times(0);

    auto result = HttpRequestBuilder(&http, &creds)
        .get("https://example.com/v1/secure")
        .with_bearer_token()
        .execute()
        .get();

    auto const* err = std::get_if<Error>(&result);
    ASSERT_NE(err, nullptr);
    EXPECT_THAT(err->message, HasSubstr("AuthError"));
}

TEST_F(HttpRequestBuilderTest, BearerRequestWithoutCredentialManagerFails) {
    EXPECT_CALL(http, send(_)).Times(0);

    auto result = HttpRequestBuilder(&http, nullptr)
        .get("https://example.com/v1/secure")
        .with_bearer_token()
        .execute()
        .get();

    EXPECT_NE(std::get_if<Error>(&result), nullptr);
}

TEST_F(HttpRequestBuilderTest, RequestWithoutBearerStillSendsWhenNoTokenAvailable) {
    ON_CALL(creds, get_valid_token()).WillByDefault(Return(""));
    EXPECT_CALL(http, send(_)).WillOnce(Return(HttpResponse{200, {}, ""}));

    auto result = HttpRequestBuilder(&http, &creds).get("https://example.com/v1/public").execute().get();

    EXPECT_NE(std::get_if<HttpResponse>(&result), nullptr);
}

TEST_F(HttpRequestBuilderTest, FormParamsArePercentEncoded) {
    HttpRequest captured;
    EXPECT_CALL(http, send(_)).WillOnce([&](HttpRequest const& req) -> HttpResult {
        captured = req;
        return HttpResponse{200, {}, ""};
    });

    HttpRequestBuilder(&http, &creds)
        .post("https://example.com/oauth/token")
        .with_form_param("username", "a@b.com")
        .with_form_param("password", "p&ss+w=rd %1 é")
        .execute()
        .get();

    EXPECT_EQ(captured.body, "username=a%40b.com&password=p%26ss%2Bw%3Drd%20%251%20%C3%A9");
    EXPECT_EQ(captured.headers.at("Content-Type"), "application/x-www-form-urlencoded");
}

TEST_F(HttpRequestBuilderTest, QueryParamsArePercentEncodedAndUnreservedKept) {
    HttpRequest captured;
    EXPECT_CALL(http, send(_)).WillOnce([&](HttpRequest const& req) -> HttpResult {
        captured = req;
        return HttpResponse{200, {}, ""};
    });

    HttpRequestBuilder(&http, &creds)
        .get("https://example.com/v1/items")
        .with_query_param("q", "a b&c=d#e")
        .with_query_param("name", "Az09-._~ 日")
        .execute()
        .get();

    EXPECT_EQ(captured.url, "https://example.com/v1/items?q=a%20b%26c%3Dd%23e&name=Az09-._~%20%E6%97%A5");
}

TEST_F(HttpRequestBuilderTest, PathParamsArePercentEncodedEverywhere) {
    HttpRequest captured;
    EXPECT_CALL(http, send(_)).WillOnce([&](HttpRequest const& req) -> HttpResult {
        captured = req;
        return HttpResponse{200, {}, ""};
    });

    HttpRequestBuilder(&http, &creds)
        .get("https://example.com/v1/{id}/sub/{id}")
        .with_path_param("id", "a/b c?%")
        .execute()
        .get();

    EXPECT_EQ(captured.url, "https://example.com/v1/a%2Fb%20c%3F%25/sub/a%2Fb%20c%3F%25");
}

TEST_F(HttpRequestBuilderTest, TransportErrorReturnedAsError) {
    EXPECT_CALL(http, send(_))
        .WillOnce([](HttpRequest const&) -> HttpResult {
            return Error{"connection refused", 0, ""};
        });

    auto result = HttpRequestBuilder(&http, &creds)
        .get("https://example.com/v1/fail")
        .execute()
        .get();

    ASSERT_TRUE(std::holds_alternative<Error>(result));
    EXPECT_EQ(std::get<Error>(result).message, "connection refused");
}

namespace {

struct WarnLevelDebugger : RecordingDebugger {
    [[nodiscard]] auto get_level() const -> LogLevel override { return LogLevel::Warn; }
};

auto joined(std::vector<std::string> const& lines) -> std::string {
    std::string out;
    for (auto const& line : lines) {
        out += line;
        out += '\n';
    }
    return out;
}

} // namespace

TEST_F(HttpRequestBuilderTest, TraceRedactsAuthorizationCookieApiKeyAndUrlSecrets) {
    HttpRequest sent;
    EXPECT_CALL(http, send(_)).WillRepeatedly([&](HttpRequest const& req) -> HttpResult {
        sent = req;
        return HttpResponse{200, {}, ""};
    });
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .get("https://example.com/v1/me?access_token=url-token-secret&offset=0#frag-secret")
        .with_bearer_token()
        .with_header("Cookie", "session=cookie-secret")
        .with_header("X-Api-Key", "api-key-secret")
        .execute().get());

    ASSERT_FALSE(dbg.traces.empty());
    std::string const text = joined(dbg.traces);
    // The request sent to the transport is not redacted; only the log is.
    EXPECT_THAT(sent.headers.at("Authorization"), HasSubstr("bearer-tok"));
    EXPECT_THAT(text, HasSubstr("Authorization=Bearer ***"));
    EXPECT_THAT(text, HasSubstr("Cookie=***"));
    EXPECT_THAT(text, HasSubstr("X-Api-Key=***"));
    EXPECT_THAT(text, HasSubstr("access_token=***&offset=0"));
    EXPECT_THAT(text, Not(HasSubstr("bearer-tok")));
    EXPECT_THAT(text, Not(HasSubstr("cookie-secret")));
    EXPECT_THAT(text, Not(HasSubstr("api-key-secret")));
    EXPECT_THAT(text, Not(HasSubstr("url-token-secret")));
    EXPECT_THAT(text, Not(HasSubstr("access_token=url")));
    EXPECT_THAT(text, Not(HasSubstr("frag-secret")));
}

TEST_F(HttpRequestBuilderTest, TraceRedactsBasicAuthAndPrintsHeadersSorted) {
    HttpRequest sent;
    EXPECT_CALL(http, send(_)).WillOnce([&](HttpRequest const& req) -> HttpResult {
        sent = req;
        return HttpResponse{200, {}, ""};
    });
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .get("https://example.com/v1/basic")
        .with_basic_auth("client-id", "client-secret")
        .accepts("application/json")
        .execute().get());

    ASSERT_FALSE(dbg.traces.empty());
    std::string const text = joined(dbg.traces);
    std::string const raw  = sent.headers.at("Authorization");
    EXPECT_THAT(text, HasSubstr("Authorization=Basic ***"));
    EXPECT_THAT(text, Not(HasSubstr(raw)));
    EXPECT_THAT(text, Not(HasSubstr("client-secret")));
    EXPECT_LT(text.find("Accept="), text.find("Authorization="));
}

TEST_F(HttpRequestBuilderTest, NoTraceTextBuiltBelowTraceLevel) {
    EXPECT_CALL(http, send(_)).WillOnce(Return(HttpResponse{200, {}, ""}));
    WarnLevelDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .get("https://example.com/v1/me?access_token=x")
        .with_bearer_token()
        .execute().get());

    EXPECT_TRUE(dbg.traces.empty());
}

namespace {

struct DebugLevelDebugger : RecordingDebugger {
    [[nodiscard]] auto get_level() const -> LogLevel override { return LogLevel::Debug; }
};

// Unique marker per call. Every marker starts with MARKSECRET, so a leak is easy to spot.
auto make_marker(std::vector<std::string>& markers, std::string const& tag) -> std::string {
    markers.push_back("MARKSECRET" + tag + std::to_string(markers.size()));
    return markers.back();
}

// Every body key of the redaction rules (camelCase, as the services send them).
auto body_key_names() -> std::vector<std::string> {
    return {
        "password", "newPassword", "clientSecret", "accessToken", "refreshToken", "idToken", "token",
        "code", "codeVerifier", "secret", "apiKey", "privateKey", "otp", "mfaCode",
        "email", "emailAddress", "phoneNumber", "dateOfBirth", "birthDate", "address", "userName",
        "displayName", "uniqueDisplayName", "ip", "ipAddress", "deviceId",
    };
}

// Every query key of the redaction rules.
auto query_key_names() -> std::vector<std::string> {
    return {
        "access_token", "refresh_token", "id_token", "token", "code", "code_verifier",
        "client_secret", "password", "api_key", "signature",
    };
}

// JSON object: one marker per body key, a nested object with an array, and non-secret keys.
auto secret_json(std::vector<std::string>& markers, std::string const& tag) -> std::string {
    std::string out = "{";
    for (auto const& key : body_key_names()) {
        out += "\"" + key + "\":\"" + make_marker(markers, tag) + "\",";
    }
    out += "\"nested\":{\"items\":[{\"clientSecret\":\"" + make_marker(markers, tag) + "\"}],\"keep\":\"visible\"},";
    out += "\"keep\":\"visible\"}";
    return out;
}

} // namespace

// Conformance (Settings-Spec section 5): every header, query, JSON and form key of the rules carries a unique
// marker. Body logging on, Trace level. The captured log text must hold no marker.
TEST_F(HttpRequestBuilderTest, BodyLogConformanceNoMarkerReachesTheLog) {
    std::vector<std::string> markers;

    std::string items_url = "https://example.com/v1/items?";
    for (auto const& key : query_key_names()) {
        items_url += key + "=" + make_marker(markers, "query") + "&";
    }
    items_url += "offset=0#" + make_marker(markers, "fragment");

    std::string const auth_basic = "Basic " + make_marker(markers, "authorization");
    std::string const proxy_auth = make_marker(markers, "proxyauth");
    std::string const cookie     = make_marker(markers, "cookie");
    std::string const api_key    = make_marker(markers, "apikeyheader");
    std::string const auth_token = make_marker(markers, "authtoken");
    std::string const set_cookie = make_marker(markers, "setcookie");

    std::string const json_req    = secret_json(markers, "jsonreq");
    std::string const json_resp   = secret_json(markers, "jsonresp");
    std::string const plain_resp  = make_marker(markers, "plainresp");
    std::string const oauth_req   = secret_json(markers, "oauthreq");
    std::string const oauth_resp  = secret_json(markers, "oauthresp");
    std::string const logout_req  = secret_json(markers, "logoutreq");
    std::string const logout_resp = secret_json(markers, "logoutresp");

    EXPECT_CALL(http, send(_))
        .WillOnce(Return(HttpResponse{200, {{"Content-Type", "application/json"}, {"Set-Cookie", set_cookie}}, json_resp}))
        .WillOnce(Return(HttpResponse{200, {{"Content-Type", "text/plain"}}, plain_resp}))
        .WillOnce(Return(HttpResponse{200, {{"Content-Type", "application/json"}}, oauth_resp}))
        .WillOnce(Return(HttpResponse{204, {{"Content-Type", "application/json"}}, logout_resp}));
    RecordingDebugger dbg;

    // 1. JSON request and JSON response on an ordinary endpoint, with every header and every query key.
    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post(items_url)
        .with_header("Authorization", auth_basic)
        .with_header("Proxy-Authorization", proxy_auth)
        .with_header("Cookie", cookie)
        .with_header("X-Api-Key", api_key)
        .with_header("X-Auth-Token", auth_token)
        .with_body_logging(true, {"customField"})
        .with_json_body(json_req)
        .execute().get());

    // 2. Form request on an ordinary endpoint, every form key of the rules.
    auto form = HttpRequestBuilder(&http, &creds, &dbg);
    static_cast<void>(form.post("https://example.com/v1/form").with_body_logging(true, {"customField"}));
    for (auto const& key : body_key_names()) {
        static_cast<void>(form.with_form_param(key, make_marker(markers, "form")));
    }
    static_cast<void>(form.execute().get());

    // 3. Token endpoint: the body is never logged, only its size.
    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/iam/v3/oauth/token")
        .with_body_logging(true)
        .with_json_body(oauth_req)
        .execute().get());

    // 4. Logout endpoint: same rule.
    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/iam/v3/logout")
        .with_body_logging(true)
        .with_json_body(logout_req)
        .execute().get());

    std::string const text = joined(dbg.traces);
    ASSERT_FALSE(dbg.traces.empty());
    for (auto const& marker : markers) {
        EXPECT_THAT(text, Not(HasSubstr(marker))) << "marker leaked into the log: " << marker;
    }
    // The bodies were logged, masked, not dropped.
    EXPECT_THAT(text, HasSubstr("\"password\":\"***\""));
    EXPECT_THAT(text, HasSubstr("\"keep\":\"visible\""));
    EXPECT_THAT(text, HasSubstr("password=***&newPassword=***"));
    EXPECT_THAT(text, HasSubstr("body=<" + std::to_string(oauth_req.size()) + " bytes>"));
    EXPECT_THAT(text, HasSubstr("body=<" + std::to_string(plain_resp.size()) + " bytes, content-type>"));
    EXPECT_THAT(text, HasSubstr("Authorization=Basic ***"));
    EXPECT_THAT(text, HasSubstr("access_token=***"));
}

TEST_F(HttpRequestBuilderTest, BodyNotLoggedWhenBodyLoggingIsOff) {
    EXPECT_CALL(http, send(_)).WillOnce(Return(HttpResponse{200, {{"Content-Type", "application/json"}}, R"({"a":"OFFMARK"})"}));
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/v1/x")
        .with_json_body(R"({"token":"OFFMARK"})")
        .execute().get());

    ASSERT_FALSE(dbg.traces.empty());   // the URL and headers are still traced
    std::string const text = joined(dbg.traces);
    EXPECT_THAT(text, Not(HasSubstr("body=")));
    EXPECT_THAT(text, Not(HasSubstr("OFFMARK")));
}

TEST_F(HttpRequestBuilderTest, BodyNotLoggedBelowTraceLevel) {
    EXPECT_CALL(http, send(_))
        .WillRepeatedly(Return(HttpResponse{200, {{"Content-Type", "application/json"}}, R"({"a":"LVLMARK"})"}));
    WarnLevelDebugger warn_dbg;
    DebugLevelDebugger debug_dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &warn_dbg)
        .post("https://example.com/v1/x")
        .with_body_logging(true)
        .with_json_body(R"({"token":"LVLMARK"})")
        .execute().get());
    static_cast<void>(HttpRequestBuilder(&http, &creds, &debug_dbg)
        .post("https://example.com/v1/x")
        .with_body_logging(true)
        .with_json_body(R"({"token":"LVLMARK"})")
        .execute().get());

    EXPECT_TRUE(warn_dbg.traces.empty());
    EXPECT_TRUE(debug_dbg.traces.empty());
}

TEST_F(HttpRequestBuilderTest, NonJsonBodiesLoggedAsByteCountOnly) {
    EXPECT_CALL(http, send(_)).WillOnce(Return(HttpResponse{200, {{"Content-Type", "image/png"}}, "PNGDATA"}));
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/v1/upload")
        .with_body_logging(true)
        .with_json_body("hello world")
        .with_content_type("multipart/form-data; boundary=x")
        .execute().get());

    std::string const text = joined(dbg.traces);
    EXPECT_THAT(text, HasSubstr("body=<11 bytes, content-type>"));
    EXPECT_THAT(text, HasSubstr("body=<7 bytes, content-type>"));
    EXPECT_THAT(text, Not(HasSubstr("hello world")));
    EXPECT_THAT(text, Not(HasSubstr("PNGDATA")));
}

TEST_F(HttpRequestBuilderTest, OauthAndLogoutBodiesAreNeverLoggedBeyondTheByteCount) {
    std::string const token_body  = R"({"password":"OAUTHMARK","refresh_token":"OAUTHMARK2"})";
    std::string const logout_body = R"({"accessToken":"LOGOUTMARK"})";
    EXPECT_CALL(http, send(_))
        .WillOnce(Return(HttpResponse{200, {{"Content-Type", "application/json"}}, R"({"access_token":"OAUTHRESPMARK"})"}))
        .WillOnce(Return(HttpResponse{204, {{"Content-Type", "application/json"}}, R"({"x":"LOGOUTRESPMARK"})"}));
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/iam/v3/oauth/token?grant_type=password")
        .with_body_logging(true)
        .with_json_body(token_body)
        .execute().get());
    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/iam/v3/logout")
        .with_body_logging(true)
        .with_json_body(logout_body)
        .execute().get());

    std::string const text = joined(dbg.traces);
    EXPECT_THAT(text, HasSubstr("body=<" + std::to_string(token_body.size()) + " bytes>"));
    EXPECT_THAT(text, HasSubstr("body=<" + std::to_string(logout_body.size()) + " bytes>"));
    EXPECT_THAT(text, Not(HasSubstr("OAUTHMARK")));
    EXPECT_THAT(text, Not(HasSubstr("LOGOUTMARK")));
    EXPECT_THAT(text, Not(HasSubstr("RESPMARK")));
}

TEST_F(HttpRequestBuilderTest, LoggedBodyIsCappedAt4096Bytes) {
    std::string const body = R"({"big":")" + std::string(5000, 'a') + R"("})";
    EXPECT_CALL(http, send(_)).WillOnce(Return(HttpResponse{200, {}, ""}));
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/v1/big")
        .with_body_logging(true)
        .with_json_body(body)
        .execute().get());

    std::string const text = joined(dbg.traces);
    auto const body_at = text.find("body=");
    ASSERT_NE(body_at, std::string::npos);
    auto const start  = body_at + std::string{"body="}.size();
    auto const marker = text.find("...(truncated, " + std::to_string(body.size()) + " bytes)");
    ASSERT_NE(marker, std::string::npos);
    EXPECT_EQ(marker - start, 4096U);
}

TEST_F(HttpRequestBuilderTest, UnparsableJsonIsLoggedAsUnparsedNeverRaw) {
    std::string const bad = R"({"password":"UNPARSEMARK",)";
    EXPECT_CALL(http, send(_)).WillOnce(Return(HttpResponse{200, {}, ""}));
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/v1/bad")
        .with_body_logging(true)
        .with_json_body(bad)
        .execute().get());

    std::string const text = joined(dbg.traces);
    EXPECT_THAT(text, HasSubstr("body=<" + std::to_string(bad.size()) + " bytes, unparsed>"));
    EXPECT_THAT(text, Not(HasSubstr("UNPARSEMARK")));
}

TEST_F(HttpRequestBuilderTest, ExtraRedactKeysAndNestedJsonAndArraysMasked) {
    std::string const body =
        R"({"customField":"EXTRAMARK1","Custom-Field":"EXTRAMARK2","keep":"visible",)"
        R"("a":{"b":[{"token":"NESTMARK1"},{"x":{"Client_Secret":"NESTMARK2"}}]},)"
        R"("list":[{"email":"NESTMARK3"},"visible2"]})";
    EXPECT_CALL(http, send(_)).WillOnce(Return(HttpResponse{200, {}, ""}));
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/v1/nested")
        .with_body_logging(true, {"customField"})
        .with_json_body(body)
        .execute().get());

    std::string const text = joined(dbg.traces);
    EXPECT_THAT(text, HasSubstr("\"customField\":\"***\""));
    EXPECT_THAT(text, HasSubstr("\"Custom-Field\":\"***\""));
    EXPECT_THAT(text, HasSubstr("\"token\":\"***\""));
    EXPECT_THAT(text, HasSubstr("\"Client_Secret\":\"***\""));
    EXPECT_THAT(text, HasSubstr("\"email\":\"***\""));
    EXPECT_THAT(text, HasSubstr("\"keep\":\"visible\""));
    EXPECT_THAT(text, HasSubstr("\"visible2\""));
    EXPECT_THAT(text, Not(HasSubstr("EXTRAMARK")));
    EXPECT_THAT(text, Not(HasSubstr("NESTMARK")));
}

TEST_F(HttpRequestBuilderTest, FormBodyValuesOfRedactedKeysAreMasked) {
    EXPECT_CALL(http, send(_)).WillOnce(Return(HttpResponse{200, {}, ""}));
    RecordingDebugger dbg;

    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/v1/form")
        .with_body_logging(true)
        .with_form_param("password", "FORMMARK1")
        .with_form_param("keep", "visible")
        .with_form_param("client_secret", "FORMMARK2")
        .execute().get());

    std::string const text = joined(dbg.traces);
    EXPECT_THAT(text, HasSubstr("body=password=***&keep=visible&client_secret=***"));
    EXPECT_THAT(text, Not(HasSubstr("FORMMARK")));
}

// ============================================================================
// multipart/form-data
// ============================================================================

namespace {

struct ParsedPart {
    std::string name{};
    std::string file_name{};
    bool        has_file_name{false};
    std::string content_type{};
    std::string data{};
};

[[nodiscard]] auto header_ci(HttpRequest const& req, std::string const& name) -> std::string {
    for (auto const& [k, v] : req.headers) {
        std::string lk = k;
        for (auto& c : lk) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (lk == name) return v;
    }
    return {};
}

// Tiny multipart parser: splits on the boundary taken from the Content-Type header.
[[nodiscard]] auto parse_multipart(HttpRequest const& req) -> std::vector<ParsedPart> {
    std::vector<ParsedPart> parts;
    auto const ct = header_ci(req, "content-type");
    auto const marker = std::string{"multipart/form-data; boundary="};
    EXPECT_EQ(ct.rfind(marker, 0), 0U);
    auto const delim = "--" + ct.substr(marker.size());
    std::size_t pos = req.body.find(delim);
    while (pos != std::string::npos) {
        pos += delim.size();
        if (req.body.compare(pos, 2, "--") == 0) break;
        pos += 2;  // CRLF
        auto const head_end = req.body.find("\r\n\r\n", pos);
        auto const next     = req.body.find("\r\n" + delim, head_end);
        ParsedPart part;
        std::istringstream heads(req.body.substr(pos, head_end - pos));
        std::string line;
        while (std::getline(heads, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.rfind("Content-Disposition: form-data; name=\"", 0) == 0) {
                auto rest = line.substr(std::string{"Content-Disposition: form-data; name=\""}.size());
                auto const fn = rest.find("\"; filename=\"");
                if (fn == std::string::npos) {
                    part.name = rest.substr(0, rest.size() - 1);
                } else {
                    part.name = rest.substr(0, fn);
                    part.file_name = rest.substr(fn + 13, rest.size() - fn - 14);
                    part.has_file_name = true;
                }
            } else if (line.rfind("Content-Type: ", 0) == 0) {
                part.content_type = line.substr(14);
            }
        }
        part.data = req.body.substr(head_end + 4, next - head_end - 4);
        parts.push_back(std::move(part));
        pos = next + 2;
    }
    return parts;
}

struct OneByteBuf : std::streambuf {
    std::string data{};
    std::size_t pos{0};
    std::size_t total_read{0};
    explicit OneByteBuf(std::string d) : data(std::move(d)) {}
    auto xsgetn(char* s, std::streamsize n) -> std::streamsize override {
        if (n <= 0 || pos >= data.size()) return 0;
        *s = data[pos++];
        ++total_read;
        return 1;
    }
    auto underflow() -> int_type override { return traits_type::eof(); }
};

} // namespace

struct MultipartTest : HttpRequestBuilderTest {
    HttpRequest captured{};
    int         calls{0};

    void expect_ok() {
        EXPECT_CALL(http, send(_)).WillRepeatedly([this](HttpRequest const& req) -> HttpResult {
            captured = req;
            ++calls;
            return HttpResponse{200, {}, ""};
        });
    }
    auto builder() -> HttpRequestBuilder { return HttpRequestBuilder(&http, &creds); }
};

TEST_F(MultipartTest, SingleFileAndTextFieldsAreParsedBack) {
    expect_ok();
    auto result = builder().post("https://example.com/up")
        .with_form_param("note", "line1\nline2 \"q\"")
        .with_multipart_file("file", FilePart::from_string("hello", "a.txt", "text/plain"))
        .execute().get();
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    auto const parts = parse_multipart(captured);
    ASSERT_EQ(parts.size(), 2U);
    EXPECT_EQ(parts[0].name, "note");
    EXPECT_FALSE(parts[0].has_file_name);
    EXPECT_EQ(parts[0].data, "line1\nline2 \"q\"");
    EXPECT_EQ(parts[1].name, "file");
    EXPECT_EQ(parts[1].file_name, "a.txt");
    EXPECT_EQ(parts[1].content_type, "text/plain");
    EXPECT_EQ(parts[1].data, "hello");
}

TEST_F(MultipartTest, FourFilesKeepOrderAfterTextParts) {
    expect_ok();
    static_cast<void>(builder().post("https://example.com/up")
        .with_multipart_file("f1", FilePart::from_string("1", "1.json"))
        .with_multipart_file("f2", FilePart::from_string("2", "2.csv"))
        .with_form_param("t", "v")
        .with_multipart_file("f3", FilePart::from_string("3", "3.PNG"))
        .with_multipart_file("f4", FilePart::from_bytes({0, 1, 2, 255}, "4.weird"))
        .execute().get());
    auto const parts = parse_multipart(captured);
    ASSERT_EQ(parts.size(), 5U);
    EXPECT_EQ(parts[0].name, "t");
    EXPECT_EQ(parts[1].name, "f1");
    EXPECT_EQ(parts[1].content_type, "application/json");
    EXPECT_EQ(parts[2].content_type, "text/csv");
    EXPECT_EQ(parts[3].content_type, "image/png");
    EXPECT_EQ(parts[4].content_type, "application/octet-stream");
    EXPECT_EQ(parts[4].data, std::string({'\0', '\x01', '\x02', '\xff'}));
}

TEST_F(MultipartTest, EmptyFileNameDefaultsToFieldName) {
    expect_ok();
    static_cast<void>(builder().post("https://example.com/up")
        .with_multipart_file("cert.pem", FilePart::from_string("x")).execute().get());
    auto const parts = parse_multipart(captured);
    ASSERT_EQ(parts.size(), 1U);
    EXPECT_EQ(parts[0].file_name, "cert.pem");
    EXPECT_EQ(parts[0].content_type, "application/x-pem-file");
}

TEST_F(MultipartTest, CallerContentTypeIsReplacedCaseInsensitively) {
    expect_ok();
    static_cast<void>(builder().post("https://example.com/up")
        .with_header("content-type", "application/json")
        .with_content_type("text/plain")
        .with_form_param("a", "b")
        .with_multipart_file("f", FilePart::from_string("x", "x.txt")).execute().get());
    int count = 0;
    for (auto const& [k, v] : captured.headers) {
        if (k == "Content-Type" || k == "content-type") {
            ++count;
            EXPECT_EQ(v.rfind("multipart/form-data; boundary=----AccelByteSdk", 0), 0U);
            EXPECT_EQ(v.size(), std::string{"multipart/form-data; boundary=----AccelByteSdk"}.size() + 32);
        }
    }
    EXPECT_EQ(count, 1);
    EXPECT_EQ(parse_multipart(captured).size(), 2U);
}

TEST_F(MultipartTest, NamesAreSanitized) {
    expect_ok();
    static_cast<void>(builder().post("https://example.com/up")
        .with_multipart_file("fi\"e\\ld\r\n", FilePart::from_string("x", "a\"b\\c\r\nd\0e.txt"s))
        .execute().get());
    auto const parts = parse_multipart(captured);
    ASSERT_EQ(parts.size(), 1U);
    EXPECT_EQ(parts[0].name, "fi\\\"e\\\\ld");
    EXPECT_EQ(parts[0].file_name, "a\\\"b\\\\cde.txt");
}

TEST_F(MultipartTest, ContentTypeCannotInjectHeaders) {
    expect_ok();
    static_cast<void>(builder().post("https://example.com/up")
        .with_multipart_file("f", FilePart::from_string("x", "a.bin", "text/plain\r\nX-Evil: 1"))
        .execute().get());
    auto const parts = parse_multipart(captured);
    ASSERT_EQ(parts.size(), 1U);
    EXPECT_EQ(parts[0].content_type, "text/plainX-Evil: 1");
    EXPECT_EQ(captured.body.find("\r\nX-Evil"), std::string::npos);
}

TEST_F(MultipartTest, CapExceededFailsWithoutNetworkCall) {
    EXPECT_CALL(http, send(_)).Times(0);
    auto result = builder().post("https://example.com/up").with_max_upload_bytes(10)
        .with_multipart_file("f", FilePart::from_string(std::string(100, 'x'), "a.txt"))
        .execute().get();
    ASSERT_TRUE(std::holds_alternative<Error>(result));
    auto const& err = std::get<Error>(result);
    EXPECT_EQ(err.kind, ErrorKind::ConfigError);
    EXPECT_THAT(err.message, HasSubstr("upload exceeds the limit of 10 bytes"));
}

TEST_F(MultipartTest, ExactlyAtCapPassesAndOneLessFails) {
    expect_ok();
    // file: 5 data + 2*"f" (2) + 2*"a.txt" (10) + "" content type (0) + 200 overhead
    constexpr std::uint64_t cost = 5 + 2 + 10 + 0 + 200;
    auto ok = builder().post("https://example.com/up").with_max_upload_bytes(cost)
        .with_multipart_file("f", FilePart::from_string("12345", "a.txt")).execute().get();
    EXPECT_TRUE(std::holds_alternative<HttpResponse>(ok));
    auto bad = builder().post("https://example.com/up").with_max_upload_bytes(cost - 1)
        .with_multipart_file("f", FilePart::from_string("12345", "a.txt")).execute().get();
    EXPECT_TRUE(std::holds_alternative<Error>(bad));
    EXPECT_EQ(calls, 1);
}

TEST_F(MultipartTest, TextBytesAndOverheadCountAgainstCap) {
    EXPECT_CALL(http, send(_)).Times(0);
    // file 1 byte only; the text value pushes it over.
    auto result = builder().post("https://example.com/up").with_max_upload_bytes(210)
        .with_form_param("k", std::string(50, 'v'))
        .with_multipart_file("f", FilePart::from_string("1"))
        .execute().get();
    EXPECT_TRUE(std::holds_alternative<Error>(result));
    // overhead alone (200 per part) exceeds a tiny cap even for empty data
    auto result2 = builder().post("https://example.com/up").with_max_upload_bytes(150)
        .with_multipart_file("f", FilePart::from_string(""))
        .execute().get();
    EXPECT_TRUE(std::holds_alternative<Error>(result2));
}

TEST_F(MultipartTest, TooManyPartsAndInvalidInputFailBeforeSend) {
    EXPECT_CALL(http, send(_)).Times(0);
    auto b = builder().post("https://example.com/up").with_max_upload_bytes(2147483647ull);
    for (int i = 0; i < 10001; ++i) {
        static_cast<void>(b.with_form_param("k", "v"));
    }
    auto many = b.with_multipart_file("f", FilePart::from_string("x")).execute().get();
    ASSERT_TRUE(std::holds_alternative<Error>(many));
    EXPECT_THAT(std::get<Error>(many).message, HasSubstr("too many multipart parts"));

    auto empty_name = builder().post("https://example.com/up")
        .with_multipart_file("", FilePart::from_string("x")).execute().get();
    ASSERT_TRUE(std::holds_alternative<Error>(empty_name));
    EXPECT_EQ(std::get<Error>(empty_name).kind, ErrorKind::ConfigError);

    auto zero = builder().post("https://example.com/up").with_max_upload_bytes(0)
        .with_multipart_file("f", FilePart::from_string("x")).execute().get();
    ASSERT_TRUE(std::holds_alternative<Error>(zero));
}

namespace {
struct RetryOnce : IHttpRetry {
    [[nodiscard]] auto should_retry(HttpRequest const&, HttpResponse const*, Error const*, int attempt) const
        -> RetryDecision override {
        return RetryDecision{attempt < 2, 0};
    }
};
} // namespace

TEST_F(MultipartTest, RetryReplaysIdenticalBody) {
    std::vector<HttpRequest> seen;
    EXPECT_CALL(http, send(_)).WillRepeatedly([&](HttpRequest const& req) -> HttpResult {
        seen.push_back(req);
        if (seen.size() == 1) {
            return make_transport_error(ErrorKind::NetworkUnreachable, "down", req.method, req.url);
        }
        return HttpResponse{200, {}, ""};
    });
    RetryOnce policy;
    auto result = builder().post("https://example.com/up")
        .with_retry(&policy).with_retry_non_idempotent()
        .with_form_param("t", "v")
        .with_multipart_file("f", FilePart::from_string("data", "d.txt")).execute().get();
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    ASSERT_EQ(seen.size(), 2U);
    EXPECT_EQ(seen[0].body, seen[1].body);
    EXPECT_EQ(header_ci(seen[0], "content-type"), header_ci(seen[1], "content-type"));
}

TEST_F(MultipartTest, MultipartWinsOverJsonBody) {
    expect_ok();
    static_cast<void>(builder().post("https://example.com/up").with_json_body("{}")
        .with_multipart_file("f", FilePart::from_string("x", "x.txt")).execute().get());
    EXPECT_EQ(parse_multipart(captured).size(), 1U);
}

TEST_F(MultipartTest, FromStreamHandlesShortReads) {
    OneByteBuf buf("abcdefghij");
    std::istream in(&buf);
    auto part = FilePart::from_stream(in, "s.txt", "text/plain", 100);
    ASSERT_TRUE(part.has_value());
    EXPECT_EQ(std::string(part.value().data.begin(), part.value().data.end()), "abcdefghij");
    EXPECT_EQ(part.value().file_name, "s.txt");
}

TEST_F(MultipartTest, FromStreamStopsAtLimitReadingAtMostOneExtraByte) {
    OneByteBuf buf(std::string(1000, 'x'));
    std::istream in(&buf);
    auto part = FilePart::from_stream(in, "s.bin", "", 10);
    ASSERT_TRUE(part.has_error());
    EXPECT_EQ(part.error().kind, ErrorKind::ConfigError);
    EXPECT_LE(buf.total_read, 11U);

    std::istringstream exact(std::string(10, 'y'));
    EXPECT_TRUE(FilePart::from_stream(exact, "e", "", 10).has_value());
}

namespace {
struct ThrowingBuf : std::streambuf {
    auto underflow() -> int_type override { throw std::runtime_error("io"); }
};
} // namespace

TEST_F(MultipartTest, FromStreamIoErrorIsAnError) {
    ThrowingBuf buf;
    std::istream in(&buf);
    auto part = FilePart::from_stream(in, "s", "", 100);
    ASSERT_TRUE(part.has_error());
    EXPECT_EQ(part.error().kind, ErrorKind::ConfigError);

    std::istringstream bad("abc");
    bad.setstate(std::ios::badbit);
    EXPECT_TRUE(FilePart::from_stream(bad, "s", "", 100).has_error());
}

TEST_F(MultipartTest, FromStreamRejectsZeroAndMaxLimit) {
    std::istringstream a("abc");
    EXPECT_TRUE(FilePart::from_stream(a, "s", "", std::numeric_limits<std::uint64_t>::max()).has_error());
    std::istringstream b("abc");
    EXPECT_TRUE(FilePart::from_stream(b, "s", "", 0).has_error());
}

TEST_F(MultipartTest, UploadCapAboveTwoGiBIsRejected) {
    EXPECT_CALL(http, send(_)).Times(0);
    auto result = builder().post("https://example.com/up").with_max_upload_bytes(2147483648ull)
        .with_multipart_file("f", FilePart::from_string("x")).execute().get();
    ASSERT_TRUE(std::holds_alternative<Error>(result));
    EXPECT_EQ(std::get<Error>(result).kind, ErrorKind::ConfigError);
}

TEST_F(MultipartTest, EscapeDoublingNamesCountTowardCap) {
    EXPECT_CALL(http, send(_)).Times(0);
    // 100 quote chars escape to 200 bytes in the body; cost counts 2 per name char.
    auto result = builder().post("https://example.com/up").with_max_upload_bytes(200 + 200 + 199)
        .with_multipart_file(std::string(100, '"'), FilePart::from_string("")).execute().get();
    EXPECT_TRUE(std::holds_alternative<Error>(result));
}

TEST_F(MultipartTest, FromPathChecksSizeAndUsesFilename) {
    auto const dir = std::filesystem::temp_directory_path();
    auto const path = dir / "ab_multipart_test_file.json";
    {
        std::ofstream out(path, std::ios::binary);
        out << "0123456789";
    }
    auto ok = FilePart::from_path(path, "application/json", 10);
    ASSERT_TRUE(ok.has_value());
    EXPECT_EQ(ok.value().file_name, "ab_multipart_test_file.json");
    EXPECT_EQ(ok.value().data.size(), 10U);
    auto too_big = FilePart::from_path(path, {}, 9);
    ASSERT_TRUE(too_big.has_error());
    EXPECT_EQ(too_big.error().kind, ErrorKind::ConfigError);
    auto missing = FilePart::from_path(dir / "ab_multipart_missing_file.bin");
    EXPECT_TRUE(missing.has_error());
    std::filesystem::remove(path);
}

TEST_F(MultipartTest, LoggingShowsOnlyAPlaceholder) {
    expect_ok();
    RecordingDebugger dbg;
    static_cast<void>(HttpRequestBuilder(&http, &creds, &dbg)
        .post("https://example.com/up").with_body_logging(true)
        .with_form_param("password", "TEXTMARK")
        .with_multipart_file("f", FilePart::from_string("FILEMARK", "x.txt")).execute().get());
    std::string const text = joined(dbg.traces);
    EXPECT_THAT(text, HasSubstr("body=<multipart/form-data: " + std::to_string(captured.body.size()) + " bytes>"));
    EXPECT_THAT(text, Not(HasSubstr("TEXTMARK")));
    EXPECT_THAT(text, Not(HasSubstr("FILEMARK")));
}
