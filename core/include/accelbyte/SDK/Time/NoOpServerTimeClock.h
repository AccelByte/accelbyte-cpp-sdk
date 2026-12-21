// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TIME_NOOPSERVERTIMECLOCK_H_
#define ACCELBYTE_SDK_TIME_NOOPSERVERTIMECLOCK_H_

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/ServerTimeClock.h"

// STL
#include <chrono>
#include <optional>
#include <string>

namespace accelbyte {

class NoOpServerTimeClock : public ServerTimeClock {
public:
    auto now() -> std::chrono::system_clock::time_point override
    {
        return std::chrono::system_clock::now();
    }

    auto sync(std::string const& /*base_url*/) -> bool override
    {
        return true;
    }

    auto is_synced() const -> bool override
    {
        return true;
    }

    auto last_synced_at() const -> std::optional<std::chrono::system_clock::time_point> override
    {
        return std::chrono::system_clock::now();
    }
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TIME_NOOPSERVERTIMECLOCK_H_
