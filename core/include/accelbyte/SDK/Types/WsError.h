// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_WSERROR_H_
#define ACCELBYTE_SDK_TYPES_WSERROR_H_

#include <accelbyte/SDK/Types/SdkError.h>

namespace accelbyte {

// Error originating from a WebSocket operation.
// code: AGS lobby error code (e.g. 3101) — 0 for client-side parse failures.
// message: inherited from SdkError — human-readable description.
struct WsError : SdkError {
    int code{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_WSERROR_H_
