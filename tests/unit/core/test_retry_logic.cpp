// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <algorithm>
#include <accelbyte/SDK/Config/SdkOptions.h>
#include <accelbyte/SDK/Retry/ExponentialRetry.h>
#include <accelbyte/SDK/Retry/LinearRetry.h>
#include <accelbyte/SDK/Retry/NoRetry.h>
#include <accelbyte/SDK/Types/HttpRequest.h>
#include <accelbyte/SDK/Types/HttpResponse.h>
#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>

using namespace accelbyte;

static HttpRequest  dummy_req{ "GET", "", {}, "", 0, 0, false, false };
static HttpResponse server_error_500{ 500 };
static auto transport_error(ErrorKind kind) -> Error
{
    Error e{ "transport", 0, "" };
    e.kind = kind;
    return e;
}

static Error network_err = transport_error(ErrorKind::Timeout);

static auto retry_req(char const* method) -> HttpRequest {
    HttpRequest req{};
    req.method = method;
    return req;
}

// --- NoRetry ---

TEST(NoRetry, NeverRetries) {
    NoRetry policy;
    auto d = policy.should_retry(dummy_req, &server_error_500, nullptr, 1);
    EXPECT_FALSE(d.should_retry);
    EXPECT_EQ(d.delay, 0);
}

// --- LinearRetry ---

TEST(LinearRetry, RetriesUpToMaxAttempts) {
    // max_attempts=3 means retry on attempts 1 and 2; stop at attempt >= 3
    LinearRetry policy{3, std::chrono::milliseconds{500}};
    EXPECT_TRUE(policy.should_retry(dummy_req, &server_error_500, nullptr, 1).should_retry);
    EXPECT_TRUE(policy.should_retry(dummy_req, &server_error_500, nullptr, 2).should_retry);
    EXPECT_FALSE(policy.should_retry(dummy_req, &server_error_500, nullptr, 3).should_retry);
}

TEST(LinearRetry, DelayIsConstant) {
    LinearRetry policy{3, std::chrono::milliseconds{500}};
    auto d1 = policy.should_retry(dummy_req, &server_error_500, nullptr, 1);
    auto d2 = policy.should_retry(dummy_req, &server_error_500, nullptr, 2);
    EXPECT_EQ(d1.delay, 500);
    EXPECT_EQ(d2.delay, 500);
}

TEST(LinearRetry, GetServiceUnavailableRetried) {
    LinearRetry policy{};
    HttpResponse r503{ 503 };
    EXPECT_TRUE(policy.should_retry(retry_req("GET"), &r503, nullptr, 1).should_retry);
}

TEST(LinearRetry, Get501NotRetried) {
    LinearRetry policy{};
    HttpResponse r501{ 501 };
    EXPECT_FALSE(policy.should_retry(retry_req("GET"), &r501, nullptr, 1).should_retry);
}

TEST(LinearRetry, Get429NotRetried) {
    LinearRetry policy{};
    HttpResponse r429{ 429 };
    EXPECT_FALSE(policy.should_retry(retry_req("GET"), &r429, nullptr, 1).should_retry);
}

TEST(LinearRetry, TransportErrorGetRetried) {
    LinearRetry policy{};
    EXPECT_TRUE(policy.should_retry(retry_req("GET"), nullptr, &network_err, 1).should_retry);
}

TEST(LinearRetry, ReferenceStatusSetOnly) {
    LinearRetry policy{};
    auto const req = retry_req("GET");
    for (int status : {500, 502, 503, 504}) {
        HttpResponse resp{ status };
        EXPECT_TRUE(policy.should_retry(req, &resp, nullptr, 1).should_retry) << status;
    }
    for (int status : {400, 404, 429, 501, 505}) {
        HttpResponse resp{ status };
        EXPECT_FALSE(policy.should_retry(req, &resp, nullptr, 1).should_retry) << status;
    }
}

TEST(LinearRetry, CapRespectedForSafeMethod) {
    LinearRetry policy{2, std::chrono::milliseconds{10}};
    HttpResponse r503{ 503 };
    auto const req = retry_req("GET");
    EXPECT_TRUE(policy.should_retry(req, &r503, nullptr, 1).should_retry);
    EXPECT_FALSE(policy.should_retry(req, &r503, nullptr, 2).should_retry);
}

// --- ExponentialRetry ---

TEST(ExponentialRetry, RetriesUpToMaxAttempts) {
    // max_attempts=3: retry on attempts 1 and 2; stop at attempt >= 3
    ExponentialRetry::Config cfg;
    cfg.max_attempts  = 3;
    cfg.jitter_factor = 0.0;
    ExponentialRetry policy{cfg};
    EXPECT_TRUE(policy.should_retry(dummy_req, &server_error_500, nullptr, 1).should_retry);
    EXPECT_TRUE(policy.should_retry(dummy_req, &server_error_500, nullptr, 2).should_retry);
    EXPECT_FALSE(policy.should_retry(dummy_req, &server_error_500, nullptr, 3).should_retry);
}

TEST(ExponentialRetry, DelayGrowsWithMultiplier) {
    ExponentialRetry::Config cfg;
    cfg.max_attempts  = 5;
    cfg.base_delay    = std::chrono::milliseconds{100};
    cfg.multiplier    = 2.0;
    cfg.jitter_factor = 0.0;
    ExponentialRetry policy{cfg};

    auto d1 = policy.should_retry(dummy_req, &server_error_500, nullptr, 1);
    auto d2 = policy.should_retry(dummy_req, &server_error_500, nullptr, 2);
    EXPECT_LT(d1.delay, d2.delay);
}

TEST(ExponentialRetry, DelayDoesNotExceedMaxDelay) {
    ExponentialRetry::Config cfg;
    cfg.max_attempts  = 10;
    cfg.base_delay    = std::chrono::milliseconds{1000};
    cfg.max_delay     = std::chrono::milliseconds{3000};
    cfg.multiplier    = 10.0;
    cfg.jitter_factor = 0.0;
    ExponentialRetry policy{cfg};

    for (int i = 1; i <= 10; ++i) {
        auto d = policy.should_retry(dummy_req, &server_error_500, nullptr, i);
        if (d.should_retry) {
            EXPECT_LE(d.delay, 3000);
        }
    }
}

TEST(ExponentialRetry, AlsoRetriesOnNetworkError) {
    ExponentialRetry policy;
    auto d = policy.should_retry(dummy_req, nullptr, &network_err, 1);
    EXPECT_TRUE(d.should_retry);
}

TEST(ExponentialRetry, RetriesSafeMethodsByDefault) {
    ExponentialRetry policy{};
    for (auto const* method : {"GET", "HEAD", "OPTIONS"}) {
        HttpRequest req{};
        req.method = method;
        EXPECT_TRUE(policy.should_retry(req, &server_error_500, nullptr, 1).should_retry) << method;
    }
}

TEST(ExponentialRetry, RetriesOnlyReferenceStatusSet) {
    ExponentialRetry::Config cfg;
    cfg.jitter_factor = 0.0;
    ExponentialRetry policy{cfg};
    auto const req = retry_req("GET");
    for (int status : {500, 502, 503, 504}) {
        HttpResponse resp{ status };
        EXPECT_TRUE(policy.should_retry(req, &resp, nullptr, 1).should_retry) << status;
    }
    for (int status : {200, 301, 400, 401, 404, 408, 429, 501, 505, 507, 511}) {
        HttpResponse resp{ status };
        EXPECT_FALSE(policy.should_retry(req, &resp, nullptr, 1).should_retry) << status;
    }
}

TEST(ExponentialRetry, ErrorStatusSetMatchesResponseStatusSet) {
    ExponentialRetry policy{};
    auto const req = retry_req("GET");
    Error transport = transport_error(ErrorKind::Timeout);
    EXPECT_TRUE(policy.should_retry(req, nullptr, &transport, 1).should_retry);
    for (int status : {502, 503, 504}) {
        Error e{ "x", status, "" };
        EXPECT_TRUE(policy.should_retry(req, nullptr, &e, 1).should_retry) << status;
    }
    for (int status : {429, 501, 505}) {
        Error e{ "x", status, "" };
        EXPECT_FALSE(policy.should_retry(req, nullptr, &e, 1).should_retry) << status;
    }
}

TEST(ExponentialRetry, DelayNeverExceedsCapWithJitter) {
    ExponentialRetry::Config cfg;
    cfg.max_attempts = 20;
    cfg.base_delay   = std::chrono::milliseconds{1000};
    cfg.max_delay    = std::chrono::milliseconds{1000};   // base == cap: jitter would overshoot if applied last
    ExponentialRetry policy{cfg};
    for (int i = 0; i < 2000; ++i) {
        auto d = policy.should_retry(dummy_req, &server_error_500, nullptr, 1 + i % 19);
        ASSERT_TRUE(d.should_retry);
        ASSERT_LE(d.delay, 1000);
        ASSERT_GE(d.delay, 0);
    }
}

TEST(ExponentialRetry, JitterStaysWithinTwentyFivePercent) {
    ExponentialRetry::Config cfg;
    cfg.base_delay = std::chrono::milliseconds{1000};
    ExponentialRetry policy{cfg};
    int lo = 100000, hi = 0;
    for (int i = 0; i < 2000; ++i) {
        auto d = policy.should_retry(dummy_req, &server_error_500, nullptr, 1);
        lo = std::min(lo, d.delay);
        hi = std::max(hi, d.delay);
    }
    EXPECT_GE(lo, 750);
    EXPECT_LE(hi, 1250);
    EXPECT_LT(lo, hi);   // jitter actually applied
}

TEST(ExponentialRetry, DefaultBaseDelayIsOneSecond) {
    EXPECT_EQ(ExponentialRetry::default_config().base_delay.count(), 1000);
    EXPECT_EQ(SdkOptions{}.http_retry_base_delay_ms, 1000);
    ExponentialRetry::Config cfg;
    cfg.jitter_factor = 0.0;
    ExponentialRetry policy{cfg};
    EXPECT_EQ(policy.should_retry(dummy_req, &server_error_500, nullptr, 1).delay, 1000);
    EXPECT_EQ(policy.should_retry(dummy_req, &server_error_500, nullptr, 2).delay, 2000);
}

TEST(ExponentialRetry, DefaultJitterIsQuarter) {
    EXPECT_DOUBLE_EQ(ExponentialRetry::default_config().jitter_factor, 0.25);
}

// --- Transport classification: only Timeout / NetworkUnreachable retry (status 0) ---

TEST(RetryTransportKind, TimeoutAndNetworkUnreachableRetried) {
    ExponentialRetry policy{};
    for (auto kind : {ErrorKind::Timeout, ErrorKind::NetworkUnreachable}) {
        auto e = transport_error(kind);
        EXPECT_TRUE(policy.should_retry(retry_req("GET"), nullptr, &e, 1).should_retry) << static_cast<int>(kind);
        LinearRetry linear{};
        EXPECT_TRUE(linear.should_retry(retry_req("GET"), nullptr, &e, 1).should_retry) << static_cast<int>(kind);
    }
}

TEST(RetryTransportKind, PermanentAndNonTransportKindsNeverRetried) {
    ExponentialRetry exp_policy{};
    LinearRetry lin_policy{};
    for (auto kind : {ErrorKind::ConfigError, ErrorKind::ParseError, ErrorKind::Cancelled,
                      ErrorKind::AuthError, ErrorKind::Unknown, ErrorKind::ClientError}) {
        auto e = transport_error(kind);
        EXPECT_FALSE(exp_policy.should_retry(retry_req("GET"), nullptr, &e, 1).should_retry) << static_cast<int>(kind);
        EXPECT_FALSE(lin_policy.should_retry(retry_req("GET"), nullptr, &e, 1).should_retry) << static_cast<int>(kind);
    }
}

TEST(RetryTransportKind, CurlConfigErrorsNotRetried) {
    // Bad CA bundle / peer verification failure / malformed URL: retrying cannot help.
    ExponentialRetry policy{};
    for (int curl_code : {1, 3, 58, 60, 77, 82, 83}) {
        auto e = make_curl_error(curl_code, "config", "GET", "https://x.io");
        ASSERT_EQ(e.kind, ErrorKind::ConfigError) << curl_code;
        EXPECT_FALSE(policy.should_retry(retry_req("GET"), nullptr, &e, 1).should_retry) << curl_code;
    }
}

TEST(RetryTransportKind, CurlNetworkErrorsRetried) {
    ExponentialRetry policy{};
    auto dns  = make_curl_error(6, "dns", "GET", "https://x.io");       // CURLE_COULDNT_RESOLVE_HOST
    auto conn = make_curl_error(7, "connect", "GET", "https://x.io");   // CURLE_COULDNT_CONNECT
    auto tmo  = make_curl_error(28, "timeout", "GET", "https://x.io");  // CURLE_OPERATION_TIMEDOUT
    EXPECT_TRUE(policy.should_retry(retry_req("GET"), nullptr, &dns, 1).should_retry);
    EXPECT_TRUE(policy.should_retry(retry_req("GET"), nullptr, &conn, 1).should_retry);
    EXPECT_TRUE(policy.should_retry(retry_req("GET"), nullptr, &tmo, 1).should_retry);
}

TEST(RetryTransportKind, CancelledCurlAbortNotRetried) {
    ExponentialRetry policy{};
    auto e = make_curl_error(42, "aborted", "GET", "https://x.io");     // CURLE_ABORTED_BY_CALLBACK
    ASSERT_EQ(e.kind, ErrorKind::Cancelled);
    EXPECT_FALSE(policy.should_retry(retry_req("GET"), nullptr, &e, 1).should_retry);
}

TEST(RetryTransportKind, ParseErrorWithStatusZeroNotRetried) {
    ExponentialRetry policy{};
    auto e = make_parse_error("bad json", 0, "", "GET", "https://x.io");
    EXPECT_FALSE(policy.should_retry(retry_req("GET"), nullptr, &e, 1).should_retry);
}
