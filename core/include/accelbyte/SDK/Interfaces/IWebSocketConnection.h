// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_IWEBSOCKETCONNECTION_H_
#define ACCELBYTE_SDK_INTERFACES_IWEBSOCKETCONNECTION_H_

// STL
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

// AccelByte SDK
#include "accelbyte/SDK/Types/Error.h"
#include "accelbyte/SDK/Types/Listeners.h"
#include "accelbyte/SDK/Types/WSMessage.h"

namespace accelbyte {

class IWebSocketConnection {
public:
    virtual ~IWebSocketConnection() = default;

    virtual auto connect(
        std::string const& url,
        std::unordered_map<std::string, std::string> const& headers,
        std::function<void(Error const&)> on_error) -> void = 0;
    [[nodiscard]] virtual auto send(std::string const& text) -> bool = 0;
    [[nodiscard]] virtual auto send_binary(std::vector<uint8_t> const& data) -> bool = 0;
    virtual auto close() -> void = 0;
    [[nodiscard]] virtual auto get_state() const -> WSState = 0;
    virtual auto add_connect_listener(std::string const& id, WSConnectListener fn) -> void = 0;
    virtual auto remove_connect_listener(std::string const& id) -> void = 0;
    virtual auto add_message_listener(std::string const& id, WSMessageListener fn) -> void = 0;
    virtual auto remove_message_listener(std::string const& id) -> void = 0;
    virtual auto add_error_listener(std::string const& id, WSErrorListener fn) -> void = 0;
    virtual auto remove_error_listener(std::string const& id) -> void = 0;
    virtual auto add_close_listener(std::string const& id, WSCloseListener fn) -> void = 0;
    virtual auto remove_close_listener(std::string const& id) -> void = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_IWEBSOCKETCONNECTION_H_
