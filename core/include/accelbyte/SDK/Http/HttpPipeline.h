// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_HTTP_HTTPPIPELINE_H_
#define ACCELBYTE_SDK_HTTP_HTTPPIPELINE_H_

#include <accelbyte/SDK/Interfaces/ICacheManager.h>
#include <accelbyte/SDK/Interfaces/ICredentialManager.h>
#include <accelbyte/SDK/Interfaces/IHttpClient.h>
#include <accelbyte/SDK/Interfaces/IHttpRetry.h>
#include <accelbyte/SDK/Types/HttpRequest.h>
#include <accelbyte/SDK/Types/HttpResult.h>

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace accelbyte {

// One node of the HTTP pipeline (chain of responsibility). A node may change
// the request, call `next` zero or more times, and change the result.
class HttpMiddleware {
public:
    using Next = std::function<HttpResult(HttpRequest&)>;

    HttpMiddleware()                                          = default;
    HttpMiddleware(HttpMiddleware const&)                     = delete;
    HttpMiddleware(HttpMiddleware&&)                          = delete;
    auto operator=(HttpMiddleware const&) -> HttpMiddleware&  = delete;
    auto operator=(HttpMiddleware&&)      -> HttpMiddleware&  = delete;
    virtual ~HttpMiddleware()                                 = default;

    [[nodiscard]] virtual auto handle(HttpRequest& req, Next const& next) -> HttpResult = 0;
};

// IHttpClient decorator that runs every request through a list of middleware
// before it reaches the transport. AccelByteConfig::build() wraps the
// configured transport in one of these, so every service call gets the
// mandatory headers, default timeouts and 401 replay without consumer action.
// Consumers may add nodes with prepend() / append(); first node runs first.
class HttpPipeline : public IHttpClient {
public:
    explicit HttpPipeline(std::unique_ptr<IHttpClient> transport);
    ~HttpPipeline() override;

    [[nodiscard]] auto send(HttpRequest const& req) -> HttpResult override;

    auto prepend(std::shared_ptr<HttpMiddleware> node) -> void;
    auto append(std::shared_ptr<HttpMiddleware> node) -> void;

    [[nodiscard]] auto transport() const -> IHttpClient*;

    // First node of type T, or nullptr. Lets consumers reach a standard node
    // (e.g. MandatoryHeadersMiddleware) to adjust it at runtime.
    template<typename T>
    [[nodiscard]] auto find() const -> std::shared_ptr<T> {
        std::lock_guard<std::mutex> lock{mutex_};
        for (auto const& node : nodes_) {
            if (auto typed = std::dynamic_pointer_cast<T>(node)) {
                return typed;
            }
        }
        return nullptr;
    }

private:
    [[nodiscard]] auto run(
        std::vector<std::shared_ptr<HttpMiddleware>> const& nodes,
        std::size_t index,
        HttpRequest& req) -> HttpResult;

    std::unique_ptr<IHttpClient>                  transport_{nullptr};
    mutable std::mutex                            mutex_{};
    std::vector<std::shared_ptr<HttpMiddleware>>  nodes_{};
};

// Case-insensitive request header lookup.
// Request header that suppresses the SDK's request/response logging for that request (Core
// Requirements: log squelch). The builder strips it before sending; a value of "false" or "0" keeps
// logging on.
inline constexpr char const* k_log_squelch_header{"X-AB-LogSquelch"};

[[nodiscard]] auto has_header(HttpRequest const& req, std::string const& name) -> bool;

// Format `accelbyte-cpp-sdk/<version>`. An empty argument falls back to sdk_version().
[[nodiscard]] auto make_user_agent(std::string const& sdk_version) -> std::string;

// UUID v4 (lowercase, hyphenated).
[[nodiscard]] auto generate_uuid() -> std::string;

// AWS X-Ray style id: `Root=<version>-<8 hex epoch seconds>-<24 hex random>`.
[[nodiscard]] auto generate_trace_id(std::string const& version) -> std::string;

struct MandatoryHeaderOptions {
    std::string user_agent{};      // empty = do not inject
    bool        trace_enabled{true};
    std::string trace_version{"1"};
    std::string flight_id{};       // empty = do not inject
    std::string namespace_header{};   // `Namespace` header value; empty = do not inject
};

// Injects User-Agent, X-Amzn-Trace-Id, x-flight-id and Namespace unless the request
// already carries that header (caller wins).
class MandatoryHeadersMiddleware : public HttpMiddleware {
public:
    explicit MandatoryHeadersMiddleware(MandatoryHeaderOptions options);

    [[nodiscard]] auto handle(HttpRequest& req, Next const& next) -> HttpResult override;

    // Flight id is per SDK instance and may change at runtime.
    auto set_flight_id(std::string const& flight_id) -> void;
    [[nodiscard]] auto flight_id() const -> std::string;

    // The Namespace header value is per SDK instance and may change at runtime (login/logout).
    auto set_namespace_header(std::string const& value) -> void;
    [[nodiscard]] auto namespace_header() const -> std::string;

private:
    mutable std::mutex     mutex_{};
    MandatoryHeaderOptions options_{};
};

// Applies default timeouts to requests that did not set their own.
// Pre-send and post-send hooks (Core Requirements: raw request/response mutation for advanced
// consumers). The node sits next to the transport, so a pre-send hook sees the final request (mandatory
// headers and bearer token applied) and may change any part of it; a post-send hook sees the request and
// may replace the result. Hooks run on every attempt, in registration order. A hook that throws is
// skipped; the request goes on.
using PreSendHook  = std::function<void(HttpRequest&)>;
using PostSendHook = std::function<void(HttpRequest const&, HttpResult&)>;

class HooksMiddleware : public HttpMiddleware {
public:
    auto add_pre_send(PreSendHook hook) -> void;
    auto add_post_send(PostSendHook hook) -> void;

    [[nodiscard]] auto handle(HttpRequest& req, Next const& next) -> HttpResult override;

private:
    mutable std::mutex        mutex_{};
    std::vector<PreSendHook>  pre_{};
    std::vector<PostSendHook> post_{};
};

// HTTP response cache (Core Requirements: Cache-Control aware, pluggable). Opt-in: AccelByteConfig installs
// it when the http_enable_cache option is on. GET only. A 2xx response is stored when it carries
// Cache-Control max-age=N (N > 0) or immutable (1 hour) and no no-store; the key is the URL plus a hash of the
// Authorization header, so one user's cached response is never served to another. A hit is answered from
// the stored body as a 200 without reaching the transport.
class CacheMiddleware : public HttpMiddleware {
public:
    explicit CacheMiddleware(ICacheManager* cache);

    [[nodiscard]] auto handle(HttpRequest& req, Next const& next) -> HttpResult override;

private:
    ICacheManager* cache_{nullptr};
};

class TimeoutMiddleware : public HttpMiddleware {
public:
    TimeoutMiddleware(int64_t default_timeout_ms, int64_t default_connect_timeout_ms);

    [[nodiscard]] auto handle(HttpRequest& req, Next const& next) -> HttpResult override;

private:
    int64_t timeout_ms_{0};
    int64_t connect_timeout_ms_{0};
};

// Retries a request through an IHttpRetry policy (http_retry_* options: exponential backoff with jitter
// on 500/502/503/504 and transport errors; POST/PATCH only on opt-in). Sits inside BearerRefreshMiddleware and outside HooksMiddleware, so hooks
// run on every attempt and a 401 replay is not counted as a retry.
class RetryMiddleware : public HttpMiddleware {
public:
    explicit RetryMiddleware(std::unique_ptr<IHttpRetry> policy);

    [[nodiscard]] auto handle(HttpRequest& req, Next const& next) -> HttpResult override;

private:
    std::unique_ptr<IHttpRetry> policy_{nullptr};
};

// Per-service URL overrides (service_urls option). Generated services build their URL as
// `<base_url>/<service>/...`; a request whose URL starts with `<base_url>/<service>` has that prefix
// replaced by the override (a trailing slash on the override is ignored).
class ServiceUrlMiddleware : public HttpMiddleware {
public:
    ServiceUrlMiddleware(std::string const& base_url, std::map<std::string, std::string> const& service_urls);

    [[nodiscard]] auto handle(HttpRequest& req, Next const& next) -> HttpResult override;

    // resolve_service_url() with this node's base_url and service_urls (used by the WebSocket URL builders).
    [[nodiscard]] auto resolve(std::string const& url, bool websocket) const -> std::string;

private:
    std::string                        base_url_{};
    std::map<std::string, std::string> service_urls_{};
};

// Settings-Spec section 4 resolution rule (pure function, no state). `url` that does not start with
// `base_url` (trailing slashes ignored) followed by `/` is returned unchanged. Otherwise the service is the
// first path segment after base_url (query removed); candidate keys are tried in order (segment, canonical key,
// aliases game-telemetry/gametelemetry, agreement/legal, login-queue/loginqueue); the first non-empty
// service_urls value replaces `<base_url>/<service>` (its trailing slashes removed). With `websocket`, an
// override scheme https becomes wss and wss is kept. Any other scheme (plain http or ws included) is left as given (settings validation rejects it). No match: unchanged.
[[nodiscard]] auto resolve_service_url(
    std::string const& url,
    std::string const& base_url,
    std::map<std::string, std::string> const& service_urls,
    bool websocket = false) -> std::string;

// Candidate service_urls keys for a URL path segment, in lookup order.
[[nodiscard]] auto service_url_candidates(std::string const& segment) -> std::vector<std::string>;

// WebSocket form of a URL (Settings-Spec rule 6): https becomes wss and wss is kept.
// Anything else is returned unchanged, so a caller that needs a secure
// WebSocket URL checks the scheme of the result. Used by the generated WebSocket services.
[[nodiscard]] auto websocket_url(std::string const& url) -> std::string;

// Apply the ServiceUrlMiddleware found in `client` (an HttpPipeline) to a URL built from base_url; `url` is
// returned unchanged when `client` has no such node (no service_urls configured).
[[nodiscard]] auto resolve_service_url_for(IHttpClient* client, std::string const& url, bool websocket) -> std::string;

// 401 on a request that carried the managed `Authorization: Bearer <t>`
// (HttpRequest::is_bearer_managed): ask the credential
// manager to refresh (it owns the single refresh gate and parks concurrent
// callers), then replay the request once with the new token. A failed refresh
// returns the original 401 untouched.
class BearerRefreshMiddleware : public HttpMiddleware {
public:
    explicit BearerRefreshMiddleware(ICredentialManager* creds);

    [[nodiscard]] auto handle(HttpRequest& req, Next const& next) -> HttpResult override;

private:
    ICredentialManager* creds_{nullptr};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_HTTP_HTTPPIPELINE_H_
