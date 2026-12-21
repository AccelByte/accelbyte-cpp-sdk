// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_HTTPUTIL_HTTPREQUESTBUILDER_H_
#define ACCELBYTE_SDK_HTTPUTIL_HTTPREQUESTBUILDER_H_

#include <accelbyte/SDK/Interfaces/IHttpClient.h>
#include <accelbyte/SDK/Interfaces/ICredentialManager.h>
#include <accelbyte/SDK/Interfaces/IDebugger.h>
#include <accelbyte/SDK/Interfaces/IHttpRetry.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/Types/HttpRequest.h>
#include <accelbyte/SDK/Types/HttpResult.h>

#include <chrono>
#include <cstdint>
#include <future>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace accelbyte {

class HttpRequestBuilder {
public:
    HttpRequestBuilder(
        IHttpClient*        http,
        ICredentialManager* creds,
        IDebugger*          debugger = nullptr) noexcept;

    HttpRequestBuilder(HttpRequestBuilder const&)                          = default;
    HttpRequestBuilder(HttpRequestBuilder&&)                               = default;
    auto operator=(HttpRequestBuilder const&) -> HttpRequestBuilder&      = default;
    auto operator=(HttpRequestBuilder&&)      -> HttpRequestBuilder&      = default;
    ~HttpRequestBuilder()                                                  = default;

    [[nodiscard]] auto get(std::string const& url)         noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto post(std::string const& url)        noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto put(std::string const& url)         noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto patch(std::string const& url)       noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto http_delete(std::string const& url) noexcept -> HttpRequestBuilder&;

    [[nodiscard]] auto with_path_param(std::string const& key, std::string const& value)  noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto with_query_param(std::string const& key, std::string const& value) noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto with_form_param(std::string const& key, std::string const& value)  noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto with_header(std::string const& key, std::string const& value)      noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto with_content_type(std::string const& content_type)                 noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto accepts(std::string const& media_type)                             noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto with_bearer_token()                                                noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto with_basic_auth(std::string const& id, std::string const& secret)  noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto with_json_body(std::string const& json)                            noexcept -> HttpRequestBuilder&;
    // Adds one file part and switches the body to multipart/form-data (repeatable, order kept). Form params
    // then become text parts (text parts first, in insertion order, then the files). The body is assembled once
    // in execute(), so retries replay identical bytes; the Content-Type header (any caller value is replaced)
    // carries the boundary. Multipart wins over with_json_body. An empty field_name makes execute() fail with
    // ErrorKind::ConfigError before any network call. The upload is bounded by with_max_upload_bytes.
    [[nodiscard]] auto with_multipart_file(std::string const& field_name, FilePart file)  noexcept -> HttpRequestBuilder&;
    // Upper bound for the multipart body (file bytes + text values + per-part overhead); default
    // kDefaultMaxUploadBytes. Exceeding it (or more than 10000 parts) makes execute() resolve to a ConfigError
    // without calling the HTTP client. 0 is invalid and also resolves to a ConfigError.
    [[nodiscard]] auto with_max_upload_bytes(std::uint64_t max_bytes)                     noexcept -> HttpRequestBuilder&;
    // Bypass the HTTP response cache for this request (never served from it, never stored in it).
    [[nodiscard]] auto with_no_cache(bool enabled = true)                                 noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto with_retry(IHttpRetry* policy)                                     noexcept -> HttpRequestBuilder&;
    // Opt this request in to retrying PUT/DELETE/POST/PATCH (otherwise only GET, HEAD, OPTIONS are retried).
    [[nodiscard]] auto with_retry_non_idempotent(bool enabled = true)                     noexcept -> HttpRequestBuilder&;
    // Per-operation limits. Without them the pipeline defaults apply
    // (http_timeout_secs / http_connect_timeout_secs).
    [[nodiscard]] auto with_timeout(std::chrono::milliseconds timeout)                    noexcept -> HttpRequestBuilder&;
    [[nodiscard]] auto with_connect_timeout(std::chrono::milliseconds timeout)            noexcept -> HttpRequestBuilder&;
    // Trace-level body logging (Settings-Spec section 5). Off by default. Bodies are redacted before the
    // debugger sees them; extra_redact_keys are added to the built-in masked keys. AccelByteInstance::raw()
    // sets this from http_enable_body_logging / log_http_body and log_redact_keys.
    [[nodiscard]] auto with_body_logging(bool enabled, std::vector<std::string> extra_redact_keys = {})
        noexcept -> HttpRequestBuilder&;

    // Returns a future that resolves to the raw HTTP result.
    // std::launch::async    — new thread, starts immediately (default).
    // std::launch::deferred — runs on the thread that calls .get().
    [[nodiscard]] auto execute(std::launch policy = std::launch::async) -> std::future<HttpResult>;

private:
    [[nodiscard]] auto build_url() const noexcept -> std::string;

    IHttpClient*        http_{nullptr};
    ICredentialManager* creds_{nullptr};
    IDebugger*          debugger_{nullptr};
    IHttpRetry*         retry_{nullptr};
    HttpRequest         req_{};
    std::unordered_map<std::string, std::string> path_params_{};
    std::string         form_body_{};
    bool                has_form_params_{false};
    std::vector<std::pair<std::string, std::string>> form_fields_{};   // raw (unencoded) text parts
    std::vector<std::pair<std::string, FilePart>>    multipart_files_{};
    std::uint64_t       max_upload_bytes_{kDefaultMaxUploadBytes};
    std::string         invalid_input_{};  // first invalid builder input; execute() fails with it
    bool                should_attach_bearer_token_{false};
    bool                log_bodies_{false};
    std::vector<std::string> redact_keys_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_HTTPUTIL_HTTPREQUESTBUILDER_H_
