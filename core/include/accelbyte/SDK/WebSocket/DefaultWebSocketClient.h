// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_WEBSOCKET_DEFAULTWEBSOCKETCLIENT_H_
#define ACCELBYTE_SDK_WEBSOCKET_DEFAULTWEBSOCKETCLIENT_H_

#include <accelbyte/SDK/Interfaces/IWebSocketConnection.h>

#include <atomic>
#include <chrono>
#include <map>
#include <memory>
#include <mutex>

// IXWebSocket stays a private dependency: only forward-declared here.
namespace ix {
class WebSocket;
} // namespace ix

namespace accelbyte {

// Default RFC 6455 transport (IXWebSocket). One instance per service
// connection; hand it to a generated *WsService constructor, optionally behind
// a WsResilientConnection. No reconnect on its own.
class DefaultWebSocketClient : public IWebSocketConnection {
public:
    static constexpr std::chrono::milliseconds k_default_ping_interval{4000};

    // `ping_interval`: heartbeat ping period. IXWebSocket works in whole
    // seconds, so the interval is rounded up. 0 disables pings.
    explicit DefaultWebSocketClient(std::chrono::milliseconds ping_interval = k_default_ping_interval);
    DefaultWebSocketClient(DefaultWebSocketClient const&) = delete;
    DefaultWebSocketClient(DefaultWebSocketClient&&) = delete;
    auto operator=(DefaultWebSocketClient const&) -> DefaultWebSocketClient& = delete;
    auto operator=(DefaultWebSocketClient&&) -> DefaultWebSocketClient& = delete;
    ~DefaultWebSocketClient() override;

    auto connect(
        std::string const& url,
        std::unordered_map<std::string, std::string> const& headers,
        std::function<void(Error const&)> on_error) -> void override;

    [[nodiscard]] auto send(std::string const& text) -> bool override;
    [[nodiscard]] auto send_binary(std::vector<uint8_t> const& data) -> bool override;
    auto close() -> void override;
    [[nodiscard]] auto get_state() const -> WSState override;

    auto add_connect_listener(std::string const& id, WSConnectListener fn) -> void override;
    auto add_message_listener(std::string const& id, WSMessageListener fn) -> void override;
    auto add_error_listener(std::string const& id, WSErrorListener fn) -> void override;
    auto add_close_listener(std::string const& id, WSCloseListener fn) -> void override;
    auto remove_connect_listener(std::string const& id) -> void override;
    auto remove_message_listener(std::string const& id) -> void override;
    auto remove_error_listener(std::string const& id) -> void override;
    auto remove_close_listener(std::string const& id) -> void override;

    [[nodiscard]] auto ping_interval() const -> std::chrono::milliseconds;

private:
    std::unique_ptr<ix::WebSocket> ws_{};
    std::chrono::milliseconds ping_interval_{k_default_ping_interval};
    std::atomic<WSState> state_{WSState::Disconnected};

    std::mutex listener_mutex_{};
    std::map<std::string, WSConnectListener> connect_listeners_{};
    std::map<std::string, WSMessageListener> message_listeners_{};
    std::map<std::string, WSErrorListener> error_listeners_{};
    std::map<std::string, WSCloseListener> close_listeners_{};

    auto fire_connect() -> void;
    auto fire_message(WSMessage const& msg) -> void;
    auto fire_error(Error const& err) -> void;
    auto fire_close(WSCloseInfo const& info) -> void;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_WEBSOCKET_DEFAULTWEBSOCKETCLIENT_H_
