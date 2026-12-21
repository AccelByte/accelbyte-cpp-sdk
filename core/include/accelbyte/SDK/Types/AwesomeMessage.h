// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_AWESOMEMESSAGE_H_
#define ACCELBYTE_SDK_TYPES_AWESOMEMESSAGE_H_

// STL
#include <string>
#include <unordered_map>

namespace accelbyte {

struct AwesomeMessage {
    std::string type{};
    int64_t id{-1};
    int code{};
    std::unordered_map<std::string, std::string> fields{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_AWESOMEMESSAGE_H_
