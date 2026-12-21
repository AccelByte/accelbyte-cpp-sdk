// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <MockHttpClient.h>
#include <accelbyte/SDK/Auth/DefaultCredentialManager.h>
#include <accelbyte/SDK/Cache/InMemoryCache.h>
#include <accelbyte/SDK/Cache/NoOpCache.h>
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>

#include <atomic>
#include <chrono>
#include <thread>

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace testing;

namespace {

auto make_response(int status) -> HttpResult {
    HttpResponse resp{};
    resp.status_code = status;
    return resp;
}

auto make_options() -> SdkOptions {
    SdkOptions options;
    options.http_retry_max           = 2;
    options.http_retry_base_delay_ms = 1;
    options.http_retry_max_delay_ms  = 2;
    return options;
}

} // namespace

TEST(SdkOptionsWiring, HttpRetryMaxRetriesServerErrors) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(make_options())
        .with_http_client(std::move(http_owned))
        .build();

    EXPECT_CALL(*http, send(_)).Times(3).WillRepeatedly(Return(make_response(503)));
    HttpRequest req;
    req.method = "GET";
    req.url    = "https://x.io/basic/v1";
    auto result = sdk->get_http_client()->send(req);
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 503);
}

TEST(SdkOptionsWiring, HttpRetryDoesNotRetryClientErrors) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(make_options())
        .with_http_client(std::move(http_owned))
        .build();

    EXPECT_CALL(*http, send(_)).Times(1).WillOnce(Return(make_response(404)));
    HttpRequest req;
    req.method = "GET";
    EXPECT_EQ(std::get<HttpResponse>(sdk->get_http_client()->send(req)).status_code, 404);
}

TEST(SdkOptionsWiring, HttpRetryMaxZeroDisablesRetry) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    auto options = make_options();
    options.http_retry_max = 0;
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(options)
        .with_http_client(std::move(http_owned))
        .build();

    EXPECT_CALL(*http, send(_)).Times(1).WillOnce(Return(make_response(503)));
    HttpRequest req;
    req.method = "GET";
    EXPECT_EQ(std::get<HttpResponse>(sdk->get_http_client()->send(req)).status_code, 503);
}

TEST(SdkOptionsWiring, DefaultCacheIsNoOpWhenHttpCacheDisabled) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_http_client(std::move(http_owned))
        .build();
    EXPECT_NE(dynamic_cast<NoOpCache*>(sdk->get_cache()), nullptr);
    EXPECT_EQ(dynamic_cast<InMemoryCache*>(sdk->get_cache()), nullptr);
}

TEST(SdkOptionsWiring, InMemoryCacheOnlyWhenHttpEnableCacheSet) {
    auto http_owned = std::make_unique<MockHttpClient>();
    SdkOptions options;
    options.http_enable_cache = true;
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(options)
        .with_http_client(std::move(http_owned))
        .build();
    EXPECT_NE(dynamic_cast<InMemoryCache*>(sdk->get_cache()), nullptr);
    EXPECT_EQ(dynamic_cast<NoOpCache*>(sdk->get_cache()), nullptr);
}

TEST(SdkOptionsWiring, ServiceUrlsRewriteMatchingServicePrefix) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    auto options = make_options();
    options.http_retry_max = 0;
    options.service_urls["iam"] = "https://iam.internal/";
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(options)
        .with_http_client(std::move(http_owned))
        .build();

    std::vector<std::string> urls;
    EXPECT_CALL(*http, send(_)).WillRepeatedly([&](HttpRequest const& req) {
        urls.push_back(req.url);
        return make_response(200);
    });
    HttpRequest req;
    req.method = "GET";
    req.url    = "https://x.io/iam/v3/public/users?limit=1";
    std::ignore = sdk->get_http_client()->send(req);
    req.url = "https://x.io/iamx/v3";           // other service sharing the prefix text
    std::ignore = sdk->get_http_client()->send(req);
    req.url = "https://x.io/basic/v1";          // no override
    std::ignore = sdk->get_http_client()->send(req);

    ASSERT_EQ(urls.size(), 3U);
    EXPECT_EQ(urls[0], "https://iam.internal/v3/public/users?limit=1");
    EXPECT_EQ(urls[1], "https://x.io/iamx/v3");
    EXPECT_EQ(urls[2], "https://x.io/basic/v1");
}

TEST(SdkOptionsWiring, TokenRefreshMaxRetriesStopsBackgroundTimer) {
    SdkOptions options;
    options.token_refresh_threshold     = 0.1;   // lifetime 1s: refresh timer fires at once
    options.token_refresh_max_retries   = 3;
    options.token_refresh_base_delay_ms = 5;
    options.token_refresh_max_delay_ms  = 10;

    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(options)
        .build();
    auto* creds = sdk->get_credentials();

    std::atomic<int> calls{0};
    creds->set_refresh_fn([&](std::string const&, auto, auto on_error) {
        ++calls;
        on_error("fail");
    });
    TokenData token{};
    token.access_token  = "a";
    token.refresh_token = "r";
    token.expires_in    = 1;
    token.issued_at     = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    creds->store_token(token);

    for (int i = 0; i < 100 && calls < 3; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds{20});
    }
    std::this_thread::sleep_for(std::chrono::milliseconds{100});
    EXPECT_EQ(calls.load(), 3);   // stops after token_refresh_max_retries failures
}

TEST(SdkOptionsWiring, HttpRetryDoesNotRetryPost) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(make_options())
        .with_http_client(std::move(http_owned))
        .build();

    EXPECT_CALL(*http, send(_)).Times(1).WillOnce(Return(make_response(503)));
    HttpRequest req;
    req.method = "POST";
    req.url    = "https://x.io/basic/v1";
    EXPECT_EQ(std::get<HttpResponse>(sdk->get_http_client()->send(req)).status_code, 503);
}

TEST(SdkOptionsWiring, HttpRetryPostOptInRetries) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(make_options())
        .with_http_client(std::move(http_owned))
        .build();

    EXPECT_CALL(*http, send(_)).Times(3).WillRepeatedly(Return(make_response(503)));
    HttpRequest req;
    req.method = "POST";
    req.url    = "https://x.io/basic/v1";
    req.retry_non_idempotent = true;
    EXPECT_EQ(std::get<HttpResponse>(sdk->get_http_client()->send(req)).status_code, 503);
}

TEST(SdkOptionsWiring, HttpRetryDoesNotRetry501Or429) {
    for (int status : {501, 429, 505}) {
        auto http_owned = std::make_unique<MockHttpClient>();
        auto* http = http_owned.get();
        auto sdk = AccelByteConfig{}
            .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
            .with_options(make_options())
            .with_http_client(std::move(http_owned))
            .build();
        EXPECT_CALL(*http, send(_)).Times(1).WillOnce(Return(make_response(status)));
        HttpRequest req;
        req.method = "GET";
        req.url    = "https://x.io/basic/v1";
        EXPECT_EQ(std::get<HttpResponse>(sdk->get_http_client()->send(req)).status_code, status);
    }
}

TEST(SdkOptionsWiring, HttpRetryKeepsSameTraceIdAcrossAttempts) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(make_options())
        .with_http_client(std::move(http_owned))
        .build();

    std::vector<std::string> traces;
    EXPECT_CALL(*http, send(_)).Times(3).WillRepeatedly([&](HttpRequest const& r) {
        auto it = r.headers.find("X-Amzn-Trace-Id");
        traces.push_back(it == r.headers.end() ? std::string{} : it->second);
        return make_response(503);
    });
    HttpRequest req;
    req.method = "GET";
    req.url    = "https://x.io/basic/v1";
    std::ignore = sdk->get_http_client()->send(req);

    ASSERT_EQ(traces.size(), 3U);
    EXPECT_FALSE(traces[0].empty());
    EXPECT_EQ(traces[0], traces[1]);
    EXPECT_EQ(traces[1], traces[2]);
}
