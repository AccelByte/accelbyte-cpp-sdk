// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_LOGGING_CONSOLEDEBUGGER_H_
#define ACCELBYTE_SDK_LOGGING_CONSOLEDEBUGGER_H_

// STL
#include <atomic>
#include <mutex>
#include <string>
#include <vector>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IDebugger.h"
#include "accelbyte/SDK/Types/LogField.h"

namespace accelbyte {

class ConsoleDebugger : public IDebugger {
public:
    explicit ConsoleDebugger(LogLevel level = LogLevel::Warn);

    ConsoleDebugger(ConsoleDebugger const&) = delete;
    ConsoleDebugger(ConsoleDebugger&&) = delete;
    auto operator=(ConsoleDebugger const&) -> ConsoleDebugger& = delete;
    auto operator=(ConsoleDebugger&&) -> ConsoleDebugger& = delete;
    ~ConsoleDebugger() override = default;

    auto trace(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto debug(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto info(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto warn(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto error(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto set_level(LogLevel level) -> void override;
    [[nodiscard]] auto get_level() const -> LogLevel override;

private:
    auto log(
        LogLevel msg_level,
        std::string const& prefix,
        std::string const& msg,
        std::vector<LogField> const& fields) -> void;

    std::atomic<LogLevel> level_{LogLevel::Warn};
    std::mutex mutex_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_LOGGING_CONSOLEDEBUGGER_H_
