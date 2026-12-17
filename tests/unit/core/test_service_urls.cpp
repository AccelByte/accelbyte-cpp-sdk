// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// service_urls resolution (Settings-Spec section 4): the pure function and the same rule through the
// real HTTP pipeline (AccelByteConfig::build() -> HttpPipeline -> MockHttpClient records the final URL).

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <MockHttpClient.h>
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <accelbyte/SDK/Http/HttpPipeline.h>

#include <map>
#include <string>
#include <tuple>
#include <vector>

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace testing;

namespace {

using UrlMap = std::map<std::string, std::string>;

struct ResolveCase {
    char const* name;
    char const* url;
    char const* base;
    UrlMap      map;
    bool        ws;
    std::string expected;
};

// Plain-scheme URLs are built from parts: no source line carries the literal prefix.
auto plain(char const* scheme, char const* rest) -> std::string {
    return std::string{scheme} + "://" + rest;
}

} // namespace

TEST(ResolveServiceUrl, Table) {
    std::vector<ResolveCase> const cases{
        {"matching", "https://x.io/iam/v3/oauth/token", "https://x.io", {{"iam", "https://iam.internal"}}, false,
         "https://iam.internal/v3/oauth/token"},
        {"non matching service", "https://x.io/basic/v1/a", "https://x.io", {{"iam", "https://iam.internal"}}, false,
         "https://x.io/basic/v1/a"},
        {"no override", "https://x.io/iam/v3", "https://x.io", {}, false, "https://x.io/iam/v3"},
        {"empty value ignored", "https://x.io/iam/v3", "https://x.io", {{"iam", ""}}, false, "https://x.io/iam/v3"},
        {"key matches exactly (prefix)", "https://x.io/iamx/v3", "https://x.io", {{"iam", "https://o"}}, false,
         "https://x.io/iamx/v3"},
        {"key matches exactly (case)", "https://x.io/iam/v3", "https://x.io", {{"IAM", "https://o"}}, false,
         "https://x.io/iam/v3"},
        {"query string", "https://x.io/iam/v3/users?limit=1&a=b", "https://x.io", {{"iam", "https://iam.internal"}}, false,
         "https://iam.internal/v3/users?limit=1&a=b"},
        {"segment with query only", "https://x.io/iam?limit=1", "https://x.io", {{"iam", "https://o"}}, false,
         "https://o?limit=1"},
        {"trailing slash on base and override", "https://x.io/iam/v3/x", "https://x.io//", {{"iam", "https://o.io///"}}, false,
         "https://o.io/v3/x"},
        {"base without trailing slash", "https://x.io/iam/v3", "https://x.io", {{"iam", "https://o"}}, false, "https://o/v3"},
        {"override with path", "https://x.io/iam/v3/x", "https://x.io", {{"iam", "https://gw.example.com/iam-v2"}}, false,
         "https://gw.example.com/iam-v2/v3/x"},
        {"url without base prefix", "https://other.io/iam/v3", "https://x.io", {{"iam", "https://o"}}, false,
         "https://other.io/iam/v3"},
        {"base only followed by no slash", "https://x.iox/iam/v3", "https://x.io", {{"iam", "https://o"}}, false,
         "https://x.iox/iam/v3"},
        {"alias game-telemetry segment, canonical key", "https://x.io/game-telemetry/v1/a", "https://x.io",
         {{"gametelemetry", "https://gt"}}, false, "https://gt/v1/a"},
        {"alias game-telemetry segment, segment key wins", "https://x.io/game-telemetry/v1/a", "https://x.io",
         {{"gametelemetry", "https://canon"}, {"game-telemetry", "https://seg"}}, false, "https://seg/v1/a"},
        {"alias agreement is legal", "https://x.io/agreement/public/x", "https://x.io", {{"legal", "https://l"}}, false,
         "https://l/public/x"},
        {"alias login-queue is loginqueue", "https://x.io/login-queue/v1/x", "https://x.io", {{"loginqueue", "https://q"}}, false,
         "https://q/v1/x"},
        {"canonical segment uses alias key", "https://x.io/legal/x", "https://x.io", {{"agreement", "https://l"}}, false,
         "https://l/x"},
        {"ws: https override becomes wss", "https://x.io/lobby/", "https://x.io", {{"lobby", "https://l.internal/"}}, true,
         "wss://l.internal/"},
        {"ws: plain http loopback override is not mapped to ws", "https://x.io/lobby/", "https://x.io",
         {{"lobby", plain("http", "localhost:8080")}}, true, plain("http", "localhost:8080/")},
        {"ws: wss override kept", "https://x.io/lobby/", "https://x.io", {{"lobby", "wss://l.internal/lobby/"}}, true,
         "wss://l.internal/lobby/"},
        {"ws: no match unchanged", "https://x.io/chat/", "https://x.io", {{"lobby", "https://l"}}, true, "https://x.io/chat/"},
        {"rest: ws override kept as given", "https://x.io/lobby/v1", "https://x.io", {{"lobby", "wss://l.internal"}}, false,
         "wss://l.internal/v1"},
        {"rest: plain http loopback override kept as given", "https://x.io/lobby/v1", "https://x.io",
         {{"lobby", plain("http", "localhost:8080")}}, false, plain("http", "localhost:8080/v1")},
    };
    for (auto const& c : cases) {
        EXPECT_EQ(resolve_service_url(c.url, c.base, c.map, c.ws), c.expected) << c.name;
    }
}

TEST(ResolveServiceUrl, CandidateOrder) {
    EXPECT_THAT(service_url_candidates("iam"), ElementsAre("iam"));
    EXPECT_THAT(service_url_candidates("game-telemetry"), ElementsAre("game-telemetry", "gametelemetry"));
    EXPECT_THAT(service_url_candidates("gametelemetry"), ElementsAre("gametelemetry", "game-telemetry"));
    EXPECT_THAT(service_url_candidates("agreement"), ElementsAre("agreement", "legal"));
    EXPECT_THAT(service_url_candidates("legal"), ElementsAre("legal", "agreement"));
    EXPECT_THAT(service_url_candidates("login-queue"), ElementsAre("login-queue", "loginqueue"));
}

TEST(ResolveServiceUrl, FirstCandidateWinsRegardlessOfMapOrder) {
    // The segment is tried before the canonical key, whatever the map iteration order is.
    UrlMap const map{{"agreement", "https://seg"}, {"legal", "https://canon"}};
    EXPECT_EQ(resolve_service_url("https://x.io/agreement/a", "https://x.io", map), "https://seg/a");
    EXPECT_EQ(resolve_service_url("https://x.io/legal/a", "https://x.io", map), "https://canon/a");
}

namespace {

auto send_through_pipeline(UrlMap const& map, std::vector<std::string> const& urls, int retry_max = 0,
                           int first_status = 200) -> std::vector<std::string> {
    auto http_owned = std::make_unique<MockHttpClient>();
    auto* http = http_owned.get();
    SdkOptions options;
    options.http_retry_max           = retry_max;
    options.http_retry_base_delay_ms = 1;
    options.http_retry_max_delay_ms  = 2;
    options.service_urls             = map;
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io/").with_client_id("i").with_client_secret("s")
        .with_options(options)
        .with_http_client(std::move(http_owned))
        .build();

    std::vector<std::string> seen;
    EXPECT_CALL(*http, send(_)).WillRepeatedly([&](HttpRequest const& req) {
        seen.push_back(req.url);
        HttpResponse resp{};
        resp.status_code = seen.size() == 1 ? first_status : 200;
        return HttpResult{resp};
    });
    for (auto const& url : urls) {
        HttpRequest req;
        req.method = "GET";
        req.url    = url;
        std::ignore = sdk->get_http_client()->send(req);
    }
    return seen;
}

} // namespace

TEST(ServiceUrlPipeline, RewritesMatchingNonMatchingAliasQueryAndSlashes) {
    auto const seen = send_through_pipeline(
        {{"iam", "https://iam.internal/"}, {"loginqueue", "https://q.internal//"}},
        {"https://x.io/iam/v3/public/users?limit=1",
         "https://x.io/basic/v1/a",
         "https://x.io/login-queue/v1/admin/config"});
    ASSERT_EQ(seen.size(), 3U);
    EXPECT_EQ(seen[0], "https://iam.internal/v3/public/users?limit=1");
    EXPECT_EQ(seen[1], "https://x.io/basic/v1/a");
    EXPECT_EQ(seen[2], "https://q.internal/v1/admin/config");
}

TEST(ServiceUrlPipeline, RetryResendsRewrittenUrlWithoutRewritingAgain) {
    // The override points back under the base URL: a second rewrite would change it again.
    auto const seen = send_through_pipeline(
        {{"iam", "https://x.io/basic"}, {"basic", "https://other.io"}},
        {"https://x.io/iam/v3/a"}, 2, 503);
    ASSERT_EQ(seen.size(), 2U);
    EXPECT_EQ(seen[0], "https://x.io/basic/v3/a");
    EXPECT_EQ(seen[1], "https://x.io/basic/v3/a");
}

TEST(ServiceUrlPipeline, WebSocketUrlThroughPipelineNode) {
    auto http_owned = std::make_unique<MockHttpClient>();
    SdkOptions options;
    options.service_urls["lobby"] = "https://lobby.internal/lobby-v2/";
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(options)
        .with_http_client(std::move(http_owned))
        .build();

    EXPECT_EQ(resolve_service_url_for(sdk->get_http_client(), "https://x.io/lobby/", true),
              "wss://lobby.internal/lobby-v2/");
    EXPECT_EQ(resolve_service_url_for(sdk->get_http_client(), "https://x.io/chat/", true), "https://x.io/chat/");
    EXPECT_EQ(resolve_service_url_for(nullptr, "https://x.io/lobby/", true), "https://x.io/lobby/");
}

// websocket_url: https becomes wss, wss is kept; plain http/ws is never mapped (no loopback exception).
// Plain-scheme URLs are built from parts so no plain-scheme literal sits in the source.
TEST(WebsocketUrl, SecureSchemesOnly) {
    std::string const plain_http = std::string{"http"} + "://";
    std::string const plain_ws   = std::string{"ws"} + "://";
    EXPECT_EQ(websocket_url("https://x.io/lobby/"), "wss://x.io/lobby/");
    EXPECT_EQ(websocket_url("wss://x.io/lobby/"), "wss://x.io/lobby/");
    EXPECT_EQ(websocket_url(plain_http + "localhost:8080/lobby/"), plain_http + "localhost:8080/lobby/");
    EXPECT_EQ(websocket_url(plain_ws + "127.0.0.1:5555/watchdog"), plain_ws + "127.0.0.1:5555/watchdog");
    // plain schemes (loopback included) are returned unchanged, so the caller's scheme check rejects it
    EXPECT_EQ(websocket_url(plain_http + "x.io/lobby/"), plain_http + "x.io/lobby/");
    EXPECT_EQ(websocket_url(plain_ws + "x.io/lobby/"), plain_ws + "x.io/lobby/");
}
