// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

// STL
#include <mutex>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <string>
#include <unordered_map>

// Third-party
#include <nlohmann/json.hpp>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IAccelByteInstance.h"
#include "accelbyte/SDK/Interfaces/IWebSocketConnection.h"

#include <accelbyte/services/Watchdog/watchdog_ws_service.h>

#if defined(_WIN32)
#include <stdlib.h>
#endif

namespace {

// Watchdog protocol: DS_ID env var, or -dsid <id> / -dsid=<id> on the command line.
constexpr char const* k_ds_id_env = "DS_ID";
constexpr char const* k_watchdog_url_env = "AMS_WATCHDOG_URL";
// The watchdog agent is a local process that serves plain ws on loopback only, so there is no TLS to use.
// nosemgrep: detect-insecure-websocket
constexpr char const* k_watchdog_default_url = "ws://localhost:5555/watchdog";

[[nodiscard]] auto env_value(char const* name) -> std::string
{
    char const* value = std::getenv(name);
    return value != nullptr ? std::string{value} : std::string{};
}

[[nodiscard]] auto command_line_args() -> std::vector<std::string>
{
    std::vector<std::string> args;
#if defined(_WIN32)
    for (int i = 1; i < __argc; ++i) {
        args.emplace_back(__argv[i]);
    }
#else
    std::ifstream in{"/proc/self/cmdline", std::ios::binary};
    std::string arg;
    bool is_first = true;
    while (std::getline(in, arg, '\0')) {
        if (!is_first) {
            args.push_back(arg);
        }
        is_first = false;
    }
#endif
    return args;
}

[[nodiscard]] auto ds_id_from_command_line() -> std::string
{
    constexpr char const* k_flag = "-dsid";
    auto const args = command_line_args();
    for (std::size_t i = 0; i < args.size(); ++i) {
        if (args[i] == k_flag && i + 1 < args.size()) {
            return args[i + 1];
        }
        std::string const prefix = std::string{k_flag} + "=";
        if (args[i].compare(0, prefix.size(), prefix) == 0) {
            return args[i].substr(prefix.size());
        }
    }
    return {};
}

} // namespace

namespace accelbyte::watchdog {

// ── Constructor / Destructor ──────────────────────────────────────────────────

WatchdogWsService::WatchdogWsService(
    IWebSocketConnection& conn,
    IAccelByteInstance* sdk)
    : conn_{conn}, sdk_{sdk}
{
    conn_.add_message_listener(
        "watchdog::dispatch",
        [this](WSMessage const& msg) {
            if (msg.is_binary) {
                return;
            }
            dispatch(msg.text);
        });
}

WatchdogWsService::~WatchdogWsService()
{
    conn_.remove_message_listener("watchdog::dispatch");
}

// ── Connection ────────────────────────────────────────────────────────────────

auto WatchdogWsService::connect(
    std::unordered_map<std::string, std::string> const& extra_headers) -> void
{
    std::unordered_map<std::string, std::string> headers;

    // Watchdog is local to the DS and carries no authorization: only the DS id identifies it.
    if (auto const ds_id = resolve_ds_id(); !ds_id.empty()) {
        headers["ams-dsid"] = ds_id;
    }

    for (auto const& [k, v] : extra_headers) {
        headers[k] = v;
    }

    std::string const url = override_url_.empty() ? build_ws_url() : override_url_;
    conn_.connect(url, headers, nullptr);
}

auto WatchdogWsService::disconnect() -> void
{
    conn_.close();
}

auto WatchdogWsService::session_id() const -> std::string
{
    return resolve_ds_id();
}

auto WatchdogWsService::with_ds_id(std::string const& value) -> WatchdogWsService&
{
    std::lock_guard<std::mutex> lk{session_mu_};
    session_id_ = value;
    return *this;
}

auto WatchdogWsService::with_url(std::string const& url) -> WatchdogWsService&
{
    override_url_ = url;
    return *this;
}

// ── Dispatcher ────────────────────────────────────────────────────────────────

auto WatchdogWsService::dispatch(std::string const& raw) -> void
{
    nlohmann::json j;
    try {
        j = nlohmann::json::parse(raw);
    } catch (...) {
        return;
    }
    if (!j.is_object() || j.empty())
        return;
    std::string const key = j.begin().key();
    nlohmann::json const& val = j.begin().value();

    // Keyed JSON carries no request ids: frames are notifications only.

    if (key == WatchdogMsgTypes::k_drain_notif) {
        DrainNotif n;
        try {
            from_json(val, n);
        } catch (std::exception const& e) {
            on_drain_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_drain_notif.publish(std::move(n));
        return;
    }
}

// ── URL builder ───────────────────────────────────────────────────────────────

auto WatchdogWsService::build_ws_url() const -> std::string
{
    // The watchdog is a local process, never behind the AGS base URL (no https requirement).
    if (auto const url = env_value(k_watchdog_url_env); !url.empty()) {
        return url;
    }
    return k_watchdog_default_url;
}

// ── Request method implementations ───────────────────────────────────────────

auto WatchdogWsService::send_ready(ReadyRequest const& req) -> std::future<WsVoidResponse>
{
    nlohmann::json params;
    to_json(params, req);
    // WithDsId / DS_ID / -dsid fill in the id when the request carries none.
    if (req.dsid.empty()) {
        params["dsid"] = resolve_ds_id();
    }
    return send_request<WsVoidResponse>("ready", std::move(params));
}

auto WatchdogWsService::send_heartbeat() -> std::future<WsVoidResponse>
{
    return send_request<WsVoidResponse>("heartbeat", nlohmann::json::object());
}

auto WatchdogWsService::send_claim(ClaimRequest const& req) -> std::future<WsVoidResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<WsVoidResponse>("claim", std::move(params));
}

auto WatchdogWsService::send_reset_session_timeout(ResetSessionTimeoutRequest const& req) -> std::future<WsVoidResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<WsVoidResponse>("reset_session_timeout", std::move(params));
}

auto WatchdogWsService::resolve_ds_id() const -> std::string
{
    {
        std::lock_guard<std::mutex> lk{session_mu_};
        if (!session_id_.empty()) {
            return session_id_;
        }
    }
    if (auto id = env_value(k_ds_id_env); !id.empty()) {
        return id;
    }
    return ds_id_from_command_line();
}

} // namespace accelbyte::watchdog