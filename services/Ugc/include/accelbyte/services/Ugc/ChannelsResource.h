// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_CHANNELS_RESOURCE_H_
#define ACCELBYTE_UGC_CHANNELS_RESOURCE_H_

#include "models/UgcModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::ugc {

// ChannelsListRequest — Lists channels for a user
// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels
struct ChannelsListRequest {
    // Required fields
    std::string user_id;

    explicit ChannelsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
};

// ChannelsCreateRequest — Creates a channel for a user
// POST /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels
struct ChannelsCreateRequest {
    // Required fields
    std::string user_id;
    models::ModelsPublicChannelRequest body;

    explicit ChannelsCreateRequest(std::string const& user_id, models::ModelsPublicChannelRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChannelsUpdateRequest — Updates a user's channel
// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}
struct ChannelsUpdateRequest {
    // Required fields
    std::string channel_id;
    std::string user_id;
    models::ModelsUpdateChannelRequest body;

    explicit ChannelsUpdateRequest(std::string const& channel_id, std::string const& user_id, models::ModelsUpdateChannelRequest const& body)
        : channel_id(channel_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChannelsDeleteRequest — Deletes a channel for a user
// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}
struct ChannelsDeleteRequest {
    // Required fields
    std::string channel_id;
    std::string user_id;

    explicit ChannelsDeleteRequest(std::string const& channel_id, std::string const& user_id)
        : channel_id(channel_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChannelsResource handles public-scoped channels operations.
class ChannelsResource {
public:
    explicit ChannelsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ChannelsResource(ChannelsResource const&) = delete;
    ChannelsResource(ChannelsResource&&) = default;
    auto operator=(ChannelsResource const&) -> ChannelsResource& = delete;
    auto operator=(ChannelsResource&&) -> ChannelsResource& = default;
    ~ChannelsResource() = default;

    /// list — Lists channels for a user
    ///
    /// Get user channel paginated
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CHANNEL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `name`: Likes filter by channel name
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels
    [[nodiscard]] auto list(
        ChannelsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGetChannelResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGetChannelResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGetChannelResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a channel for a user
    ///
    /// Create user channel
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CHANNEL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels
    [[nodiscard]] auto create(
        ChannelsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsChannelResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a user's channel
    ///
    /// Update user channel
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CHANNEL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}
    [[nodiscard]] auto update(
        ChannelsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsChannelResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a channel for a user
    ///
    /// Delete user channel
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CHANNEL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}
    [[nodiscard]] auto delete_(
        ChannelsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

namespace admin {

// ChannelsListRequest — Lists channels in the namespace
// GET /ugc/v1/admin/namespaces/{namespace}/channels
struct ChannelsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ChannelsCreateRequest — Creates a channel in the namespace
// POST /ugc/v1/admin/namespaces/{namespace}/channels
struct ChannelsCreateRequest {
    // Required fields
    models::ModelsChannelRequest body;

    explicit ChannelsCreateRequest(models::ModelsChannelRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChannelsUpdateRequest — Updates a channel in the namespace
// PUT /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}
struct ChannelsUpdateRequest {
    // Required fields
    std::string channel_id;
    models::ModelsUpdateChannelRequest body;

    explicit ChannelsUpdateRequest(std::string const& channel_id, models::ModelsUpdateChannelRequest const& body)
        : channel_id(channel_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChannelsDeleteRequest — Deletes a channel from the namespace
// DELETE /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}
struct ChannelsDeleteRequest {
    // Required fields
    std::string channel_id;

    explicit ChannelsDeleteRequest(std::string const& channel_id)
        : channel_id(channel_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChannelsListUserRequest — Lists channels for a user
// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels
struct ChannelsListUserRequest {
    // Required fields
    std::string user_id;

    explicit ChannelsListUserRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
};

// ChannelsUpdateUserRequest — Updates a user's channel
// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}
struct ChannelsUpdateUserRequest {
    // Required fields
    std::string channel_id;
    std::string user_id;
    models::ModelsUpdateChannelRequest body;

    explicit ChannelsUpdateUserRequest(std::string const& channel_id, std::string const& user_id, models::ModelsUpdateChannelRequest const& body)
        : channel_id(channel_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChannelsDeleteUserRequest — Deletes a channel for a user
// DELETE /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}
struct ChannelsDeleteUserRequest {
    // Required fields
    std::string channel_id;
    std::string user_id;

    explicit ChannelsDeleteUserRequest(std::string const& channel_id, std::string const& user_id)
        : channel_id(channel_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChannelsResource handles admin-scoped channels operations.
class ChannelsResource {
public:
    explicit ChannelsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ChannelsResource(ChannelsResource const&) = delete;
    ChannelsResource(ChannelsResource&&) = default;
    auto operator=(ChannelsResource const&) -> ChannelsResource& = delete;
    auto operator=(ChannelsResource&&) -> ChannelsResource& = default;
    ~ChannelsResource() = default;

    /// list — Lists channels in the namespace
    ///
    /// Get official channel paginated
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CHANNEL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/channels
    [[nodiscard]] auto list(
        ChannelsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGetChannelResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGetChannelResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/channels");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGetChannelResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a channel in the namespace
    ///
    /// Create official channel
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CHANNEL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/admin/namespaces/{namespace}/channels
    [[nodiscard]] auto create(
        ChannelsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/channels");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsChannelResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a channel in the namespace
    ///
    /// Update official channel
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CHANNEL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}
    [[nodiscard]] auto update(
        ChannelsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/channels/{channelId}");
            builder = builder.with_path_param("channelId", req.channel_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsChannelResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a channel from the namespace
    ///
    /// Delete official channel
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CHANNEL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}
    [[nodiscard]] auto delete_(
        ChannelsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/channels/{channelId}");
            builder = builder.with_path_param("channelId", req.channel_id);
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

    /// list_user — Lists channels for a user
    ///
    /// Get user channel paginated
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CHANNEL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `name`: Likes filter by channel name
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels
    [[nodiscard]] auto list_user(
        ChannelsListUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGetChannelResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGetChannelResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGetChannelResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_user — Updates a user's channel
    ///
    /// Update user channel
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CHANNEL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel to update.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}
    [[nodiscard]] auto update_user(
        ChannelsUpdateUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsChannelResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsChannelResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_user — Deletes a channel for a user
    ///
    /// Delete user channel
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CHANNEL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel to delete.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}
    [[nodiscard]] auto delete_user(
        ChannelsDeleteUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_CHANNELS_RESOURCE_H_