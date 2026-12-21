// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_ERRORSOURCE_H_
#define ACCELBYTE_SDK_TYPES_ERRORSOURCE_H_

namespace accelbyte {

enum class ErrorSource {
    Http,
    WebSocket,
    Scheduler,
    Auth
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_ERRORSOURCE_H_
