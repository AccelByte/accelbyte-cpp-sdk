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
#include "accelbyte/SDK/WsUtil/AwesomeFormat.h"

#include <accelbyte/services/Lobby/lobby_ws_service.h>

namespace accelbyte::lobby {

// ── Constructor / Destructor ──────────────────────────────────────────────────

LobbyWsService::LobbyWsService(
    IWebSocketConnection& conn,
    IAccelByteInstance* sdk)
    : conn_{conn}, sdk_{sdk}
{
    conn_.add_message_listener(
        "lobby::dispatch",
        [this](WSMessage const& msg) {
            if (msg.is_binary) {
                return;
            }
            dispatch(msg.text);
        });
}

LobbyWsService::~LobbyWsService()
{
    conn_.remove_message_listener("lobby::dispatch");
    {
        // Settle every in-flight request so no caller waits for its timeout.
        std::lock_guard<std::mutex> lk{pending_mu_};
        for (auto const& entry : pending_) {
            entry.second.reject(std::make_exception_ptr(
                std::runtime_error{"lobby WS service destroyed before the response arrived"}));
        }
        pending_.clear();
    }
}

// ── Connection ────────────────────────────────────────────────────────────────

auto LobbyWsService::connect(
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
        headers["X-Ab-LobbySessionId"] = session_id_;
    }

    for (auto const& [k, v] : extra_headers) {
        headers[k] = v;
    }

    std::string const url = build_ws_url();
    conn_.connect(url, headers, nullptr);
}

auto LobbyWsService::disconnect() -> void
{
    conn_.close();
}

auto LobbyWsService::session_id() const -> std::string
{
    std::lock_guard<std::mutex> lk{session_mu_};
    return session_id_;
}

// ── Dispatcher ────────────────────────────────────────────────────────────────

auto LobbyWsService::dispatch(std::string const& raw) -> void
{
    auto opt = awesome_format::parse(raw);
    if (!opt.has_value()) {
        return;
    }
    auto const& msg = opt.value();

    // Correlated response — settle the pending request
    if (msg.id >= 0) {
        std::unique_lock<std::mutex> lk{pending_mu_};
        auto it = pending_.find(msg.id);
        if (it != pending_.end()) {
            nlohmann::json j = nlohmann::json::object();
            for (auto const& [k, v] : msg.fields) {
                // AwesomeFormat sends all values as strings. Coerce JSON objects and
                // "[a,b,]" lists to typed JSON so that from_json type checks pass.
                if (!v.empty() && v.front() == '{') {
                    // JSON object blob: parse directly
                    try {
                        j[k] = nlohmann::json::parse(v);
                        continue;
                    } catch (...) {
                    }
                } else if (!v.empty() && v.front() == '[') {
                    // AwesomeFormat array "[elem1,elem2,]" is NOT valid JSON: split manually
                    std::string inner = v.substr(1);
                    if (!inner.empty() && inner.back() == ']')
                        inner.pop_back();
                    nlohmann::json arr = nlohmann::json::array();
                    // The lobby joins some lists with ", ": drop the blanks around each element.
                    auto const trim_blanks = [](std::string const& s) {
                        auto const b = s.find_first_not_of(" 	");
                        if (b == std::string::npos)
                            return std::string{};
                        return s.substr(b, s.find_last_not_of(" 	") - b + 1);
                    };
                    std::string::size_type start = 0;
                    std::string::size_type pos;
                    while ((pos = inner.find(',', start)) != std::string::npos) {
                        auto elem = trim_blanks(inner.substr(start, pos - start));
                        if (!elem.empty())
                            arr.push_back(elem);
                        start = pos + 1;
                    }
                    auto last = trim_blanks(inner.substr(start));
                    if (!last.empty())
                        arr.push_back(last);
                    j[k] = std::move(arr);
                    continue;
                }
                j[k] = v;
            }
            j["code"] = msg.code;
            j["id"] = msg.id;
            auto const pending = std::move(it->second);
            pending_.erase(it);
            lk.unlock();
            pending.resolve(j);
            return;
        }
    }

    // Unsolicited notification — build json and publish to EventBus
    nlohmann::json jf = nlohmann::json::object();
    for (auto const& [k, v] : msg.fields) {
        jf[k] = v;
    }

    if (msg.type == LobbyMsgTypes::k_accept_friends_notif) {
        AcceptFriendsNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_accept_friends_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_accept_friends_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_block_player_notif) {
        BlockPlayerNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_block_player_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_block_player_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_cancel_friends_notif) {
        CancelFriendsNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_cancel_friends_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_cancel_friends_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_channel_chat_notif) {
        ChannelChatNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_channel_chat_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_channel_chat_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_connect_notif) {
        ConnectNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_connect_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        {
            auto const sid = n.lobby_session_id.value_or(std::string{});
            if (!sid.empty()) {
                std::lock_guard<std::mutex> lk{session_mu_};
                session_id_ = sid;
            }
        }
        on_connect_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_disconnect_notif) {
        DisconnectNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_disconnect_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_disconnect_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_ds_notif) {
        DsNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_ds_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        {
            auto const sid = n.session_id.value_or(std::string{});
            if (!sid.empty()) {
                std::lock_guard<std::mutex> lk{session_mu_};
                session_id_ = sid;
            }
        }
        on_ds_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_error_notif) {
        ErrorNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_error_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_error_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_heartbeat) {
        Heartbeat n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_heartbeat.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_heartbeat.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_matchmaking_notif) {
        MatchmakingNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_matchmaking_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_matchmaking_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_message_notif) {
        MessageNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_message_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_message_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_message_session_notif) {
        MessageSessionNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_message_session_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_message_session_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_chat_notif) {
        PartyChatNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_chat_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_chat_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_connect_notif) {
        PartyConnectNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_connect_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_connect_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_data_update_notif) {
        PartyDataUpdateNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_data_update_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_data_update_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_disconnect_notif) {
        PartyDisconnectNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_disconnect_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_disconnect_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_get_invited_notif) {
        PartyGetInvitedNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_get_invited_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_get_invited_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_invite_notif) {
        PartyInviteNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_invite_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_invite_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_join_notif) {
        PartyJoinNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_join_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_join_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_kick_notif) {
        PartyKickNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_kick_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_kick_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_leave_notif) {
        PartyLeaveNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_leave_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_leave_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_notif) {
        PartyNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_party_reject_notif) {
        PartyRejectNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_party_reject_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_party_reject_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_personal_chat_notif) {
        PersonalChatNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_personal_chat_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_personal_chat_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_reject_friends_notif) {
        RejectFriendsNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_reject_friends_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_reject_friends_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_rematchmaking_notif) {
        RematchmakingNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_rematchmaking_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_rematchmaking_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_request_friends_notif) {
        RequestFriendsNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_request_friends_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_request_friends_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_set_ready_consent_notif) {
        SetReadyConsentNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_set_ready_consent_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_set_ready_consent_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_set_reject_consent_notif) {
        SetRejectConsentNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_set_reject_consent_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_set_reject_consent_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_shutdown_notif) {
        ShutdownNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_shutdown_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_shutdown_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_signaling_p2p_notif) {
        SignalingP2PNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_signaling_p2p_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_signaling_p2p_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_system_components_status) {
        SystemComponentsStatus n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_system_components_status.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_system_components_status.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_unblock_player_notif) {
        UnblockPlayerNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_unblock_player_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_unblock_player_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_unfriend_notif) {
        UnfriendNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_unfriend_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_unfriend_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_user_banned_notification) {
        UserBannedNotification n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_user_banned_notification.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_user_banned_notification.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_user_status_notif) {
        UserStatusNotif n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_user_status_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_user_status_notif.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_user_unbanned_notification) {
        UserUnbannedNotification n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_user_unbanned_notification.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_user_unbanned_notification.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_party_invited) {
        SessionV2PartyInvited n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_party_invited.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_party_invited.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_party_joined) {
        SessionV2PartyJoined n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_party_joined.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_party_joined.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_party_members_changed) {
        SessionV2PartyMembersChanged n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_party_members_changed.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_party_members_changed.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_party_rejected) {
        SessionV2PartyRejected n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_party_rejected.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_party_rejected.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_party_cancelled) {
        SessionV2PartyCancelled n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_party_cancelled.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_party_cancelled.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_party_kicked) {
        SessionV2PartyKicked n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_party_kicked.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_party_kicked.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_party_updated) {
        SessionV2PartyUpdated n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_party_updated.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_party_updated.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_game_invited) {
        SessionV2GameInvited n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_game_invited.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_game_invited.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_game_joined) {
        SessionV2GameJoined n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_game_joined.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_game_joined.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_game_kicked) {
        SessionV2GameKicked n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_game_kicked.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_game_kicked.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_game_rejected) {
        SessionV2GameRejected n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_game_rejected.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_game_rejected.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_game_members_changed) {
        SessionV2GameMembersChanged n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_game_members_changed.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_game_members_changed.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_game_updated) {
        SessionV2GameUpdated n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_game_updated.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_game_updated.publish(std::move(n));
        return;
    }
    if (msg.type == LobbyMsgTypes::k_session_v2_game_ended) {
        SessionV2GameEnded n;
        try {
            from_json(jf, n);
        } catch (std::exception const& e) {
            on_session_v2_game_ended.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_session_v2_game_ended.publish(std::move(n));
        return;
    }
}

// ── URL builder ───────────────────────────────────────────────────────────────

auto LobbyWsService::build_ws_url() const -> std::string
{
    if (sdk_ == nullptr) {
        return "/lobby/";
    }
    auto base = sdk_->get_config()->get_base_url();
    while (!base.empty() && base.back() == '/') {
        base.pop_back();
    }
    // service_urls override (Settings-Spec section 4): same rule as REST, WebSocket scheme.
    // The scheme is derived from the parsed URL by the core (https to wss; plain http to ws on a loopback host only).
    auto const url = websocket_url(resolve_service_url_for(sdk_->get_http_client(), base + "/lobby/", true));
    if (url.compare(0, 4, "wss:") == 0 || url.compare(0, 3, "ws:") == 0) {
        return url;
    }
    throw std::runtime_error{"lobby WS: base URL must use https (got: " + base + ")"};
}

// ── Request method implementations ───────────────────────────────────────────

auto LobbyWsService::send_accept_friends(AcceptFriendsRequest const& req) -> std::future<AcceptFriendsResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["friendId"] = req.friend_id;
    return send_request<AcceptFriendsResponse>("acceptFriendsRequest", std::move(fields));
}

auto LobbyWsService::send_block_player(BlockPlayerRequest const& req) -> std::future<BlockPlayerResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["blockedUserId"] = req.blocked_user_id;
    fields["namespace"] = req.namespace_;
    return send_request<BlockPlayerResponse>("blockPlayerRequest", std::move(fields));
}

auto LobbyWsService::send_cancel_friends(CancelFriendsRequest const& req) -> std::future<CancelFriendsResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["friendId"] = req.friend_id;
    return send_request<CancelFriendsResponse>("cancelFriendsRequest", std::move(fields));
}

auto LobbyWsService::send_cancel_matchmaking(CancelMatchmakingRequest const& req) -> std::future<CancelMatchmakingResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["gameMode"] = req.game_mode;
    fields["isTempParty"] = (req.is_temp_party ? "true" : "false");
    return send_request<CancelMatchmakingResponse>("cancelMatchmakingRequest", std::move(fields));
}

auto LobbyWsService::send_change_region(ChangeRegionRequest const& req) -> std::future<ChangeRegionResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["region"] = req.region.value_or(std::string{});
    return send_request<ChangeRegionResponse>("changeRegionRequest", std::move(fields));
}

auto LobbyWsService::send_clear_party_matchmaking(ClearPartyMatchmakingRequest const& req) -> std::future<ClearMatchmakingResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["partyID"] = req.party_id.value_or(std::string{});
    return send_request<ClearMatchmakingResponse>("clearPartyMatchmakingRequest", std::move(fields));
}

auto LobbyWsService::send_create_ds(CreateDSRequest const& req) -> std::future<CreateDSResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["matchId"] = req.match_id.value_or(std::string{});
    fields["gameMode"] = req.game_mode.value_or(std::string{});
    fields["serverName"] = req.server_name.value_or(std::string{});
    fields["clientVersion"] = req.client_version.value_or(std::string{});
    fields["region"] = req.region.value_or(std::string{});
    fields["deployment"] = req.deployment.value_or(std::string{});
    return send_request<CreateDSResponse>("createDSRequest", std::move(fields));
}

auto LobbyWsService::send_friends_status() -> std::future<FriendsStatusResponse>
{
    return send_request<FriendsStatusResponse>("friendsStatusRequest", {});
}

auto LobbyWsService::send_get_all_session_attribute() -> std::future<GetAllSessionAttributeResponse>
{
    return send_request<GetAllSessionAttributeResponse>("getAllSessionAttributeRequest", {});
}

auto LobbyWsService::send_get_blocked_player() -> std::future<GetBlockedPlayerResponse>
{
    return send_request<GetBlockedPlayerResponse>("getBlockedPlayerRequest", {});
}

auto LobbyWsService::send_get_friendship_status(GetFriendshipStatusRequest const& req) -> std::future<GetFriendshipStatusResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["friendId"] = req.friend_id;
    return send_request<GetFriendshipStatusResponse>("getFriendshipStatusRequest", std::move(fields));
}

auto LobbyWsService::send_get_session_attribute(GetSessionAttributeRequest const& req) -> std::future<GetSessionAttributeResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["key"] = req.key;
    return send_request<GetSessionAttributeResponse>("getSessionAttributeRequest", std::move(fields));
}

auto LobbyWsService::send_join_default_channel() -> std::future<JoinDefaultChannelResponse>
{
    return send_request<JoinDefaultChannelResponse>("joinDefaultChannelRequest", {});
}

auto LobbyWsService::send_list_incoming_friends() -> std::future<ListIncomingFriendsResponse>
{
    return send_request<ListIncomingFriendsResponse>("listIncomingFriendsRequest", {});
}

auto LobbyWsService::send_list_incoming_friends_with_time() -> std::future<ListIncomingFriendsWithTimeResponse>
{
    return send_request<ListIncomingFriendsWithTimeResponse>("listIncomingFriendsWithTimeRequest", {});
}

auto LobbyWsService::send_list_of_friends() -> std::future<ListOfFriendsResponse>
{
    return send_request<ListOfFriendsResponse>("listOfFriendsRequest", {});
}

auto LobbyWsService::send_list_outgoing_friends() -> std::future<ListOutgoingFriendsResponse>
{
    return send_request<ListOutgoingFriendsResponse>("listOutgoingFriendsRequest", {});
}

auto LobbyWsService::send_list_outgoing_friends_with_time() -> std::future<ListOutgoingFriendsWithTimeResponse>
{
    return send_request<ListOutgoingFriendsWithTimeResponse>("listOutgoingFriendsWithTimeRequest", {});
}

auto LobbyWsService::send_offline_notification() -> std::future<OfflineNotificationResponse>
{
    return send_request<OfflineNotificationResponse>("offlineNotificationRequest", {});
}

auto LobbyWsService::send_party_chat(PartyChatRequest const& req) -> std::future<PartyChatResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["from"] = req.from;
    fields["payload"] = req.payload;
    fields["receivedAt"] = req.received_at;
    fields["to"] = req.to;
    return send_request<PartyChatResponse>("partyChatRequest", std::move(fields));
}

auto LobbyWsService::send_party_create() -> std::future<PartyCreateResponse>
{
    return send_request<PartyCreateResponse>("partyCreateRequest", {});
}

auto LobbyWsService::send_party_delete_code() -> std::future<PartyDeleteCodeResponse>
{
    return send_request<PartyDeleteCodeResponse>("partyDeleteCodeRequest", {});
}

auto LobbyWsService::send_party_generate_code() -> std::future<PartyGenerateCodeResponse>
{
    return send_request<PartyGenerateCodeResponse>("partyGenerateCodeRequest", {});
}

auto LobbyWsService::send_party_get_code() -> std::future<PartyGetCodeResponse>
{
    return send_request<PartyGetCodeResponse>("partyGetCodeRequest", {});
}

auto LobbyWsService::send_party_info() -> std::future<PartyInfoResponse>
{
    return send_request<PartyInfoResponse>("partyInfoRequest", {});
}

auto LobbyWsService::send_party_invite(PartyInviteRequest const& req) -> std::future<PartyInviteResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["friendID"] = req.friend_id;
    return send_request<PartyInviteResponse>("partyInviteRequest", std::move(fields));
}

auto LobbyWsService::send_party_join(PartyJoinRequest const& req) -> std::future<PartyJoinResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["invitationToken"] = req.invitation_token;
    fields["partyID"] = req.party_id;
    return send_request<PartyJoinResponse>("partyJoinRequest", std::move(fields));
}

auto LobbyWsService::send_party_join_via_code(PartyJoinViaCodeRequest const& req) -> std::future<PartyJoinViaCodeResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["partyCode"] = req.party_code.value_or(std::string{});
    return send_request<PartyJoinViaCodeResponse>("partyJoinViaCodeRequest", std::move(fields));
}

auto LobbyWsService::send_party_kick(PartyKickRequest const& req) -> std::future<PartyKickResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["memberID"] = req.member_id;
    return send_request<PartyKickResponse>("partyKickRequest", std::move(fields));
}

auto LobbyWsService::send_party_leave(PartyLeaveRequest const& req) -> std::future<PartyLeaveResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["ignoreUserRegistry"] = (req.ignore_user_registry ? "true" : "false");
    return send_request<PartyLeaveResponse>("partyLeaveRequest", std::move(fields));
}

auto LobbyWsService::send_party_promote_leader(PartyPromoteLeaderRequest const& req) -> std::future<PartyPromoteLeaderResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["newLeaderUserId"] = req.new_leader_user_id;
    return send_request<PartyPromoteLeaderResponse>("partyPromoteLeaderRequest", std::move(fields));
}

auto LobbyWsService::send_party_reject(PartyRejectRequest const& req) -> std::future<PartyRejectResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["invitationToken"] = req.invitation_token;
    fields["partyID"] = req.party_id;
    return send_request<PartyRejectResponse>("partyRejectRequest", std::move(fields));
}

auto LobbyWsService::send_party_send_notif(PartySendNotifRequest const& req) -> std::future<PartySendNotifResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["topic"] = req.topic.value_or(std::string{});
    fields["payload"] = req.payload.value_or(std::string{});
    return send_request<PartySendNotifResponse>("partySendNotifRequest", std::move(fields));
}

auto LobbyWsService::send_personal_chat_history(PersonalChatHistoryRequest const& req) -> std::future<PersonalChatHistoryResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["friendId"] = req.friend_id;
    return send_request<PersonalChatHistoryResponse>("personalChatHistoryRequest", std::move(fields));
}

auto LobbyWsService::send_personal_chat(PersonalChatRequest const& req) -> std::future<PersonalChatResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["from"] = req.from;
    fields["payload"] = req.payload;
    fields["receivedAt"] = req.received_at;
    fields["to"] = req.to;
    return send_request<PersonalChatResponse>("personalChatRequest", std::move(fields));
}

auto LobbyWsService::send_refresh_token(RefreshTokenRequest const& req) -> std::future<RefreshTokenResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["token"] = req.token;
    return send_request<RefreshTokenResponse>("refreshTokenRequest", std::move(fields));
}

auto LobbyWsService::send_reject_friends(RejectFriendsRequest const& req) -> std::future<RejectFriendsResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["friendId"] = req.friend_id;
    return send_request<RejectFriendsResponse>("rejectFriendsRequest", std::move(fields));
}

auto LobbyWsService::send_request_friends_by_public_id(RequestFriendsByPublicIDRequest const& req) -> std::future<RequestFriendsByPublicIDResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["friendPublicId"] = req.friend_public_id;
    return send_request<RequestFriendsByPublicIDResponse>("requestFriendsByPublicIDRequest", std::move(fields));
}

auto LobbyWsService::send_request_friends(RequestFriendsRequest const& req) -> std::future<RequestFriendsResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["friendId"] = req.friend_id;
    return send_request<RequestFriendsResponse>("requestFriendsRequest", std::move(fields));
}

auto LobbyWsService::send_send_channel_chat(SendChannelChatRequest const& req) -> std::future<SendChannelChatResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["channelSlug"] = req.channel_slug;
    fields["payload"] = req.payload;
    return send_request<SendChannelChatResponse>("sendChannelChatRequest", std::move(fields));
}

auto LobbyWsService::send_set_ready_consent(SetReadyConsentRequest const& req) -> std::future<SetReadyConsentResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["matchId"] = req.match_id;
    return send_request<SetReadyConsentResponse>("setReadyConsentRequest", std::move(fields));
}

auto LobbyWsService::send_set_reject_consent(SetRejectConsentRequest const& req) -> std::future<SetRejectConsentResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["matchId"] = req.match_id.value_or(std::string{});
    return send_request<SetRejectConsentResponse>("setRejectConsentRequest", std::move(fields));
}

auto LobbyWsService::send_set_session_attribute(SetSessionAttributeRequest const& req) -> std::future<SetSessionAttributeResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["key"] = req.key;
    fields["namespace"] = req.namespace_;
    fields["value"] = req.value;
    return send_request<SetSessionAttributeResponse>("setSessionAttributeRequest", std::move(fields));
}

auto LobbyWsService::send_set_user_status(SetUserStatusRequest const& req) -> std::future<SetUserStatusResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["activity"] = req.activity;
    fields["availability"] = req.availability;
    fields["platform"] = req.platform.value_or(std::string{});
    return send_request<SetUserStatusResponse>("setUserStatusRequest", std::move(fields));
}

auto LobbyWsService::send_start_matchmaking(StartMatchmakingRequest const& req) -> std::future<StartMatchmakingResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["extraAttributes"] = req.extra_attributes;
    fields["gameMode"] = req.game_mode;
    {
        auto const v = req.party_attributes;
        fields["partyAttributes"] = nlohmann::json(v).dump();
    }
    fields["priority"] = std::to_string(req.priority);
    fields["tempParty"] = req.temp_party;
    fields["ticketId"] = req.ticket_id.value_or(std::string{});
    fields["serverName"] = req.server_name.value_or(std::string{});
    fields["clientVersion"] = req.client_version.value_or(std::string{});
    fields["latencies"] = req.latencies.value_or(std::string{});
    return send_request<StartMatchmakingResponse>("startMatchmakingRequest", std::move(fields));
}

auto LobbyWsService::send_unblock_player(UnblockPlayerRequest const& req) -> std::future<UnblockPlayerResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["namespace"] = req.namespace_;
    fields["unblockedUserId"] = req.unblocked_user_id;
    return send_request<UnblockPlayerResponse>("unblockPlayerRequest", std::move(fields));
}

auto LobbyWsService::send_unfriend(UnfriendRequest const& req) -> std::future<UnfriendResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["friendId"] = req.friend_id;
    return send_request<UnfriendResponse>("unfriendRequest", std::move(fields));
}

auto LobbyWsService::send_user_metric() -> std::future<UserMetricResponse>
{
    return send_request<UserMetricResponse>("userMetricRequest", {});
}

auto LobbyWsService::send_client_reset(ClientResetRequest const& req) -> std::future<WsVoidResponse>
{
    std::unordered_map<std::string, std::string> fields;
    fields["namespace"] = req.namespace_;
    fields["userId"] = req.user_id;
    return send_request<WsVoidResponse>("clientResetRequest", std::move(fields));
}

auto LobbyWsService::send_list_online_friends() -> std::future<WsVoidResponse>
{
    return send_request<WsVoidResponse>("listOnlineFriendsRequest", {});
}

} // namespace accelbyte::lobby