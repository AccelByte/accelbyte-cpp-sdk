// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Logging/NoOpDebugger.h"

namespace accelbyte {

auto NoOpDebugger::trace(std::string const& msg, std::vector<LogField> const& fields) -> void
{
}

auto NoOpDebugger::debug(std::string const& msg, std::vector<LogField> const& fields) -> void
{
}

auto NoOpDebugger::info(std::string const& msg, std::vector<LogField> const& fields) -> void
{
}

auto NoOpDebugger::warn(std::string const& msg, std::vector<LogField> const& fields) -> void
{
}

auto NoOpDebugger::error(std::string const& msg, std::vector<LogField> const& fields) -> void
{
}

auto NoOpDebugger::set_level(LogLevel level) -> void
{
}

auto NoOpDebugger::get_level() const -> LogLevel
{
    return LogLevel::Off;
}

} // namespace accelbyte
