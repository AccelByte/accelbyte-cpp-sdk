// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>

#include <accelbyte/SDK/Http/DefaultHttpClient.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <accelbyte/SDK/Types/DefaultErrorContext.h>

// CURLcode values (libcurl ABI-stable; core static_asserts them against curl.h).
namespace {
constexpr int CURLE_UNSUPPORTED_PROTOCOL = 1;
constexpr int CURLE_URL_MALFORMAT = 3;
constexpr int CURLE_COULDNT_RESOLVE_PROXY = 5;
constexpr int CURLE_HTTP2 = 16;
constexpr int CURLE_PARTIAL_FILE = 18;
constexpr int CURLE_SSL_CONNECT_ERROR = 35;
constexpr int CURLE_ABORTED_BY_CALLBACK = 42;
constexpr int CURLE_GOT_NOTHING = 52;
constexpr int CURLE_SEND_ERROR = 55;
constexpr int CURLE_SSL_CERTPROBLEM = 58;
constexpr int CURLE_SSL_CIPHER = 59;
constexpr int CURLE_PEER_FAILED_VERIFICATION = 60;
constexpr int CURLE_SSL_CACERT_BADFILE = 77;
constexpr int CURLE_SSL_SHUTDOWN_FAILED = 80;
constexpr int CURLE_SSL_CRL_BADFILE = 82;
constexpr int CURLE_SSL_ISSUER_ERROR = 83;
constexpr int CURLE_HTTP2_STREAM = 92;
constexpr int CURLE_COULDNT_RESOLVE_HOST = 6;
constexpr int CURLE_COULDNT_CONNECT = 7;
constexpr int CURLE_OUT_OF_MEMORY = 27;
constexpr int CURLE_OPERATION_TIMEDOUT = 28;
constexpr int CURLE_RECV_ERROR = 56;
} // namespace

#include <string>
#include <variant>

using namespace accelbyte;

namespace {

struct Case {
    char const* name;
    char const* method;
    int         status;   // HTTP status, or 0 for a transport case
    int         curl;     // CURLcode for transport cases
    ErrorKind   kind;
    bool        retryable;
};

auto build(Case const& c) -> Error {
    if (c.status > 0) {
        HttpResponse resp;
        resp.status_code = c.status;
        resp.method      = c.method;
        resp.url         = "https://x.test/a";
        return make_http_error(resp);
    }
    return make_curl_error(c.curl, "curl failed", c.method, "https://x.test/a");
}

} // namespace

TEST(ErrorModelConformance, Table) {
    Case const cases[] = {
        {"GET 500",  "GET",  500, 0, ErrorKind::ServerError, true},
        {"GET 502",  "GET",  502, 0, ErrorKind::ServerError, true},
        {"GET 503",  "GET",  503, 0, ErrorKind::ServerError, true},
        {"GET 504",  "GET",  504, 0, ErrorKind::ServerError, true},
        {"GET 501",  "GET",  501, 0, ErrorKind::ServerError, false},
        {"GET 505",  "GET",  505, 0, ErrorKind::ServerError, false},
        {"POST 503", "POST", 503, 0, ErrorKind::ServerError, false},
        {"GET 429",  "GET",  429, 0, ErrorKind::RateLimited, false},
        {"GET 401",  "GET",  401, 0, ErrorKind::AuthError,   false},
        {"GET 403",  "GET",  403, 0, ErrorKind::AuthError,   false},
        {"GET 400",  "GET",  400, 0, ErrorKind::ClientError, false},
        {"GET 404",  "GET",  404, 0, ErrorKind::ClientError, false},
        {"GET 409",  "GET",  409, 0, ErrorKind::ClientError, false},
        {"GET timeout",          "GET",  0, CURLE_OPERATION_TIMEDOUT,   ErrorKind::Timeout,            true},
        {"POST timeout",         "POST", 0, CURLE_OPERATION_TIMEDOUT,   ErrorKind::Timeout,            false},
        {"GET connect failure",  "GET",  0, CURLE_COULDNT_CONNECT,      ErrorKind::NetworkUnreachable, true},
        {"HEAD connect failure", "HEAD", 0, CURLE_COULDNT_CONNECT,      ErrorKind::NetworkUnreachable, true},
        {"GET dns failure",      "GET",  0, CURLE_COULDNT_RESOLVE_HOST, ErrorKind::NetworkUnreachable, true},
        {"GET reset",            "GET",  0, CURLE_RECV_ERROR,           ErrorKind::NetworkUnreachable, true},
        {"POST connect failure", "POST", 0, CURLE_COULDNT_CONNECT,      ErrorKind::NetworkUnreachable, false},
        {"GET invalid url",      "GET",  0, CURLE_URL_MALFORMAT,        ErrorKind::ConfigError,        false},
        {"GET unsupported protocol", "GET", 0, CURLE_UNSUPPORTED_PROTOCOL,     ErrorKind::ConfigError,        false},
        {"GET crl bad file",         "GET", 0, CURLE_SSL_CRL_BADFILE,          ErrorKind::ConfigError,        false},
        {"GET proxy dns",            "GET", 0, CURLE_COULDNT_RESOLVE_PROXY,    ErrorKind::NetworkUnreachable, true},
        {"GET got nothing",          "GET", 0, CURLE_GOT_NOTHING,              ErrorKind::NetworkUnreachable, true},
        {"GET send error",           "GET", 0, CURLE_SEND_ERROR,               ErrorKind::NetworkUnreachable, true},
        {"GET partial file",         "GET", 0, CURLE_PARTIAL_FILE,             ErrorKind::NetworkUnreachable, true},
        {"GET ssl connect",          "GET", 0, CURLE_SSL_CONNECT_ERROR,        ErrorKind::NetworkUnreachable, true},
        {"GET peer verification",    "GET", 0, CURLE_PEER_FAILED_VERIFICATION, ErrorKind::ConfigError,        false},
        {"GET ssl cert problem",     "GET", 0, CURLE_SSL_CERTPROBLEM,          ErrorKind::ConfigError,        false},
        {"GET ssl cipher",           "GET", 0, CURLE_SSL_CIPHER,               ErrorKind::NetworkUnreachable, true},
        {"GET ssl cacert bad file",  "GET", 0, CURLE_SSL_CACERT_BADFILE,       ErrorKind::ConfigError,        false},
        {"GET ssl shutdown failed",  "GET", 0, CURLE_SSL_SHUTDOWN_FAILED,      ErrorKind::NetworkUnreachable, true},
        {"GET ssl issuer error",     "GET", 0, CURLE_SSL_ISSUER_ERROR,         ErrorKind::ConfigError,        false},
        {"GET http2 framing",        "GET", 0, CURLE_HTTP2,                    ErrorKind::NetworkUnreachable, true},
        {"GET http2 stream",         "GET", 0, CURLE_HTTP2_STREAM,             ErrorKind::NetworkUnreachable, true},
        {"POST send error",          "POST", 0, CURLE_SEND_ERROR,              ErrorKind::NetworkUnreachable, false},
        {"GET aborted by callback",  "GET", 0, CURLE_ABORTED_BY_CALLBACK,      ErrorKind::Cancelled,          false},
        {"GET unclassified",    "GET",  0, CURLE_OUT_OF_MEMORY,        ErrorKind::Unknown,            false},
        {"GET 302",              "GET",  302, 0,                        ErrorKind::Unknown,            false},
    };
    for (auto const& c : cases) {
        auto const e = build(c);
        EXPECT_EQ(e.kind, c.kind) << c.name;
        EXPECT_EQ(e.is_retryable(), c.retryable) << c.name;
    }
}

TEST(ErrorModelConformance, ParseErrorOn200IsNotRetryable) {
    auto e = make_parse_error("unexpected token", 200, "<html>", "GET", "https://x.test/a");
    EXPECT_EQ(e.kind, ErrorKind::ParseError);
    EXPECT_EQ(e.status_code, 200);
    EXPECT_FALSE(e.is_retryable());
}

TEST(ErrorModelConformance, UnknownWithoutMethodIsNotRetryable) {
    Error e;
    EXPECT_EQ(e.kind, ErrorKind::Unknown);
    EXPECT_FALSE(e.is_retryable());
    // method unknown -> never retryable, even for 503
    EXPECT_FALSE(make_http_error(503, "").is_retryable());
}

TEST(ErrorModelConformance, OptionsIsSafeMethod) {
    EXPECT_TRUE(make_curl_error(CURLE_OPERATION_TIMEDOUT, "t", "OPTIONS", "u").is_retryable());
    EXPECT_FALSE(make_curl_error(CURLE_OPERATION_TIMEDOUT, "t", "PUT", "u").is_retryable());
    EXPECT_FALSE(make_curl_error(CURLE_OPERATION_TIMEDOUT, "t", "DELETE", "u").is_retryable());
}

TEST(ErrorModelAgsCode, NumericErrorCodeRenderedAsString) {
    auto e = make_http_error(400, R"({"numericErrorCode":20019,"errorMessage":"bad"})");
    EXPECT_EQ(e.ags_code, "20019");
    EXPECT_EQ(e.message, "bad");
}

TEST(ErrorModelAgsCode, ErrorCodeIntegerAndString) {
    EXPECT_EQ(make_http_error(400, R"({"errorCode":10139})").ags_code, "10139");
    EXPECT_EQ(make_http_error(400, R"({"errorCode":"ERR_X","numericErrorCode":5})").ags_code, "ERR_X");
}

TEST(ErrorModelAgsCode, AbsentIsEmpty) {
    EXPECT_EQ(make_http_error(500, "not json").ags_code, "");
    EXPECT_EQ(make_http_error(500, R"({"errorMessage":"m"})").ags_code, "");
    EXPECT_EQ(make_http_error(500, "[1,2]").ags_code, "");
}

TEST(ErrorModelMessage, FallsBackToHttpStatus) {
    EXPECT_EQ(make_http_error(503, "").message, "HTTP 503");
    EXPECT_EQ(make_http_error(404, "{}").message, "HTTP 404");
    EXPECT_EQ(make_http_error(404, R"({"errorMessage":""})").message, "HTTP 404");
    EXPECT_EQ(make_http_error(404, R"({"errorMessage":"nope"})").message, "nope");
}

TEST(ErrorModelStamp, StampsMethodAndUrl) {
    HttpRequest req;
    req.method = "GET";
    req.url    = "https://x.test/p";
    HttpResult r = HttpResponse{};
    stamp_request(r, req);
    EXPECT_EQ(std::get<HttpResponse>(r).method, "GET");
    EXPECT_EQ(std::get<HttpResponse>(r).url, "https://x.test/p");
    HttpResult r2 = Error{};
    stamp_request(r2, req);
    EXPECT_EQ(std::get<Error>(r2).method, "GET");
}

TEST(ErrorModelCurl, InvalidBaseUrlIsConfigError) {
    DefaultHttpClient client;
    HttpRequest req;
    req.method = "GET";
    req.url    = "ht!tp://not a url";
    auto r = client.send(req);
    auto const* e = std::get_if<Error>(&r);
    ASSERT_NE(e, nullptr);
    EXPECT_EQ(e->kind, ErrorKind::ConfigError);
    EXPECT_FALSE(e->is_retryable());
    EXPECT_EQ(e->method, "GET");
}

TEST(ErrorModelCurl, UnreachableHostIsRetryableTransportKind) {
    DefaultHttpClient client;
    HttpRequest req;
    req.method             = "GET";
    req.url                = std::string{"http"} + "://127.0.0.1:1/";
    req.connect_timeout_ms = 2000;
    req.timeout_ms         = 4000;
    auto r = client.send(req);
    auto const* e = std::get_if<Error>(&r);
    ASSERT_NE(e, nullptr);
    // Refused (NetworkUnreachable) or silently dropped (Timeout) depending on the host firewall.
    EXPECT_TRUE(e->kind == ErrorKind::NetworkUnreachable || e->kind == ErrorKind::Timeout);
    EXPECT_TRUE(e->is_retryable());
}

TEST(ErrorModelContext, AgsCodeIsString) {
    DefaultErrorContext ctx;
    ctx.ags_code_val = "20019";
    ErrorContext const& base = ctx;
    EXPECT_EQ(base.ags_code(), "20019");
}
