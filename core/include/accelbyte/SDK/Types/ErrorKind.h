// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_ERRORKIND_H_
#define ACCELBYTE_SDK_TYPES_ERRORKIND_H_

namespace accelbyte {

enum class ErrorKind {
    Cancelled,
    Timeout,
    NetworkUnreachable,
    AuthError,
    RateLimited,
    ClientError,
    ServerError,
    ParseError,
    ConfigError,
    Unknown
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_ERRORKIND_H_
