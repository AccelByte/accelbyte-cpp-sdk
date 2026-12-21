// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_INMEMORYTOKENSTORAGE_H_
#define ACCELBYTE_SDK_AUTH_INMEMORYTOKENSTORAGE_H_

// STL
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/TokenStorage.h"

namespace accelbyte {

// Default token storage (Swappable-Interfaces section 11, decision 2026-11-03).
// A process-local map: tokens live for the process only and are never written
// to disk. Each instance has its own map, so two SDK instances do not share data.
// Thread-safe: every method takes the same mutex.
class InMemoryTokenStorage : public TokenStorage {
public:
    auto save(std::string const& key, StoredTokenData const& data) -> void override {
        std::lock_guard<std::mutex> lock(mutex_);
        items_[key] = data;
    }

    auto load(std::string const& key) -> std::optional<StoredTokenData> override {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = items_.find(key);
        if (it == items_.end()) {
            return std::nullopt;
        }
        return it->second;
    }

    auto remove(std::string const& key) -> void override {
        std::lock_guard<std::mutex> lock(mutex_);
        items_.erase(key);
    }

private:
    mutable std::mutex                                 mutex_{};
    std::unordered_map<std::string, StoredTokenData>   items_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_INMEMORYTOKENSTORAGE_H_
