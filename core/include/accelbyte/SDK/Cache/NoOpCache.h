// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_CACHE_NOOPCACHE_H_
#define ACCELBYTE_SDK_CACHE_NOOPCACHE_H_

// STL
#include <optional>
#include <string>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/ICacheManager.h"

namespace accelbyte {

class NoOpCache : public ICacheManager {
public:
    [[nodiscard]] auto get(std::string const& key) const -> std::optional<std::string> override;
    auto set(std::string const& key, std::string const& value) -> void override;
    auto remove(std::string const& key) -> void override;
    auto clear() -> void override;

    using ICacheManager::set;
    auto set(std::string const& key, std::string const& value, std::chrono::milliseconds ttl) -> void override;
    [[nodiscard]] auto has(std::string const& key) const -> bool override;
    [[nodiscard]] auto size() const -> std::size_t override;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_CACHE_NOOPCACHE_H_
