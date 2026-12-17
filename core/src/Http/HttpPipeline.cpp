// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Http/HttpPipeline.h>

#include <accelbyte/SDK/Version.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include "../UrlScheme.h"
#include "../Retry/RetryClassification.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <random>
#include <thread>
#include <utility>
#include <variant>

namespace accelbyte {

namespace {

constexpr std::size_t k_bearer_prefix_len{7}; // "Bearer "
constexpr char const* k_bearer_prefix{"Bearer "};

auto iequals(std::string const& a, std::string const& b) -> bool {
    return a.size() == b.size()
        && std::equal(a.begin(), a.end(), b.begin(), [](char x, char y) {
               return std::tolower(static_cast<unsigned char>(x)) == std::tolower(static_cast<unsigned char>(y));
           });
}

auto random_engine() -> std::mt19937_64& {
    thread_local std::mt19937_64 engine{[] {
        std::random_device rd;
        return (static_cast<uint64_t>(rd()) << 32) ^ rd();
    }()};
    return engine;
}

auto hex(uint64_t value, int digits) -> std::string {
    std::string out(static_cast<std::size_t>(digits), '0');
    static constexpr char k_digits[] = "0123456789abcdef";
    for (int i = digits - 1; i >= 0; --i) {
        out[static_cast<std::size_t>(i)] = k_digits[value & 0xFU];
        value >>= 4U;
    }
    return out;
}

auto find_header(HttpRequest& req, std::string const& name) -> Headers::iterator {
    return std::find_if(req.headers.begin(), req.headers.end(),
        [&](auto const& kv) { return iequals(kv.first, name); });
}

} // namespace

// ============================================================================
// Free helpers
// ============================================================================

auto has_header(HttpRequest const& req, std::string const& name) -> bool {
    return std::any_of(req.headers.begin(), req.headers.end(),
        [&](auto const& kv) { return iequals(kv.first, name); });
}

auto make_user_agent(std::string const& sdk_ver) -> std::string {
    return "accelbyte-cpp-sdk/" + (sdk_ver.empty() ? sdk_version() : sdk_ver);
}

auto generate_uuid() -> std::string {
    auto& eng = random_engine();
    auto hi = eng();
    auto lo = eng();
    hi = (hi & 0xFFFFFFFFFFFF0FFFULL) | 0x0000000000004000ULL; // version 4
    lo = (lo & 0x3FFFFFFFFFFFFFFFULL) | 0x8000000000000000ULL; // variant 10
    auto h = hex(hi, 16);
    auto l = hex(lo, 16);
    return h.substr(0, 8) + "-" + h.substr(8, 4) + "-" + h.substr(12, 4)
        + "-" + l.substr(0, 4) + "-" + l.substr(4, 12);
}

auto generate_trace_id(std::string const& version) -> std::string {
    auto epoch = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count());
    auto& eng = random_engine();
    auto a = hex(eng(), 16);
    auto b = hex(eng(), 16);
    return "Root=" + (version.empty() ? std::string{"1"} : version) + "-"
        + hex(epoch, 8) + "-" + (a + b).substr(0, 24);
}

// ============================================================================
// HttpPipeline
// ============================================================================

HttpPipeline::HttpPipeline(std::unique_ptr<IHttpClient> transport)
    : transport_{std::move(transport)} {}

HttpPipeline::~HttpPipeline() = default;

auto HttpPipeline::prepend(std::shared_ptr<HttpMiddleware> node) -> void {
    if (!node) {
        return;
    }
    std::lock_guard<std::mutex> lock{mutex_};
    nodes_.insert(nodes_.begin(), std::move(node));
}

auto HttpPipeline::append(std::shared_ptr<HttpMiddleware> node) -> void {
    if (!node) {
        return;
    }
    std::lock_guard<std::mutex> lock{mutex_};
    nodes_.push_back(std::move(node));
}

auto HttpPipeline::transport() const -> IHttpClient* {
    return transport_.get();
}

auto HttpPipeline::send(HttpRequest const& req) -> HttpResult {
    std::vector<std::shared_ptr<HttpMiddleware>> snapshot;
    {
        std::lock_guard<std::mutex> lock{mutex_};
        snapshot = nodes_;
    }
    HttpRequest copy = req;
    auto result = run(snapshot, 0, copy);
    stamp_request(result, copy);
    return result;
}

auto HttpPipeline::run(
    std::vector<std::shared_ptr<HttpMiddleware>> const& nodes,
    std::size_t index,
    HttpRequest& req) -> HttpResult
{
    if (index >= nodes.size()) {
        return transport_->send(req);
    }
    HttpMiddleware::Next next = [this, &nodes, index](HttpRequest& r) -> HttpResult {
        return run(nodes, index + 1, r);
    };
    return nodes[index]->handle(req, next);
}

// ============================================================================
// MandatoryHeadersMiddleware
// ============================================================================

MandatoryHeadersMiddleware::MandatoryHeadersMiddleware(MandatoryHeaderOptions options)
    : options_{std::move(options)} {}

auto MandatoryHeadersMiddleware::set_flight_id(std::string const& flight_id) -> void {
    std::lock_guard<std::mutex> lock{mutex_};
    options_.flight_id = flight_id;
}

auto MandatoryHeadersMiddleware::flight_id() const -> std::string {
    std::lock_guard<std::mutex> lock{mutex_};
    return options_.flight_id;
}

auto MandatoryHeadersMiddleware::set_namespace_header(std::string const& value) -> void {
    std::lock_guard<std::mutex> lock{mutex_};
    options_.namespace_header = value;
}

auto MandatoryHeadersMiddleware::namespace_header() const -> std::string {
    std::lock_guard<std::mutex> lock{mutex_};
    return options_.namespace_header;
}

auto MandatoryHeadersMiddleware::handle(HttpRequest& req, Next const& next) -> HttpResult {
    MandatoryHeaderOptions opts;
    {
        std::lock_guard<std::mutex> lock{mutex_};
        opts = options_;
    }
    if (!opts.user_agent.empty() && !has_header(req, "User-Agent")) {
        req.headers["User-Agent"] = opts.user_agent;
    }
    if (opts.trace_enabled && !has_header(req, "X-Amzn-Trace-Id")) {
        if (req.trace_id_slot && !req.trace_id_slot->empty()) {
            req.headers["X-Amzn-Trace-Id"] = *req.trace_id_slot;  // a retry of the same request: same id
        } else {
            req.headers["X-Amzn-Trace-Id"] = generate_trace_id(opts.trace_version);
            if (req.trace_id_slot) *req.trace_id_slot = req.headers["X-Amzn-Trace-Id"];
        }
    }
    if (!opts.flight_id.empty() && !has_header(req, "x-flight-id")) {
        req.headers["x-flight-id"] = opts.flight_id;
    }
    if (!opts.namespace_header.empty() && !has_header(req, "Namespace")) {
        req.headers["Namespace"] = opts.namespace_header;
    }
    return next(req);
}

// ============================================================================
// TimeoutMiddleware
// ============================================================================

TimeoutMiddleware::TimeoutMiddleware(int64_t default_timeout_ms, int64_t default_connect_timeout_ms)
    : timeout_ms_{default_timeout_ms}, connect_timeout_ms_{default_connect_timeout_ms} {}

auto TimeoutMiddleware::handle(HttpRequest& req, Next const& next) -> HttpResult {
    if (req.timeout_ms <= 0) {
        req.timeout_ms = timeout_ms_;
    }
    if (req.connect_timeout_ms <= 0) {
        req.connect_timeout_ms = connect_timeout_ms_;
    }
    return next(req);
}

// ============================================================================
// RetryMiddleware
// ============================================================================

RetryMiddleware::RetryMiddleware(std::unique_ptr<IHttpRetry> policy)
    : policy_{std::move(policy)} {}

auto RetryMiddleware::handle(HttpRequest& req, Next const& next) -> HttpResult {
    // A per-request policy (HttpRequestBuilder::with_retry) replaces this default: the caller's loop retries.
    if (req.retry_handled_by_caller) {
        return next(req);
    }
    int attempt = 1;
    while (true) {
        auto result = next(req);
        // Write gate: the loop, not the policy, decides it, so no policy retries a write without the request's opt-in.
        if (!policy_ || !retry_detail::may_retry_method(req)) {
            return result;
        }
        RetryDecision decision;
        if (auto const* resp = std::get_if<HttpResponse>(&result)) {
            decision = policy_->should_retry(req, resp, nullptr, attempt);
        } else {
            decision = policy_->should_retry(req, nullptr, &std::get<Error>(result), attempt);
        }
        if (!decision.should_retry) {
            return result;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds{decision.delay});
        ++attempt;
    }
}

// ============================================================================
// ServiceUrlMiddleware
// ============================================================================

namespace {

auto trim_trailing_slashes(std::string value) -> std::string {
    while (!value.empty() && value.back() == '/') {
        value.pop_back();
    }
    return value;
}

// WebSocket form of a service_urls target (Settings-Spec rule 6): https becomes wss and wss is kept. Other
// targets (plain http or ws included) are returned as given: the
// settings validation rejects them before a pipeline is built.
auto to_websocket_url(std::string const& target) -> std::string {
    auto const parsed = url_scheme::parse(target);
    if (!parsed) {
        return target;
    }
    if (parsed->scheme == "https") {
        return url_scheme::with_scheme(target, *parsed, "wss");
    }
    return target;
}

} // namespace

auto websocket_url(std::string const& url) -> std::string {
    return to_websocket_url(url);
}

auto service_url_candidates(std::string const& segment) -> std::vector<std::string> {
    static std::map<std::string, std::string> const segment_to_key{
        {"game-telemetry", "gametelemetry"},
        {"agreement", "legal"},
        {"login-queue", "loginqueue"},
    };
    std::vector<std::string> out{segment};
    auto const it = segment_to_key.find(segment);
    std::string const key = it != segment_to_key.end() ? it->second : segment;
    auto add = [&out](std::string const& candidate) {
        if (std::find(out.begin(), out.end(), candidate) == out.end()) {
            out.push_back(candidate);
        }
    };
    add(key);
    for (auto const& [spelling, canonical] : segment_to_key) {
        if (canonical == key) {
            add(spelling);
        }
    }
    return out;
}

auto resolve_service_url(
    std::string const& url,
    std::string const& base_url,
    std::map<std::string, std::string> const& service_urls,
    bool websocket) -> std::string {
    if (service_urls.empty()) {
        return url;
    }
    auto const base = trim_trailing_slashes(base_url) + "/";
    if (base.size() < 2 || url.compare(0, base.size(), base) != 0) {
        return url;
    }
    auto const rest = url.substr(base.size());
    auto const end  = rest.find_first_of("/?#");
    auto const segment = rest.substr(0, end);
    auto const tail    = end == std::string::npos ? std::string{} : rest.substr(end);
    if (segment.empty()) {
        return url;
    }
    for (auto const& candidate : service_url_candidates(segment)) {
        auto const found = service_urls.find(candidate);
        if (found == service_urls.end() || found->second.empty()) {
            continue;
        }
        auto target = trim_trailing_slashes(found->second);
        if (websocket) {
            target = to_websocket_url(target);
        }
        return target + tail;
    }
    return url;
}

ServiceUrlMiddleware::ServiceUrlMiddleware(
    std::string const& base_url, std::map<std::string, std::string> const& service_urls)
    : base_url_{base_url}, service_urls_{service_urls} {}

auto ServiceUrlMiddleware::resolve(std::string const& url, bool websocket) const -> std::string {
    return resolve_service_url(url, base_url_, service_urls_, websocket);
}

// Runs once per send(): this node is the outermost one (appended first), so RetryMiddleware and
// BearerRefreshMiddleware replay the already rewritten req.url and never rewrite again.
auto ServiceUrlMiddleware::handle(HttpRequest& req, Next const& next) -> HttpResult {
    req.url = resolve(req.url, false);
    return next(req);
}

auto resolve_service_url_for(IHttpClient* client, std::string const& url, bool websocket) -> std::string {
    auto* pipeline = dynamic_cast<HttpPipeline*>(client);
    if (pipeline == nullptr) {
        return url;
    }
    auto const node = pipeline->find<ServiceUrlMiddleware>();
    return node ? node->resolve(url, websocket) : url;
}

// ============================================================================
// BearerRefreshMiddleware
// ============================================================================

BearerRefreshMiddleware::BearerRefreshMiddleware(ICredentialManager* creds)
    : creds_{creds} {}

auto BearerRefreshMiddleware::handle(HttpRequest& req, Next const& next) -> HttpResult {
    auto result = next(req);
    if (!creds_) {
        return result;
    }
    auto const* resp = std::get_if<HttpResponse>(&result);
    if (!resp || resp->status_code != 401 || !req.is_bearer_managed) {
        return result;
    }
    auto it = find_header(req, "Authorization");
    if (it == req.headers.end() || it->second.compare(0, k_bearer_prefix_len, k_bearer_prefix) != 0) {
        return result;
    }
    auto rejected = it->second.substr(k_bearer_prefix_len);
    auto fresh    = creds_->bearer_auth_rejected(rejected);
    if (fresh.empty()) {
        return result;
    }
    it->second = std::string{k_bearer_prefix} + fresh;
    return next(req);
}

auto HooksMiddleware::add_pre_send(PreSendHook hook) -> void
{
    std::lock_guard<std::mutex> lock{mutex_};
    pre_.push_back(std::move(hook));
}

auto HooksMiddleware::add_post_send(PostSendHook hook) -> void
{
    std::lock_guard<std::mutex> lock{mutex_};
    post_.push_back(std::move(hook));
}

auto HooksMiddleware::handle(HttpRequest& req, Next const& next) -> HttpResult
{
    std::vector<PreSendHook>  pre;
    std::vector<PostSendHook> post;
    {
        std::lock_guard<std::mutex> lock{mutex_};
        pre  = pre_;
        post = post_;
    }
    for (auto const& hook : pre) {
        try {
            hook(req);
        } catch (...) {
            // A faulty hook must not break the request.
        }
    }
    auto result = next(req);
    for (auto const& hook : post) {
        try {
            hook(req, result);
        } catch (...) {
            // See above.
        }
    }
    return result;
}

namespace {

// FNV-1a: partitions the cache by caller identity; not a security boundary on its own, the key still
// includes the full URL.
auto identity_hash(std::string const& value) -> std::string {
    uint64_t h = 1469598103934665603ULL;
    for (unsigned char c : value) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    return hex(h, 16);
}

auto cache_key(HttpRequest const& req) -> std::string {
    for (auto const& [name, value] : req.headers) {
        if (iequals(name, "Authorization") && !value.empty()) {
            return req.url + "|" + identity_hash(value);
        }
    }
    return req.url;
}

// TTL from Cache-Control: 0 means do not cache.
auto cache_ttl_seconds(HttpResponse const& resp) -> int64_t {
    std::string value;
    for (auto const& [name, v] : resp.headers) {
        if (iequals(name, "Cache-Control")) {
            value = v;
            break;
        }
    }
    if (value.empty()) {
        return 0;
    }
    for (auto& c : value) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    if (value.find("no-store") != std::string::npos) {
        return 0;
    }
    auto pos = value.find("max-age=");
    if (pos != std::string::npos) {
        try {
            return std::stoll(value.substr(pos + 8));
        } catch (...) {
            return 0;
        }
    }
    return value.find("immutable") != std::string::npos ? 3600 : 0;
}

} // namespace

CacheMiddleware::CacheMiddleware(ICacheManager* cache)
    : cache_{cache}
{
}

auto CacheMiddleware::handle(HttpRequest& req, Next const& next) -> HttpResult
{
    if (cache_ == nullptr || req.method != "GET" || req.bypass_cache) {
        return next(req);
    }
    auto const key = cache_key(req);
    if (auto cached = cache_->get(key)) {
        HttpResponse resp{};
        resp.status_code = 200;
        resp.body        = *cached;
        return resp;
    }
    auto result = next(req);
    if (auto* resp = std::get_if<HttpResponse>(&result)) {
        if (resp->status_code >= 200 && resp->status_code < 300) {
            auto const ttl = cache_ttl_seconds(*resp);
            if (ttl > 0) {
                cache_->set(key, resp->body, std::chrono::seconds{ttl});
            }
        }
    }
    return result;
}

} // namespace accelbyte
