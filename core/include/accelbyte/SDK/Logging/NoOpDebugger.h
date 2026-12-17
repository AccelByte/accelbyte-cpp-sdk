// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_LOGGING_NOOPDEBUGGER_H_
#define ACCELBYTE_SDK_LOGGING_NOOPDEBUGGER_H_

// STL
#include <string>
#include <vector>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IDebugger.h"

namespace accelbyte {

class NoOpDebugger : public IDebugger {
public:
    auto trace(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto debug(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto info(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto warn(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto error(std::string const& msg, std::vector<LogField> const& fields = {}) -> void override;
    auto set_level(LogLevel level) -> void override;
    [[nodiscard]] auto get_level() const -> LogLevel override;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_LOGGING_NOOPDEBUGGER_H_
