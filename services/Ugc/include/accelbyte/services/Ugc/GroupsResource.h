// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_GROUPS_RESOURCE_H_
#define ACCELBYTE_UGC_GROUPS_RESOURCE_H_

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

// GroupsListRequest — Lists all groups for a user
// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups
struct GroupsListRequest {
    // Required fields
    std::string user_id;

    explicit GroupsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsCreateRequest — Creates a content group for a user
// POST /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups
struct GroupsCreateRequest {
    // Required fields
    std::string user_id;
    models::ModelsCreateGroupRequest body;

    explicit GroupsCreateRequest(std::string const& user_id, models::ModelsCreateGroupRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsGetRequest — Retrieves a content group for a user
// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}
struct GroupsGetRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit GroupsGetRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdateRequest — Updates a content group for a user
// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}
struct GroupsUpdateRequest {
    // Required fields
    std::string group_id;
    std::string user_id;
    models::ModelsCreateGroupRequest body;

    explicit GroupsUpdateRequest(std::string const& group_id, std::string const& user_id, models::ModelsCreateGroupRequest const& body)
        : group_id(group_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsDeleteRequest — Deletes a content group for a user
// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}
struct GroupsDeleteRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit GroupsDeleteRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsListContentV1Request — Lists content in a group (legacy)
// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents
struct GroupsListContentV1Request {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit GroupsListContentV1Request(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsListContentRequest — Lists content entries belonging to a group
// GET /ugc/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents
struct GroupsListContentRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit GroupsListContentRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsResource handles public-scoped groups operations.
class GroupsResource {
public:
    explicit GroupsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GroupsResource(GroupsResource const&) = delete;
    GroupsResource(GroupsResource&&) = default;
    auto operator=(GroupsResource const&) -> GroupsResource& = delete;
    auto operator=(GroupsResource&&) -> GroupsResource& = default;
    ~GroupsResource() = default;

    /// list — Lists all groups for a user
    ///
    /// Get user groups paginated
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups
    [[nodiscard]] auto list(
        GroupsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/groups");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a content group for a user
    ///
    /// Create group
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups
    [[nodiscard]] auto create(
        GroupsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/groups");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a content group for a user
    ///
    /// Get user groups by group ID
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}
    [[nodiscard]] auto get(
        GroupsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a content group for a user
    ///
    /// Replace group name and contents with new ones
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}
    [[nodiscard]] auto update(
        GroupsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a content group for a user
    ///
    /// Delete user group by group ID
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [DELETE]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}
    [[nodiscard]] auto delete_(
        GroupsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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

    /// list_content_v1 — Lists content in a group (legacy)
    ///
    /// Lists content entries belonging to a group. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents
    [[nodiscard]] [[deprecated("Deprecated: use list_content() instead. This is API v1, an older version kept for compatibility.")]] auto list_content_v1(
        GroupsListContentV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents");
            builder = builder.with_path_param("groupId", req.group_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_content — Lists content entries belonging to a group
    ///
    /// Lists content entries belonging to a group. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents
    [[nodiscard]] auto list_content(
        GroupsListContentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents");
            builder = builder.with_path_param("groupId", req.group_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// GroupsListRequest — Lists all user groups in a namespace
// GET /ugc/v1/admin/namespaces/{namespace}/groups
struct GroupsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsCreateRequest — Creates a group in the namespace
// POST /ugc/v1/admin/namespaces/{namespace}/groups
struct GroupsCreateRequest {
    // Required fields
    models::ModelsCreateGroupRequest body;

    explicit GroupsCreateRequest(models::ModelsCreateGroupRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsGetRequest — Retrieves a specific user group by ID
// GET /ugc/v1/admin/namespaces/{namespace}/groups/{groupId}
struct GroupsGetRequest {
    // Required fields
    std::string group_id;

    explicit GroupsGetRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdateRequest — Updates a group by replacing its name and contents
// PUT /ugc/v1/admin/namespaces/{namespace}/groups/{groupId}
struct GroupsUpdateRequest {
    // Required fields
    std::string group_id;
    models::ModelsCreateGroupRequest body;

    explicit GroupsUpdateRequest(std::string const& group_id, models::ModelsCreateGroupRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsDeleteRequest — Deletes a group by ID
// DELETE /ugc/v1/admin/namespaces/{namespace}/groups/{groupId}
struct GroupsDeleteRequest {
    // Required fields
    std::string group_id;

    explicit GroupsDeleteRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsListContentV1Request — Lists contents belonging to a group (legacy)
// GET /ugc/v1/admin/namespaces/{namespace}/groups/{groupId}/contents
struct GroupsListContentV1Request {
    // Required fields
    std::string group_id;

    explicit GroupsListContentV1Request(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsListUserRequest — Lists all groups for a user
// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups
struct GroupsListUserRequest {
    // Required fields
    std::string user_id;

    explicit GroupsListUserRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsGetUserRequest — Retrieves a specific group for a user
// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}
struct GroupsGetUserRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit GroupsGetUserRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdateUserRequest — Updates a group for a user
// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}
struct GroupsUpdateUserRequest {
    // Required fields
    std::string group_id;
    std::string user_id;
    models::ModelsCreateGroupRequest body;

    explicit GroupsUpdateUserRequest(std::string const& group_id, std::string const& user_id, models::ModelsCreateGroupRequest const& body)
        : group_id(group_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsDeleteUserRequest — Deletes a group for a user
// DELETE /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}
struct GroupsDeleteUserRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit GroupsDeleteUserRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsListContentsUserRequest — Lists contents belonging to a group for a user (legacy)
// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents
struct GroupsListContentsUserRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit GroupsListContentsUserRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsListContentRequest — Lists content in a group
// GET /ugc/v2/admin/namespaces/{namespace}/groups/{groupId}/contents
struct GroupsListContentRequest {
    // Required fields
    std::string group_id;

    explicit GroupsListContentRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsListContentUserRequest — Lists content in a group for a user
// GET /ugc/v2/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents
struct GroupsListContentUserRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit GroupsListContentUserRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsResource handles admin-scoped groups operations.
class GroupsResource {
public:
    explicit GroupsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GroupsResource(GroupsResource const&) = delete;
    GroupsResource(GroupsResource&&) = default;
    auto operator=(GroupsResource const&) -> GroupsResource& = delete;
    auto operator=(GroupsResource&&) -> GroupsResource& = default;
    ~GroupsResource() = default;

    /// list — Lists all user groups in a namespace
    ///
    /// Get user group paginated
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/groups
    [[nodiscard]] auto list(
        GroupsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/groups");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a group in the namespace
    ///
    /// Create group
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/admin/namespaces/{namespace}/groups
    [[nodiscard]] auto create(
        GroupsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/groups");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a specific user group by ID
    ///
    /// Get user group by group ID
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier of the group.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] auto get(
        GroupsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a group by replacing its name and contents
    ///
    /// Replace group name and contents with new ones.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier of the group to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] auto update(
        GroupsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a group by ID
    ///
    /// Delete group by group ID
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [DELETE]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier of the group to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] auto delete_(
        GroupsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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

    /// list_content_v1 — Lists contents belonging to a group (legacy)
    ///
    /// Lists contents belonging to the specified group. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier of the group.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/groups/{groupId}/contents
    [[nodiscard]] [[deprecated("Deprecated: use list_content() instead. This is API v1, an older version kept for compatibility.")]] auto list_content_v1(
        GroupsListContentV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/groups/{groupId}/contents");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_user — Lists all groups for a user
    ///
    /// Get user group paginated
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups
    [[nodiscard]] auto list_user(
        GroupsListUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_user — Retrieves a specific group for a user
    ///
    /// Get user group by group ID
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier of the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}
    [[nodiscard]] auto get_user(
        GroupsGetUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_user — Updates a group for a user
    ///
    /// Replace group name and contents with new ones.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier of the group to update.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}
    [[nodiscard]] auto update_user(
        GroupsUpdateUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_user — Deletes a group for a user
    ///
    /// Delete group
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENTGROUP [DELETE]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier of the group to delete.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}
    [[nodiscard]] auto delete_user(
        GroupsDeleteUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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

    /// list_contents_user — Lists contents belonging to a group for a user (legacy)
    ///
    /// Lists contents belonging to the specified group for a user. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier of the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents
    [[nodiscard]] auto list_contents_user(
        GroupsListContentsUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents");
            builder = builder.with_path_param("groupId", req.group_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_content — Lists content in a group
    ///
    /// Lists content entries belonging to a group. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/groups/{groupId}/contents
    [[nodiscard]] auto list_content(
        GroupsListContentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/groups/{groupId}/contents");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_content_user — Lists content in a group for a user
    ///
    /// Lists content entries belonging to a group. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents
    [[nodiscard]] auto list_content_user(
        GroupsListContentUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}/contents");
            builder = builder.with_path_param("groupId", req.group_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_GROUPS_RESOURCE_H_