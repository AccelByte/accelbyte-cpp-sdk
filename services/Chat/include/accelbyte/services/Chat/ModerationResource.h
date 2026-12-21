// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHAT_MODERATION_RESOURCE_H_
#define ACCELBYTE_CHAT_MODERATION_RESOURCE_H_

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

// ModerationGetSnapshotRequest — Retrieves a chat snapshot
// GET /chat/v1/public/namespaces/{namespace}/topic/{topic}/snapshot/{chatId}
struct ModerationGetSnapshotRequest {
    // Required fields
    std::string chat_id;
    std::string topic;

    explicit ModerationGetSnapshotRequest(std::string const& chat_id, std::string const& topic)
        : chat_id(chat_id), topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ModerationResource handles public-scoped moderation operations.
class ModerationResource {
public:
    explicit ModerationResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ModerationResource(ModerationResource const&) = delete;
    ModerationResource(ModerationResource&&) = default;
    auto operator=(ModerationResource const&) -> ModerationResource& = delete;
    auto operator=(ModerationResource&&) -> ModerationResource& = default;
    ~ModerationResource() = default;

    /// get_snapshot — Retrieves a chat snapshot
    ///
    /// Get the chat snapshot
    ///
    /// Request fields:
    ///
    /// - `chatId`: Unique identifier of the chat.
    /// - `namespace`: Game namespace
    /// - `topic`: Unique identifier of the topic.
    ///
    /// GET /chat/v1/public/namespaces/{namespace}/topic/{topic}/snapshot/{chatId}
    [[nodiscard]] auto get_snapshot(
        ModerationGetSnapshotRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChatSnapshots, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChatSnapshots, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/public/namespaces/{namespace}/topic/{topic}/snapshot/{chatId}");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsChatSnapshots>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ModerationGetSnapshotRequest — Retrieves a chat snapshot
// GET /chat/v1/admin/namespaces/{namespace}/snapshot/{chatId}
struct ModerationGetSnapshotRequest {
    // Required fields
    std::string chat_id;

    explicit ModerationGetSnapshotRequest(std::string const& chat_id)
        : chat_id(chat_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ModerationDeleteSnapshotRequest — Deletes a chat snapshot
// DELETE /chat/v1/admin/namespaces/{namespace}/snapshot/{chatId}
struct ModerationDeleteSnapshotRequest {
    // Required fields
    std::string chat_id;

    explicit ModerationDeleteSnapshotRequest(std::string const& chat_id)
        : chat_id(chat_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ModerationResource handles admin-scoped moderation operations.
class ModerationResource {
public:
    explicit ModerationResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ModerationResource(ModerationResource const&) = delete;
    ModerationResource(ModerationResource&&) = default;
    auto operator=(ModerationResource const&) -> ModerationResource& = delete;
    auto operator=(ModerationResource&&) -> ModerationResource& = default;
    ~ModerationResource() = default;

    /// get_snapshot — Retrieves a chat snapshot
    ///
    /// Get the chat snapshot
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `chatId`: Unique identifier of the chat.
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/v1/admin/namespaces/{namespace}/snapshot/{chatId}
    [[nodiscard]] auto get_snapshot(
        ModerationGetSnapshotRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChatSnapshots, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChatSnapshots, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/namespaces/{namespace}/snapshot/{chatId}");
            builder = builder.with_path_param("chatId", req.chat_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsChatSnapshots>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_snapshot — Deletes a chat snapshot
    ///
    /// Delete the chat snapshot
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:TOPIC [DELETE]
    ///
    /// Request fields:
    ///
    /// - `chatId`: Unique identifier of the chat.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /chat/v1/admin/namespaces/{namespace}/snapshot/{chatId}
    [[nodiscard]] auto delete_snapshot(
        ModerationDeleteSnapshotRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/chat/v1/admin/namespaces/{namespace}/snapshot/{chatId}");
            builder = builder.with_path_param("chatId", req.chat_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::chat

#endif // !ACCELBYTE_CHAT_MODERATION_RESOURCE_H_