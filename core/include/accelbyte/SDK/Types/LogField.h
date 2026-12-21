// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_LOGFIELD_H_
#define ACCELBYTE_SDK_TYPES_LOGFIELD_H_

// STL
#include <cstdint>
#include <string>

namespace accelbyte {

enum class LogLevel : uint32_t {
    Trace,
    Debug,
    Info,
    Warn,
    Error,
    Off
};

struct LogField {
    std::string key{};
    std::string value{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_LOGFIELD_H_
