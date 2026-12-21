// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_WSMESSAGE_H_
#define ACCELBYTE_SDK_TYPES_WSMESSAGE_H_

// STL
#include <cstdint>
#include <string>

namespace accelbyte {

enum class WSState : uint32_t {
    Disconnected,
    Connecting,
    Connected,
    Closing
};

struct WSMessage {
    std::string text{};
    std::string binary{};
    bool is_binary{};
};

struct WSCloseInfo {
    int code{};
    std::string reason{};
    bool was_clean{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_WSMESSAGE_H_
