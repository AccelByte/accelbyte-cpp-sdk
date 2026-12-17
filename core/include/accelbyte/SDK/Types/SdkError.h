// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_SDKERROR_H_
#define ACCELBYTE_SDK_TYPES_SDKERROR_H_

#include <string>

namespace accelbyte {

struct SdkError {
    std::string message{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_SDKERROR_H_
