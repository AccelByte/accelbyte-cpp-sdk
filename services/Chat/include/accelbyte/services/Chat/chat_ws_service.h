// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

#ifndef ACCELBYTE_SDK_CHAT_CHAT_WS_SERVICE_H_
#define ACCELBYTE_SDK_CHAT_CHAT_WS_SERVICE_H_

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
#include "accelbyte/SDK/WsUtil/PendingRequest.h"
#include "accelbyte/SDK/WsUtil/JsonRpc.h"
#include "accelbyte/SDK/WsUtil/FragmentAssembler.h"

// Service message types (wire constants + message structs)
#include "chat_ws_message_types.h"

namespace accelbyte::chat {

// ── Request types ─────────────────────────────────────────────────────────────

struct RefreshTokenRequest {
    std::string token{};
};

inline auto from_json(nlohmann::json const& j, RefreshTokenRequest& o) -> void
{
    if (j.contains("token") && !j.at("token").is_null())
        o.token = j.at("token").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RefreshTokenRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["token"] = o.token;
}

struct GetUserConfigRequest {
};

inline auto from_json(nlohmann::json const& j, GetUserConfigRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, GetUserConfigRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct SetUserConfigRequest {
    std::map<std::string, nlohmann::json> config{};
};

inline auto from_json(nlohmann::json const& j, SetUserConfigRequest& o) -> void
{
    if (j.contains("config") && !j.at("config").is_null())
        o.config = j.at("config").get<std::map<std::string, nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, SetUserConfigRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["config"] = o.config;
}

struct CreateTopicRequest {
    std::string namespace_{};
    std::string type{};
    std::optional<std::string> name{};
    std::vector<std::string> members{};
    std::optional<std::vector<std::string>> admins{};
    std::optional<bool> is_joinable{};
    std::optional<bool> is_channel{};
    std::optional<int64_t> shard_limit{};
};

inline auto from_json(nlohmann::json const& j, CreateTopicRequest& o) -> void
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("members") && !j.at("members").is_null())
        o.members = j.at("members").get<std::vector<std::string>>();
    if (j.contains("admins") && !j.at("admins").is_null())
        o.admins = j.at("admins").get<std::vector<std::string>>();
    if (j.contains("isJoinable") && !j.at("isJoinable").is_null())
        o.is_joinable = ::accelbyte::ws_json::read_bool(j.at("isJoinable"));
    if (j.contains("isChannel") && !j.at("isChannel").is_null())
        o.is_channel = ::accelbyte::ws_json::read_bool(j.at("isChannel"));
    if (j.contains("shardLimit") && !j.at("shardLimit").is_null())
        o.shard_limit = ::accelbyte::ws_json::read_int<int64_t>(j.at("shardLimit"));
}

inline auto to_json(nlohmann::json& j, CreateTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["namespace"] = o.namespace_;
    j["type"] = o.type;
    if (o.name.has_value())
        j["name"] = o.name.value();
    j["members"] = o.members;
    if (o.admins.has_value())
        j["admins"] = o.admins.value();
    if (o.is_joinable.has_value())
        j["isJoinable"] = o.is_joinable.value();
    if (o.is_channel.has_value())
        j["isChannel"] = o.is_channel.value();
    if (o.shard_limit.has_value())
        j["shardLimit"] = o.shard_limit.value();
}

struct JoinTopicRequest {
    std::string topic_id{};
};

inline auto from_json(nlohmann::json const& j, JoinTopicRequest& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, JoinTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["topicId"] = o.topic_id;
}

struct QuitTopicRequest {
    std::string topic_id{};
};

inline auto from_json(nlohmann::json const& j, QuitTopicRequest& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, QuitTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["topicId"] = o.topic_id;
}

struct DeleteTopicRequest {
    std::string topic_id{};
};

inline auto from_json(nlohmann::json const& j, DeleteTopicRequest& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, DeleteTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["topicId"] = o.topic_id;
}

struct QueryGroupTopicRequest {
    std::string namespace_{};
    std::optional<std::string> keyword{};
    std::optional<int64_t> offset{};
    std::optional<int64_t> limit{};
};

inline auto from_json(nlohmann::json const& j, QueryGroupTopicRequest& o) -> void
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("keyword") && !j.at("keyword").is_null())
        o.keyword = j.at("keyword").get<std::string>();
    if (j.contains("offset") && !j.at("offset").is_null())
        o.offset = ::accelbyte::ws_json::read_int<int64_t>(j.at("offset"));
    if (j.contains("limit") && !j.at("limit").is_null())
        o.limit = ::accelbyte::ws_json::read_int<int64_t>(j.at("limit"));
}

inline auto to_json(nlohmann::json& j, QueryGroupTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["namespace"] = o.namespace_;
    if (o.keyword.has_value())
        j["keyword"] = o.keyword.value();
    if (o.offset.has_value())
        j["offset"] = o.offset.value();
    if (o.limit.has_value())
        j["limit"] = o.limit.value();
}

struct QueryPersonalTopicRequest {
    std::string namespace_{};
    std::optional<std::string> keyword{};
    std::optional<int64_t> offset{};
    std::optional<int64_t> limit{};
};

inline auto from_json(nlohmann::json const& j, QueryPersonalTopicRequest& o) -> void
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("keyword") && !j.at("keyword").is_null())
        o.keyword = j.at("keyword").get<std::string>();
    if (j.contains("offset") && !j.at("offset").is_null())
        o.offset = ::accelbyte::ws_json::read_int<int64_t>(j.at("offset"));
    if (j.contains("limit") && !j.at("limit").is_null())
        o.limit = ::accelbyte::ws_json::read_int<int64_t>(j.at("limit"));
}

inline auto to_json(nlohmann::json& j, QueryPersonalTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["namespace"] = o.namespace_;
    if (o.keyword.has_value())
        j["keyword"] = o.keyword.value();
    if (o.offset.has_value())
        j["offset"] = o.offset.value();
    if (o.limit.has_value())
        j["limit"] = o.limit.value();
}

struct QueryTopicRequest {
    std::string namespace_{};
    std::optional<std::string> keyword{};
    std::optional<int64_t> offset{};
    std::optional<int64_t> limit{};
};

inline auto from_json(nlohmann::json const& j, QueryTopicRequest& o) -> void
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("keyword") && !j.at("keyword").is_null())
        o.keyword = j.at("keyword").get<std::string>();
    if (j.contains("offset") && !j.at("offset").is_null())
        o.offset = ::accelbyte::ws_json::read_int<int64_t>(j.at("offset"));
    if (j.contains("limit") && !j.at("limit").is_null())
        o.limit = ::accelbyte::ws_json::read_int<int64_t>(j.at("limit"));
}

inline auto to_json(nlohmann::json& j, QueryTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["namespace"] = o.namespace_;
    if (o.keyword.has_value())
        j["keyword"] = o.keyword.value();
    if (o.offset.has_value())
        j["offset"] = o.offset.value();
    if (o.limit.has_value())
        j["limit"] = o.limit.value();
}

struct QueryTopicByIdRequest {
    std::string topic_id{};
};

inline auto from_json(nlohmann::json const& j, QueryTopicByIdRequest& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, QueryTopicByIdRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["topicId"] = o.topic_id;
}

struct SendChatRequest {
    std::string topic_id{};
    std::string message{};
    std::optional<std::map<std::string, nlohmann::json>> metadata{};
};

inline auto from_json(nlohmann::json const& j, SendChatRequest& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("metadata") && !j.at("metadata").is_null())
        o.metadata = j.at("metadata").get<std::map<std::string, nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, SendChatRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["topicId"] = o.topic_id;
    j["message"] = o.message;
    if (o.metadata.has_value())
        j["metadata"] = o.metadata.value();
}

struct QueryChatRequest {
    std::string topic_id{};
    std::optional<int64_t> limit{};
    std::optional<int64_t> last_chat_created_at{};
};

inline auto from_json(nlohmann::json const& j, QueryChatRequest& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("limit") && !j.at("limit").is_null())
        o.limit = ::accelbyte::ws_json::read_int<int64_t>(j.at("limit"));
    if (j.contains("lastChatCreatedAt") && !j.at("lastChatCreatedAt").is_null())
        o.last_chat_created_at = ::accelbyte::ws_json::read_int<int64_t>(j.at("lastChatCreatedAt"));
}

inline auto to_json(nlohmann::json& j, QueryChatRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["topicId"] = o.topic_id;
    if (o.limit.has_value())
        j["limit"] = o.limit.value();
    if (o.last_chat_created_at.has_value())
        j["lastChatCreatedAt"] = o.last_chat_created_at.value();
}

struct ReadChatRequest {
    std::vector<std::string> chat_ids{};
};

inline auto from_json(nlohmann::json const& j, ReadChatRequest& o) -> void
{
    if (j.contains("chatIds") && !j.at("chatIds").is_null())
        o.chat_ids = j.at("chatIds").get<std::vector<std::string>>();
}

inline auto to_json(nlohmann::json& j, ReadChatRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["chatIds"] = o.chat_ids;
}

struct BlockUserRequest {
    std::string user_id{};
};

inline auto from_json(nlohmann::json const& j, BlockUserRequest& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, BlockUserRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["userId"] = o.user_id;
}

struct UnblockUserRequest {
    std::string user_id{};
};

inline auto from_json(nlohmann::json const& j, UnblockUserRequest& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UnblockUserRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["userId"] = o.user_id;
}

struct QuerySystemMessageRequest {
    std::optional<bool> unread_only{};
    std::optional<int64_t> start_created_at{};
    std::optional<int64_t> end_created_at{};
    std::optional<std::string> category{};
    std::optional<int64_t> offset{};
    std::optional<int64_t> limit{};
};

inline auto from_json(nlohmann::json const& j, QuerySystemMessageRequest& o) -> void
{
    if (j.contains("unreadOnly") && !j.at("unreadOnly").is_null())
        o.unread_only = ::accelbyte::ws_json::read_bool(j.at("unreadOnly"));
    if (j.contains("startCreatedAt") && !j.at("startCreatedAt").is_null())
        o.start_created_at = ::accelbyte::ws_json::read_int<int64_t>(j.at("startCreatedAt"));
    if (j.contains("endCreatedAt") && !j.at("endCreatedAt").is_null())
        o.end_created_at = ::accelbyte::ws_json::read_int<int64_t>(j.at("endCreatedAt"));
    if (j.contains("category") && !j.at("category").is_null())
        o.category = j.at("category").get<std::string>();
    if (j.contains("offset") && !j.at("offset").is_null())
        o.offset = ::accelbyte::ws_json::read_int<int64_t>(j.at("offset"));
    if (j.contains("limit") && !j.at("limit").is_null())
        o.limit = ::accelbyte::ws_json::read_int<int64_t>(j.at("limit"));
}

inline auto to_json(nlohmann::json& j, QuerySystemMessageRequest const& o) -> void
{
    j = nlohmann::json::object();
    if (o.unread_only.has_value())
        j["unreadOnly"] = o.unread_only.value();
    if (o.start_created_at.has_value())
        j["startCreatedAt"] = o.start_created_at.value();
    if (o.end_created_at.has_value())
        j["endCreatedAt"] = o.end_created_at.value();
    if (o.category.has_value())
        j["category"] = o.category.value();
    if (o.offset.has_value())
        j["offset"] = o.offset.value();
    if (o.limit.has_value())
        j["limit"] = o.limit.value();
}

struct UpdateSystemMessagesRequest {
    std::vector<nlohmann::json> data{};
};

inline auto from_json(nlohmann::json const& j, UpdateSystemMessagesRequest& o) -> void
{
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, UpdateSystemMessagesRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["data"] = o.data;
}

struct DeleteSystemMessagesRequest {
    std::vector<std::string> message_ids{};
};

inline auto from_json(nlohmann::json const& j, DeleteSystemMessagesRequest& o) -> void
{
    if (j.contains("messageIds") && !j.at("messageIds").is_null())
        o.message_ids = j.at("messageIds").get<std::vector<std::string>>();
}

inline auto to_json(nlohmann::json& j, DeleteSystemMessagesRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["messageIds"] = o.message_ids;
}

struct GetSystemMessageStatsRequest {
};

inline auto from_json(nlohmann::json const& j, GetSystemMessageStatsRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, GetSystemMessageStatsRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct UpdateTopicRequest {
    std::string topic_id{};
    std::optional<std::string> name{};
    std::optional<bool> is_joinable{};
};

inline auto from_json(nlohmann::json const& j, UpdateTopicRequest& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("isJoinable") && !j.at("isJoinable").is_null())
        o.is_joinable = ::accelbyte::ws_json::read_bool(j.at("isJoinable"));
}

inline auto to_json(nlohmann::json& j, UpdateTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["topicId"] = o.topic_id;
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.is_joinable.has_value())
        j["isJoinable"] = o.is_joinable.value();
}

struct AddUserToTopicRequest {
    std::string topic_id{};
    std::string user_id{};
};

inline auto from_json(nlohmann::json const& j, AddUserToTopicRequest& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, AddUserToTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["topicId"] = o.topic_id;
    j["userId"] = o.user_id;
}

struct RemoveUserFromTopicRequest {
    std::string topic_id{};
    std::string user_id{};
};

inline auto from_json(nlohmann::json const& j, RemoveUserFromTopicRequest& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RemoveUserFromTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["topicId"] = o.topic_id;
    j["userId"] = o.user_id;
}

struct QueryPublicGroupTopicRequest {
    std::optional<std::string> namespace_{};
    std::optional<std::string> keyword{};
    std::optional<int64_t> offset{};
    std::optional<int64_t> limit{};
};

inline auto from_json(nlohmann::json const& j, QueryPublicGroupTopicRequest& o) -> void
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("keyword") && !j.at("keyword").is_null())
        o.keyword = j.at("keyword").get<std::string>();
    if (j.contains("offset") && !j.at("offset").is_null())
        o.offset = ::accelbyte::ws_json::read_int<int64_t>(j.at("offset"));
    if (j.contains("limit") && !j.at("limit").is_null())
        o.limit = ::accelbyte::ws_json::read_int<int64_t>(j.at("limit"));
}

inline auto to_json(nlohmann::json& j, QueryPublicGroupTopicRequest const& o) -> void
{
    j = nlohmann::json::object();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.keyword.has_value())
        j["keyword"] = o.keyword.value();
    if (o.offset.has_value())
        j["offset"] = o.offset.value();
    if (o.limit.has_value())
        j["limit"] = o.limit.value();
}

struct SyncSystemMessageRequest {
};

inline auto from_json(nlohmann::json const& j, SyncSystemMessageRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, SyncSystemMessageRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct DisconnectRequest {
};

inline auto from_json(nlohmann::json const& j, DisconnectRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, DisconnectRequest const& o) -> void
{
    j = nlohmann::json::object();
}

// ── Response types ────────────────────────────────────────────────────────────

struct RefreshTokenResponse {
};

inline auto from_json(nlohmann::json const& j, RefreshTokenResponse& o) -> void
{
}

inline auto to_json(nlohmann::json& j, RefreshTokenResponse const& o) -> void
{
    j = nlohmann::json::object();
}

struct GetUserConfigResponse {
    std::optional<int64_t> processed{};
    std::optional<std::map<std::string, nlohmann::json>> config{};
};

inline auto from_json(nlohmann::json const& j, GetUserConfigResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("config") && !j.at("config").is_null())
        o.config = j.at("config").get<std::map<std::string, nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, GetUserConfigResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.config.has_value())
        j["config"] = o.config.value();
}

struct SetUserConfigResponse {
    std::optional<int64_t> processed{};
};

inline auto from_json(nlohmann::json const& j, SetUserConfigResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
}

inline auto to_json(nlohmann::json& j, SetUserConfigResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
}

struct CreateTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> topic_id{};
};

inline auto from_json(nlohmann::json const& j, CreateTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, CreateTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
}

struct JoinTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> topic_id{};
};

inline auto from_json(nlohmann::json const& j, JoinTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, JoinTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
}

struct QuitTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> topic_id{};
};

inline auto from_json(nlohmann::json const& j, QuitTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, QuitTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
}

struct DeleteTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> topic_id{};
};

inline auto from_json(nlohmann::json const& j, DeleteTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, DeleteTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
}

struct QueryGroupTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::vector<nlohmann::json>> data{};
};

inline auto from_json(nlohmann::json const& j, QueryGroupTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, QueryGroupTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.data.has_value())
        j["data"] = o.data.value();
}

struct QueryPersonalTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::vector<nlohmann::json>> data{};
};

inline auto from_json(nlohmann::json const& j, QueryPersonalTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, QueryPersonalTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.data.has_value())
        j["data"] = o.data.value();
}

struct QueryTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::vector<nlohmann::json>> data{};
};

inline auto from_json(nlohmann::json const& j, QueryTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, QueryTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.data.has_value())
        j["data"] = o.data.value();
}

struct QueryTopicByIdResponse {
    std::optional<int64_t> processed{};
    std::optional<std::map<std::string, nlohmann::json>> data{};
};

inline auto from_json(nlohmann::json const& j, QueryTopicByIdResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::map<std::string, nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, QueryTopicByIdResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.data.has_value())
        j["data"] = o.data.value();
}

struct SendChatResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> topic_id{};
    std::optional<std::string> chat_id{};
    std::optional<std::map<std::string, nlohmann::json>> metadata{};
};

inline auto from_json(nlohmann::json const& j, SendChatResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("chatId") && !j.at("chatId").is_null())
        o.chat_id = j.at("chatId").get<std::string>();
    if (j.contains("metadata") && !j.at("metadata").is_null())
        o.metadata = j.at("metadata").get<std::map<std::string, nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, SendChatResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.chat_id.has_value())
        j["chatId"] = o.chat_id.value();
    if (o.metadata.has_value())
        j["metadata"] = o.metadata.value();
}

struct QueryChatResponse {
    std::optional<int64_t> processed{};
    std::optional<std::vector<nlohmann::json>> data{};
};

inline auto from_json(nlohmann::json const& j, QueryChatResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, QueryChatResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.data.has_value())
        j["data"] = o.data.value();
}

struct ReadChatResponse {
    std::optional<int64_t> processed{};
};

inline auto from_json(nlohmann::json const& j, ReadChatResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
}

inline auto to_json(nlohmann::json& j, ReadChatResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
}

struct BlockUserResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, BlockUserResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, BlockUserResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct UnblockUserResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, UnblockUserResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UnblockUserResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct QuerySystemMessageResponse {
    std::optional<std::vector<nlohmann::json>> data{};
};

inline auto from_json(nlohmann::json const& j, QuerySystemMessageResponse& o) -> void
{
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, QuerySystemMessageResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.data.has_value())
        j["data"] = o.data.value();
}

struct UpdateSystemMessagesResponse {
    std::optional<int64_t> processed{};
};

inline auto from_json(nlohmann::json const& j, UpdateSystemMessagesResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
}

inline auto to_json(nlohmann::json& j, UpdateSystemMessagesResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
}

struct DeleteSystemMessagesResponse {
    std::optional<int64_t> processed{};
};

inline auto from_json(nlohmann::json const& j, DeleteSystemMessagesResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
}

inline auto to_json(nlohmann::json& j, DeleteSystemMessagesResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
}

struct GetSystemMessageStatsResponse {
    std::optional<int64_t> oldest_unread{};
    std::optional<int64_t> unread{};
};

inline auto from_json(nlohmann::json const& j, GetSystemMessageStatsResponse& o) -> void
{
    if (j.contains("oldestUnread") && !j.at("oldestUnread").is_null())
        o.oldest_unread = ::accelbyte::ws_json::read_int<int64_t>(j.at("oldestUnread"));
    if (j.contains("unread") && !j.at("unread").is_null())
        o.unread = ::accelbyte::ws_json::read_int<int64_t>(j.at("unread"));
}

inline auto to_json(nlohmann::json& j, GetSystemMessageStatsResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.oldest_unread.has_value())
        j["oldestUnread"] = o.oldest_unread.value();
    if (o.unread.has_value())
        j["unread"] = o.unread.value();
}

struct UpdateTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> topic_id{};
};

inline auto from_json(nlohmann::json const& j, UpdateTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UpdateTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
}

struct AddUserToTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> topic_id{};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, AddUserToTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, AddUserToTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct RemoveUserFromTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::string> topic_id{};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, RemoveUserFromTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RemoveUserFromTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct QueryPublicGroupTopicResponse {
    std::optional<int64_t> processed{};
    std::optional<std::vector<nlohmann::json>> data{};
};

inline auto from_json(nlohmann::json const& j, QueryPublicGroupTopicResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, QueryPublicGroupTopicResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
    if (o.data.has_value())
        j["data"] = o.data.value();
}

struct SyncSystemMessageResponse {
    std::optional<int64_t> processed{};
};

inline auto from_json(nlohmann::json const& j, SyncSystemMessageResponse& o) -> void
{
    if (j.contains("processed") && !j.at("processed").is_null())
        o.processed = ::accelbyte::ws_json::read_int<int64_t>(j.at("processed"));
}

inline auto to_json(nlohmann::json& j, SyncSystemMessageResponse const& o) -> void
{
    j = nlohmann::json::object();
    if (o.processed.has_value())
        j["processed"] = o.processed.value();
}

struct DisconnectResponse {
};

inline auto from_json(nlohmann::json const& j, DisconnectResponse& o) -> void
{
}

inline auto to_json(nlohmann::json& j, DisconnectResponse const& o) -> void
{
    j = nlohmann::json::object();
}

// ── Notification types ────────────────────────────────────────────────────────

struct ConnectedNotif {
    std::optional<std::string> session_id{};
};

inline auto from_json(nlohmann::json const& j, ConnectedNotif& o) -> void
{
    if (j.contains("sessionId") && !j.at("sessionId").is_null())
        o.session_id = j.at("sessionId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ConnectedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.session_id.has_value())
        j["sessionId"] = o.session_id.value();
}

struct DisconnectedNotif {
};

inline auto from_json(nlohmann::json const& j, DisconnectedNotif& o) -> void
{
}

inline auto to_json(nlohmann::json& j, DisconnectedNotif const& o) -> void
{
    j = nlohmann::json::object();
}

struct AddedToTopicNotif {
    std::optional<std::string> type{};
    std::optional<std::string> name{};
    std::optional<std::string> topic_id{};
    std::optional<std::string> sender_id{};
    std::optional<bool> is_channel{};
};

inline auto from_json(nlohmann::json const& j, AddedToTopicNotif& o) -> void
{
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("senderId") && !j.at("senderId").is_null())
        o.sender_id = j.at("senderId").get<std::string>();
    if (j.contains("isChannel") && !j.at("isChannel").is_null())
        o.is_channel = ::accelbyte::ws_json::read_bool(j.at("isChannel"));
}

inline auto to_json(nlohmann::json& j, AddedToTopicNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.type.has_value())
        j["type"] = o.type.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.sender_id.has_value())
        j["senderId"] = o.sender_id.value();
    if (o.is_channel.has_value())
        j["isChannel"] = o.is_channel.value();
}

struct RemovedFromTopicNotif {
    std::optional<std::string> type{};
    std::optional<std::string> name{};
    std::optional<std::string> topic_id{};
    std::optional<std::string> sender_id{};
    std::optional<bool> is_channel{};
};

inline auto from_json(nlohmann::json const& j, RemovedFromTopicNotif& o) -> void
{
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("senderId") && !j.at("senderId").is_null())
        o.sender_id = j.at("senderId").get<std::string>();
    if (j.contains("isChannel") && !j.at("isChannel").is_null())
        o.is_channel = ::accelbyte::ws_json::read_bool(j.at("isChannel"));
}

inline auto to_json(nlohmann::json& j, RemovedFromTopicNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.type.has_value())
        j["type"] = o.type.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.sender_id.has_value())
        j["senderId"] = o.sender_id.value();
    if (o.is_channel.has_value())
        j["isChannel"] = o.is_channel.value();
}

struct TopicDeletedNotif {
    std::optional<std::string> name{};
    std::optional<std::string> topic_id{};
    std::optional<std::string> sender_id{};
};

inline auto from_json(nlohmann::json const& j, TopicDeletedNotif& o) -> void
{
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("senderId") && !j.at("senderId").is_null())
        o.sender_id = j.at("senderId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, TopicDeletedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.sender_id.has_value())
        j["senderId"] = o.sender_id.value();
}

struct NewChatNotif {
    std::optional<std::string> chat_id{};
    std::optional<std::string> message{};
    std::optional<std::string> topic_id{};
    std::optional<std::string> from{};
    std::optional<int64_t> created_at{};
};

inline auto from_json(nlohmann::json const& j, NewChatNotif& o) -> void
{
    if (j.contains("chatId") && !j.at("chatId").is_null())
        o.chat_id = j.at("chatId").get<std::string>();
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("from") && !j.at("from").is_null())
        o.from = j.at("from").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = ::accelbyte::ws_json::read_int<int64_t>(j.at("createdAt"));
}

inline auto to_json(nlohmann::json& j, NewChatNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.chat_id.has_value())
        j["chatId"] = o.chat_id.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.from.has_value())
        j["from"] = o.from.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
}

struct ReadChatNotif {
    std::optional<std::vector<nlohmann::json>> read_chat{};
};

inline auto from_json(nlohmann::json const& j, ReadChatNotif& o) -> void
{
    if (j.contains("readChat") && !j.at("readChat").is_null())
        o.read_chat = j.at("readChat").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, ReadChatNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.read_chat.has_value())
        j["readChat"] = o.read_chat.value();
}

struct BanChatNotif {
    std::optional<std::string> user_id{};
    std::optional<std::string> namespace_{};
    std::optional<std::string> ban{};
    std::optional<std::string> end_date{};
    std::optional<std::string> reason{};
    std::optional<bool> enable{};
};

inline auto from_json(nlohmann::json const& j, BanChatNotif& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("ban") && !j.at("ban").is_null())
        o.ban = j.at("ban").get<std::string>();
    if (j.contains("endDate") && !j.at("endDate").is_null())
        o.end_date = j.at("endDate").get<std::string>();
    if (j.contains("reason") && !j.at("reason").is_null())
        o.reason = j.at("reason").get<std::string>();
    if (j.contains("enable") && !j.at("enable").is_null())
        o.enable = ::accelbyte::ws_json::read_bool(j.at("enable"));
}

inline auto to_json(nlohmann::json& j, BanChatNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.ban.has_value())
        j["ban"] = o.ban.value();
    if (o.end_date.has_value())
        j["endDate"] = o.end_date.value();
    if (o.reason.has_value())
        j["reason"] = o.reason.value();
    if (o.enable.has_value())
        j["enable"] = o.enable.value();
}

struct UnbanChatNotif {
    std::optional<std::string> user_id{};
    std::optional<std::string> namespace_{};
    std::optional<std::string> ban{};
    std::optional<std::string> end_date{};
    std::optional<std::string> reason{};
    std::optional<bool> enable{};
};

inline auto from_json(nlohmann::json const& j, UnbanChatNotif& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("ban") && !j.at("ban").is_null())
        o.ban = j.at("ban").get<std::string>();
    if (j.contains("endDate") && !j.at("endDate").is_null())
        o.end_date = j.at("endDate").get<std::string>();
    if (j.contains("reason") && !j.at("reason").is_null())
        o.reason = j.at("reason").get<std::string>();
    if (j.contains("enable") && !j.at("enable").is_null())
        o.enable = ::accelbyte::ws_json::read_bool(j.at("enable"));
}

inline auto to_json(nlohmann::json& j, UnbanChatNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.ban.has_value())
        j["ban"] = o.ban.value();
    if (o.end_date.has_value())
        j["endDate"] = o.end_date.value();
    if (o.reason.has_value())
        j["reason"] = o.reason.value();
    if (o.enable.has_value())
        j["enable"] = o.enable.value();
}

struct TopicBanChatNotif {
    std::optional<std::string> user_id{};
    std::optional<std::string> topic_id{};
    std::optional<bool> enable{};
};

inline auto from_json(nlohmann::json const& j, TopicBanChatNotif& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("enable") && !j.at("enable").is_null())
        o.enable = ::accelbyte::ws_json::read_bool(j.at("enable"));
}

inline auto to_json(nlohmann::json& j, TopicBanChatNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.enable.has_value())
        j["enable"] = o.enable.value();
}

struct TopicUnbanChatNotif {
    std::optional<std::string> user_id{};
    std::optional<std::string> topic_id{};
    std::optional<bool> enable{};
};

inline auto from_json(nlohmann::json const& j, TopicUnbanChatNotif& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("enable") && !j.at("enable").is_null())
        o.enable = ::accelbyte::ws_json::read_bool(j.at("enable"));
}

inline auto to_json(nlohmann::json& j, TopicUnbanChatNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.enable.has_value())
        j["enable"] = o.enable.value();
}

struct TopicUpdatedNotif {
    std::optional<std::string> name{};
    std::optional<std::string> topic_id{};
    std::optional<std::string> sender_id{};
};

inline auto from_json(nlohmann::json const& j, TopicUpdatedNotif& o) -> void
{
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("senderId") && !j.at("senderId").is_null())
        o.sender_id = j.at("senderId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, TopicUpdatedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.sender_id.has_value())
        j["senderId"] = o.sender_id.value();
}

struct UserMutedNotif {
    std::optional<std::string> topic_id{};
    std::optional<int64_t> remaining_time{};
    std::optional<int64_t> expired_at{};
};

inline auto from_json(nlohmann::json const& j, UserMutedNotif& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("remainingTime") && !j.at("remainingTime").is_null())
        o.remaining_time = ::accelbyte::ws_json::read_int<int64_t>(j.at("remainingTime"));
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        o.expired_at = ::accelbyte::ws_json::read_int<int64_t>(j.at("expiredAt"));
}

inline auto to_json(nlohmann::json& j, UserMutedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.remaining_time.has_value())
        j["remainingTime"] = o.remaining_time.value();
    if (o.expired_at.has_value())
        j["expiredAt"] = o.expired_at.value();
}

struct UserUnmutedNotif {
    std::optional<std::string> topic_id{};
};

inline auto from_json(nlohmann::json const& j, UserUnmutedNotif& o) -> void
{
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UserUnmutedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
}

struct NewSystemMessageNotif {
    std::optional<std::string> message_id{};
    std::optional<std::string> category{};
    std::optional<std::string> message{};
    std::optional<int64_t> created_at{};
    std::optional<int64_t> expired_at{};
};

inline auto from_json(nlohmann::json const& j, NewSystemMessageNotif& o) -> void
{
    if (j.contains("messageId") && !j.at("messageId").is_null())
        o.message_id = j.at("messageId").get<std::string>();
    if (j.contains("category") && !j.at("category").is_null())
        o.category = j.at("category").get<std::string>();
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = ::accelbyte::ws_json::read_int<int64_t>(j.at("createdAt"));
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        o.expired_at = ::accelbyte::ws_json::read_int<int64_t>(j.at("expiredAt"));
}

inline auto to_json(nlohmann::json& j, NewSystemMessageNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.message_id.has_value())
        j["messageId"] = o.message_id.value();
    if (o.category.has_value())
        j["category"] = o.category.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.expired_at.has_value())
        j["expiredAt"] = o.expired_at.value();
}

struct ServerShutdownNotif {
};

inline auto from_json(nlohmann::json const& j, ServerShutdownNotif& o) -> void
{
}

inline auto to_json(nlohmann::json& j, ServerShutdownNotif const& o) -> void
{
    j = nlohmann::json::object();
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

class ChatWsService {
public:
    explicit ChatWsService(
        IWebSocketConnection& conn,
        IAccelByteInstance* sdk = nullptr);

    ChatWsService(ChatWsService const&) = delete;
    auto operator=(ChatWsService const&) -> ChatWsService& = delete;
    ChatWsService(ChatWsService&&) = delete;
    auto operator=(ChatWsService&&) -> ChatWsService& = delete;
    ~ChatWsService();

    auto connect(std::unordered_map<std::string, std::string> const& extra_headers = {}) -> void;
    auto disconnect() -> void;
    // The session id the connect header carries: set by with_*(), or issued by the server.
    [[nodiscard]] auto session_id() const -> std::string;

    // ── Notification buses (pub-sub) ─────────────────────────────────────────
    EventBus<Expected<ConnectedNotif, WsError>> on_connected_notif;
    EventBus<Expected<DisconnectedNotif, WsError>> on_disconnected_notif;
    EventBus<Expected<AddedToTopicNotif, WsError>> on_added_to_topic_notif;
    EventBus<Expected<RemovedFromTopicNotif, WsError>> on_removed_from_topic_notif;
    EventBus<Expected<TopicDeletedNotif, WsError>> on_topic_deleted_notif;
    EventBus<Expected<NewChatNotif, WsError>> on_new_chat_notif;
    EventBus<Expected<ReadChatNotif, WsError>> on_read_chat_notif;
    EventBus<Expected<BanChatNotif, WsError>> on_ban_chat_notif;
    EventBus<Expected<UnbanChatNotif, WsError>> on_unban_chat_notif;
    EventBus<Expected<TopicBanChatNotif, WsError>> on_topic_ban_chat_notif;
    EventBus<Expected<TopicUnbanChatNotif, WsError>> on_topic_unban_chat_notif;
    EventBus<Expected<TopicUpdatedNotif, WsError>> on_topic_updated_notif;
    EventBus<Expected<UserMutedNotif, WsError>> on_user_muted_notif;
    EventBus<Expected<UserUnmutedNotif, WsError>> on_user_unmuted_notif;
    EventBus<Expected<NewSystemMessageNotif, WsError>> on_new_system_message_notif;
    EventBus<Expected<ServerShutdownNotif, WsError>> on_server_shutdown_notif;

    // ── Request methods (future-based) ───────────────────────────────────────
    [[nodiscard]] auto send_refresh_token(RefreshTokenRequest const& req) -> std::future<RefreshTokenResponse>;
    [[nodiscard]] auto send_get_user_config() -> std::future<GetUserConfigResponse>;
    [[nodiscard]] auto send_set_user_config(SetUserConfigRequest const& req) -> std::future<SetUserConfigResponse>;
    [[nodiscard]] auto send_create_topic(CreateTopicRequest const& req) -> std::future<CreateTopicResponse>;
    [[nodiscard]] auto send_join_topic(JoinTopicRequest const& req) -> std::future<JoinTopicResponse>;
    [[nodiscard]] auto send_quit_topic(QuitTopicRequest const& req) -> std::future<QuitTopicResponse>;
    [[nodiscard]] auto send_delete_topic(DeleteTopicRequest const& req) -> std::future<DeleteTopicResponse>;
    [[nodiscard]] auto send_query_group_topic(QueryGroupTopicRequest const& req) -> std::future<QueryGroupTopicResponse>;
    [[nodiscard]] auto send_query_personal_topic(QueryPersonalTopicRequest const& req) -> std::future<QueryPersonalTopicResponse>;
    [[nodiscard]] auto send_query_topic(QueryTopicRequest const& req) -> std::future<QueryTopicResponse>;
    [[nodiscard]] auto send_query_topic_by_id(QueryTopicByIdRequest const& req) -> std::future<QueryTopicByIdResponse>;
    [[nodiscard]] auto send_send_chat(SendChatRequest const& req) -> std::future<SendChatResponse>;
    [[nodiscard]] auto send_query_chat(QueryChatRequest const& req) -> std::future<QueryChatResponse>;
    [[nodiscard]] auto send_read_chat(ReadChatRequest const& req) -> std::future<ReadChatResponse>;
    [[nodiscard]] auto send_block_user(BlockUserRequest const& req) -> std::future<BlockUserResponse>;
    [[nodiscard]] auto send_unblock_user(UnblockUserRequest const& req) -> std::future<UnblockUserResponse>;
    [[nodiscard]] auto send_query_system_message(QuerySystemMessageRequest const& req) -> std::future<QuerySystemMessageResponse>;
    [[nodiscard]] auto send_update_system_messages(UpdateSystemMessagesRequest const& req) -> std::future<UpdateSystemMessagesResponse>;
    [[nodiscard]] auto send_delete_system_messages(DeleteSystemMessagesRequest const& req) -> std::future<DeleteSystemMessagesResponse>;
    [[nodiscard]] auto send_get_system_message_stats() -> std::future<GetSystemMessageStatsResponse>;
    [[nodiscard]] auto send_update_topic(UpdateTopicRequest const& req) -> std::future<UpdateTopicResponse>;
    [[nodiscard]] auto send_add_user_to_topic(AddUserToTopicRequest const& req) -> std::future<AddUserToTopicResponse>;
    [[nodiscard]] auto send_remove_user_from_topic(RemoveUserFromTopicRequest const& req) -> std::future<RemoveUserFromTopicResponse>;
    [[nodiscard]] auto send_query_public_group_topic(QueryPublicGroupTopicRequest const& req) -> std::future<QueryPublicGroupTopicResponse>;
    [[nodiscard]] auto send_sync_system_message() -> std::future<SyncSystemMessageResponse>;
    [[nodiscard]] auto send_disconnect() -> std::future<DisconnectResponse>;

private:
    auto dispatch(std::string const& raw) -> void;

    // Never blocks: the returned future settles later (response, timeout, or service teardown).
    template <typename ResponseT>
    [[nodiscard]] auto send_request(
        std::string const& msg_type,
        nlohmann::json params) -> std::future<ResponseT>;

    [[nodiscard]] auto build_ws_url() const -> std::string;

    IWebSocketConnection& conn_;
    IAccelByteInstance* sdk_{nullptr};

    mutable std::mutex session_mu_{};
    std::string session_id_{};

    std::mutex pending_mu_{};
    std::unordered_map<int64_t, PendingRequest> pending_{};
    std::atomic<int64_t> next_id_{1};
    accelbyte::FragmentAssembler assembler_{};
};

// ── send_request inline template ────────────────────────────────────────────

template <typename ResponseT>
auto ChatWsService::send_request(
    std::string const& msg_type,
    nlohmann::json params) -> std::future<ResponseT>
{
    auto const id = next_id_.fetch_add(1, std::memory_order_relaxed);

    auto [pending, result_future] = PendingRequest::create<ResponseT>(
        std::chrono::seconds{10}, msg_type + " timed out");
    {
        std::lock_guard<std::mutex> lk{pending_mu_};
        // Entries that timed out are never answered: drop them here.
        for (auto it = pending_.begin(); it != pending_.end();) {
            it = it->second.is_settled() ? pending_.erase(it) : std::next(it);
        }
        pending_.emplace(id, std::move(pending));
    }

    accelbyte::JsonRpcEnvelope out;
    out.id = std::to_string(id);
    out.method = msg_type;
    out.params = params.dump();
    static_cast<void>(conn_.send(accelbyte::json_rpc::encode(out)));

    return std::move(result_future);
}

} // namespace accelbyte::chat

#endif // !ACCELBYTE_SDK_CHAT_CHAT_WS_SERVICE_H_