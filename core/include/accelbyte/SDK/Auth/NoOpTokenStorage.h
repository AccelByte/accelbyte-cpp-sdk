// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_NOOPTOKENSTORAGE_H_
#define ACCELBYTE_SDK_AUTH_NOOPTOKENSTORAGE_H_

// STL
#include <optional>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/TokenStorage.h"

namespace accelbyte {

class NoOpTokenStorage : public TokenStorage {
public:
    auto save(std::string const& /*key*/, StoredTokenData const& /*data*/) -> void override {}
    auto load(std::string const& /*key*/) -> std::optional<StoredTokenData> override { return std::nullopt; }
    auto remove(std::string const& /*key*/) -> void override {}
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_NOOPTOKENSTORAGE_H_
