// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_HTTPRESULT_H_
#define ACCELBYTE_SDK_TYPES_HTTPRESULT_H_

#include <accelbyte/SDK/Types/HttpResponse.h>
#include <accelbyte/SDK/Types/Error.h>
#include <variant>

namespace accelbyte {

// Either a full HTTP response (including 4xx/5xx) or a transport-level failure.
// HttpResponse: curl returned CURLE_OK — status_code, headers, body are valid.
//               4xx and 5xx land here; they are valid HTTP, not transport errors.
// Error:        curl failed (CURLE_*) — no HTTP response exists.
//               Error::message carries the curl error string; status_code is 0.
using HttpResult = std::variant<HttpResponse, Error>;

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_HTTPRESULT_H_
