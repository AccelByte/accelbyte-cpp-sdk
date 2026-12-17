// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Cache/NoOpCache.h"

namespace accelbyte {

auto NoOpCache::get(std::string const& key) const -> std::optional<std::string>
{
    return std::nullopt;
}

auto NoOpCache::set(std::string const& key, std::string const& value) -> void
{
}

auto NoOpCache::remove(std::string const& key) -> void
{
}

auto NoOpCache::clear() -> void
{
}

auto NoOpCache::set(std::string const& /*key*/, std::string const& /*value*/, std::chrono::milliseconds /*ttl*/) -> void
{
}

auto NoOpCache::has(std::string const& /*key*/) const -> bool
{
    return false;
}

auto NoOpCache::size() const -> std::size_t
{
    return 0;
}

} // namespace accelbyte
