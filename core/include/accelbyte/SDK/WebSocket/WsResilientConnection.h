// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_WEBSOCKET_WSRESILIENTCONNECTION_H_
#define ACCELBYTE_SDK_WEBSOCKET_WSRESILIENTCONNECTION_H_

#include <accelbyte/SDK/Interfaces/IScheduler.h>
#include <accelbyte/SDK/Interfaces/IWebSocketConnection.h>
#include <accelbyte/SDK/Types/HttpRequest.h>
#include <accelbyte/SDK/WebSocket/WsReconnectPolicy.h>

#include <atomic>
#include <chrono>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace accelbyte {

class IDebugger;

// Carried by the OnReconnectAttempt hook.
struct WsReconnectAttempt {
    int attempt{0};                          // 1-based count since the drop
    std::chrono::milliseconds next_delay{0}; // wait before this attempt runs
};

using WsReconnectAttemptListener = std::function<void(WsReconnectAttempt const&)>;
// Argument: how long the connection has been down.
using WsMassiveOutageListener = std::function<void(std::chrono::milliseconds)>;
// OnReconnected / OnGaveUp carry no payload.
using WsReconnectedListener = std::function<void()>;
using WsGaveUpListener      = std::function<void()>;

// Decorator that reconnects `inner` with backoff when it drops. Not part of
// IWebSocketConnection: wrap a transport in it where reconnect is wanted.
// Each reconnect attempt, the massive outage and the give-up are logged as warnings through `debugger`
// (optional, not owned; must outlive this object). Logs carry no tokens and no URLs.
class WsResilientConnection : public IWebSocketConnection {
public:
    WsResilientConnection(
        std::shared_ptr<IWebSocketConnection> inner,
        std::shared_ptr<IScheduler>           scheduler,
        WsReconnectPolicy                     policy,
        IDebugger*                            debugger = nullptr);

    WsResilientConnection(WsResilientConnection const&) = delete;
    WsResilientConnection(WsResilientConnection&&) = delete;
    auto operator=(WsResilientConnection const&) -> WsResilientConnection& = delete;
    auto operator=(WsResilientConnection&&) -> WsResilientConnection& = delete;
    ~WsResilientConnection() override;

    // Optional: called on reconnect to get fresh auth headers (e.g. refreshed token)
    auto set_headers_factory(std::function<Headers()> factory) -> void;

    // OnReconnectAttempt: fired before each scheduled reconnect.
    auto set_reconnect_attempt_listener(WsReconnectAttemptListener listener) -> void;
    // OnMassiveOutage: fired once per outage after policy.massive_outage_threshold.
    auto set_massive_outage_listener(WsMassiveOutageListener listener) -> void;
    // OnReconnected: fired after an automatic reconnect succeeded, once the connect listeners ran. Not fired
    // for the first connect, nor for a connect() that follows an explicit close().
    auto set_reconnected_listener(WsReconnectedListener listener) -> void;
    // OnGaveUp: fired once per outage when the policy stops retrying (max attempts, total timeout, or a
    // close code the policy does not retry), after the close listeners. Not fired for an explicit close().
    auto set_gave_up_listener(WsGaveUpListener listener) -> void;

    // IWebSocketConnection
    auto connect(std::string const& url, Headers const& headers,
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

private:
    using Clock = std::chrono::steady_clock;

    std::shared_ptr<IWebSocketConnection>    inner_{};
    std::shared_ptr<IScheduler>              scheduler_{};
    WsReconnectPolicy                        policy_{};
    IDebugger*                               debugger_{nullptr};
    std::function<Headers()>                 headers_factory_{};
    WsReconnectAttemptListener               attempt_listener_{};
    WsMassiveOutageListener                  outage_listener_{};
    WsReconnectedListener                    reconnected_listener_{};
    WsGaveUpListener                         gave_up_listener_{};
    bool                                     is_reconnecting_{false};   // an automatic reconnect attempt is in flight

    std::atomic<bool>                        is_manual_close_{false};
    std::uint64_t                            close_generation_{0};   // bumped by close(); guarded by mutex_
    int                                      attempts_{0};
    bool                                     is_reconnect_pending_{false};
    std::optional<Clock::time_point>         disconnected_since_{};
    bool                                     is_outage_reported_{false};
    std::string                              last_url_{};
    Headers                                  last_headers_{};
    std::function<void(Error const&)>        last_on_error_{};
    std::shared_ptr<ISchedulerHandle>        reconnect_handle_{};
    std::shared_ptr<ISchedulerHandle>        outage_handle_{};
    mutable std::mutex                       mutex_{};

    // Listener passthrough maps (keyed by string id)
    std::mutex                               listener_mutex_{};
    std::map<std::string, WSConnectListener> connect_listeners_{};
    std::map<std::string, WSMessageListener> message_listeners_{};
    std::map<std::string, WSErrorListener>   error_listeners_{};
    std::map<std::string, WSCloseListener>   close_listeners_{};

    auto on_inner_connect() -> void;
    auto on_inner_close(WSCloseInfo const& info) -> void;
    auto on_connect_failed(Error const& err) -> void;
    // Decide: schedule the next attempt or give up. `info` goes to close
    // listeners when giving up. Returns after scheduling or notifying.
    auto schedule_or_give_up(WSCloseInfo const& info) -> void;
    auto notify_close(WSCloseInfo const& info) -> void;
    // The policy stopped retrying: close listeners first, then the give-up listener. `reason` is logged.
    auto give_up(WSCloseInfo const& info, char const* reason) -> void;
    auto attempt_reconnect() -> void;
    auto report_massive_outage() -> void;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_WEBSOCKET_WSRESILIENTCONNECTION_H_
