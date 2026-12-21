// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GROUP_ROLES_RESOURCE_H_
#define ACCELBYTE_GROUP_ROLES_RESOURCE_H_

#include "models/GroupModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::group {

// RolesListV1Request — Lists member roles
// GET /group/v1/public/namespaces/{namespace}/roles
struct RolesListV1Request {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RolesUpdateV1Request — Assigns a role to a group member
// POST /group/v1/public/namespaces/{namespace}/roles/{memberRoleId}/members
struct RolesUpdateV1Request {
    // Required fields
    std::string member_role_id;
    models::ModelsAssignRoleToMemberRequest body;

    explicit RolesUpdateV1Request(std::string const& member_role_id, models::ModelsAssignRoleToMemberRequest const& body)
        : member_role_id(member_role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesDeleteV1Request — Removes a role from a group member
// DELETE /group/v1/public/namespaces/{namespace}/roles/{memberRoleId}/members
struct RolesDeleteV1Request {
    // Required fields
    std::string member_role_id;
    models::ModelsRemoveRoleFromMemberRequest body;

    explicit RolesDeleteV1Request(std::string const& member_role_id, models::ModelsRemoveRoleFromMemberRequest const& body)
        : member_role_id(member_role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesListRequest — Lists member roles
// GET /group/v2/public/namespaces/{namespace}/roles
struct RolesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RolesUpdateRequest — Assigns a role to a group member
// POST /group/v2/public/namespaces/{namespace}/roles/{memberRoleId}/groups/{groupId}/members
struct RolesUpdateRequest {
    // Required fields
    std::string group_id;
    std::string member_role_id;
    models::ModelsAssignRoleToMemberRequest body;

    explicit RolesUpdateRequest(std::string const& group_id, std::string const& member_role_id, models::ModelsAssignRoleToMemberRequest const& body)
        : group_id(group_id), member_role_id(member_role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesDeleteRequest — Removes a role from a group member
// DELETE /group/v2/public/namespaces/{namespace}/roles/{memberRoleId}/groups/{groupId}/members
struct RolesDeleteRequest {
    // Required fields
    std::string group_id;
    std::string member_role_id;
    models::ModelsRemoveRoleFromMemberRequest body;

    explicit RolesDeleteRequest(std::string const& group_id, std::string const& member_role_id, models::ModelsRemoveRoleFromMemberRequest const& body)
        : group_id(group_id), member_role_id(member_role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesResource handles public-scoped roles operations.
class RolesResource {
public:
    explicit RolesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RolesResource(RolesResource const&) = delete;
    RolesResource(RolesResource&&) = default;
    auto operator=(RolesResource const&) -> RolesResource& = delete;
    auto operator=(RolesResource&&) -> RolesResource& = default;
    ~RolesResource() = default;

    /// list_v1 — Lists member roles
    ///
    /// Lists all member roles in the namespace. Requires the GROUP:ROLE [READ] member role permission. Supports pagination via the limit and offset query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v1/public/namespaces/{namespace}/roles
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v1, an older version kept for compatibility.")]] auto list_v1(
        RolesListV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetMemberRolesListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetMemberRolesListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/roles");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetMemberRolesListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_v1 — Assigns a role to a group member
    ///
    /// Assigns a member role to a group member. Requires the GROUP:ROLE [UPDATE] member role permission.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `memberRoleId`: Unique identifier for the member role to assign.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/public/namespaces/{namespace}/roles/{memberRoleId}/members
    [[nodiscard]] [[deprecated("Deprecated: use update() instead. This is API v1, an older version kept for compatibility.")]] auto update_v1(
        RolesUpdateV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/roles/{memberRoleId}/members");
            builder = builder.with_path_param("memberRoleId", req.member_role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserGroupInformationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_v1 — Removes a role from a group member
    ///
    /// Removes a member role from a group member. Requires the GROUP:ROLE [UPDATE] member role permission.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `memberRoleId`: Unique identifier for the member role to remove.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v1/public/namespaces/{namespace}/roles/{memberRoleId}/members
    [[nodiscard]] [[deprecated("Deprecated: use delete_() instead. This is API v1, an older version kept for compatibility.")]] auto delete_v1(
        RolesDeleteV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/roles/{memberRoleId}/members");
            builder = builder.with_path_param("memberRoleId", req.member_role_id);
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list — Lists member roles
    ///
    /// Lists all member roles in the namespace. Supports pagination via the limit and offset query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v2/public/namespaces/{namespace}/roles
    [[nodiscard]] auto list(
        RolesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetMemberRolesListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetMemberRolesListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/roles");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetMemberRolesListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Assigns a role to a group member
    ///
    /// Assigns a member role to a group member. Requires the GROUP:ROLE [UPDATE] member role permission.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `memberRoleId`: Unique identifier for the member role to assign.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v2/public/namespaces/{namespace}/roles/{memberRoleId}/groups/{groupId}/members
    [[nodiscard]] auto update(
        RolesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/roles/{memberRoleId}/groups/{groupId}/members");
            builder = builder.with_path_param("groupId", req.group_id);
            builder = builder.with_path_param("memberRoleId", req.member_role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserGroupInformationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Removes a role from a group member
    ///
    /// Removes a member role from a group member. Requires the GROUP:ROLE [UPDATE] member role permission.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `memberRoleId`: Unique identifier for the member role to remove.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v2/public/namespaces/{namespace}/roles/{memberRoleId}/groups/{groupId}/members
    [[nodiscard]] auto delete_(
        RolesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/roles/{memberRoleId}/groups/{groupId}/members");
            builder = builder.with_path_param("groupId", req.group_id);
            builder = builder.with_path_param("memberRoleId", req.member_role_id);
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// RolesListRequest — Lists member roles
// GET /group/v1/admin/namespaces/{namespace}/roles
struct RolesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RolesCreateRequest — Creates a new member role
// POST /group/v1/admin/namespaces/{namespace}/roles
struct RolesCreateRequest {
    // Required fields
    models::ModelsCreateMemberRoleRequest body;

    explicit RolesCreateRequest(models::ModelsCreateMemberRoleRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesGetRequest — Retrieves a member role
// GET /group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}
struct RolesGetRequest {
    // Required fields
    std::string member_role_id;

    explicit RolesGetRequest(std::string const& member_role_id)
        : member_role_id(member_role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesDeleteRequest — Deletes a member role
// DELETE /group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}
struct RolesDeleteRequest {
    // Required fields
    std::string member_role_id;

    explicit RolesDeleteRequest(std::string const& member_role_id)
        : member_role_id(member_role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesUpdateRequest — Updates a member role
// PATCH /group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}
struct RolesUpdateRequest {
    // Required fields
    std::string member_role_id;
    models::ModelsUpdateMemberRoleRequest body;

    explicit RolesUpdateRequest(std::string const& member_role_id, models::ModelsUpdateMemberRoleRequest const& body)
        : member_role_id(member_role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesUpdatePermissionsRequest — Updates permissions for a member role
// PUT /group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}/permissions
struct RolesUpdatePermissionsRequest {
    // Required fields
    std::string member_role_id;
    models::ModelsUpdateMemberRolePermissionsRequest body;

    explicit RolesUpdatePermissionsRequest(std::string const& member_role_id, models::ModelsUpdateMemberRolePermissionsRequest const& body)
        : member_role_id(member_role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesResource handles admin-scoped roles operations.
class RolesResource {
public:
    explicit RolesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RolesResource(RolesResource const&) = delete;
    RolesResource(RolesResource&&) = default;
    auto operator=(RolesResource const&) -> RolesResource& = delete;
    auto operator=(RolesResource&&) -> RolesResource& = default;
    ~RolesResource() = default;

    /// list — Lists member roles
    ///
    /// Lists all member roles in the namespace. Supports pagination via the limit and offset query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:ROLE [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v1/admin/namespaces/{namespace}/roles
    [[nodiscard]] auto list(
        RolesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetMemberRolesListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetMemberRolesListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/roles");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetMemberRolesListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new member role
    ///
    /// With the specified permissions. For example, setting action 1 on GROUP:ROLE grants users with this role permission to create roles for group members.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:ROLE [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/admin/namespaces/{namespace}/roles
    [[nodiscard]] auto create(
        RolesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRoleResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRoleResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/roles");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRoleResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a member role
    ///
    /// By its ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:ROLE [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `memberRoleId`: Unique identifier for the member role.
    /// - `namespace`: Game namespace
    ///
    /// GET /group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}
    [[nodiscard]] auto get(
        RolesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRoleResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRoleResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}");
            builder = builder.with_path_param("memberRoleId", req.member_role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRoleResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a member role
    ///
    /// By its ID. Deletion fails if the role is currently assigned to a configuration as the admin or member role.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:ROLE [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `memberRoleId`: Unique identifier for the member role to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}
    [[nodiscard]] auto delete_(
        RolesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}");
            builder = builder.with_path_param("memberRoleId", req.member_role_id);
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

    /// update — Updates a member role
    ///
    /// 's name by its ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:ROLE [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `memberRoleId`: Unique identifier for the member role to update.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}
    [[nodiscard]] auto update(
        RolesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRoleResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRoleResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}");
            builder = builder.with_path_param("memberRoleId", req.member_role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRoleResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_permissions — Updates permissions for a member role
    ///
    /// Replaces all permissions for a member role. For example, setting action 2 on GROUP:ROLE grants users with this role permission to read the roles of other members.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:ROLE [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `memberRoleId`: Unique identifier for the member role.
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}/permissions
    [[nodiscard]] auto update_permissions(
        RolesUpdatePermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRoleResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRoleResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/roles/{memberRoleId}/permissions");
            builder = builder.with_path_param("memberRoleId", req.member_role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRoleResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::group

#endif // !ACCELBYTE_GROUP_ROLES_RESOURCE_H_