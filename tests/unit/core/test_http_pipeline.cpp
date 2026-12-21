// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <MockHttpClient.h>
#include <accelbyte/SDK/Auth/DefaultCredentialManager.h>
#include <accelbyte/SDK/Cache/InMemoryCache.h>
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <accelbyte/SDK/Http/HttpPipeline.h>
#include <accelbyte/SDK/HttpUtil/HttpRequestBuilder.h>
#include <accelbyte/SDK/Retry/ExponentialRetry.h>
#include <accelbyte/SDK/Retry/NoRetry.h>
#include <accelbyte/SDK/Version.h>

#include <atomic>
#include <chrono>
#include <regex>
#include <thread>
#include <vector>

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace testing;

namespace {

auto make_response(int status) -> HttpResult {
    HttpResponse resp{};
    resp.status_code = status;
    return resp;
}

auto now_epoch() -> int64_t {
    return std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

auto make_token(std::string const& access) -> TokenData {
    TokenData t{};
    t.access_token  = access;
    t.refresh_token = "refresh-" + access;
    t.expires_in    = 3600;
    t.issued_at     = now_epoch();
    return t;
}

auto header(HttpRequest const& req, std::string const& name) -> std::string {
    auto it = req.headers.find(name);
    return it == req.headers.end() ? std::string{} : it->second;
}

struct Pipeline {
    MockHttpClient* http{nullptr};
    HttpPipeline*   pipeline{nullptr};
    std::unique_ptr<HttpPipeline> owned{};
};

} // namespace

TEST(HttpPipelineHelpers, UserAgentFormat) {
    EXPECT_EQ(make_user_agent("1.2.3"), "accelbyte-cpp-sdk/1.2.3");
    EXPECT_EQ(make_user_agent(""), "accelbyte-cpp-sdk/" + sdk_version());
}

TEST(HttpPipelineHelpers, UuidAndTraceIdShape) {
    EXPECT_TRUE(std::regex_match(generate_uuid(),
        std::regex{"[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}"}));
    EXPECT_TRUE(std::regex_match(generate_trace_id("1"),
        std::regex{"Root=1-[0-9a-f]{8}-[0-9a-f]{24}"}));
    EXPECT_NE(generate_uuid(), generate_uuid());
}

TEST(HttpPipeline, MiddlewareRunsInOrderAndReachesTransport) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};

    struct Tag : HttpMiddleware {
        std::string tag;
        explicit Tag(std::string t) : tag{std::move(t)} {}
        auto handle(HttpRequest& req, Next const& next) -> HttpResult override {
            req.headers["Order"] += tag;
            return next(req);
        }
    };
    pipeline.append(std::make_shared<Tag>("b"));
    pipeline.prepend(std::make_shared<Tag>("a"));

    EXPECT_CALL(*http, send(_)).WillOnce([](HttpRequest const& req) {
        EXPECT_EQ(req.headers.at("Order"), "ab");
        return make_response(200);
    });
    HttpRequest req;
    req.method = "GET";
    EXPECT_TRUE(std::holds_alternative<HttpResponse>(pipeline.send(req)));
}

TEST(HttpPipeline, MandatoryHeadersInjectedAndCallerWins) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    MandatoryHeaderOptions opts;
    opts.user_agent = "AccelByteSDK/9.9.9 (Game)";
    opts.flight_id  = "flight-1";
    pipeline.append(std::make_shared<MandatoryHeadersMiddleware>(opts));

    HttpRequest seen;
    EXPECT_CALL(*http, send(_)).WillRepeatedly([&](HttpRequest const& req) {
        seen = req;
        return make_response(200);
    });

    HttpRequest req;
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(pipeline.send(req)));
    EXPECT_EQ(header(seen, "User-Agent"), "AccelByteSDK/9.9.9 (Game)");
    EXPECT_EQ(header(seen, "x-flight-id"), "flight-1");
    EXPECT_TRUE(std::regex_match(header(seen, "X-Amzn-Trace-Id"), std::regex{"Root=1-[0-9a-f]{8}-[0-9a-f]{24}"}));

    HttpRequest custom;
    custom.headers["user-agent"] = "mine";
    custom.headers["X-Flight-Id"] = "mine-flight";
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(pipeline.send(custom)));
    EXPECT_EQ(header(seen, "user-agent"), "mine");
    EXPECT_EQ(seen.headers.count("User-Agent"), 0U);
    EXPECT_EQ(header(seen, "X-Flight-Id"), "mine-flight");
    EXPECT_EQ(seen.headers.count("x-flight-id"), 0U);
}

TEST(HttpPipeline, HooksMutateTheFinalRequestAndReplaceTheResult) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    auto hooks = std::make_shared<HooksMiddleware>();
    std::vector<std::string> order;
    hooks->add_pre_send([&](HttpRequest& req) { order.push_back("pre1"); req.headers["X-Hook"] = "1"; });
    hooks->add_pre_send([&](HttpRequest&) -> void { throw std::runtime_error("faulty hook"); });
    hooks->add_pre_send([&](HttpRequest& req) { order.push_back("pre2"); req.headers["X-Hook"] += "2"; });
    hooks->add_post_send([&](HttpRequest const& req, HttpResult& result) {
        order.push_back("post");
        EXPECT_EQ(req.headers.at("X-Hook"), "12");
        std::get<HttpResponse>(result).status_code = 201;
    });
    pipeline.append(hooks);

    HttpRequest seen;
    EXPECT_CALL(*http, send(_)).WillOnce([&](HttpRequest const& req) {
        seen = req;
        return make_response(200);
    });
    HttpRequest req;
    auto result = pipeline.send(req);

    EXPECT_EQ(header(seen, "X-Hook"), "12");
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 201);
    EXPECT_EQ(order, (std::vector<std::string>{"pre1", "pre2", "post"}));
}

TEST(HttpPipeline, ConfigHooksRunOnInstanceRequests) {
    int pre = 0;
    int post = 0;
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_pre_send_hook([&](HttpRequest&) { ++pre; })
        .with_post_send_hook([&](HttpRequest const&, HttpResult&) { ++post; })
        .build();
    auto* pipeline = sdk->get_http_pipeline();
    ASSERT_NE(pipeline, nullptr);
    EXPECT_NE(pipeline->find<HooksMiddleware>(), nullptr);

    int added = 0;
    sdk->add_pre_send_hook([&](HttpRequest&) { ++added; });
    // The default transport would hit the network; the node itself is what is under test here.
    auto node = pipeline->find<HooksMiddleware>();
    HttpRequest req;
    auto result = node->handle(req, [](HttpRequest&) -> HttpResult { return HttpResponse{}; });
    EXPECT_EQ(pre, 1);
    EXPECT_EQ(post, 1);
    EXPECT_EQ(added, 1);
}

TEST(HttpPipeline, TraceIdCanBeDisabled) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    MandatoryHeaderOptions opts;
    opts.trace_enabled = false;
    pipeline.append(std::make_shared<MandatoryHeadersMiddleware>(opts));
    EXPECT_CALL(*http, send(_)).WillOnce([](HttpRequest const& req) {
        EXPECT_EQ(req.headers.count("X-Amzn-Trace-Id"), 0U);
        return make_response(200);
    });
    HttpRequest req;
    static_cast<void>(pipeline.send(req));
}

TEST(HttpPipeline, TimeoutDefaultsAppliedPerRequestOverrideWins) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    pipeline.append(std::make_shared<TimeoutMiddleware>(60000, 10000));

    std::vector<HttpRequest> seen;
    EXPECT_CALL(*http, send(_)).WillRepeatedly([&](HttpRequest const& req) {
        seen.push_back(req);
        return make_response(200);
    });
    HttpRequest a;
    HttpRequest b;
    b.timeout_ms = 1500;
    static_cast<void>(pipeline.send(a));
    static_cast<void>(pipeline.send(b));
    ASSERT_EQ(seen.size(), 2U);
    EXPECT_EQ(seen[0].timeout_ms, 60000);
    EXPECT_EQ(seen[0].connect_timeout_ms, 10000);
    EXPECT_EQ(seen[1].timeout_ms, 1500);
    EXPECT_EQ(seen[1].connect_timeout_ms, 10000);
}

TEST(HttpRequestBuilder, WithTimeoutSetsRequestFields) {
    MockHttpClient http;
    HttpRequest seen;
    EXPECT_CALL(http, send(_)).WillOnce([&](HttpRequest const& req) {
        seen = req;
        return make_response(200);
    });
    auto result = HttpRequestBuilder(&http, nullptr)
        .get("https://example.com/x")
        .with_timeout(std::chrono::milliseconds{2500})
        .with_connect_timeout(std::chrono::milliseconds{700})
        .execute()
        .get();
    EXPECT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_EQ(seen.timeout_ms, 2500);
    EXPECT_EQ(seen.connect_timeout_ms, 700);
}

// ---------------------------------------------------------------------------
// 401 pause / queue / resume
// ---------------------------------------------------------------------------

namespace {

// Transport that answers 401 for the stale token and 200 for the fresh one.
struct TokenAwareHttp : MockHttpClient {
    TokenAwareHttp() {
        ON_CALL(*this, send(_)).WillByDefault([this](HttpRequest const& req) -> HttpResult {
            ++calls;
            auto auth = req.headers.count("Authorization") ? req.headers.at("Authorization") : "";
            return make_response(auth == "Bearer fresh" ? 200 : 401);
        });
    }
    std::atomic<int> calls{0};
};

} // namespace

TEST(BearerRefresh, ReplaysOnceWithRefreshedToken) {
    DefaultCredentialManager creds;
    creds.store_token(make_token("stale"));
    std::atomic<int> refreshes{0};
    creds.set_refresh_fn([&](std::string const&, std::function<void(TokenData const&)> ok,
                             std::function<void(std::string const&)>) {
        ++refreshes;
        ok(make_token("fresh"));
    });

    auto http_owned = std::make_unique<TokenAwareHttp>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    pipeline.append(std::make_shared<BearerRefreshMiddleware>(&creds));

    HttpRequest req;
    req.headers["Authorization"] = "Bearer stale";
    req.is_bearer_managed = true;
    auto result = pipeline.send(req);
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 200);
    EXPECT_EQ(refreshes.load(), 1);
    EXPECT_EQ(http->calls.load(), 2);
    EXPECT_EQ(creds.get_valid_token(), "fresh");
}

TEST(BearerRefresh, ConcurrentRejectionsShareOneRefresh) {
    DefaultCredentialManager creds;
    creds.store_token(make_token("stale"));
    std::atomic<int> refreshes{0};
    creds.set_refresh_fn([&](std::string const&, std::function<void(TokenData const&)> ok,
                             std::function<void(std::string const&)>) {
        ++refreshes;
        std::this_thread::sleep_for(std::chrono::milliseconds{150});
        ok(make_token("fresh"));
    });

    auto http_owned = std::make_unique<TokenAwareHttp>();
    HttpPipeline pipeline{std::move(http_owned)};
    pipeline.append(std::make_shared<BearerRefreshMiddleware>(&creds));

    constexpr int k_threads{6};
    std::atomic<int> ok_count{0};
    std::vector<std::thread> threads;
    for (int i = 0; i < k_threads; ++i) {
        threads.emplace_back([&] {
            HttpRequest req;
            req.headers["Authorization"] = "Bearer stale";
            req.is_bearer_managed = true;
    req.is_bearer_managed = true;
            auto result = pipeline.send(req);
            if (auto* resp = std::get_if<HttpResponse>(&result); resp && resp->status_code == 200) {
                ++ok_count;
            }
        });
    }
    for (auto& t : threads) {
        t.join();
    }
    EXPECT_EQ(ok_count.load(), k_threads);
    EXPECT_EQ(refreshes.load(), 1);
}

TEST(BearerRefresh, FailedRefreshReturnsOriginal401) {
    DefaultCredentialManager creds;
    creds.store_token(make_token("stale"));
    creds.set_refresh_fn([](std::string const&, std::function<void(TokenData const&)>,
                            std::function<void(std::string const&)> fail) { fail("nope"); });

    auto http_owned = std::make_unique<TokenAwareHttp>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    pipeline.append(std::make_shared<BearerRefreshMiddleware>(&creds));

    HttpRequest req;
    req.headers["Authorization"] = "Bearer stale";
    req.is_bearer_managed = true;
    auto result = pipeline.send(req);
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 401);
    EXPECT_EQ(http->calls.load(), 1);
}

TEST(BearerRefresh, NonBearerRequestsAreNotReplayed) {
    DefaultCredentialManager creds;
    creds.store_token(make_token("stale"));
    std::atomic<int> refreshes{0};
    creds.set_refresh_fn([&](std::string const&, std::function<void(TokenData const&)> ok,
                             std::function<void(std::string const&)>) {
        ++refreshes;
        ok(make_token("fresh"));
    });
    auto http_owned = std::make_unique<TokenAwareHttp>();
    HttpPipeline pipeline{std::move(http_owned)};
    pipeline.append(std::make_shared<BearerRefreshMiddleware>(&creds));

    HttpRequest req;
    req.headers["Authorization"] = "Basic abc";
    auto result = pipeline.send(req);
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 401);
    EXPECT_EQ(refreshes.load(), 0);
}

TEST(BearerRefresh, HandSetBearerIsNeverRefreshedOrReplaced) {
    // e.g. a login queue ticket id sent as `Authorization: Bearer <TicketId>`.
    DefaultCredentialManager creds;
    creds.store_token(make_token("user-token"));
    std::atomic<int> refreshes{0};
    creds.set_refresh_fn([&](std::string const&, std::function<void(TokenData const&)> ok,
                             std::function<void(std::string const&)>) {
        ++refreshes;
        ok(make_token("fresh"));
    });
    auto http_owned = std::make_unique<TokenAwareHttp>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    pipeline.append(std::make_shared<BearerRefreshMiddleware>(&creds));

    HttpRequest req;
    req.headers["Authorization"] = "Bearer ticket-123";   // not marked managed
    auto result = pipeline.send(req);
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 401);
    EXPECT_EQ(refreshes.load(), 0);
    EXPECT_EQ(http->calls.load(), 1);
}

TEST(BearerRefresh, BuilderMarksCredentialTokenAsManaged) {
    MockHttpClient http;
    HttpRequest seen;
    EXPECT_CALL(http, send(_)).WillOnce([&](HttpRequest const& req) {
        seen = req;
        return make_response(200);
    });
    DefaultCredentialManager creds;
    creds.store_token(make_token("tok"));
    auto result = HttpRequestBuilder(&http, &creds).get("https://x.io/a").with_bearer_token().execute().get();
    EXPECT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_TRUE(seen.is_bearer_managed);
    EXPECT_EQ(header(seen, "Authorization"), "Bearer tok");

    HttpRequest hand;
    EXPECT_CALL(http, send(_)).WillOnce([&](HttpRequest const& req) {
        hand = req;
        return make_response(200);
    });
    auto result2 = HttpRequestBuilder(&http, &creds).get("https://x.io/b")
        .with_header("Authorization", "Bearer ticket-9").execute().get();
    EXPECT_TRUE(std::holds_alternative<HttpResponse>(result2));
    EXPECT_FALSE(hand.is_bearer_managed);
}

// ---------------------------------------------------------------------------
// AccelByteConfig::build() wiring
// ---------------------------------------------------------------------------

TEST(AccelByteConfigPipeline, BuildWrapsTransportAndInjectsHeaders) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpRequest seen;
    EXPECT_CALL(*http, send(_)).WillOnce([&](HttpRequest const& req) {
        seen = req;
        return make_response(200);
    });

    auto sdk = AccelByteConfig{}
        .with_base_url("https://test.accelbyte.io")
        .with_client_id("id")
        .with_client_secret("secret")
        .with_app_name("MyGame")
        .with_flight_id("flight-xyz")
        .with_http_client(std::move(http_owned))
        .build();

    ASSERT_NE(sdk->get_http_pipeline(), nullptr);
    EXPECT_EQ(sdk->get_flight_id(), "flight-xyz");
    auto result = HttpRequestBuilder(sdk->get_http_client(), sdk->get_credentials())
        .get("https://test.accelbyte.io/x")
        .execute()
        .get();
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_EQ(header(seen, "User-Agent"), "accelbyte-cpp-sdk/" + sdk_version());
    EXPECT_EQ(header(seen, "x-flight-id"), "flight-xyz");
    EXPECT_EQ(seen.timeout_ms, 60000);
    EXPECT_EQ(seen.connect_timeout_ms, 10000);
    EXPECT_FALSE(header(seen, "X-Amzn-Trace-Id").empty());
}

TEST(AccelByteConfigPipeline, FlightIdGeneratedAndUpdatable) {
    auto sdk = AccelByteConfig{}
        .with_base_url("https://test.accelbyte.io")
        .with_client_id("id")
        .with_client_secret("secret")
        .build();
    auto original = sdk->get_flight_id();
    EXPECT_TRUE(std::regex_match(original, std::regex{"[0-9a-f-]{36}"}));
    sdk->set_flight_id("changed");
    EXPECT_EQ(sdk->get_flight_id(), "changed");
}

TEST(AccelByteConfigPipeline, SetFlightIdChangesHeaderOnNextRequest) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    std::vector<HttpRequest> seen;
    EXPECT_CALL(*http, send(_)).Times(2).WillRepeatedly([&](HttpRequest const& req) {
        seen.push_back(req);
        return make_response(200);
    });

    auto sdk = AccelByteConfig{}
        .with_base_url("https://test.accelbyte.io")
        .with_client_id("id")
        .with_client_secret("secret")
        .with_flight_id("flight-before")
        .with_http_client(std::move(http_owned))
        .build();

    auto send_get = [&]() {
        return HttpRequestBuilder(sdk->get_http_client(), sdk->get_credentials())
            .get("https://test.accelbyte.io/x")
            .execute()
            .get();
    };
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(send_get()));
    sdk->set_flight_id("flight-after");
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(send_get()));

    ASSERT_EQ(seen.size(), 2U);
    EXPECT_EQ(header(seen[0], "x-flight-id"), "flight-before");
    EXPECT_EQ(header(seen[1], "x-flight-id"), "flight-after");
}

TEST(MandatoryHeadersNamespace, InjectsConfiguredNamespace) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    MandatoryHeaderOptions opts;
    opts.namespace_header = "game-ns";
    pipeline.append(std::make_shared<MandatoryHeadersMiddleware>(opts));

    HttpRequest seen;
    EXPECT_CALL(*http, send(_)).WillRepeatedly([&](HttpRequest const& req) {
        seen = req;
        return make_response(200);
    });

    HttpRequest req;
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(pipeline.send(req)));
    EXPECT_EQ(header(seen, "Namespace"), "game-ns");
}

TEST(MandatoryHeadersNamespace, CallerSetHeaderWinsCaseInsensitive) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    MandatoryHeaderOptions opts;
    opts.namespace_header = "game-ns";
    pipeline.append(std::make_shared<MandatoryHeadersMiddleware>(opts));

    HttpRequest seen;
    EXPECT_CALL(*http, send(_)).WillRepeatedly([&](HttpRequest const& req) {
        seen = req;
        return make_response(200);
    });

    HttpRequest custom;
    custom.headers["namespace"] = "mine-ns";
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(pipeline.send(custom)));
    EXPECT_EQ(header(seen, "namespace"), "mine-ns");
    EXPECT_EQ(seen.headers.count("Namespace"), 0U);
}

TEST(MandatoryHeadersNamespace, EmptyNamespaceInjectsNoHeader) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    pipeline.append(std::make_shared<MandatoryHeadersMiddleware>(MandatoryHeaderOptions{}));

    HttpRequest seen;
    EXPECT_CALL(*http, send(_)).WillRepeatedly([&](HttpRequest const& req) {
        seen = req;
        return make_response(200);
    });

    HttpRequest req;
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(pipeline.send(req)));
    EXPECT_EQ(seen.headers.count("Namespace"), 0U);
}

TEST(AccelByteConfigPipeline, NamespaceHeaderStartsConfiguredAndFollowsStoredToken) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    std::vector<HttpRequest> seen;
    EXPECT_CALL(*http, send(_)).Times(3).WillRepeatedly([&](HttpRequest const& req) {
        seen.push_back(req);
        return make_response(200);
    });

    auto sdk = AccelByteConfig{}
        .with_base_url("https://test.accelbyte.io")
        .with_client_id("id")
        .with_client_secret("secret")
        .with_namespace("game-ns")
        .with_http_client(std::move(http_owned))
        .build();

    auto send_get = [&]() {
        return HttpRequestBuilder(sdk->get_http_client(), sdk->get_credentials())
            .get("https://test.accelbyte.io/x")
            .execute()
            .get();
    };
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(send_get()));

    auto token       = make_token("tok");
    token.namespace_ = "other-ns";
    sdk->get_credentials()->store_token(token);
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(send_get()));

    // A token without a namespace leaves the value alone.
    auto bare = make_token("tok2");
    sdk->get_credentials()->store_token(bare);
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(send_get()));

    ASSERT_EQ(seen.size(), 3U);
    EXPECT_EQ(header(seen[0], "Namespace"), "game-ns");
    EXPECT_EQ(header(seen[1], "Namespace"), "other-ns");
    EXPECT_EQ(header(seen[2], "Namespace"), "other-ns");
    EXPECT_EQ(sdk->get_namespace_header(), "other-ns");
}

namespace {

auto cacheable_response(std::string const& body, std::string const& cache_control) -> HttpResult {
    HttpResponse resp{};
    resp.status_code = 200;
    resp.body        = body;
    if (!cache_control.empty()) {
        resp.headers["Cache-Control"] = cache_control;
    }
    return resp;
}

auto get_with_token(HttpPipeline& pipeline, std::string const& token) -> HttpResult {
    HttpRequest req;
    req.method                = "GET";
    req.url                   = "https://x.io/profile";
    req.headers["Authorization"] = "Bearer " + token;
    return pipeline.send(req);
}

} // namespace

TEST(CacheMiddleware, ServesAMaxAgeResponseFromTheCacheAndKeysItByCaller) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    InMemoryCache cache{};
    pipeline.append(std::make_shared<CacheMiddleware>(&cache));

    // user-a: first call reaches the transport, the second is a hit. user-b misses and reaches it.
    EXPECT_CALL(*http, send(_)).Times(2).WillRepeatedly([](HttpRequest const&) {
        return cacheable_response("body", "public, max-age=60");
    });
    EXPECT_TRUE(std::holds_alternative<HttpResponse>(get_with_token(pipeline, "a")));
    auto hit = get_with_token(pipeline, "a");
    ASSERT_TRUE(std::holds_alternative<HttpResponse>(hit));
    EXPECT_EQ(std::get<HttpResponse>(hit).body, "body");
    EXPECT_TRUE(std::holds_alternative<HttpResponse>(get_with_token(pipeline, "b")));
}

TEST(CacheMiddleware, DoesNotCacheNoStoreMissingHeaderOrNonGet) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    InMemoryCache cache{};
    pipeline.append(std::make_shared<CacheMiddleware>(&cache));

    EXPECT_CALL(*http, send(_)).Times(5)
        .WillOnce([](HttpRequest const&) { return cacheable_response("x", "no-store, max-age=60"); })
        .WillOnce([](HttpRequest const&) { return cacheable_response("x", "no-store, max-age=60"); })
        .WillOnce([](HttpRequest const&) { return cacheable_response("x", ""); })
        .WillOnce([](HttpRequest const&) { return cacheable_response("x", ""); })
        .WillOnce([](HttpRequest const&) { return cacheable_response("x", "max-age=60"); });
    (void)get_with_token(pipeline, "a");
    (void)get_with_token(pipeline, "a");
    (void)get_with_token(pipeline, "a");
    (void)get_with_token(pipeline, "a");
    HttpRequest post;
    post.method = "POST";
    post.url    = "https://x.io/profile";
    (void)pipeline.send(post);
    EXPECT_EQ(cache.size(), 0u);
}

TEST(CacheMiddleware, ImmutableIsCachedAndEntriesAreBounded) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    InMemoryCache cache{{}, 2};
    pipeline.append(std::make_shared<CacheMiddleware>(&cache));

    EXPECT_CALL(*http, send(_)).Times(3).WillRepeatedly([](HttpRequest const&) {
        return cacheable_response("x", "immutable");
    });
    for (auto const* token : {"a", "b", "c"}) {
        (void)get_with_token(pipeline, token);
    }
    EXPECT_EQ(cache.size(), 2u);  // least recently used entry evicted
}

TEST(CacheMiddleware, ARequestThatBypassesTheCacheNeitherReadsNorFillsIt) {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    HttpPipeline pipeline{std::move(http_owned)};
    InMemoryCache cache{};
    pipeline.append(std::make_shared<CacheMiddleware>(&cache));

    // A normal GET fills the cache; the bypassing GETs still reach the transport and store nothing new.
    EXPECT_CALL(*http, send(_)).Times(3).WillRepeatedly([](HttpRequest const&) {
        return cacheable_response("fresh", "max-age=60");
    });
    (void)get_with_token(pipeline, "a");
    EXPECT_EQ(cache.size(), 1u);
    for (int i = 0; i < 2; ++i) {
        HttpRequest req;
        req.method                   = "GET";
        req.url                      = "https://x.io/profile";
        req.headers["Authorization"] = "Bearer a";
        req.bypass_cache             = true;
        auto result = pipeline.send(req);
        ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
        EXPECT_EQ(std::get<HttpResponse>(result).body, "fresh");
    }
}

// ---------------------------------------------------------------------------
// Per-request retry replaces the pipeline default (Swappable-Interfaces section 5)
// ---------------------------------------------------------------------------

namespace {

// Retry policy that does not wait, so attempt counts are exact and the tests stay fast.
auto no_wait_exponential(int max_attempts) -> std::unique_ptr<IHttpRetry> {
    ExponentialRetry::Config cfg{};
    cfg.max_attempts  = max_attempts;
    cfg.base_delay    = std::chrono::milliseconds{0};
    cfg.max_delay     = std::chrono::milliseconds{0};
    cfg.jitter_factor = 0.0;
    return std::make_unique<ExponentialRetry>(cfg);
}

// Pipeline shaped like AccelByteConfig's default: RetryMiddleware with 4 attempts (first try + 3 retries).
struct DefaultRetryPipeline {
    MockHttpClient*               http{nullptr};
    std::unique_ptr<HttpPipeline> pipeline{};

    DefaultRetryPipeline() {
        auto owned = std::make_unique<MockHttpClient>();
        http       = owned.get();
        pipeline   = std::make_unique<HttpPipeline>(std::move(owned));
        pipeline->append(std::make_shared<RetryMiddleware>(no_wait_exponential(4)));
    }
};

} // namespace

TEST(HttpRequestBuilderRetry, DefaultPipelineRetriesPersistent503FourTimes) {
    DefaultRetryPipeline env;
    EXPECT_CALL(*env.http, send(_)).Times(4).WillRepeatedly(Return(make_response(503)));

    auto result = HttpRequestBuilder(env.pipeline.get(), nullptr)
        .get("https://example.com/v1/x")
        .execute()
        .get();

    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 503);
}

TEST(HttpRequestBuilderRetry, PerRequestPolicyReplacesDefaultAttempts) {
    DefaultRetryPipeline env;
    auto policy = no_wait_exponential(2);
    // Exactly the per-request policy's 2 attempts, not 2 x the pipeline default (8).
    EXPECT_CALL(*env.http, send(_)).Times(2).WillRepeatedly(Return(make_response(503)));

    auto result = HttpRequestBuilder(env.pipeline.get(), nullptr)
        .get("https://example.com/v1/x")
        .with_retry(policy.get())
        .execute()
        .get();

    ASSERT_TRUE(std::holds_alternative<HttpResponse>(result));
    EXPECT_EQ(std::get<HttpResponse>(result).status_code, 503);
}

TEST(HttpRequestBuilderRetry, NoRetryPolicyDisablesDefaultRetry) {
    DefaultRetryPipeline env;
    NoRetry none;
    EXPECT_CALL(*env.http, send(_)).Times(1).WillRepeatedly(Return(make_response(503)));

    static_cast<void>(HttpRequestBuilder(env.pipeline.get(), nullptr)
        .get("https://example.com/v1/x")
        .with_retry(&none)
        .execute()
        .get());
}

TEST(HttpRequestBuilderRetry, PostWithoutOptInSendsOnceWithDefaultPipeline) {
    DefaultRetryPipeline env;
    EXPECT_CALL(*env.http, send(_)).Times(1).WillRepeatedly(Return(make_response(503)));

    static_cast<void>(HttpRequestBuilder(env.pipeline.get(), nullptr)
        .post("https://example.com/v1/x")
        .execute()
        .get());
}

TEST(HttpRequestBuilderRetry, PostWithoutOptInSendsOnceWithPerRequestPolicy) {
    DefaultRetryPipeline env;
    auto policy = no_wait_exponential(2);
    EXPECT_CALL(*env.http, send(_)).Times(1).WillRepeatedly(Return(make_response(503)));

    static_cast<void>(HttpRequestBuilder(env.pipeline.get(), nullptr)
        .post("https://example.com/v1/x")
        .with_retry(policy.get())
        .execute()
        .get());
}

TEST(HttpRequestBuilderRetry, PostOptInWithoutPolicyUsesDefaultRetry) {
    DefaultRetryPipeline env;
    // No per-request policy: the pipeline default still applies (4 attempts), as before.
    EXPECT_CALL(*env.http, send(_)).Times(4).WillRepeatedly(Return(make_response(503)));

    static_cast<void>(HttpRequestBuilder(env.pipeline.get(), nullptr)
        .post("https://example.com/v1/x")
        .with_retry_non_idempotent()
        .execute()
        .get());
}

TEST(HttpRequestBuilderRetry, PostOptInWithPerRequestPolicyUsesThatPolicy) {
    DefaultRetryPipeline env;
    auto policy = no_wait_exponential(2);
    EXPECT_CALL(*env.http, send(_)).Times(2).WillRepeatedly(Return(make_response(503)));

    static_cast<void>(HttpRequestBuilder(env.pipeline.get(), nullptr)
        .post("https://example.com/v1/x")
        .with_retry_non_idempotent()
        .with_retry(policy.get())
        .execute()
        .get());
}

// ---------------------------------------------------------------------------
// Retry policy injected at construction (AccelByteConfig::with_http_retry)
// ---------------------------------------------------------------------------

namespace {

// Retries `max_retries` times without waiting; counts how often it was asked.
class CountingRetry final : public IHttpRetry {
public:
    explicit CountingRetry(int max_retries, std::shared_ptr<std::atomic<int>> calls)
        : max_retries_{max_retries}, calls_{std::move(calls)} {}

    [[nodiscard]] auto should_retry(
        HttpRequest const&, HttpResponse const*, Error const*, int attempt) const -> RetryDecision override {
        ++(*calls_);
        return RetryDecision{attempt <= max_retries_, 0};
    }

private:
    int                                max_retries_;
    std::shared_ptr<std::atomic<int>>  calls_;
};

// Builds an instance over a mock transport that answers 503 forever; returns the instance and the mock.
auto sdk_with_503(AccelByteConfig config, MockHttpClient** http_out) -> std::unique_ptr<AccelByteInstance> {
    auto owned = std::make_unique<MockHttpClient>();
    *http_out  = owned.get();
    return std::move(config)
        .with_base_url("https://test.accelbyte.io")
        .with_client_id("id")
        .with_client_secret("secret")
        .with_http_client(std::move(owned))
        .build();
}

auto get_x(AccelByteInstance& sdk) -> HttpResult {
    return HttpRequestBuilder(sdk.get_http_client(), sdk.get_credentials())
        .get("https://test.accelbyte.io/x")
        .execute()
        .get();
}

} // namespace

TEST(AccelByteConfigRetry, WithHttpRetryReplacesTheDefaultPolicy) {
    MockHttpClient* http  = nullptr;
    auto            calls = std::make_shared<std::atomic<int>>(0);
    auto            sdk   = sdk_with_503(
        std::move(AccelByteConfig{}.with_http_retry(std::make_unique<CountingRetry>(1, calls))), &http);
    EXPECT_CALL(*http, send(_)).Times(2).WillRepeatedly(Return(make_response(503)));  // first try + 1 retry, not 3
    (void)get_x(*sdk);
    EXPECT_EQ(calls->load(), 2);
}

TEST(AccelByteConfigRetry, NoRetryDisablesRetry) {
    MockHttpClient* http = nullptr;
    auto            sdk  = sdk_with_503(std::move(AccelByteConfig{}.with_http_retry(std::make_unique<NoRetry>())), &http);
    EXPECT_CALL(*http, send(_)).Times(1).WillRepeatedly(Return(make_response(503)));
    (void)get_x(*sdk);
}

TEST(AccelByteConfigRetry, WithHttpRetryWinsOverHttpRetryMaxZero) {
    MockHttpClient* http  = nullptr;
    auto            calls = std::make_shared<std::atomic<int>>(0);
    SdkOptions      options;
    options.http_retry_max = 0;
    auto sdk = sdk_with_503(
        std::move(AccelByteConfig{}.with_options(options).with_http_retry(std::make_unique<CountingRetry>(2, calls))),
        &http);
    EXPECT_CALL(*http, send(_)).Times(3).WillRepeatedly(Return(make_response(503)));
    (void)get_x(*sdk);
}

TEST(AccelByteConfigRetry, NullPolicyKeepsTheSettingsDefault) {
    MockHttpClient* http = nullptr;
    SdkOptions      options;
    options.http_retry_base_delay_ms = 1;
    options.http_retry_max_delay_ms  = 1;
    options.http_retry_jitter_factor = 0.0;
    auto sdk = sdk_with_503(std::move(AccelByteConfig{}.with_options(options).with_http_retry(nullptr)), &http);
    EXPECT_CALL(*http, send(_)).Times(4).WillRepeatedly(Return(make_response(503)));  // first try + default 3
    (void)get_x(*sdk);
}

// ---------------------------------------------------------------------------
// Write gate: the retry loop, not the policy, decides it
// ---------------------------------------------------------------------------

namespace {

// Says "retry" for everything, three times, with no knowledge of methods.
class AlwaysRetry final : public IHttpRetry {
public:
    explicit AlwaysRetry(std::shared_ptr<std::atomic<int>> calls) : calls_{std::move(calls)} {}

    [[nodiscard]] auto should_retry(
        HttpRequest const&, HttpResponse const*, Error const*, int attempt) const -> RetryDecision override {
        ++(*calls_);
        return RetryDecision{attempt <= 3, 0};
    }

private:
    std::shared_ptr<std::atomic<int>> calls_;
};

struct GatePipeline {
    MockHttpClient*                   http{nullptr};
    std::shared_ptr<std::atomic<int>> calls{std::make_shared<std::atomic<int>>(0)};
    std::unique_ptr<HttpPipeline>     pipeline{};

    GatePipeline() {
        auto owned = std::make_unique<MockHttpClient>();
        http       = owned.get();
        pipeline   = std::make_unique<HttpPipeline>(std::move(owned));
        pipeline->append(std::make_shared<RetryMiddleware>(std::make_unique<AlwaysRetry>(calls)));
    }
};

} // namespace

TEST(WriteGate, PipelinePolicyCannotRetryAWriteWithoutOptIn) {
    for (auto const* method : {"post", "patch", "put", "del"}) {
        GatePipeline env;
        EXPECT_CALL(*env.http, send(_)).Times(1).WillRepeatedly(Return(make_response(503)));
        auto builder = HttpRequestBuilder(env.pipeline.get(), nullptr);
        std::string const m{method};
        if (m == "post")  static_cast<void>(builder.post("https://example.com/x").execute().get());
        if (m == "patch") static_cast<void>(builder.patch("https://example.com/x").execute().get());
        if (m == "put")   static_cast<void>(builder.put("https://example.com/x").execute().get());
        if (m == "del")   static_cast<void>(builder.http_delete("https://example.com/x").execute().get());
        EXPECT_EQ(env.calls->load(), 0) << m << ": the loop never asks the policy about a gated write";
    }
}

TEST(WriteGate, RequestOptInLetsThePipelinePolicyRetryAWrite) {
    GatePipeline env;
    EXPECT_CALL(*env.http, send(_)).Times(4).WillRepeatedly(Return(make_response(503)));
    static_cast<void>(HttpRequestBuilder(env.pipeline.get(), nullptr)
        .post("https://example.com/x")
        .with_retry_non_idempotent()
        .execute()
        .get());
}

TEST(WriteGate, PerRequestPolicyCannotBypassTheGate) {
    GatePipeline env;
    auto calls  = std::make_shared<std::atomic<int>>(0);
    AlwaysRetry policy{calls};
    EXPECT_CALL(*env.http, send(_)).Times(1).WillRepeatedly(Return(make_response(503)));
    static_cast<void>(HttpRequestBuilder(env.pipeline.get(), nullptr)
        .post("https://example.com/x")
        .with_retry(&policy)
        .execute()
        .get());
    EXPECT_EQ(calls->load(), 0);
}

TEST(WriteGate, GetStillRetriedByAnInjectedPolicy) {
    GatePipeline env;
    EXPECT_CALL(*env.http, send(_)).Times(4).WillRepeatedly(Return(make_response(503)));
    static_cast<void>(HttpRequestBuilder(env.pipeline.get(), nullptr).get("https://example.com/x").execute().get());
}

// ---------------------------------------------------------------------------
// HTTP retry conformance (3 retries = 4 attempts, 1 s base x2, +-25% jitter then 30 s cap)
// ---------------------------------------------------------------------------

namespace {

auto make_transport_err(ErrorKind kind) -> HttpResult {
    Error err{"transport", 0, ""};
    err.kind = kind;
    return err;
}

// Default-shaped policy (as AccelByteConfig builds it from SdkOptions).
auto default_shaped_config() -> ExponentialRetry::Config {
    SdkOptions const options{};
    ExponentialRetry::Config cfg{};
    cfg.max_attempts  = options.http_retry_max + 1;
    cfg.base_delay    = std::chrono::milliseconds{options.http_retry_base_delay_ms};
    cfg.max_delay     = std::chrono::milliseconds{options.http_retry_max_delay_ms};
    cfg.jitter_factor = options.http_retry_jitter_factor;
    return cfg;
}

auto send_method(HttpPipeline& pipeline, std::string const& method) -> HttpResult {
    HttpRequest req;
    req.method = method;
    req.url    = "https://example.com/x";
    return pipeline.send(req);
}

} // namespace

TEST(RetryConformance, DefaultPolicyDelaysAreOneTwoFourSecondsThenStops) {
    auto cfg = default_shaped_config();
    EXPECT_EQ(cfg.max_attempts, 4);
    EXPECT_EQ(cfg.max_delay.count(), 30000);
    HttpRequest req;
    req.method = "GET";
    HttpResponse r503{};
    r503.status_code = 503;

    auto exact_cfg          = cfg;
    exact_cfg.jitter_factor = 0.0;
    ExponentialRetry exact{exact_cfg};
    EXPECT_EQ(exact.should_retry(req, &r503, nullptr, 1).delay, 1000);
    EXPECT_EQ(exact.should_retry(req, &r503, nullptr, 2).delay, 2000);
    EXPECT_EQ(exact.should_retry(req, &r503, nullptr, 3).delay, 4000);
    EXPECT_FALSE(exact.should_retry(req, &r503, nullptr, 4).should_retry);

    ExponentialRetry jittered{cfg};
    int const base[3] = {1000, 2000, 4000};
    for (int i = 0; i < 500; ++i) {
        for (int attempt = 1; attempt <= 3; ++attempt) {
            auto const d = jittered.should_retry(req, &r503, nullptr, attempt);
            ASSERT_TRUE(d.should_retry);
            ASSERT_GE(d.delay, base[attempt - 1] * 3 / 4);
            ASSERT_LE(d.delay, base[attempt - 1] * 5 / 4);
        }
    }
}

TEST(RetryConformance, DefaultPolicyCapsAtThirtySecondsEvenWithJitter) {
    auto cfg         = default_shaped_config();
    cfg.max_attempts = 20;
    ExponentialRetry policy{cfg};
    HttpRequest req;
    req.method = "GET";
    HttpResponse r503{};
    r503.status_code = 503;
    for (int i = 0; i < 500; ++i) {
        auto const d = policy.should_retry(req, &r503, nullptr, 10);   // 1000 * 2^9 far above the cap
        ASSERT_LE(d.delay, 30000);
        ASSERT_GE(d.delay, 22500);                                      // 75% of the cap
    }
}

TEST(RetryConformance, EachOfTheFourRetriableStatusesIsRetriedToFourAttempts) {
    for (int status : {500, 502, 503, 504}) {
        DefaultRetryPipeline env;
        EXPECT_CALL(*env.http, send(_)).Times(4).WillRepeatedly(Return(make_response(status)));
        auto result = send_method(*env.pipeline, "GET");
        ASSERT_TRUE(std::holds_alternative<HttpResponse>(result)) << status;
        EXPECT_EQ(std::get<HttpResponse>(result).status_code, status);
    }
}

TEST(RetryConformance, NonRetriableStatusesAreSentOnce) {
    for (int status : {501, 429, 408, 400, 401, 404}) {
        DefaultRetryPipeline env;
        EXPECT_CALL(*env.http, send(_)).Times(1).WillRepeatedly(Return(make_response(status)));
        static_cast<void>(send_method(*env.pipeline, "GET"));
    }
}

TEST(RetryConformance, TransportErrorOnGetIsRetriedToFourAttempts) {
    for (auto kind : {ErrorKind::Timeout, ErrorKind::NetworkUnreachable}) {
        DefaultRetryPipeline env;
        EXPECT_CALL(*env.http, send(_)).Times(4).WillRepeatedly(
            [kind](HttpRequest const&) { return make_transport_err(kind); });
        auto result = send_method(*env.pipeline, "GET");
        EXPECT_TRUE(std::holds_alternative<Error>(result));
    }
}

TEST(RetryConformance, SafeMethodsRetriedWritesSentOnce) {
    for (auto const* method : {"GET", "HEAD", "OPTIONS"}) {
        DefaultRetryPipeline env;
        EXPECT_CALL(*env.http, send(_)).Times(4).WillRepeatedly(Return(make_response(503)));
        static_cast<void>(send_method(*env.pipeline, method));
    }
    for (auto const* method : {"POST", "PUT", "PATCH", "DELETE"}) {
        DefaultRetryPipeline env;
        EXPECT_CALL(*env.http, send(_)).Times(1).WillRepeatedly(Return(make_response(503)));
        static_cast<void>(send_method(*env.pipeline, method));
    }
}

TEST(RetryConformance, WriteRetriedOnlyWithPerRequestOptIn) {
    for (auto const* method : {"POST", "PUT", "PATCH", "DELETE"}) {
        DefaultRetryPipeline env;
        EXPECT_CALL(*env.http, send(_)).Times(4).WillRepeatedly(Return(make_response(503)));
        HttpRequest req;
        req.method               = method;
        req.url                  = "https://example.com/x";
        req.retry_non_idempotent = true;
        static_cast<void>(env.pipeline->send(req));
    }
}

TEST(RetryConformance, CustomWithHttpRetryPolicyCannotRetryAWriteWithoutOptIn) {
    MockHttpClient* http  = nullptr;
    auto            calls = std::make_shared<std::atomic<int>>(0);
    auto            sdk   = sdk_with_503(
        std::move(AccelByteConfig{}.with_http_retry(std::make_unique<CountingRetry>(5, calls))), &http);
    EXPECT_CALL(*http, send(_)).Times(1).WillRepeatedly(Return(make_response(503)));
    static_cast<void>(HttpRequestBuilder(sdk->get_http_client(), sdk->get_credentials())
        .post("https://test.accelbyte.io/x")
        .execute()
        .get());
    EXPECT_EQ(calls->load(), 0);
}

TEST(RetryConformance, CancelledIsNotRetried) {
    DefaultRetryPipeline env;
    EXPECT_CALL(*env.http, send(_)).Times(1).WillRepeatedly(
        [](HttpRequest const&) { return make_transport_err(ErrorKind::Cancelled); });
    auto result = send_method(*env.pipeline, "GET");
    ASSERT_TRUE(std::holds_alternative<Error>(result));
    EXPECT_EQ(std::get<Error>(result).kind, ErrorKind::Cancelled);

    // Same through the per-request retry loop of the builder.
    DefaultRetryPipeline env2;
    auto policy = no_wait_exponential(4);
    EXPECT_CALL(*env2.http, send(_)).Times(1).WillRepeatedly(
        [](HttpRequest const&) { return make_transport_err(ErrorKind::Cancelled); });
    static_cast<void>(HttpRequestBuilder(env2.pipeline.get(), nullptr)
        .get("https://example.com/x")
        .with_retry(policy.get())
        .execute()
        .get());
}

TEST(RetryConformance, TraceIdIsTheSameAcrossRetryAttemptsOfTheDefaultPipeline) {
    auto owned = std::make_unique<MockHttpClient>();
    auto* http = owned.get();
    HttpPipeline pipeline{std::move(owned)};
    pipeline.append(std::make_shared<MandatoryHeadersMiddleware>(MandatoryHeaderOptions{}));
    pipeline.append(std::make_shared<RetryMiddleware>(no_wait_exponential(4)));
    std::vector<std::string> ids;
    EXPECT_CALL(*http, send(_)).Times(4).WillRepeatedly([&ids](HttpRequest const& req) {
        ids.push_back(header(req, "X-Amzn-Trace-Id"));
        return make_response(503);
    });
    static_cast<void>(send_method(pipeline, "GET"));
    ASSERT_EQ(ids.size(), 4U);
    EXPECT_FALSE(ids[0].empty());
    for (auto const& id : ids) {
        EXPECT_EQ(id, ids[0]);
    }
}

TEST(RetryConformance, TraceIdIsTheSameAcrossRetryAttemptsOfAPerRequestPolicy) {
    auto owned = std::make_unique<MockHttpClient>();
    auto* http = owned.get();
    HttpPipeline pipeline{std::move(owned)};
    pipeline.append(std::make_shared<MandatoryHeadersMiddleware>(MandatoryHeaderOptions{}));
    auto policy = no_wait_exponential(4);
    std::vector<std::string> ids;
    EXPECT_CALL(*http, send(_)).Times(4).WillRepeatedly([&ids](HttpRequest const& req) {
        ids.push_back(header(req, "X-Amzn-Trace-Id"));
        return make_response(503);
    });
    static_cast<void>(HttpRequestBuilder(&pipeline, nullptr)
        .get("https://example.com/x")
        .with_retry(policy.get())
        .execute()
        .get());
    ASSERT_EQ(ids.size(), 4U);
    EXPECT_FALSE(ids[0].empty());
    for (auto const& id : ids) {
        EXPECT_EQ(id, ids[0]);
    }
}

TEST(RetryConformance, RetryAfterHeaderIsIgnored) {
    HttpRequest req;
    req.method = "GET";
    HttpResponse plain{};
    plain.status_code = 503;
    HttpResponse with_header           = plain;
    with_header.headers["Retry-After"] = "120";
    auto cfg          = default_shaped_config();
    cfg.jitter_factor = 0.0;
    ExponentialRetry policy{cfg};
    EXPECT_EQ(policy.should_retry(req, &with_header, nullptr, 1).delay, 1000);
    EXPECT_EQ(policy.should_retry(req, &plain, nullptr, 1).delay, 1000);

    // End to end: four attempts and no wait of 120 s.
    DefaultRetryPipeline env;
    EXPECT_CALL(*env.http, send(_)).Times(4).WillRepeatedly([](HttpRequest const&) {
        HttpResponse resp{};
        resp.status_code            = 503;
        resp.headers["Retry-After"] = "120";
        return HttpResult{resp};
    });
    auto const started = std::chrono::steady_clock::now();
    static_cast<void>(send_method(*env.pipeline, "GET"));
    EXPECT_LT(std::chrono::steady_clock::now() - started, std::chrono::seconds{5});
}

TEST(RetryConformance, TimeoutIsSetOncePerRequestAndAppliesToEveryAttempt) {
    auto owned = std::make_unique<MockHttpClient>();
    auto* http = owned.get();
    HttpPipeline pipeline{std::move(owned)};
    pipeline.append(std::make_shared<TimeoutMiddleware>(60000, 10000));
    pipeline.append(std::make_shared<RetryMiddleware>(no_wait_exponential(4)));
    std::vector<int64_t> timeouts;
    EXPECT_CALL(*http, send(_)).Times(4).WillRepeatedly([&timeouts](HttpRequest const& req) {
        timeouts.push_back(req.timeout_ms);
        return make_response(503);
    });
    static_cast<void>(send_method(pipeline, "GET"));
    ASSERT_EQ(timeouts.size(), 4U);
    for (auto t : timeouts) {
        EXPECT_EQ(t, 60000);   // each attempt gets the full per-request timeout (curl CURLOPT_TIMEOUT_MS)
    }
}
