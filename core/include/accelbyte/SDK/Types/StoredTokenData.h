// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_STOREDTOKENDATA_H_
#define ACCELBYTE_SDK_TYPES_STOREDTOKENDATA_H_

// STL
#include <cstdint>
#include <string>

namespace accelbyte {

struct StoredTokenData {
    std::string encoded_refresh_token;
    int64_t expires_at_unix{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_STOREDTOKENDATA_H_
