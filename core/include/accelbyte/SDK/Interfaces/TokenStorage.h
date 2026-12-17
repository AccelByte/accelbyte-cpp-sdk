// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_TOKENSTORAGE_H_
#define ACCELBYTE_SDK_INTERFACES_TOKENSTORAGE_H_

// STL
#include <optional>
#include <string>

// AccelByte SDK
#include "accelbyte/SDK/Types/StoredTokenData.h"

namespace accelbyte {

class TokenStorage {
public:
    virtual ~TokenStorage() = default;
    virtual auto save(std::string const& key, StoredTokenData const& data) -> void = 0;
    virtual auto load(std::string const& key) -> std::optional<StoredTokenData> = 0;
    virtual auto remove(std::string const& key) -> void = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_TOKENSTORAGE_H_
