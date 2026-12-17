// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_ENVIRONMENT_H_
#define ACCELBYTE_SDK_TYPES_ENVIRONMENT_H_

// STL
#include <cstdint>

namespace accelbyte {

enum class Environment : uint32_t {
    Development,
    Certification,
    Production,
    Sandbox,
    Integration,
    QA,
    Default
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_ENVIRONMENT_H_
