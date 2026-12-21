// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

// STL
#include <stdexcept>
#include <string>

// Third-party
#include <nlohmann/json.hpp>

// AccelByte SDK
#include "accelbyte/SDK/Http/HttpPipeline.h"
#include "accelbyte/SDK/Interfaces/IAccelByteInstance.h"
#include "accelbyte/SDK/Interfaces/IWebSocketConnection.h"
#include "accelbyte/SDK/WsUtil/JsonRpc.h"
#include "accelbyte/SDK/WsUtil/FragmentAssembler.h"

#include <accelbyte/services/Chat/chat_ws_service.h>

namespace accelbyte::chat {

// ── Constructor / Destructor ──────────────────────────────────────────────────

ChatWsService::ChatWsService(
    IWebSocketConnection& conn,
    IAccelByteInstance* sdk)
    : conn_{conn}, sdk_{sdk}
{
    conn_.add_message_listener(
        "chat::dispatch",
        [this](WSMessage const& msg) {
            if (msg.is_binary) {
                return;
            }
            auto frag = assembler_.process(msg.text);
            if (frag)
                dispatch(*frag);
        });
}

ChatWsService::~ChatWsService()
{
    conn_.remove_message_listener("chat::dispatch");
    {
        // Settle every in-flight request so no caller waits for its timeout.
        std::lock_guard<std::mutex> lk{pending_mu_};
        for (auto const& entry : pending_) {
            entry.second.reject(std::make_exception_ptr(
                std::runtime_error{"chat WS service destroyed before the response arrived"}));
        }
        pending_.clear();
    }
}

// ── Connection ────────────────────────────────────────────────────────────────

auto ChatWsService::connect(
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
    headers["X-Ab-RpcEnvelopeStart"] = accelbyte::json_rpc::frame_start;
    headers["X-Ab-RpcEnvelopeEnd"] = accelbyte::json_rpc::frame_end;

    for (auto const& [k, v] : extra_headers) {
        headers[k] = v;
    }

    std::string const url = build_ws_url();
    conn_.connect(url, headers, nullptr);
}

auto ChatWsService::disconnect() -> void
{
    conn_.close();
}

auto ChatWsService::session_id() const -> std::string
{
    std::lock_guard<std::mutex> lk{session_mu_};
    return session_id_;
}

// ── Dispatcher ────────────────────────────────────────────────────────────────

auto ChatWsService::dispatch(std::string const& raw) -> void
{
    auto opt = accelbyte::json_rpc::parse(raw);
    if (!opt.has_value()) {
        return;
    }
    auto const& env = opt.value();

    // A response carrying "error" is a failure: reject the matching pending request with the
    // server's code and message instead of resolving it with an empty result.
    if (!env.error.empty()) {
        std::string what = "chat WS error";
        try {
            auto const err = nlohmann::json::parse(env.error);
            std::string code;
            std::string message;
            if (err.is_object()) {
                if (err.contains("code")) {
                    code = err["code"].is_string() ? err["code"].get<std::string>() : err["code"].dump();
                }
                if (err.contains("message")) {
                    message = err["message"].is_string() ? err["message"].get<std::string>() : err["message"].dump();
                }
            } else {
                message = env.error;
            }
            what += " " + code + ": " + message;
        } catch (...) {
            what += ": " + env.error;
        }
        auto const error = std::make_exception_ptr(std::runtime_error{what});

        std::unique_lock<std::mutex> lk{pending_mu_};
        auto it = pending_.end();
        if (!env.id.empty()) {
            try {
                it = pending_.find(std::stoll(env.id));
            } catch (...) {
            }
        } else if (pending_.size() == 1) {
            // Error frame without an id (e.g. -32700 parse error) cannot be correlated. Fail fast
            // when exactly one request is in flight (it must be the culprit); with several in
            // flight the target is ambiguous, so the frame is ignored and those requests time out.
            it = pending_.begin();
        }
        if (it != pending_.end()) {
            auto const pending = std::move(it->second);
            pending_.erase(it);
            lk.unlock();
            pending.reject(error);
        }
        return;
    }

    if (!env.id.empty()) {
        std::unique_lock<std::mutex> lk{pending_mu_};
        auto it = pending_.find(std::stoll(env.id));
        if (it != pending_.end()) {
            nlohmann::json result;
            try {
                result = nlohmann::json::parse(env.result);
            } catch (...) {
                result = nlohmann::json::object();
            }
            auto const pending = std::move(it->second);
            pending_.erase(it);
            lk.unlock();
            pending.resolve(result);
        }
        return;
    }

    nlohmann::json params;
    try {
        params = nlohmann::json::parse(env.params);
    } catch (...) {
        return;
    }

    if (env.method == ChatMsgTypes::k_connected_notif) {
        ConnectedNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_connected_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        {
            auto const sid = n.session_id.value_or(std::string{});
            if (!sid.empty()) {
                std::lock_guard<std::mutex> lk{session_mu_};
                session_id_ = sid;
            }
        }
        on_connected_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_disconnected_notif) {
        DisconnectedNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_disconnected_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_disconnected_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_added_to_topic_notif) {
        AddedToTopicNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_added_to_topic_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_added_to_topic_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_removed_from_topic_notif) {
        RemovedFromTopicNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_removed_from_topic_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_removed_from_topic_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_topic_deleted_notif) {
        TopicDeletedNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_topic_deleted_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_topic_deleted_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_new_chat_notif) {
        NewChatNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_new_chat_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_new_chat_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_read_chat_notif) {
        ReadChatNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_read_chat_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_read_chat_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_ban_chat_notif) {
        BanChatNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_ban_chat_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_ban_chat_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_unban_chat_notif) {
        UnbanChatNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_unban_chat_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_unban_chat_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_topic_ban_chat_notif) {
        TopicBanChatNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_topic_ban_chat_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_topic_ban_chat_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_topic_unban_chat_notif) {
        TopicUnbanChatNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_topic_unban_chat_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_topic_unban_chat_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_topic_updated_notif) {
        TopicUpdatedNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_topic_updated_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_topic_updated_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_user_muted_notif) {
        UserMutedNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_user_muted_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_user_muted_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_user_unmuted_notif) {
        UserUnmutedNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_user_unmuted_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_user_unmuted_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_new_system_message_notif) {
        NewSystemMessageNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_new_system_message_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_new_system_message_notif.publish(std::move(n));
        return;
    }
    if (env.method == ChatMsgTypes::k_server_shutdown_notif) {
        ServerShutdownNotif n;
        try {
            from_json(params, n);
        } catch (std::exception const& e) {
            on_server_shutdown_notif.publish(unexpected(WsError{e.what(), 0}));
            return;
        }
        on_server_shutdown_notif.publish(std::move(n));
        return;
    }
}

// ── URL builder ───────────────────────────────────────────────────────────────

auto ChatWsService::build_ws_url() const -> std::string
{
    if (sdk_ == nullptr) {
        return "/chat/";
    }
    auto base = sdk_->get_config()->get_base_url();
    while (!base.empty() && base.back() == '/') {
        base.pop_back();
    }
    // service_urls override (Settings-Spec section 4): same rule as REST, WebSocket scheme.
    // The scheme is derived from the parsed URL by the core (https to wss; plain http to ws on a loopback host only).
    auto const url = websocket_url(resolve_service_url_for(sdk_->get_http_client(), base + "/chat/", true));
    if (url.compare(0, 4, "wss:") == 0 || url.compare(0, 3, "ws:") == 0) {
        return url;
    }
    throw std::runtime_error{"chat WS: base URL must use https (got: " + base + ")"};
}

// ── Request method implementations ───────────────────────────────────────────

auto ChatWsService::send_refresh_token(RefreshTokenRequest const& req) -> std::future<RefreshTokenResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<RefreshTokenResponse>("actionRefreshToken", std::move(params));
}

auto ChatWsService::send_get_user_config() -> std::future<GetUserConfigResponse>
{
    return send_request<GetUserConfigResponse>("actionGetUserConfig", nlohmann::json::object());
}

auto ChatWsService::send_set_user_config(SetUserConfigRequest const& req) -> std::future<SetUserConfigResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<SetUserConfigResponse>("actionSetUserConfig", std::move(params));
}

auto ChatWsService::send_create_topic(CreateTopicRequest const& req) -> std::future<CreateTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<CreateTopicResponse>("actionCreateTopic", std::move(params));
}

auto ChatWsService::send_join_topic(JoinTopicRequest const& req) -> std::future<JoinTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<JoinTopicResponse>("actionJoinTopic", std::move(params));
}

auto ChatWsService::send_quit_topic(QuitTopicRequest const& req) -> std::future<QuitTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<QuitTopicResponse>("actionQuitTopic", std::move(params));
}

auto ChatWsService::send_delete_topic(DeleteTopicRequest const& req) -> std::future<DeleteTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<DeleteTopicResponse>("actionDeleteTopic", std::move(params));
}

auto ChatWsService::send_query_group_topic(QueryGroupTopicRequest const& req) -> std::future<QueryGroupTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<QueryGroupTopicResponse>("actionQueryGroupTopic", std::move(params));
}

auto ChatWsService::send_query_personal_topic(QueryPersonalTopicRequest const& req) -> std::future<QueryPersonalTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<QueryPersonalTopicResponse>("actionQueryPersonalTopic", std::move(params));
}

auto ChatWsService::send_query_topic(QueryTopicRequest const& req) -> std::future<QueryTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<QueryTopicResponse>("actionQueryTopic", std::move(params));
}

auto ChatWsService::send_query_topic_by_id(QueryTopicByIdRequest const& req) -> std::future<QueryTopicByIdResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<QueryTopicByIdResponse>("actionQueryTopicById", std::move(params));
}

auto ChatWsService::send_send_chat(SendChatRequest const& req) -> std::future<SendChatResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<SendChatResponse>("sendChat", std::move(params));
}

auto ChatWsService::send_query_chat(QueryChatRequest const& req) -> std::future<QueryChatResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<QueryChatResponse>("queryChat", std::move(params));
}

auto ChatWsService::send_read_chat(ReadChatRequest const& req) -> std::future<ReadChatResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<ReadChatResponse>("readChat", std::move(params));
}

auto ChatWsService::send_block_user(BlockUserRequest const& req) -> std::future<BlockUserResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<BlockUserResponse>("actionBlockUser", std::move(params));
}

auto ChatWsService::send_unblock_user(UnblockUserRequest const& req) -> std::future<UnblockUserResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<UnblockUserResponse>("actionUnblockUser", std::move(params));
}

auto ChatWsService::send_query_system_message(QuerySystemMessageRequest const& req) -> std::future<QuerySystemMessageResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<QuerySystemMessageResponse>("actionQuerySystemMessage", std::move(params));
}

auto ChatWsService::send_update_system_messages(UpdateSystemMessagesRequest const& req) -> std::future<UpdateSystemMessagesResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<UpdateSystemMessagesResponse>("actionUpdateSystemMessages", std::move(params));
}

auto ChatWsService::send_delete_system_messages(DeleteSystemMessagesRequest const& req) -> std::future<DeleteSystemMessagesResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<DeleteSystemMessagesResponse>("actionDeleteSystemMessages", std::move(params));
}

auto ChatWsService::send_get_system_message_stats() -> std::future<GetSystemMessageStatsResponse>
{
    return send_request<GetSystemMessageStatsResponse>("actionGetSystemMessageStats", nlohmann::json::object());
}

auto ChatWsService::send_update_topic(UpdateTopicRequest const& req) -> std::future<UpdateTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<UpdateTopicResponse>("actionUpdateTopic", std::move(params));
}

auto ChatWsService::send_add_user_to_topic(AddUserToTopicRequest const& req) -> std::future<AddUserToTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<AddUserToTopicResponse>("actionAddUserToTopic", std::move(params));
}

auto ChatWsService::send_remove_user_from_topic(RemoveUserFromTopicRequest const& req) -> std::future<RemoveUserFromTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<RemoveUserFromTopicResponse>("actionRemoveUserFromTopic", std::move(params));
}

auto ChatWsService::send_query_public_group_topic(QueryPublicGroupTopicRequest const& req) -> std::future<QueryPublicGroupTopicResponse>
{
    nlohmann::json params;
    to_json(params, req);
    return send_request<QueryPublicGroupTopicResponse>("actionQueryPublicGroupTopic", std::move(params));
}

auto ChatWsService::send_sync_system_message() -> std::future<SyncSystemMessageResponse>
{
    return send_request<SyncSystemMessageResponse>("actionSyncSystemMessage", nlohmann::json::object());
}

auto ChatWsService::send_disconnect() -> std::future<DisconnectResponse>
{
    return send_request<DisconnectResponse>("actionDisconnect", nlohmann::json::object());
}

} // namespace accelbyte::chat