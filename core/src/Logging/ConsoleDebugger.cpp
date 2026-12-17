// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Logging/ConsoleDebugger.h"

// STL
#include <iostream>

namespace accelbyte {

ConsoleDebugger::ConsoleDebugger(LogLevel level) : level_{level} {}

auto ConsoleDebugger::set_level(LogLevel level) -> void {
    level_.store(level, std::memory_order_relaxed);
}

auto ConsoleDebugger::get_level() const -> LogLevel {
    return level_.load(std::memory_order_relaxed);
}

auto ConsoleDebugger::log(
    LogLevel msg_level,
    std::string const& prefix,
    std::string const& msg,
    std::vector<LogField> const& fields) -> void {
    if (msg_level < level_.load(std::memory_order_relaxed)) {
        return;
    }
    std::lock_guard<std::mutex> lock{mutex_};
    std::cout << "[" << prefix << "] " << msg;
    for (auto const& field : fields) {
        std::cout << " " << field.key << "=" << field.value;
    }
    std::cout << "\n";
}

auto ConsoleDebugger::trace(std::string const& msg, std::vector<LogField> const& fields) -> void {
    log(LogLevel::Trace, "TRACE", msg, fields);
}

auto ConsoleDebugger::debug(std::string const& msg, std::vector<LogField> const& fields) -> void {
    log(LogLevel::Debug, "DEBUG", msg, fields);
}

auto ConsoleDebugger::info(std::string const& msg, std::vector<LogField> const& fields) -> void {
    log(LogLevel::Info, "INFO", msg, fields);
}

auto ConsoleDebugger::warn(std::string const& msg, std::vector<LogField> const& fields) -> void {
    log(LogLevel::Warn, "WARN", msg, fields);
}

auto ConsoleDebugger::error(std::string const& msg, std::vector<LogField> const& fields) -> void {
    log(LogLevel::Error, "ERROR", msg, fields);
}

} // namespace accelbyte
