// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_ERRORHANDLER_H_
#define ACCELBYTE_SDK_INTERFACES_ERRORHANDLER_H_

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/ErrorContext.h"

namespace accelbyte {

class ErrorHandler {
public:
    virtual ~ErrorHandler() = default;
    virtual auto on_error(ErrorContext const& ctx) -> bool = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_ERRORHANDLER_H_
