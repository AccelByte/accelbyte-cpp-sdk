// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_HTTPREQUEST_H_
#define ACCELBYTE_SDK_TYPES_HTTPREQUEST_H_

// STL
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

namespace accelbyte {

using Headers = std::unordered_map<std::string, std::string>;

struct HttpRequest {
    std::string method{};
    std::string url{};
    std::unordered_map<std::string, std::string> headers{};
    std::string body{};
    // Per-request limits in milliseconds. 0 = use the client / pipeline default.
    int64_t timeout_ms{0};
    int64_t connect_timeout_ms{0};
    // True when the Authorization header carries the credential manager's access
    // token (HttpRequestBuilder::with_bearer_token). Only such requests are
    // refreshed and replayed on 401: a hand-set bearer (e.g. a login queue
    // ticket id) is not ours to refresh.
    bool is_bearer_managed{false};
    // Per-request opt-in to retry PUT/DELETE/POST/PATCH (HttpRequestBuilder::with_retry_non_idempotent).
    // Default off: a retried mutation may be applied twice.
    bool retry_non_idempotent{false};
    // Set by HttpRequestBuilder when the caller passed its own IHttpRetry (with_retry). The builder's loop
    // is then the only retrier: RetryMiddleware passes the request through, so the per-request policy
    // replaces the pipeline default instead of multiplying it (Swappable-Interfaces section 5).
    bool retry_handled_by_caller{false};

    // Set by HttpRequestBuilder::with_no_cache: CacheMiddleware neither serves nor stores this request, so the
    // answer is always the server's current one (for example the token revocation list).
    bool bypass_cache{false};

    // Shared by every copy of one logical request. HttpRequestBuilder sets it before its retry loop; the
    // pipeline copies the request on each send, so MandatoryHeadersMiddleware stores the generated trace id
    // here and later attempts reuse it. Null outside the builder's loop: each send then generates its own.
    std::shared_ptr<std::string> trace_id_slot;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_HTTPREQUEST_H_
