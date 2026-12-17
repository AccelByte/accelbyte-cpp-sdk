// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_IDEBUGGER_H_
#define ACCELBYTE_SDK_INTERFACES_IDEBUGGER_H_

// STL
#include <string>
#include <vector>

// AccelByte SDK
#include "accelbyte/SDK/Types/LogField.h"

namespace accelbyte {

class IDebugger {
public:
    virtual ~IDebugger() = default;

    virtual auto trace(std::string const& msg, std::vector<LogField> const& fields = {}) -> void = 0;
    virtual auto debug(std::string const& msg, std::vector<LogField> const& fields = {}) -> void = 0;
    virtual auto info(std::string const& msg, std::vector<LogField> const& fields = {}) -> void = 0;
    virtual auto warn(std::string const& msg, std::vector<LogField> const& fields = {}) -> void = 0;
    virtual auto error(std::string const& msg, std::vector<LogField> const& fields = {}) -> void = 0;
    virtual auto set_level(LogLevel level) -> void = 0;
    [[nodiscard]] virtual auto get_level() const -> LogLevel = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_IDEBUGGER_H_
