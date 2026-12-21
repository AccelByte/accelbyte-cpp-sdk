// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_VERSION_H_
#define ACCELBYTE_SDK_VERSION_H_

#include <string>

namespace accelbyte {

// Keep in sync with project(VERSION) in core/CMakeLists.txt.
constexpr char const* k_sdk_version{"0.1.0"};

// Self-describing SDK version, used by the User-Agent header.
[[nodiscard]] inline auto sdk_version() -> std::string {
    return k_sdk_version;
}

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_VERSION_H_
