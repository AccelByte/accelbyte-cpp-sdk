// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

#ifndef ACCELBYTE_SDK_WATCHDOG_WATCHDOG_WS_SERVICE_H_
#define ACCELBYTE_SDK_WATCHDOG_WATCHDOG_WS_SERVICE_H_

// STL
#include <atomic>
#include <chrono>
#include <cstdint>
#include <future>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>

// Third-party
#include <nlohmann/json.hpp>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IAccelByteInstance.h"
#include "accelbyte/SDK/Interfaces/IWebSocketConnection.h"
#include "accelbyte/SDK/Types/Expected.h"
#include "accelbyte/SDK/Types/WsError.h"
#include "accelbyte/SDK/WsUtil/AwesomeFormat.h"
#include "accelbyte/SDK/WsUtil/EventBus.h"
#include "accelbyte/SDK/WsUtil/LenientJson.h"

// Service message types (wire constants + message structs)
#include "watchdog_ws_message_types.h"

namespace accelbyte::watchdog {

// ── Request types ─────────────────────────────────────────────────────────────

struct ReadyRequest {
    std::string dsid{};
};

inline auto from_json(nlohmann::json const& j, ReadyRequest& o) -> void
{
    if (j.contains("dsid") && !j.at("dsid").is_null())
        o.dsid = j.at("dsid").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ReadyRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["dsid"] = o.dsid;
}

struct HeartbeatRequest {
};

inline auto from_json(nlohmann::json const& j, HeartbeatRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, HeartbeatRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct ClaimRequest {
    std::string session_id{};
};

inline auto from_json(nlohmann::json const& j, ClaimRequest& o) -> void
{
    if (j.contains("sessionId") && !j.at("sessionId").is_null())
        o.session_id = j.at("sessionId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ClaimRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["sessionId"] = o.session_id;
}

struct ResetSessionTimeoutRequest {
    std::optional<int32_t> new_timeout{};
};

inline auto from_json(nlohmann::json const& j, ResetSessionTimeoutRequest& o) -> void
{
    if (j.contains("new_timeout") && !j.at("new_timeout").is_null())
        o.new_timeout = ::accelbyte::ws_json::read_int<int32_t>(j.at("new_timeout"));
}

inline auto to_json(nlohmann::json& j, ResetSessionTimeoutRequest const& o) -> void
{
    j = nlohmann::json::object();
    if (o.new_timeout.has_value())
        j["new_timeout"] = o.new_timeout.value();
}

// ── Response types ────────────────────────────────────────────────────────────

// ── Notification types ────────────────────────────────────────────────────────

struct DrainNotif {
    std::optional<std::string> current_state{};
};

inline auto from_json(nlohmann::json const& j, DrainNotif& o) -> void
{
    if (j.contains("currentState") && !j.at("currentState").is_null())
        o.current_state = j.at("currentState").get<std::string>();
}

inline auto to_json(nlohmann::json& j, DrainNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.current_state.has_value())
        j["currentState"] = o.current_state.value();
}

// ── Void response sentinel (used when a request has no paired response type) ──

struct WsVoidResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, WsVoidResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

// ── Service class ─────────────────────────────────────────────────────────────

class WatchdogWsService {
public:
    explicit WatchdogWsService(
        IWebSocketConnection& conn,
        IAccelByteInstance* sdk = nullptr);

    WatchdogWsService(WatchdogWsService const&) = delete;
    auto operator=(WatchdogWsService const&) -> WatchdogWsService& = delete;
    WatchdogWsService(WatchdogWsService&&) = delete;
    auto operator=(WatchdogWsService&&) -> WatchdogWsService& = delete;
    ~WatchdogWsService();

    auto connect(std::unordered_map<std::string, std::string> const& extra_headers = {}) -> void;
    auto disconnect() -> void;
    // The session id the connect header carries: set by with_*(), or issued by the server.
    [[nodiscard]] auto session_id() const -> std::string;

    auto with_ds_id(std::string const& value) -> WatchdogWsService&;
    auto with_url(std::string const& url) -> WatchdogWsService&;

    // ── Notification buses (pub-sub) ─────────────────────────────────────────
    EventBus<Expected<DrainNotif, WsError>> on_drain_notif;

    // ── Request methods (future-based) ───────────────────────────────────────
    [[nodiscard]] auto send_ready(ReadyRequest const& req) -> std::future<WsVoidResponse>;
    [[nodiscard]] auto send_heartbeat() -> std::future<WsVoidResponse>;
    [[nodiscard]] auto send_claim(ClaimRequest const& req) -> std::future<WsVoidResponse>;
    [[nodiscard]] auto send_reset_session_timeout(ResetSessionTimeoutRequest const& req) -> std::future<WsVoidResponse>;

private:
    auto dispatch(std::string const& raw) -> void;

    // Never blocks: the returned future settles later (response, timeout, or service teardown).
    template <typename ResponseT>
    [[nodiscard]] auto send_request(
        std::string const& msg_type,
        nlohmann::json params,
        bool* sent = nullptr) -> std::future<ResponseT>;

    [[nodiscard]] auto build_ws_url() const -> std::string;

    IWebSocketConnection& conn_;
    IAccelByteInstance* sdk_{nullptr};

    mutable std::mutex session_mu_{};
    std::string session_id_{};

    // The heartbeat ticker is not here: it is orchestration, owned by the wrapper (ManagedWatchdog).
    [[nodiscard]] auto resolve_ds_id() const -> std::string;
    std::string override_url_{};
};

// ── send_request inline template ────────────────────────────────────────────

template <typename ResponseT>
auto WatchdogWsService::send_request(
    std::string const& msg_type,
    nlohmann::json params,
    bool* sent) -> std::future<ResponseT>
{
    // Keyed JSON: {"<type>": {<fields>}}. No ids and no acks, so the future settles once the frame
    // is handed to the transport.
    std::promise<ResponseT> result_promise;
    auto result_future = result_promise.get_future();

    nlohmann::json frame = nlohmann::json::object();
    frame[msg_type] = std::move(params);
    bool const is_sent = conn_.send(frame.dump());
    if (sent != nullptr) {
        *sent = is_sent;
    }
    if (is_sent) {
        result_promise.set_value(ResponseT{});
    } else {
        result_promise.set_exception(std::make_exception_ptr(
            std::runtime_error{msg_type + ": WebSocket send failed (not connected)"}));
    }
    return result_future;
}

} // namespace accelbyte::watchdog

#endif // !ACCELBYTE_SDK_WATCHDOG_WATCHDOG_WS_SERVICE_H_