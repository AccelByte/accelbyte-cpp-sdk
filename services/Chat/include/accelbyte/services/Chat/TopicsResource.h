// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHAT_TOPICS_RESOURCE_H_
#define ACCELBYTE_CHAT_TOPICS_RESOURCE_H_

#include "models/ChatModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::chat {

// TopicsListMutedRequest — Retrieves topics where the current user is muted
// GET /chat/public/namespaces/{namespace}/muted
struct TopicsListMutedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsListRequest — Lists chat topics in a namespace
// GET /chat/public/namespaces/{namespace}/topic
struct TopicsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> topic_type;
};

// TopicsBanMembersRequest — Bans members from a group topic
// POST /chat/public/namespaces/{namespace}/topic/{topic}/ban-members
struct TopicsBanMembersRequest {
    // Required fields
    std::string topic;
    models::ModelsPublicBanTopicMembersRequest body;

    explicit TopicsBanMembersRequest(std::string const& topic, models::ModelsPublicBanTopicMembersRequest const& body)
        : topic(topic), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsGetHistoryRequest — Retrieves chat message history for a topic
// GET /chat/public/namespaces/{namespace}/topic/{topic}/chats
struct TopicsGetHistoryRequest {
    // Required fields
    std::string topic;

    explicit TopicsGetHistoryRequest(std::string const& topic)
        : topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> order;
    std::optional<int64_t> start_created_at;
};

// TopicsDeleteRequest — Deletes a chat message
// DELETE /chat/public/namespaces/{namespace}/topic/{topic}/chats/{chatId}
struct TopicsDeleteRequest {
    // Required fields
    std::string chat_id;
    std::string topic;

    explicit TopicsDeleteRequest(std::string const& chat_id, std::string const& topic)
        : chat_id(chat_id), topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsMuteMemberRequest — Mutes a topic member for the given duration
// PUT /chat/public/namespaces/{namespace}/topic/{topic}/mute
struct TopicsMuteMemberRequest {
    // Required fields
    std::string topic;
    models::ApiMuteUserRequest body;

    explicit TopicsMuteMemberRequest(std::string const& topic, models::ApiMuteUserRequest const& body)
        : topic(topic), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsUnbanMembersRequest — Unbans members from a group topic
// POST /chat/public/namespaces/{namespace}/topic/{topic}/unban-members
struct TopicsUnbanMembersRequest {
    // Required fields
    std::string topic;
    models::ModelsPublicUnbanTopicMembersRequest body;

    explicit TopicsUnbanMembersRequest(std::string const& topic, models::ModelsPublicUnbanTopicMembersRequest const& body)
        : topic(topic), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsUnmuteMemberRequest — Removes the mute from a topic member
// PUT /chat/public/namespaces/{namespace}/topic/{topic}/unmute
struct TopicsUnmuteMemberRequest {
    // Required fields
    std::string topic;
    models::ApiUnmuteUserRequest body;

    explicit TopicsUnmuteMemberRequest(std::string const& topic, models::ApiUnmuteUserRequest const& body)
        : topic(topic), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsResource handles public-scoped topics operations.
class TopicsResource {
public:
    explicit TopicsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TopicsResource(TopicsResource const&) = delete;
    TopicsResource(TopicsResource&&) = default;
    auto operator=(TopicsResource const&) -> TopicsResource& = delete;
    auto operator=(TopicsResource&&) -> TopicsResource& = default;
    ~TopicsResource() = default;

    /// list_muted — Retrieves topics where the current user is muted
    ///
    /// Get chat muted topics in a namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/public/namespaces/{namespace}/muted
    [[nodiscard]] auto list_muted(
        TopicsListMutedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApiMutedTopicResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApiMutedTopicResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/public/namespaces/{namespace}/muted");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApiMutedTopicResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists chat topics in a namespace
    ///
    /// Lists chat topics in a namespace. Supports offset/limit pagination.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `topicType`: PERSONAL or GROUP
    ///
    /// GET /chat/public/namespaces/{namespace}/topic
    [[nodiscard]] auto list(
        TopicsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsChatMessageResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsChatMessageResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/public/namespaces/{namespace}/topic");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.topic_type.has_value())
                builder = builder.with_query_param("topicType", req.topic_type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsChatMessageResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// ban_members — Bans members from a group topic
    ///
    /// Ban topic members in a group topic.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Unique identifier of the topic.
    ///
    /// POST /chat/public/namespaces/{namespace}/topic/{topic}/ban-members
    [[nodiscard]] auto ban_members(
        TopicsBanMembersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPublicBanTopicMembersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPublicBanTopicMembersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/public/namespaces/{namespace}/topic/{topic}/ban-members");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPublicBanTopicMembersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history — Retrieves chat message history for a topic
    ///
    /// Get chat history in a namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID that receives the chat
    /// - `limit`: Number of results to return
    /// - `order`: Sort order for results. Valid values: createdAt:asc, createdAt:desc.
    /// - `startCreatedAt`: Filters results to messages created at or after this Unix timestamp (milliseconds).
    ///
    /// GET /chat/public/namespaces/{namespace}/topic/{topic}/chats
    [[nodiscard]] auto get_history(
        TopicsGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsChatMessageResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsChatMessageResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/public/namespaces/{namespace}/topic/{topic}/chats");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.start_created_at.has_value())
                builder = builder.with_query_param("startCreatedAt", std::to_string(req.start_created_at.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsChatMessageResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a chat message
    ///
    /// Delete chat.
    ///
    /// Request fields:
    ///
    /// - `chatId`: Chat ID od the chat
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID of the chat
    ///
    /// DELETE /chat/public/namespaces/{namespace}/topic/{topic}/chats/{chatId}
    [[nodiscard]] auto delete_(
        TopicsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/chat/public/namespaces/{namespace}/topic/{topic}/chats/{chatId}");
            builder = builder.with_path_param("chatId", req.chat_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// mute_member — Mutes a topic member for the given duration
    ///
    /// Mute user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Unique identifier of the topic.
    ///
    /// PUT /chat/public/namespaces/{namespace}/topic/{topic}/mute
    [[nodiscard]] auto mute_member(
        TopicsMuteMemberRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/chat/public/namespaces/{namespace}/topic/{topic}/mute");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// unban_members — Unbans members from a group topic
    ///
    /// Unban topic members in a group topic.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Unique identifier of the topic.
    ///
    /// POST /chat/public/namespaces/{namespace}/topic/{topic}/unban-members
    [[nodiscard]] auto unban_members(
        TopicsUnbanMembersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPublicUnbanTopicMembersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPublicUnbanTopicMembersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/public/namespaces/{namespace}/topic/{topic}/unban-members");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPublicUnbanTopicMembersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unmute_member — Removes the mute from a topic member
    ///
    /// Unmute user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Unique identifier of the topic.
    ///
    /// PUT /chat/public/namespaces/{namespace}/topic/{topic}/unmute
    [[nodiscard]] auto unmute_member(
        TopicsUnmuteMemberRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/chat/public/namespaces/{namespace}/topic/{topic}/unmute");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// TopicsFilterMessageRequest — Returns a filtered chat message with profanity analysis
// POST /chat/admin/namespaces/{namespace}/chat/filter
struct TopicsFilterMessageRequest {
    // Required fields
    models::ModelsMessageRequest body;

    explicit TopicsFilterMessageRequest(models::ModelsMessageRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> detail;
};

// TopicsGetHistoryRequest — Retrieves chat message history across all topics in a namespace
// GET /chat/admin/namespaces/{namespace}/chats
struct TopicsGetHistoryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> chat_id;
    std::optional<int64_t> end_created_at;
    std::optional<std::string> keyword;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> sender_user_id;
    std::optional<std::string> shard_id;
    std::optional<int64_t> start_created_at;
    std::optional<std::vector<std::string>> topic;
    std::optional<bool> unfiltered;
};

// TopicsCreateNamespaceRequest — Creates a namespace group topic
// POST /chat/admin/namespaces/{namespace}/namespace-topic
struct TopicsCreateNamespaceRequest {
    // Required fields
    models::ApiCreateNamespaceTopicParams body;

    explicit TopicsCreateNamespaceRequest(models::ApiCreateNamespaceTopicParams const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsGetRequest — Lists chat topics in a namespace
// GET /chat/admin/namespaces/{namespace}/topic
struct TopicsGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> topic_type;
};

// TopicsCreateRequest — Creates a group chat topic
// POST /chat/admin/namespaces/{namespace}/topic
struct TopicsCreateRequest {
    // Required fields
    models::ApiCreateTopicParams body;

    explicit TopicsCreateRequest(models::ApiCreateTopicParams const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsListChannelsRequest — Lists channel chat topics in a namespace
// GET /chat/admin/namespaces/{namespace}/topic/channel
struct TopicsListChannelsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> topic_name;
};

// TopicsGetChannelSummaryRequest — Retrieves a summary of channel topics in a namespace
// GET /chat/admin/namespaces/{namespace}/topic/channel/summary
struct TopicsGetChannelSummaryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsSearchLogRequest — Queries the topic activity log for a namespace
// GET /chat/admin/namespaces/{namespace}/topic/log
struct TopicsSearchLogRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> end_created_at;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sender_user_id;
    std::optional<int64_t> start_created_at;
    std::optional<std::string> topic_id;
    std::optional<std::vector<std::string>> topic_ids;
    std::optional<std::string> user_id;
};

// TopicsUpdateRequest — Updates group topic information
// PUT /chat/admin/namespaces/{namespace}/topic/{topic}
struct TopicsUpdateRequest {
    // Required fields
    std::string topic;
    models::ApiUpdateTopicParams body;

    explicit TopicsUpdateRequest(std::string const& topic, models::ApiUpdateTopicParams const& body)
        : topic(topic), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsDeleteRequest — Deletes a group chat topic
// DELETE /chat/admin/namespaces/{namespace}/topic/{topic}
struct TopicsDeleteRequest {
    // Required fields
    std::string topic;

    explicit TopicsDeleteRequest(std::string const& topic)
        : topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsBanMembersRequest — Bans users from a group topic
// POST /chat/admin/namespaces/{namespace}/topic/{topic}/ban-members
struct TopicsBanMembersRequest {
    // Required fields
    std::string topic;
    models::ModelsBanTopicMemberParam body;

    explicit TopicsBanMembersRequest(std::string const& topic, models::ModelsBanTopicMemberParam const& body)
        : topic(topic), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsGetChannelInfoRequest — Retrieves details of a channel topic
// GET /chat/admin/namespaces/{namespace}/topic/{topic}/channel
struct TopicsGetChannelInfoRequest {
    // Required fields
    std::string topic;

    explicit TopicsGetChannelInfoRequest(std::string const& topic)
        : topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsSendRequest — Sends a system message to a group topic
// POST /chat/admin/namespaces/{namespace}/topic/{topic}/chats
struct TopicsSendRequest {
    // Required fields
    std::string topic;
    models::ApiSendChatParams body;

    explicit TopicsSendRequest(std::string const& topic, models::ApiSendChatParams const& body)
        : topic(topic), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsDeleteMessageRequest — Deletes a chat message from a topic
// DELETE /chat/admin/namespaces/{namespace}/topic/{topic}/chats/{chatId}
struct TopicsDeleteMessageRequest {
    // Required fields
    std::string chat_id;
    std::string topic;

    explicit TopicsDeleteMessageRequest(std::string const& chat_id, std::string const& topic)
        : chat_id(chat_id), topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsListMembersRequest — Lists members of a topic
// GET /chat/admin/namespaces/{namespace}/topic/{topic}/members
struct TopicsListMembersRequest {
    // Required fields
    std::string topic;

    explicit TopicsListMembersRequest(std::string const& topic)
        : topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_banned;
    std::optional<bool> is_moderator;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> shard_id;
};

// TopicsListShardsRequest — Lists shards for a topic
// GET /chat/admin/namespaces/{namespace}/topic/{topic}/shards
struct TopicsListShardsRequest {
    // Required fields
    std::string topic;

    explicit TopicsListShardsRequest(std::string const& topic)
        : topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsUnbanMembersRequest — Unbans users from a group topic
// POST /chat/admin/namespaces/{namespace}/topic/{topic}/unban-members
struct TopicsUnbanMembersRequest {
    // Required fields
    std::string topic;
    models::ModelsUnbanTopicMemberParam body;

    explicit TopicsUnbanMembersRequest(std::string const& topic, models::ModelsUnbanTopicMemberParam const& body)
        : topic(topic), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsAddMemberRequest — Adds a user to a topic
// POST /chat/admin/namespaces/{namespace}/topic/{topic}/user/{userId}
struct TopicsAddMemberRequest {
    // Required fields
    std::string topic;
    std::string user_id;
    models::ApiAddMemberParams body;

    explicit TopicsAddMemberRequest(std::string const& topic, std::string const& user_id, models::ApiAddMemberParams const& body)
        : topic(topic), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsRemoveMemberRequest — Removes a user from a topic
// DELETE /chat/admin/namespaces/{namespace}/topic/{topic}/user/{userId}
struct TopicsRemoveMemberRequest {
    // Required fields
    std::string topic;
    std::string user_id;

    explicit TopicsRemoveMemberRequest(std::string const& topic, std::string const& user_id)
        : topic(topic), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsListRequest — Lists topics in a namespace
// GET /chat/admin/namespaces/{namespace}/topics
struct TopicsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> include_members;
    std::optional<bool> include_past_members;
    std::optional<bool> include_past_topics;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::vector<std::string>> topic;
    std::optional<std::string> topic_sub_type;
    std::optional<std::string> topic_type;
    std::optional<std::string> user_id;
};

// TopicsListJoinedRequest — Lists topics a user belongs to
// GET /chat/admin/namespaces/{namespace}/users/{userId}/topics
struct TopicsListJoinedRequest {
    // Required fields
    std::string user_id;

    explicit TopicsListJoinedRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> include_past_topics;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> topic_sub_type;
    std::optional<std::string> topic_type;
};

// TopicsResource handles admin-scoped topics operations.
class TopicsResource {
public:
    explicit TopicsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TopicsResource(TopicsResource const&) = delete;
    TopicsResource(TopicsResource&&) = default;
    auto operator=(TopicsResource const&) -> TopicsResource& = delete;
    auto operator=(TopicsResource&&) -> TopicsResource& = default;
    ~TopicsResource() = default;

    /// filter_message — Returns a filtered chat message with profanity analysis
    ///
    /// For testing purpose, doesn't send any message to the topic. Always do filter regardless of enableProfanityFilter configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `detail`: Includes filter driver details in the response when set to true.
    ///
    /// POST /chat/admin/namespaces/{namespace}/chat/filter
    [[nodiscard]] auto filter_message(
        TopicsFilterMessageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMessageResultWithAttributes, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMessageResultWithAttributes, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/chat/filter");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.detail.has_value())
                builder = builder.with_query_param("detail", req.detail.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsMessageResultWithAttributes>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history — Retrieves chat message history across all topics in a namespace
    ///
    /// Retrieves the message history across all topics in a namespace. Supports offset/limit pagination; use the `next` and `previous` cursor fields in the response to navigate pages.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `chatId`: Filters results to messages with the specified chat IDs.
    /// - `endCreatedAt`: End date
    /// - `keyword`: Keyword containing in message
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `order`: Sort order for results. Valid values: createdAt:asc, createdAt:desc.
    /// - `senderUserId`: Filters results to messages sent by this user.
    /// - `shardId`: Filters results to messages from the specified shard.
    /// - `startCreatedAt`: Start date
    /// - `topic`: Topic ID that receives the chat
    /// - `unfiltered`: Unfiltered chat messages
    ///
    /// GET /chat/admin/namespaces/{namespace}/chats
    [[nodiscard]] auto get_history(
        TopicsGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChatMessageWithPaginationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChatMessageWithPaginationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/chats");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.chat_id.has_value()) {
                std::string joined;
                for (auto const& v : req.chat_id.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("chatId", joined);
            }
            if (req.end_created_at.has_value())
                builder = builder.with_query_param("endCreatedAt", std::to_string(req.end_created_at.value()));
            if (req.keyword.has_value())
                builder = builder.with_query_param("keyword", req.keyword.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.sender_user_id.has_value())
                builder = builder.with_query_param("senderUserId", req.sender_user_id.value());
            if (req.shard_id.has_value())
                builder = builder.with_query_param("shardId", req.shard_id.value());
            if (req.start_created_at.has_value())
                builder = builder.with_query_param("startCreatedAt", std::to_string(req.start_created_at.value()));
            if (req.topic.has_value()) {
                std::string joined;
                for (auto const& v : req.topic.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("topic", joined);
            }
            if (req.unfiltered.has_value())
                builder = builder.with_query_param("unfiltered", req.unfiltered.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsChatMessageWithPaginationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_namespace — Creates a namespace group topic
    ///
    /// Create new namespace group topic in a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /chat/admin/namespaces/{namespace}/namespace-topic
    [[nodiscard]] auto create_namespace(
        TopicsCreateNamespaceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiCreateTopicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiCreateTopicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/namespace-topic");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiCreateTopicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Lists chat topics in a namespace
    ///
    /// Lists chat topics in a namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `topicType`: PERSONAL or GROUP
    ///
    /// GET /chat/admin/namespaces/{namespace}/topic
    [[nodiscard]] auto get(
        TopicsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsTopicResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsTopicResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.topic_type.has_value())
                builder = builder.with_query_param("topicType", req.topic_type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsTopicResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a group chat topic
    ///
    /// Create new group topic in a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /chat/admin/namespaces/{namespace}/topic
    [[nodiscard]] auto create(
        TopicsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiCreateTopicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiCreateTopicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiCreateTopicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_channels — Lists channel chat topics in a namespace
    ///
    /// Lists channel-type chat topics in a namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `topicName`: Filters results to topics whose name contains this string.
    ///
    /// GET /chat/admin/namespaces/{namespace}/topic/channel
    [[nodiscard]] auto list_channels(
        TopicsListChannelsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChannelTopicWithPaginationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChannelTopicWithPaginationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/channel");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.topic_name.has_value())
                builder = builder.with_query_param("topicName", req.topic_name.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsChannelTopicWithPaginationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_channel_summary — Retrieves a summary of channel topics in a namespace
    ///
    /// Returns aggregated statistics and metadata for channel topics in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/admin/namespaces/{namespace}/topic/channel/summary
    [[nodiscard]] auto get_channel_summary(
        TopicsGetChannelSummaryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChannelTopicSummaryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChannelTopicSummaryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/channel/summary");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsChannelTopicSummaryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// search_log — Queries the topic activity log for a namespace
    ///
    /// Queries the topic activity log for a namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endCreatedAt`: End date
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `senderUserId`: User ID of the message sender to filter results by.
    /// - `startCreatedAt`: Start date
    /// - `topicId`: Filters results to the specified topic.
    /// - `topicIds`: Filters results to the specified topics.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /chat/admin/namespaces/{namespace}/topic/log
    [[nodiscard]] auto search_log(
        TopicsSearchLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsTopicLogWithPaginationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsTopicLogWithPaginationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/log");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end_created_at.has_value())
                builder = builder.with_query_param("endCreatedAt", std::to_string(req.end_created_at.value()));
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sender_user_id.has_value())
                builder = builder.with_query_param("senderUserId", req.sender_user_id.value());
            if (req.start_created_at.has_value())
                builder = builder.with_query_param("startCreatedAt", std::to_string(req.start_created_at.value()));
            if (req.topic_id.has_value())
                builder = builder.with_query_param("topicId", req.topic_id.value());
            if (req.topic_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.topic_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("topicIds", joined);
            }
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsTopicLogWithPaginationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates group topic information
    ///
    /// Update group topic in a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID that receives the chat
    ///
    /// PUT /chat/admin/namespaces/{namespace}/topic/{topic}
    [[nodiscard]] auto update(
        TopicsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiCreateTopicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiCreateTopicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiCreateTopicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a group chat topic
    ///
    /// Delete topic in a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID that receives the chat
    ///
    /// DELETE /chat/admin/namespaces/{namespace}/topic/{topic}
    [[nodiscard]] auto delete_(
        TopicsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::MessageActionDeleteTopicResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::MessageActionDeleteTopicResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::MessageActionDeleteTopicResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// ban_members — Bans users from a group topic
    ///
    /// Ban users in some topic. banned user not assigned to shard for channel topic, and cannot send and query chat.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID that receives the chat
    ///
    /// POST /chat/admin/namespaces/{namespace}/topic/{topic}/ban-members
    [[nodiscard]] auto ban_members(
        TopicsBanMembersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBanTopicMemberResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBanTopicMemberResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}/ban-members");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsBanTopicMemberResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_channel_info — Retrieves details of a channel topic
    ///
    /// Returns configuration and metadata for the specified channel topic, including its settings and current state.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Unique identifier of the topic.
    ///
    /// GET /chat/admin/namespaces/{namespace}/topic/{topic}/channel
    [[nodiscard]] auto get_channel_info(
        TopicsGetChannelInfoRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChannelTopicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChannelTopicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}/channel");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsChannelTopicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// send — Sends a system message to a group topic
    ///
    /// Send message to chat topic as system.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID that receives the chat
    ///
    /// POST /chat/admin/namespaces/{namespace}/topic/{topic}/chats
    [[nodiscard]] auto send(
        TopicsSendRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChatMessageResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChatMessageResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}/chats");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsChatMessageResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_message — Deletes a chat message from a topic
    ///
    /// Delete chat.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [DELETE]
    ///
    /// Request fields:
    ///
    /// - `chatId`: Chat ID od the chat
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID of the chat
    ///
    /// DELETE /chat/admin/namespaces/{namespace}/topic/{topic}/chats/{chatId}
    [[nodiscard]] auto delete_message(
        TopicsDeleteMessageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}/chats/{chatId}");
            builder = builder.with_path_param("chatId", req.chat_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list_members — Lists members of a topic
    ///
    /// Lists members of a topic. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Unique identifier of the topic.
    /// - `isBanned`: Only show banned member
    /// - `isModerator`: Only show moderator member
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `shardId`: Filters results to members on the specified shard.
    ///
    /// GET /chat/admin/namespaces/{namespace}/topic/{topic}/members
    [[nodiscard]] auto list_members(
        TopicsListMembersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsTopicMemberWithPaginationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsTopicMemberWithPaginationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}/members");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            if (req.is_banned.has_value())
                builder = builder.with_query_param("isBanned", req.is_banned.value() ? "true" : "false");
            if (req.is_moderator.has_value())
                builder = builder.with_query_param("isModerator", req.is_moderator.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.shard_id.has_value())
                builder = builder.with_query_param("shardId", req.shard_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsTopicMemberWithPaginationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_shards — Lists shards for a topic
    ///
    /// Get shard list from topic.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Unique identifier of the topic.
    ///
    /// GET /chat/admin/namespaces/{namespace}/topic/{topic}/shards
    [[nodiscard]] auto list_shards(
        TopicsListShardsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<std::string>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<std::string>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}/shards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<std::string>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unban_members — Unbans users from a group topic
    ///
    /// Unban users in some topic.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID that receives the chat
    ///
    /// POST /chat/admin/namespaces/{namespace}/topic/{topic}/unban-members
    [[nodiscard]] auto unban_members(
        TopicsUnbanMembersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUnbanTopicMemberResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUnbanTopicMemberResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}/unban-members");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUnbanTopicMemberResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// add_member — Adds a user to a topic
    ///
    /// Add new member for topic in a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID that will added user to
    /// - `userId`: AccelByte user ID
    ///
    /// POST /chat/admin/namespaces/{namespace}/topic/{topic}/user/{userId}
    [[nodiscard]] auto add_member(
        TopicsAddMemberRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::MessageActionAddUserToTopicResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::MessageActionAddUserToTopicResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}/user/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::MessageActionAddUserToTopicResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// remove_member — Removes a user from a topic
    ///
    /// Remove member from topic in a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic ID that will removed user from
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /chat/admin/namespaces/{namespace}/topic/{topic}/user/{userId}
    [[nodiscard]] auto remove_member(
        TopicsRemoveMemberRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::MessageActionAddUserToTopicResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::MessageActionAddUserToTopicResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topic/{topic}/user/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::MessageActionAddUserToTopicResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists topics in a namespace
    ///
    /// Lists topics in a namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `includeMembers`: Include topic's members
    /// - `includePastMembers`: Include past members (user that had left topic)
    /// - `includePastTopics`: Includes soft-deleted topics in the results.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `topic`: Filters results to the specified topic ID.
    /// - `topicSubType`: Filters results to topics with the specified sub-type.
    /// - `topicType`: Filters results to topics with the specified type.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /chat/admin/namespaces/{namespace}/topics
    [[nodiscard]] auto list(
        TopicsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsTopicInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsTopicInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/topics");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.include_members.has_value())
                builder = builder.with_query_param("includeMembers", req.include_members.value() ? "true" : "false");
            if (req.include_past_members.has_value())
                builder = builder.with_query_param("includePastMembers", req.include_past_members.value() ? "true" : "false");
            if (req.include_past_topics.has_value())
                builder = builder.with_query_param("includePastTopics", req.include_past_topics.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.topic.has_value()) {
                std::string joined;
                for (auto const& v : req.topic.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("topic", joined);
            }
            if (req.topic_sub_type.has_value())
                builder = builder.with_query_param("topicSubType", req.topic_sub_type.value());
            if (req.topic_type.has_value())
                builder = builder.with_query_param("topicType", req.topic_type.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsTopicInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_joined — Lists topics a user belongs to
    ///
    /// Lists topics a user belongs to in a namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `includePastTopics`: When true will include topics that user already left
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `topicSubType`: Filters results to topics with the specified sub-type.
    /// - `topicType`: Filters results to topics with the specified type.
    ///
    /// GET /chat/admin/namespaces/{namespace}/users/{userId}/topics
    [[nodiscard]] auto list_joined(
        TopicsListJoinedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsUsersTopic>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsUsersTopic>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/admin/namespaces/{namespace}/users/{userId}/topics");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.include_past_topics.has_value())
                builder = builder.with_query_param("includePastTopics", req.include_past_topics.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.topic_sub_type.has_value())
                builder = builder.with_query_param("topicSubType", req.topic_sub_type.value());
            if (req.topic_type.has_value())
                builder = builder.with_query_param("topicType", req.topic_type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsUsersTopic>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::chat

#endif // !ACCELBYTE_CHAT_TOPICS_RESOURCE_H_