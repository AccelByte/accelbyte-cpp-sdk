// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_ERROR_H_
#define ACCELBYTE_SDK_TYPES_ERROR_H_

#include <accelbyte/SDK/Types/ErrorKind.h>
#include <accelbyte/SDK/Types/SdkError.h>

// STL
#include <string>

namespace accelbyte {

// Uniform error. Aggregate: `Error{message, status_code, body}` keeps working;
// the fields after `body` are additive and default-initialised.
struct Error : SdkError {
    int status_code{};           // HTTP status; 0 when no HTTP response exists (transport / local error)
    std::string body{};
    ErrorKind kind{ErrorKind::Unknown};
    std::string ags_code{};      // body `errorCode` or `numericErrorCode` as a string; "" if absent
    std::string method{};        // request method when known
    std::string url{};           // request URL when known

    // True only for a safe method (GET/HEAD/OPTIONS) AND (Timeout, NetworkUnreachable,
    // or HTTP 500/502/503/504). Mirrors the default retry policy; ignores the per-request
    // retry_non_idempotent opt-in.
    [[nodiscard]] auto is_retryable() const -> bool {
        if (method != "GET" && method != "HEAD" && method != "OPTIONS")
            return false;
        if (kind == ErrorKind::Timeout || kind == ErrorKind::NetworkUnreachable)
            return true;
        return status_code == 500 || status_code == 502 || status_code == 503 || status_code == 504;
    }
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_ERROR_H_
