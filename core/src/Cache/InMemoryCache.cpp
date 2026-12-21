// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Cache/InMemoryCache.h"

// STL
#include <mutex>
#include <utility>

namespace accelbyte {

InMemoryCache::InMemoryCache(std::function<TimePoint()> now, std::size_t max_entries)
    : clock_{std::move(now)}
    , max_entries_{max_entries > 0 ? max_entries : k_default_max_entries}
{
}

auto InMemoryCache::now() const -> TimePoint
{
    return clock_ ? clock_() : Clock::now();
}

auto InMemoryCache::purge_expired() const -> void
{
    auto current = now();
    for (auto it = store_.begin(); it != store_.end();) {
        if (it->second.expires_at.has_value() && *it->second.expires_at <= current) {
            order_.erase(it->second.position);
            it = store_.erase(it);
        } else {
            ++it;
        }
    }
}

auto InMemoryCache::get(std::string const& key) const -> std::optional<std::string>
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = store_.find(key);
    if (it == store_.end()) {
        return std::nullopt;
    }
    if (it->second.expires_at.has_value() && *it->second.expires_at <= now()) {
        order_.erase(it->second.position);
        store_.erase(it);
        return std::nullopt;
    }
    order_.splice(order_.begin(), order_, it->second.position);  // most recently used
    return it->second.value;
}

auto InMemoryCache::set(std::string const& key, std::string const& value) -> void
{
    set(key, value, std::chrono::milliseconds{0});
}

auto InMemoryCache::set(std::string const& key, std::string const& value, std::chrono::milliseconds ttl) -> void
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto existing = store_.find(key);
    if (existing != store_.end()) {
        order_.erase(existing->second.position);
        store_.erase(existing);
    }
    Entry entry;
    entry.value = value;
    if (ttl.count() > 0) {
        entry.expires_at = now() + ttl;
    }
    order_.push_front(key);
    entry.position = order_.begin();
    store_[key] = std::move(entry);
    while (store_.size() > max_entries_ && !order_.empty()) {
        store_.erase(order_.back());
        order_.pop_back();
    }
}

auto InMemoryCache::has(std::string const& key) const -> bool
{
    return get(key).has_value();
}

auto InMemoryCache::size() const -> std::size_t
{
    std::lock_guard<std::mutex> lock(mutex_);
    purge_expired();
    return store_.size();
}

auto InMemoryCache::remove(std::string const& key) -> void
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = store_.find(key);
    if (it != store_.end()) {
        order_.erase(it->second.position);
        store_.erase(it);
    }
}

auto InMemoryCache::clear() -> void
{
    std::lock_guard<std::mutex> lock(mutex_);
    store_.clear();
    order_.clear();
}

} // namespace accelbyte
