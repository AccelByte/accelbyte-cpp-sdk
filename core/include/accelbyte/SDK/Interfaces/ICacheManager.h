// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_ICACHEMANAGER_H_
#define ACCELBYTE_SDK_INTERFACES_ICACHEMANAGER_H_

// STL
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace accelbyte {

class ICacheManager {
public:
    virtual ~ICacheManager() = default;

    [[nodiscard]] virtual auto get(std::string const& key) const -> std::optional<std::string> = 0;
    virtual auto set(std::string const& key, std::string const& value) -> void = 0;
    virtual auto remove(std::string const& key) -> void = 0;
    virtual auto clear() -> void = 0;

    // --- Swappable-Interfaces section 6 additions. Non-pure with defaults so
    // existing implementations keep compiling; override what you can do better.

    // `ttl` of 0 means no expiration. The default ignores the ttl and stores
    // without expiry: a cache that cannot expire entries must override this.
    virtual auto set(std::string const& key, std::string const& value, std::chrono::milliseconds ttl) -> void {
        static_cast<void>(ttl);
        set(key, value);
    }

    // Missing or expired key: false, never an error.
    [[nodiscard]] virtual auto has(std::string const& key) const -> bool {
        return get(key).has_value();
    }

    // Number of live (not expired) entries. The default reports 0 (unknown).
    [[nodiscard]] virtual auto size() const -> std::size_t {
        return 0;
    }

    // Values are raw bytes; std::string is binary safe. These are conveniences
    // over get()/set() for callers that work with byte vectors.
    [[nodiscard]] auto get_bytes(std::string const& key) const -> std::optional<std::vector<uint8_t>> {
        auto value = get(key);
        if (!value.has_value()) {
            return std::nullopt;
        }
        return std::vector<uint8_t>(value->begin(), value->end());
    }

    auto set_bytes(
        std::string const& key,
        std::vector<uint8_t> const& value,
        std::chrono::milliseconds ttl = std::chrono::milliseconds{0}) -> void {
        set(key, std::string(value.begin(), value.end()), ttl);
    }
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_ICACHEMANAGER_H_
