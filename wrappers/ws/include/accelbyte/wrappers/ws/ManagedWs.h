// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_WRAPPERS_WS_MANAGEDWS_H_
#define ACCELBYTE_WRAPPERS_WS_MANAGEDWS_H_

// AccelByte SDK
#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/WsError.h>
#include <accelbyte/SDK/WebSocket/WsReconnectPolicy.h>
#include <accelbyte/SDK/WebSocket/WsResilientConnection.h>

// STL
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>

namespace accelbyte::lobby { class LobbyWsService; }
namespace accelbyte::chat { class ChatWsService; }
namespace accelbyte::dshub { class DshubWsService; }
namespace accelbyte::watchdog { class WatchdogWsService; }

namespace accelbyte::wrappers {

/// A generated WS service over its own reconnecting connection (Porting Guide 6a).
///
/// service() is the generated service itself, so every notification bus, request method and with_*
/// setter is the generated one; this class adds reconnect with backoff and a fresh token
/// (WsResilientConnection), the heartbeat, is_connected() and the reconnect hooks.
///
/// @tparam TService Generated WS service type.
/// @note connect() is always explicit and nothing reconnects after disconnect().
/// @warning The service must not outlive the AccelByteInstance it was created from.
template <typename TService>
class ManagedWsService {
public:
    /// Creates the connection and the generated service over it.
    ///
    /// @param sdk Instance that owns the connection factory; the service must not outlive it.
    /// @param policy Reconnect policy of the connection.
    /// @param session_header The header that carries the service's session id. It is resent on every
    ///        reconnect (the server may issue a new id after the first connect, e.g. the Lobby session).
    ///        When empty, no headers factory is installed.
    /// @param is_bearer_attached false for services that carry no authorization (the AMS watchdog).
    ManagedWsService(
        AccelByteInstance& sdk,
        WsReconnectPolicy policy,
        std::string session_header = {},
        bool const is_bearer_attached = true)
        : conn_{sdk.create_websocket_connection(std::move(policy))}
        , service_{std::make_unique<TService>(*conn_, &sdk)}
    {
        if (!session_header.empty()) {
            auto* creds   = sdk.get_credentials();
            auto* service = service_.get();
            conn_->set_headers_factory([creds, service, session_header, is_bearer_attached]() -> Headers {
                Headers headers;
                if (is_bearer_attached) {
                    auto token = creds->get_valid_token();
                    if (!token.empty()) {
                        headers["Authorization"] = "Bearer " + token;
                    }
                }
                auto id = service->session_id();
                if (!id.empty()) {
                    headers[session_header] = id;
                }
                return headers;
            });
        }
    }

    /// Not copyable.
    ManagedWsService(ManagedWsService const&)                    = delete;
    /// Not movable.
    ManagedWsService(ManagedWsService&&)                         = delete;
    /// Not copy-assignable.
    auto operator=(ManagedWsService const&) -> ManagedWsService& = delete;
    /// Not move-assignable.
    auto operator=(ManagedWsService&&)      -> ManagedWsService& = delete;
    /// Closes the connection, which stops the reconnect loop, before the service goes away.
    ~ManagedWsService()
    {
        // Stop the reconnect loop before the service goes away.
        conn_->close();
    }

    /// Returns the generated service.
    /// @return The generated service itself: its notification buses, request methods and with_* setters.
    [[nodiscard]] auto service() -> TService& { return *service_; }

    /// Connects the service.
    ///
    /// @param extra_headers Extra headers passed to the generated service's connect().
    /// @note Always explicit: nothing connects on its own, and nothing reconnects after disconnect().
    auto connect(std::unordered_map<std::string, std::string> const& extra_headers = {}) -> void
    {
        service_->connect(extra_headers);
    }

    /// Closes the connection and stops reconnecting.
    /// @note Idempotent.
    auto disconnect() -> void { service_->disconnect(); }

    /// Tells whether the connection is up.
    /// @return true when the connection state is WSState::Connected.
    [[nodiscard]] auto is_connected() const -> bool { return conn_->get_state() == WSState::Connected; }
    /// Returns the current connection state.
    /// @return The state of the underlying connection.
    [[nodiscard]] auto get_state() const -> WSState { return conn_->get_state(); }

    /// Sets the listener fired before each scheduled reconnect.
    /// @param listener Listener to call.
    auto set_on_reconnect_attempt(WsReconnectAttemptListener listener) -> void
    {
        conn_->set_reconnect_attempt_listener(std::move(listener));
    }

    /// Sets the listener fired after an automatic reconnect succeeded.
    ///
    /// @param listener Listener to call.
    /// @note Not fired after the first connect, nor after an explicit disconnect() followed by connect().
    /// @note Runs on the connection's thread.
    auto set_on_reconnected(WsReconnectedListener listener) -> void
    {
        conn_->set_reconnected_listener(std::move(listener));
    }

    /// Sets the listener fired once per outage when the reconnect policy stops retrying.
    ///
    /// @param listener Listener to call.
    /// @note The policy stops on max attempts, total timeout, or a close code it does not retry.
    /// @note The connection stays closed until the next connect().
    auto set_on_gave_up(WsGaveUpListener listener) -> void
    {
        conn_->set_gave_up_listener(std::move(listener));
    }

    /// Sets the listener fired once per outage after the policy's massive-outage threshold.
    /// @param listener Listener to call.
    auto set_on_massive_outage(WsMassiveOutageListener listener) -> void
    {
        conn_->set_massive_outage_listener(std::move(listener));
    }

    /// Returns the underlying connection, for connect / close listeners.
    /// @return The WsResilientConnection of this service.
    [[nodiscard]] auto connection() -> WsResilientConnection& { return *conn_; }

private:
    // Declared first so it is destroyed last: the service removes its listener from it.
    std::unique_ptr<WsResilientConnection> conn_{};
    std::unique_ptr<TService>              service_{};

};

/// AMS watchdog lifecycle over a managed watchdog service (Porting Guide section 15).
///
/// The generated service resolves the DS id (with_ds_id, DS_ID, -dsid) and sends the messages; this
/// owns the orchestration: connect_and_ready(), the heartbeat ticker (runs only after ready, every
/// 15 s by default), and ready again after every reconnect (the heartbeat stops with the connection
/// and the AMS only keeps a DS that is ready).
class ManagedWatchdog {
public:
    /// Creates the lifecycle over a managed watchdog service.
    ///
    /// @param managed Managed watchdog service; held by reference, so it must outlive this object.
    /// @param options `ds_id` and `ams_heartbeat_interval_secs` are read from it; the heartbeat interval
    ///        changes from the default only when `ams_heartbeat_interval_secs` is greater than 0.
    explicit ManagedWatchdog(
        ManagedWsService<watchdog::WatchdogWsService>& managed,
        SdkOptions const& options = SdkOptions{});
    /// Not copyable.
    ManagedWatchdog(ManagedWatchdog const&)                    = delete;
    /// Not movable.
    ManagedWatchdog(ManagedWatchdog&&)                         = delete;
    /// Not copy-assignable.
    auto operator=(ManagedWatchdog const&) -> ManagedWatchdog& = delete;
    /// Not move-assignable.
    auto operator=(ManagedWatchdog&&)      -> ManagedWatchdog& = delete;
    /// Removes its connect and close listeners and stops the heartbeat.
    ~ManagedWatchdog();

    /// Connects, waits until the connection is up, then sends ready and waits for it to be handed to the transport.
    ///
    /// @param timeout Time budget for the connect and the ready together. Default 10 s.
    /// @return Empty on success, or a WsError (connect timeout, ready timeout, ready rejected, send failure).
    /// @note After success the heartbeat runs and ready is sent again after every reconnect.
    /// @note Failure (timeout, ready not sent) leaves the connection as it is.
    [[nodiscard]] auto connect_and_ready(std::chrono::milliseconds timeout = std::chrono::seconds{10})
        -> Expected<void, WsError>;

    /// Stops re-ready and heartbeat, closes the connection.
    /// @note Idempotent.
    auto disconnect() -> void;

    /// Sets the interval between heartbeats once ready.
    ///
    /// @param interval Interval between heartbeats. Default 15 s.
    /// @note Takes effect on the next ready.
    auto set_heartbeat_interval(std::chrono::milliseconds interval) -> void;
    /// Returns the interval between heartbeats once ready.
    /// @return The configured interval (default 15 s).
    [[nodiscard]] auto heartbeat_interval() const -> std::chrono::milliseconds;

    /// Returns the managed watchdog service this lifecycle runs over.
    /// @return The service passed to the constructor.
    [[nodiscard]] auto managed() -> ManagedWsService<watchdog::WatchdogWsService>& { return managed_; }

private:
    ManagedWsService<watchdog::WatchdogWsService>& managed_;
    std::atomic<bool>                              is_ready_{false};

    // Heartbeat: runs from a ready that was handed to the transport until close, disconnect or destruction.
    auto start_heartbeat() -> void;
    auto signal_heartbeat_stop() -> void;
    auto stop_heartbeat() -> void;

    // Applies the ds_id setting unless an id was given through with_ds_id.
    auto apply_ds_id_setting() -> void;

    std::string               ds_id_setting_{};
    std::chrono::milliseconds heartbeat_interval_{std::chrono::seconds{15}};
    mutable std::mutex        heartbeat_mutex_{};
    std::condition_variable   heartbeat_cv_{};
    std::thread               heartbeat_thread_{};
    bool                      heartbeat_stop_{true};
};

/// Entry point to the managed WebSocket services (Lobby, Chat, DS hub, Watchdog).
///
/// The services belong to the AccelByteInstance, not to the Ws object: each is created on the first
/// accessor call (from any Ws made on that instance) and every later call returns the same one.
///
/// @note A policy passed to an accessor is honoured by that first call only.
/// @note Defaults: the ws_reconnect_* options, for all four services.
class Ws {
public:
    /// Creates the accessor over an SDK instance.
    /// @param sdk Must be an AccelByteInstance (the connection factory is not on the interface).
    explicit Ws(IAccelByteInstance* sdk);
    /// Not copyable.
    Ws(Ws const&)                    = delete;
    /// Not movable.
    Ws(Ws&&)                         = delete;
    /// Not copy-assignable.
    auto operator=(Ws const&) -> Ws& = delete;
    /// Not move-assignable.
    auto operator=(Ws&&)      -> Ws& = delete;
    /// Destroys the accessor; the services belong to the instance and are not destroyed with it.
    ~Ws();

    /// Returns the managed Lobby service.
    /// @param policy Reconnect policy; honoured by the first call only. Default: the ws_reconnect_* options.
    /// @return The managed Lobby service of the instance.
    [[nodiscard]] auto lobby(std::optional<WsReconnectPolicy> policy = std::nullopt)
        -> ManagedWsService<lobby::LobbyWsService>&;
    /// Returns the managed Chat service.
    /// @param policy Reconnect policy; honoured by the first call only. Default: the ws_reconnect_* options.
    /// @return The managed Chat service of the instance.
    [[nodiscard]] auto chat(std::optional<WsReconnectPolicy> policy = std::nullopt)
        -> ManagedWsService<chat::ChatWsService>&;
    /// Returns the managed DS hub service.
    /// @param policy Reconnect policy; honoured by the first call only. Default: the ws_reconnect_* options.
    /// @return The managed DS hub service of the instance.
    /// @note Call `service().with_server_id(id)` before connect().
    [[nodiscard]] auto dshub(std::optional<WsReconnectPolicy> policy = std::nullopt)
        -> ManagedWsService<dshub::DshubWsService>&;
    /// Returns the managed watchdog service.
    /// @param policy Reconnect policy; honoured by the first call only. Default: the ws_reconnect_* options.
    /// @return The managed watchdog service of the instance.
    /// @note Call `service().with_ds_id(id)` before connect().
    [[nodiscard]] auto watchdog(std::optional<WsReconnectPolicy> policy = std::nullopt)
        -> ManagedWsService<watchdog::WatchdogWsService>&;
    /// Returns the ready lifecycle over watchdog().
    /// @param policy Reconnect policy; honoured by the first watchdog call only.
    /// @return The ManagedWatchdog of the instance.
    [[nodiscard]] auto managed_watchdog(std::optional<WsReconnectPolicy> policy = std::nullopt)
        -> ManagedWatchdog&;

private:
    struct Services;   // defined in Ws.cpp; owned by the instance (get_or_create_attachment)
    AccelByteInstance* sdk_{nullptr};
    Services*          services_{nullptr};
};

} // namespace accelbyte::wrappers

#endif // !ACCELBYTE_WRAPPERS_WS_MANAGEDWS_H_
