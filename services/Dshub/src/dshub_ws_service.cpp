// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

// STL
#include <stdexcept>
#include <string>
#include <unordered_map>

// Third-party
#include <nlohmann/json.hpp>

// AccelByte SDK
#include "accelbyte/SDK/Http/HttpPipeline.h"
#include "accelbyte/SDK/Interfaces/IAccelByteInstance.h"
#include "accelbyte/SDK/Interfaces/IWebSocketConnection.h"

#include <accelbyte/services/Dshub/dshub_ws_service.h>

namespace accelbyte::dshub {

// ── Constructor / Destructor ──────────────────────────────────────────────────

DshubWsService::DshubWsService(
    IWebSocketConnection& conn,
    IAccelByteInstance* sdk)
    : conn_{conn}, sdk_{sdk}
{
    conn_.add_message_listener(
        "dshub::dispatch",
        [this](WSMessage const& msg) {
            if (msg.is_binary) {
                return;
            }
            dispatch(msg.text);
        });
}

DshubWsService::~DshubWsService()
{
    conn_.remove_message_listener("dshub::dispatch");
}

// ── Connection ────────────────────────────────────────────────────────────────

auto DshubWsService::connect(
    std::unordered_map<std::string, std::string> const& extra_headers) -> void
{
    std::unordered_map<std::string, std::string> headers;

    if (sdk_ != nullptr) {
        auto const token = sdk_->get_credentials()->get_valid_token();
        if (!token.empty()) {
            headers["Authorization"] = "Bearer " + token;
        }
    }

    if (!session_id_.empty()) {
        headers["X-Ab-ServerID"] = session_id_;
    }

    for (auto const& [k, v] : extra_headers) {
        headers[k] = v;
    }

    std::string const url = build_ws_url();
    conn_.connect(url, headers, nullptr);
}

auto DshubWsService::disconnect() -> void
{
    conn_.close();
}

auto DshubWsService::session_id() const -> std::string
{
    std::lock_guard<std::mutex> lk{session_mu_};
    return session_id_;
}

auto DshubWsService::with_server_id(std::string const& value) -> DshubWsService&
{
    std::lock_guard<std::mutex> lk{session_mu_};
    session_id_ = value;
    return *this;
}

// ── Dispatcher ────────────────────────────────────────────────────────────────

auto DshubWsService::dispatch(std::string const& raw) -> void
{
    nlohmann::json j;
    try {
        j = nlohmann::json::parse(raw);
    } catch (...) {
        return;
    }

    // Correlated response — frame contains "id" matching a pending request
    std::string const topic = j.value("topic", std::string{});
    // Frames wrap the message fields in "payload": {"topic":"...","payload":{...}}.
    // Fall back to the envelope itself for frames without one.
    nlohmann::json const payload = j.contains("payload") ? j.at("payload") : j;

    if (topic == DshubMsgTypes::k_connected_notif) {
        ConnectedNotif n;
        try {
            from_json(payload, n);
        } catch (std::exception const& e) {
            on_connected_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_connected_notif.publish(std::move(n));
        return;
    }
    if (topic == DshubMsgTypes::k_disconnected_notif) {
        DisconnectedNotif n;
        try {
            from_json(payload, n);
        } catch (std::exception const& e) {
            on_disconnected_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_disconnected_notif.publish(std::move(n));
        return;
    }
    if (topic == DshubMsgTypes::k_server_claimed_notif) {
        ServerClaimedNotif n;
        try {
            from_json(payload, n);
        } catch (std::exception const& e) {
            on_server_claimed_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_server_claimed_notif.publish(std::move(n));
        return;
    }
    if (topic == DshubMsgTypes::k_backfill_proposal_notif) {
        BackfillProposalNotif n;
        try {
            from_json(payload, n);
        } catch (std::exception const& e) {
            on_backfill_proposal_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_backfill_proposal_notif.publish(std::move(n));
        return;
    }
    if (topic == DshubMsgTypes::k_session_member_changed_notif) {
        SessionMemberChangedNotif n;
        try {
            from_json(payload, n);
        } catch (std::exception const& e) {
            on_session_member_changed_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_member_changed_notif.publish(std::move(n));
        return;
    }
    if (topic == DshubMsgTypes::k_session_ended_notif) {
        SessionEndedNotif n;
        try {
            from_json(payload, n);
        } catch (std::exception const& e) {
            on_session_ended_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_ended_notif.publish(std::move(n));
        return;
    }
    if (topic == DshubMsgTypes::k_session_server_secret_notif) {
        SessionServerSecretNotif n;
        try {
            from_json(payload, n);
        } catch (std::exception const& e) {
            on_session_server_secret_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_server_secret_notif.publish(std::move(n));
        return;
    }
    if (topic == DshubMsgTypes::k_backfill_ticket_expire_notif) {
        BackfillTicketExpireNotif n;
        try {
            from_json(payload, n);
        } catch (std::exception const& e) {
            on_backfill_ticket_expire_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_backfill_ticket_expire_notif.publish(std::move(n));
        return;
    }
}

// ── URL builder ───────────────────────────────────────────────────────────────

auto DshubWsService::build_ws_url() const -> std::string
{
    if (sdk_ == nullptr) {
        return "/dshub";
    }
    auto base = sdk_->get_config()->get_base_url();
    while (!base.empty() && base.back() == '/') {
        base.pop_back();
    }
    // service_urls override (Settings-Spec section 4): same rule as REST, WebSocket scheme.
    // The scheme is derived from the parsed URL by the core (https to wss; plain http to ws on a loopback host only).
    auto const url = websocket_url(resolve_service_url_for(sdk_->get_http_client(), base + "/dshub", true));
    if (url.compare(0, 4, "wss:") == 0 || url.compare(0, 3, "ws:") == 0) {
        return url;
    }
    throw std::runtime_error{"dshub WS: base URL must use https (got: " + base + ")"};
}

// ── Request method implementations ───────────────────────────────────────────

} // namespace accelbyte::dshub