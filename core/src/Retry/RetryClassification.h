// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SRC_RETRY_RETRYCLASSIFICATION_H_
#define ACCELBYTE_SRC_RETRY_RETRYCLASSIFICATION_H_

// STL
#include <string>

// AccelByte SDK
#include "accelbyte/SDK/Types/Error.h"
#include "accelbyte/SDK/Types/HttpRequest.h"
#include "accelbyte/SDK/Types/HttpResponse.h"

// Internal: shared by ExponentialRetry and LinearRetry. Not installed.
namespace accelbyte::retry_detail {

// Retried statuses: 500, 502, 503, 504 only. 501 and 505 are permanent; 4xx (incl. 429) never retry.
[[nodiscard]] inline auto is_retriable_status(int status) -> bool
{
    return status == 500 || status == 502 || status == 503 || status == 504;
}

// Methods retried by default. Anything else (PUT, DELETE, POST, PATCH, unknown) needs an explicit
// opt-in: AGS gives no idempotency guarantee for writes, a 5xx can follow a committed write.
[[nodiscard]] inline auto is_safe_method(std::string const& method) -> bool
{
    return method == "GET" || method == "HEAD" || method == "OPTIONS";
}

// The write gate, enforced by the retry loops (RetryMiddleware and the HttpRequestBuilder loop), not by a
// policy: GET/HEAD/OPTIONS retry by default, PUT/DELETE/POST/PATCH only when that request opted in.
[[nodiscard]] inline auto may_retry_method(HttpRequest const& req) -> bool
{
    return req.retry_non_idempotent || is_safe_method(req.method);
}

// Transient transport failure only: timeout or network unreachable. Config errors (bad URL, bad CA
// bundle), parse errors, cancellation and auth errors are permanent and never retried.
[[nodiscard]] inline auto is_retriable_transport_error(Error const& err) -> bool
{
    return err.status_code == 0 &&
           (err.kind == ErrorKind::Timeout || err.kind == ErrorKind::NetworkUnreachable);
}

// True for a retriable transport error or a retriable status in the error or response.
[[nodiscard]] inline auto is_retriable_outcome(HttpResponse const* resp, Error const* err) -> bool
{
    if (err && (is_retriable_transport_error(*err) || is_retriable_status(err->status_code)))
    {
        return true;
    }
    return resp && is_retriable_status(resp->status_code);
}

} // namespace accelbyte::retry_detail

#endif // !ACCELBYTE_SRC_RETRY_RETRYCLASSIFICATION_H_
