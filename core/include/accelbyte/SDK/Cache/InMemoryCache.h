// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_CACHE_INMEMORYCACHE_H_
#define ACCELBYTE_SDK_CACHE_INMEMORYCACHE_H_

// STL
#include <chrono>
#include <cstddef>
#include <functional>
#include <list>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/ICacheManager.h"

namespace accelbyte {

class InMemoryCache : public ICacheManager {
public:
    using Clock     = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

    static constexpr std::size_t k_default_max_entries{512};

    // `now` is injectable so TTL behaviour can be tested without sleeping. When more than `max_entries`
    // entries are stored, the least recently used one is evicted (the http_cache_max_entries option).
    explicit InMemoryCache(std::function<TimePoint()> now = {}, std::size_t max_entries = k_default_max_entries);
    InMemoryCache(InMemoryCache const&) = delete;
    InMemoryCache(InMemoryCache&&) = delete;
    auto operator=(InMemoryCache const&) -> InMemoryCache& = delete;
    auto operator=(InMemoryCache&&) -> InMemoryCache& = delete;
    ~InMemoryCache() override = default;

    [[nodiscard]] auto get(std::string const& key) const -> std::optional<std::string> override;
    auto set(std::string const& key, std::string const& value) -> void override;
    auto remove(std::string const& key) -> void override;
    auto clear() -> void override;

    // ttl == 0: no expiration. Expired entries are evicted lazily on access.
    using ICacheManager::set;
    auto set(std::string const& key, std::string const& value, std::chrono::milliseconds ttl) -> void override;
    [[nodiscard]] auto has(std::string const& key) const -> bool override;
    [[nodiscard]] auto size() const -> std::size_t override;

private:
    struct Entry {
        std::string value{};
        std::optional<TimePoint> expires_at{};
        std::list<std::string>::iterator position{};
    };

    [[nodiscard]] auto now() const -> TimePoint;
    // Caller holds mutex_.
    auto purge_expired() const -> void;

    mutable std::mutex mutex_{};
    mutable std::unordered_map<std::string, Entry> store_{};
    mutable std::list<std::string>                 order_{};  // most recently used first
    std::function<TimePoint()> clock_{};
    std::size_t                max_entries_{k_default_max_entries};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_CACHE_INMEMORYCACHE_H_
