// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_JSONRPCENVELOPE_H_
#define ACCELBYTE_SDK_TYPES_JSONRPCENVELOPE_H_

// STL
#include <string>

namespace accelbyte {

struct JsonRpcEnvelope {
    std::string id{};
    std::string method{};
    std::string params{};
    std::string result{};
    std::string error{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_JSONRPCENVELOPE_H_
