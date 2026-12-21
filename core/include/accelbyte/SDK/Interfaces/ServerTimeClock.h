// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_SERVERTIMECLOCK_H_
#define ACCELBYTE_SDK_INTERFACES_SERVERTIMECLOCK_H_

// STL
#include <chrono>
#include <optional>
#include <string>

namespace accelbyte {

class ServerTimeClock {
public:
    virtual ~ServerTimeClock() = default;

    [[nodiscard]] virtual auto now() -> std::chrono::system_clock::time_point = 0;
    virtual auto sync(std::string const& base_url) -> bool = 0;
    [[nodiscard]] virtual auto is_synced() const -> bool = 0;
    [[nodiscard]] virtual auto last_synced_at() const -> std::optional<std::chrono::system_clock::time_point> = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_SERVERTIMECLOCK_H_
