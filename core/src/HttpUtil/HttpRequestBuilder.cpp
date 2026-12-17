// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/HttpUtil/HttpRequestBuilder.h>
#include <accelbyte/SDK/Http/HttpPipeline.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <accelbyte/SDK/Types/HttpResult.h>

// Internal: redaction of headers and URLs before they reach IDebugger
#include "../Http/LogRedaction.h"
#include "../Retry/RetryClassification.h"

// STL
#include <algorithm>
#include <cctype>
#include <iterator>
#include <limits>
#include <chrono>
#include <cstdint>
#include <future>
#include <random>
#include <sstream>
#include <thread>
#include <vector>

// ============================================================================
// File-static helpers
// ============================================================================

namespace {
constexpr int k_base64_bits_init{-6};      // sentinel: no bits accumulated yet
constexpr int k_base64_sextet_mask{0x3F};  // low 6 bits
constexpr int k_base64_bits_per_sextet{6};
constexpr int k_base64_group_size{4};      // output chars per padding group
constexpr unsigned k_hex_shift{4};
constexpr unsigned k_hex_mask{0x0F};

// RFC 3986 percent-encoding of one component: every byte except the unreserved set
// (ALPHA / DIGIT / "-" / "." / "_" / "~") becomes %XX (UTF-8 bytes, upper-case hex).
// Spaces become %20, never '+', so the output is valid in a path, a query and a
// application/x-www-form-urlencoded body alike.
[[nodiscard]] auto percent_encode(std::string const& in) -> std::string {
    static constexpr char k_hex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(in.size());
    for (unsigned char const c : in) {
        bool const unreserved = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')
            || (c >= '0' && c <= '9') || c == '-' || c == '.' || c == '_' || c == '~';
        if (unreserved) {
            out += static_cast<char>(c);
        } else {
            out += '%';
            out += k_hex[(c >> k_hex_shift) & k_hex_mask];
            out += k_hex[c & k_hex_mask];
        }
    }
    return out;
}

constexpr std::size_t   k_max_multipart_parts{10000};
constexpr std::uint64_t k_part_overhead_bytes{200};
// Largest accepted upload cap: 2 GiB - 1, so a body size always fits a 32-bit long.
constexpr std::uint64_t k_max_upload_bytes_ceiling{2147483647ull};
constexpr std::size_t   k_boundary_hex_chars{32};

// Backslash and double quote escaped; CR, LF and NUL dropped (header injection).
[[nodiscard]] auto sanitize_disposition_name(std::string const& in) -> std::string {
    std::string out;
    out.reserve(in.size());
    for (char const c : in) {
        if (c == '\r' || c == '\n' || c == '\0') {
            continue;
        }
        if (c == '\\' || c == '"') {
            out += '\\';
        }
        out += c;
    }
    return out;
}

[[nodiscard]] auto strip_crlf_nul(std::string const& in) -> std::string {
    std::string out;
    out.reserve(in.size());
    for (char const c : in) {
        if (c != '\r' && c != '\n' && c != '\0') {
            out += c;
        }
    }
    return out;
}

[[nodiscard]] auto lower_ascii(std::string value) -> std::string {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

[[nodiscard]] auto content_type_for_file(std::string const& declared, std::string const& file_name) -> std::string {
    auto const explicit_type = strip_crlf_nul(declared);
    if (!explicit_type.empty()) {
        return explicit_type;
    }
    static constexpr std::pair<char const*, char const*> k_types[] = {
        {"json", "application/json"}, {"csv", "text/csv"}, {"txt", "text/plain"}, {"xml", "application/xml"},
        {"zip", "application/zip"}, {"pdf", "application/pdf"}, {"png", "image/png"}, {"jpg", "image/jpeg"},
        {"jpeg", "image/jpeg"}, {"p12", "application/x-pkcs12"}, {"pfx", "application/x-pkcs12"},
        {"p8", "application/pkcs8"}, {"pem", "application/x-pem-file"}, {"bin", "application/octet-stream"}};
    auto const dot = file_name.rfind('.');
    if (dot != std::string::npos) {
        auto const ext = lower_ascii(file_name.substr(dot + 1));
        for (auto const& [name, type] : k_types) {
            if (ext == name) {
                return type;
            }
        }
    }
    return "application/octet-stream";
}

[[nodiscard]] auto make_boundary() -> std::string {
    static constexpr char k_hex[] = "0123456789abcdef";
    std::random_device rd;
    std::mt19937_64 gen{(static_cast<std::uint64_t>(rd()) << 32) ^ rd()};
    std::string boundary = "----AccelByteSdk";
    for (std::size_t i = 0; i < k_boundary_hex_chars; ++i) {
        boundary += k_hex[gen() & 0x0F];
    }
    return boundary;
}

// Adds with saturation at UINT64_MAX.
[[nodiscard]] auto sat_add(std::uint64_t const a, std::uint64_t const b) -> std::uint64_t {
    return b > std::numeric_limits<std::uint64_t>::max() - a ? std::numeric_limits<std::uint64_t>::max() : a + b;
}

// Bytes this request's multipart body is counted as against the cap (saturating). Names are counted
// twice: escaping can double them, and a file name falls back to the field name.
[[nodiscard]] auto multipart_cost(std::vector<std::pair<std::string, std::string>> const& texts,
                                  std::vector<std::pair<std::string, accelbyte::FilePart>> const& files) -> std::uint64_t {
    std::uint64_t total{0};
    for (auto const& [name, value] : texts) {
        total = sat_add(total, value.size());
        total = sat_add(total, 2ull * name.size());
        total = sat_add(total, k_part_overhead_bytes);
    }
    for (auto const& [name, file] : files) {
        total = sat_add(total, file.data.size());
        total = sat_add(total, 2ull * name.size());
        total = sat_add(total, 2ull * (file.file_name.empty() ? name.size() : file.file_name.size()));
        total = sat_add(total, file.content_type.size());
        total = sat_add(total, k_part_overhead_bytes);
    }
    return total;
}

// Assembles the body; returns the boundary through `boundary`.
[[nodiscard]] auto build_multipart_body(std::vector<std::pair<std::string, std::string>> const& texts,
                                        std::vector<std::pair<std::string, accelbyte::FilePart>> const& files,
                                        std::string const& boundary) -> std::string {
    std::string body;
    body.reserve(static_cast<std::size_t>(std::min<std::uint64_t>(multipart_cost(texts, files), k_max_upload_bytes_ceiling)));
    for (auto const& [name, value] : texts) {
        body += "--" + boundary + "\r\nContent-Disposition: form-data; name=\"" + sanitize_disposition_name(name)
            + "\"\r\n\r\n" + value + "\r\n";
    }
    for (auto const& [name, file] : files) {
        auto const file_name = file.file_name.empty() ? name : file.file_name;
        body += "--" + boundary + "\r\nContent-Disposition: form-data; name=\"" + sanitize_disposition_name(name)
            + "\"; filename=\"" + sanitize_disposition_name(file_name) + "\"\r\nContent-Type: "
            + content_type_for_file(file.content_type, file_name) + "\r\n\r\n";
        body.append(reinterpret_cast<char const*>(file.data.data()), file.data.size());
        body += "\r\n";
    }
    body += "--" + boundary + "--\r\n";
    return body;
}
} // namespace

namespace accelbyte {

auto base64_encode(std::string const& in) noexcept -> std::string {
    static char const* chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    int val = 0;
    int bits = k_base64_bits_init;
    for (unsigned char c : in) {
        val = (val << 8) + c;
        bits += 8;
        while (bits >= 0) {
            out += chars[(val >> bits) & k_base64_sextet_mask];
            bits -= k_base64_bits_per_sextet;
        }
    }
    if (bits > k_base64_bits_init) {
        out += chars[((val << 8) >> (bits + 8)) & k_base64_sextet_mask];
    }
    while (out.size() % k_base64_group_size) {
        out += '=';
    }
    return out;
}

// ============================================================================
// HttpRequestBuilder
// ============================================================================

HttpRequestBuilder::HttpRequestBuilder(
    IHttpClient* const http,
    ICredentialManager* const creds,
    IDebugger* const debugger) noexcept
    : http_(http), creds_(creds), debugger_(debugger) {}

auto HttpRequestBuilder::get(std::string const& url) noexcept -> HttpRequestBuilder& {
    req_.method = "GET";
    req_.url = url;
    return *this;
}

auto HttpRequestBuilder::post(std::string const& url) noexcept -> HttpRequestBuilder& {
    req_.method = "POST";
    req_.url = url;
    return *this;
}

auto HttpRequestBuilder::put(std::string const& url) noexcept -> HttpRequestBuilder& {
    req_.method = "PUT";
    req_.url = url;
    return *this;
}

auto HttpRequestBuilder::patch(std::string const& url) noexcept -> HttpRequestBuilder& {
    req_.method = "PATCH";
    req_.url = url;
    return *this;
}

auto HttpRequestBuilder::http_delete(std::string const& url) noexcept -> HttpRequestBuilder& {
    req_.method = "DELETE";
    req_.url = url;
    return *this;
}

auto HttpRequestBuilder::with_path_param(
    std::string const& key,
    std::string const& value) noexcept -> HttpRequestBuilder& {
    path_params_[key] = value;
    return *this;
}

auto HttpRequestBuilder::with_query_param(
    std::string const& key,
    std::string const& value) noexcept -> HttpRequestBuilder& {
    bool has_query = req_.url.find('?') != std::string::npos;
    req_.url += (has_query ? "&" : "?") + percent_encode(key) + "=" + percent_encode(value);
    return *this;
}

auto HttpRequestBuilder::with_form_param(
    std::string const& key,
    std::string const& value) noexcept -> HttpRequestBuilder& {
    form_fields_.emplace_back(key, value);
    if (!form_body_.empty()) {
        form_body_ += "&";
    }
    form_body_ += percent_encode(key) + "=" + percent_encode(value);
    has_form_params_ = true;
    req_.headers["Content-Type"] = "application/x-www-form-urlencoded";
    return *this;
}

auto HttpRequestBuilder::with_header(
    std::string const& key,
    std::string const& value) noexcept -> HttpRequestBuilder& {
    req_.headers[key] = value;
    return *this;
}

auto HttpRequestBuilder::with_content_type(std::string const& ct) noexcept -> HttpRequestBuilder& {
    req_.headers["Content-Type"] = ct;
    return *this;
}

auto HttpRequestBuilder::accepts(std::string const& media_type) noexcept -> HttpRequestBuilder& {
    req_.headers["Accept"] = media_type;
    return *this;
}

auto HttpRequestBuilder::with_bearer_token() noexcept -> HttpRequestBuilder& {
    should_attach_bearer_token_ = true;
    return *this;
}

auto HttpRequestBuilder::with_basic_auth(
    std::string const& client_id,
    std::string const& secret) noexcept -> HttpRequestBuilder& {
    req_.headers["Authorization"] = "Basic " + base64_encode(client_id + ":" + secret);
    return *this;
}

auto HttpRequestBuilder::with_json_body(std::string const& json) noexcept -> HttpRequestBuilder& {
    req_.headers["Content-Type"] = "application/json";
    req_.body = json;
    return *this;
}

auto HttpRequestBuilder::with_multipart_file(std::string const& field_name, FilePart file) noexcept
    -> HttpRequestBuilder&
{
    if (field_name.empty()) {
        if (invalid_input_.empty()) invalid_input_ = "multipart field name must not be empty";
        return *this;
    }
    multipart_files_.emplace_back(field_name, std::move(file));
    return *this;
}

auto HttpRequestBuilder::with_max_upload_bytes(std::uint64_t const max_bytes) noexcept -> HttpRequestBuilder& {
    if (max_bytes == 0) {
        if (invalid_input_.empty()) invalid_input_ = "max upload bytes must be greater than 0";
        return *this;
    }
    if (max_bytes > k_max_upload_bytes_ceiling) {
        if (invalid_input_.empty()) invalid_input_ = "max upload bytes must not exceed 2147483647 (2 GiB - 1)";
        return *this;
    }
    max_upload_bytes_ = max_bytes;
    return *this;
}

auto HttpRequestBuilder::with_no_cache(bool const enabled) noexcept -> HttpRequestBuilder& {
    req_.bypass_cache = enabled;
    return *this;
}

auto HttpRequestBuilder::with_retry(IHttpRetry* const policy) noexcept -> HttpRequestBuilder& {
    retry_ = policy;
    return *this;
}

auto HttpRequestBuilder::with_retry_non_idempotent(bool const enabled) noexcept -> HttpRequestBuilder& {
    req_.retry_non_idempotent = enabled;
    return *this;
}

auto HttpRequestBuilder::with_timeout(std::chrono::milliseconds const timeout) noexcept -> HttpRequestBuilder& {
    req_.timeout_ms = timeout.count();
    return *this;
}

auto HttpRequestBuilder::with_connect_timeout(std::chrono::milliseconds const timeout) noexcept -> HttpRequestBuilder& {
    req_.connect_timeout_ms = timeout.count();
    return *this;
}

auto HttpRequestBuilder::with_body_logging(bool const enabled, std::vector<std::string> extra_redact_keys) noexcept
    -> HttpRequestBuilder&
{
    log_bodies_  = enabled;
    redact_keys_ = std::move(extra_redact_keys);
    return *this;
}

auto HttpRequestBuilder::build_url() const noexcept -> std::string {
    std::string url = req_.url;
    for (auto const& [key, value] : path_params_) {
        std::string const placeholder = "{" + key + "}";
        std::string const encoded = percent_encode(value);
        auto pos = url.find(placeholder);
        while (pos != std::string::npos) {
            url.replace(pos, placeholder.size(), encoded);
            pos = url.find(placeholder, pos + encoded.size());
        }
    }
    return url;
}

auto HttpRequestBuilder::execute(std::launch policy) -> std::future<HttpResult>
{
    // Snapshot all builder state by value — the builder may be destroyed
    // before the async task runs (deferred) or while it runs (async).
    HttpRequest req = req_;
    req.url = build_url();

    auto http                 = http_;
    auto creds                = creds_;
    auto retry                = retry_;
    auto dbg                  = debugger_;
    auto should_attach_bearer = should_attach_bearer_token_;
    auto form_body            = form_body_;
    auto const log_bodies     = log_bodies_;
    auto redact_keys          = redact_keys_;

    // X-AB-LogSquelch: log nothing about this request; the header is SDK-internal, never sent.
    for (auto it = req.headers.begin(); it != req.headers.end();) {
        if (it->first.size() == std::string{k_log_squelch_header}.size()
            && std::equal(it->first.begin(), it->first.end(), k_log_squelch_header,
                [](char a, char b) { return std::tolower(static_cast<unsigned char>(a)) == std::tolower(static_cast<unsigned char>(b)); })) {
            if (it->second != "false" && it->second != "0") {
                dbg = nullptr;
            }
            it = req.headers.erase(it);
        } else {
            ++it;
        }
    }

    bool const is_multipart = !multipart_files_.empty();
    if (is_multipart) {
        std::string failure = invalid_input_;
        if (failure.empty() && form_fields_.size() + multipart_files_.size() > k_max_multipart_parts) {
            failure = "too many multipart parts (limit " + std::to_string(k_max_multipart_parts) + ")";
        }
        if (failure.empty() && multipart_cost(form_fields_, multipart_files_) > max_upload_bytes_) {
            failure = "upload exceeds the limit of " + std::to_string(max_upload_bytes_) + " bytes";
        }
        if (!failure.empty()) {
            std::promise<HttpResult> failed;
            failed.set_value(HttpResult{make_transport_error(ErrorKind::ConfigError, "ConfigError: " + failure,
                req.method, req.url)});
            return failed.get_future();
        }
        // Built once, before any attempt: every retry replays these exact bytes.
        auto const boundary = make_boundary();
        req.body = build_multipart_body(form_fields_, multipart_files_, boundary);
        for (auto it = req.headers.begin(); it != req.headers.end();) {
            it = lower_ascii(it->first) == "content-type" ? req.headers.erase(it) : std::next(it);
        }
        req.headers["Content-Type"] = "multipart/form-data; boundary=" + boundary;
    } else if (!invalid_input_.empty()) {
        std::promise<HttpResult> failed;
        failed.set_value(HttpResult{make_transport_error(ErrorKind::ConfigError, "ConfigError: " + invalid_input_,
            req.method, req.url)});
        return failed.get_future();
    } else if (has_form_params_) {
        req.body                        = form_body;
        req.headers["Content-Type"]     = "application/x-www-form-urlencoded";
    }

    // A per-request policy replaces the pipeline default (Swappable-Interfaces section 5): the loop below is
    // the only retrier. Without one, RetryMiddleware in the pipeline retries as before.
    req.retry_handled_by_caller = retry != nullptr;
    if (retry != nullptr) req.trace_id_slot = std::make_shared<std::string>();  // one trace id across the loop's attempts

    return std::async(policy,
        [req = std::move(req), http, creds, retry, dbg, should_attach_bearer, log_bodies, redact_keys, is_multipart]() mutable -> HttpResult
        {
            // Trace output is built only at Trace level (Settings-Spec section 5). Headers and the URL
            // are redacted by log_redaction before the debugger sees them.
            bool const tracing = dbg != nullptr && dbg->get_level() == LogLevel::Trace;
            // Bodies: only with body logging on, only at Trace (Settings-Spec section 5).
            bool const trace_bodies = tracing && log_bodies;
            auto const describe = [&req] {
                return req.method + " " + log_redaction::redact_url(req.url) + " headers=["
                    + log_redaction::redacted_headers(req.headers) + "]";
            };

            // "line body=<redacted body>" when the body is logged; the bare line otherwise.
            auto const with_body = [&req, &redact_keys, trace_bodies, is_multipart](std::string line, std::string const& body,
                                                                       std::string const& content_type) {
                if (trace_bodies && is_multipart && &body == &req.body) {
                    // Never file bytes or text part values (a part may be a password).
                    line += " body=<multipart/form-data: " + std::to_string(body.size()) + " bytes>";
                } else if (trace_bodies && !body.empty()) {
                    line += " body=" + log_redaction::body_for_log(body, content_type, req.url, redact_keys);
                }
                return line;
            };

            if (should_attach_bearer) {
                // A bearer-authenticated request must never go out without its token.
                auto token = creds ? creds->get_valid_token() : std::string{};
                if (token.empty()) {
                    auto err = make_transport_error(ErrorKind::AuthError,
                        "AuthError: no valid access token for a bearer-authenticated request "
                        "(not logged in, or the token expired and could not be refreshed)",
                        req.method, req.url);
                    if (tracing) dbg->trace("[HTTP ERR] " + describe() + " error=" + err.message);
                    return HttpResult{std::move(err)};
                }
                req.headers["Authorization"] = "Bearer " + token;
                req.is_bearer_managed        = true;
            }

            if (tracing)
                dbg->trace(with_body("[HTTP REQ] " + describe(), req.body,
                    log_redaction::header_value(req.headers, "Content-Type")));

            auto attempt = 1;
            while (true) {
                auto result = http->send(req);
                stamp_request(result, req);

                if (auto* resp = std::get_if<HttpResponse>(&result)) {
                    if (tracing)
                        dbg->trace(with_body("[HTTP RES] " + std::to_string(resp->status_code) + " " + describe(),
                            resp->body, log_redaction::header_value(resp->headers, "Content-Type")));

                    if (retry && retry_detail::may_retry_method(req)) {  // write gate: no policy retries a write without opt-in
                        auto decision = retry->should_retry(req, resp, nullptr, attempt);
                        if (decision.should_retry) {
                            std::this_thread::sleep_for(std::chrono::milliseconds(decision.delay));
                            ++attempt;
                            continue;
                        }
                    }
                    return result;
                }

                // transport error
                auto& err = std::get<Error>(result);
                if (tracing)
                    dbg->trace("[HTTP ERR] " + describe()
                        + " error=" + err.message);

                if (retry && retry_detail::may_retry_method(req)) {
                    auto decision = retry->should_retry(req, nullptr, &err, attempt);
                    if (decision.should_retry) {
                        std::this_thread::sleep_for(std::chrono::milliseconds(decision.delay));
                        ++attempt;
                        continue;
                    }
                }
                return result;
            }
        });
}

} // namespace accelbyte
