// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_ROLES_RESOURCE_H_
#define ACCELBYTE_IAM_ROLES_RESOURCE_H_

#include "models/IamModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::iam {

// RolesListRequest — Retrieves non-admin roles
// GET /iam/v3/public/roles
struct RolesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<bool> is_wildcard;
    std::optional<int64_t> limit;
};

// RolesGetRequest — Retrieves a non-admin role by ID
// GET /iam/v3/public/roles/{roleId}
struct RolesGetRequest {
    // Required fields
    std::string role_id;

    explicit RolesGetRequest(std::string const& role_id)
        : role_id(role_id) {}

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

    /// list — Retrieves non-admin roles
    ///
    /// Returns all non-admin roles.
    ///
    /// Request fields:
    ///
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `isWildcard`: - true if the expected result should only returns records with wildcard = true - false if the expected result should only returns records with wildcard = false - empty (omitted) if the expected result should returns records with no wildcard filter at all
    /// - `limit`: Number of results to return
    ///
    /// GET /iam/v3/public/roles
    [[nodiscard]] auto list(
        RolesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleNamesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleNamesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/roles");
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.is_wildcard.has_value())
                builder = builder.with_query_param("isWildcard", req.is_wildcard.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleNamesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a non-admin role by ID
    ///
    /// Returns the non-admin role for the specified role ID.
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// GET /iam/v3/public/roles/{roleId}
    [[nodiscard]] auto get(
        RolesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/roles/{roleId}");
            builder = builder.with_path_param("roleId", req.role_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// RolesListAssignedUsersV3Request — Retrieves admin users assigned to a role
// GET /iam/v3/admin/namespaces/{namespace}/roles/{roleId}/users
struct RolesListAssignedUsersV3Request {
    // Required fields
    std::string role_id;

    explicit RolesListAssignedUsersV3Request(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> after;
    std::optional<int64_t> before;
    std::optional<int64_t> limit;
};

// RolesListV3Request — Lists available roles
// GET /iam/v3/admin/roles
struct RolesListV3Request {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<bool> is_wildcard;
    std::optional<int64_t> limit;
};

// RolesCreateV3Request — Creates a new role
// POST /iam/v3/admin/roles
struct RolesCreateV3Request {
    // Required fields
    models::ModelRoleCreateV3Request body;

    explicit RolesCreateV3Request(models::ModelRoleCreateV3Request const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesGetV3Request — Retrieves a role by ID
// GET /iam/v3/admin/roles/{roleId}
struct RolesGetV3Request {
    // Required fields
    std::string role_id;

    explicit RolesGetV3Request(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesDeleteV3Request — Deletes a role
// DELETE /iam/v3/admin/roles/{roleId}
struct RolesDeleteV3Request {
    // Required fields
    std::string role_id;

    explicit RolesDeleteV3Request(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesUpdateV3Request — Updates a role
// PATCH /iam/v3/admin/roles/{roleId}
struct RolesUpdateV3Request {
    // Required fields
    std::string role_id;
    models::ModelRoleUpdateRequest body;

    explicit RolesUpdateV3Request(std::string const& role_id, models::ModelRoleUpdateRequest const& body)
        : role_id(role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesGetAdminStatusRequest — Retrieves the admin status of a role
// GET /iam/v3/admin/roles/{roleId}/admin
struct RolesGetAdminStatusRequest {
    // Required fields
    std::string role_id;

    explicit RolesGetAdminStatusRequest(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesUpdateAdminStatusRequest — Marks a role as an admin role
// POST /iam/v3/admin/roles/{roleId}/admin
struct RolesUpdateAdminStatusRequest {
    // Required fields
    std::string role_id;

    explicit RolesUpdateAdminStatusRequest(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesRemoveAdminStatusRequest — Removes the admin status from a role
// DELETE /iam/v3/admin/roles/{roleId}/admin
struct RolesRemoveAdminStatusRequest {
    // Required fields
    std::string role_id;

    explicit RolesRemoveAdminStatusRequest(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesListManagersRequest — Lists the managers of a role
// GET /iam/v3/admin/roles/{roleId}/managers
struct RolesListManagersRequest {
    // Required fields
    std::string role_id;

    explicit RolesListManagersRequest(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
};

// RolesListMembersRequest — Lists the members of a role
// GET /iam/v3/admin/roles/{roleId}/members
struct RolesListMembersRequest {
    // Required fields
    std::string role_id;

    explicit RolesListMembersRequest(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
};

// RolesUpdatePermissionsV3Request — Replaces a role's permissions
// PUT /iam/v3/admin/roles/{roleId}/permissions
struct RolesUpdatePermissionsV3Request {
    // Required fields
    std::string role_id;
    models::AccountcommonPermissions body;

    explicit RolesUpdatePermissionsV3Request(std::string const& role_id, models::AccountcommonPermissions const& body)
        : role_id(role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesAddPermissionsV3Request — Adds permissions to the role
// POST /iam/v3/admin/roles/{roleId}/permissions
struct RolesAddPermissionsV3Request {
    // Required fields
    std::string role_id;
    models::AccountcommonPermissions body;

    explicit RolesAddPermissionsV3Request(std::string const& role_id, models::AccountcommonPermissions const& body)
        : role_id(role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesRemovePermissionsV3Request — Removes permissions from a role
// DELETE /iam/v3/admin/roles/{roleId}/permissions
struct RolesRemovePermissionsV3Request {
    // Required fields
    std::string role_id;
    std::vector<std::string> body;

    explicit RolesRemovePermissionsV3Request(std::string const& role_id, std::vector<std::string> const& body)
        : role_id(role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesRemovePermissionRequest — Removes a permission from a role
// DELETE /iam/v3/admin/roles/{roleId}/permissions/{resource}/{action}
struct RolesRemovePermissionRequest {
    // Required fields
    int64_t action;
    std::string resource;
    std::string role_id;

    explicit RolesRemovePermissionRequest(int64_t const& action, std::string const& resource, std::string const& role_id)
        : action(action), resource(resource), role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesListRequest — Lists all roles in the namespace
// GET /iam/v4/admin/roles
struct RolesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> admin_role;
    std::optional<bool> is_wildcard;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RolesCreateRequest — Creates a new role
// POST /iam/v4/admin/roles
struct RolesCreateRequest {
    // Required fields
    models::ModelRoleV4Request body;

    explicit RolesCreateRequest(models::ModelRoleV4Request const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesGetRequest — Retrieves a role by ID
// GET /iam/v4/admin/roles/{roleId}
struct RolesGetRequest {
    // Required fields
    std::string role_id;

    explicit RolesGetRequest(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesDeleteRequest — Deletes a role
// DELETE /iam/v4/admin/roles/{roleId}
struct RolesDeleteRequest {
    // Required fields
    std::string role_id;

    explicit RolesDeleteRequest(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesUpdateRequest — Updates a role
// PATCH /iam/v4/admin/roles/{roleId}
struct RolesUpdateRequest {
    // Required fields
    std::string role_id;
    models::ModelRoleV4Request body;

    explicit RolesUpdateRequest(std::string const& role_id, models::ModelRoleV4Request const& body)
        : role_id(role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesUpdatePermissionsRequest — Replaces all permissions assigned to a role
// PUT /iam/v4/admin/roles/{roleId}/permissions
struct RolesUpdatePermissionsRequest {
    // Required fields
    std::string role_id;
    models::AccountcommonPermissions body;

    explicit RolesUpdatePermissionsRequest(std::string const& role_id, models::AccountcommonPermissions const& body)
        : role_id(role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesAddPermissionsRequest — Adds permissions to a role
// POST /iam/v4/admin/roles/{roleId}/permissions
struct RolesAddPermissionsRequest {
    // Required fields
    std::string role_id;
    models::AccountcommonPermissions body;

    explicit RolesAddPermissionsRequest(std::string const& role_id, models::AccountcommonPermissions const& body)
        : role_id(role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesRemovePermissionsRequest — Removes permissions from a role
// DELETE /iam/v4/admin/roles/{roleId}/permissions
struct RolesRemovePermissionsRequest {
    // Required fields
    std::string role_id;
    std::vector<std::string> body;

    explicit RolesRemovePermissionsRequest(std::string const& role_id, std::vector<std::string> const& body)
        : role_id(role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesListAssignedUsersRequest — Lists users assigned to a role
// GET /iam/v4/admin/roles/{roleId}/users
struct RolesListAssignedUsersRequest {
    // Required fields
    std::string role_id;

    explicit RolesListAssignedUsersRequest(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
};

// RolesAssignUserRequest — Assigns a user to a role
// POST /iam/v4/admin/roles/{roleId}/users
struct RolesAssignUserRequest {
    // Required fields
    std::string role_id;
    models::ModelAssignUserV4Request body;

    explicit RolesAssignUserRequest(std::string const& role_id, models::ModelAssignUserV4Request const& body)
        : role_id(role_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RolesRevokeUsersRequest — Revokes a user from a role
// DELETE /iam/v4/admin/roles/{roleId}/users
struct RolesRevokeUsersRequest {
    // Required fields
    std::string role_id;
    models::ModelRevokeUserV4Request body;

    explicit RolesRevokeUsersRequest(std::string const& role_id, models::ModelRevokeUserV4Request const& body)
        : role_id(role_id), body(body) {}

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

    /// list_assigned_users_v3 — Retrieves admin users assigned to a role
    ///
    /// Retrieves admin users assigned to the specified role.
    ///
    /// Notes: This operation only accepts admin roles. An admin role has admin status and members.
    /// Use [GET] /roles/{roleId}/admin to check the role status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `roleId`: IAM role ID
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/roles/{roleId}/users
    [[nodiscard]] [[deprecated("Deprecated: use list_assigned_users() instead. This is API v3, an older version kept for compatibility.")]] auto list_assigned_users_v3(
        RolesListAssignedUsersV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUsersResponseWithPagination, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUsersResponseWithPagination, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/roles/{roleId}/users");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("roleId", req.role_id);
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", std::to_string(req.after.value()));
            if (req.before.has_value())
                builder = builder.with_query_param("before", std::to_string(req.before.value()));
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetUsersResponseWithPagination>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_v3 — Lists available roles
    ///
    /// Returns a paginated list of roles for the namespace.
    ///
    /// Required permission: ADMIN:ROLE [READ]
    ///
    /// Request fields:
    ///
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `isWildcard`: - true if the expected result should only returns records with wildcard = true - false if the expected result should only returns records with wildcard = false - empty (omitted) if the expected result should returns records with no wildcard filter at all
    /// - `limit`: Number of results to return
    ///
    /// GET /iam/v3/admin/roles
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v3, an older version kept for compatibility.")]] auto list_v3(
        RolesListV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleResponseWithManagersAndPagination, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleResponseWithManagersAndPagination, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles");
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.is_wildcard.has_value())
                builder = builder.with_query_param("isWildcard", req.is_wildcard.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleResponseWithManagersAndPagination>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_v3 — Creates a new role
    ///
    /// Creates a new role with the specified name, permissions, and settings.
    /// - roleName: alphanumeric, no special characters (required).
    /// - permissions: permissions to assign to the role.
    /// - managers: users who manage this role.
    /// - members: users who are members of this role.
    /// - adminRole: whether the role is for admin users (default false).
    /// - isWildcard: whether the role can be assigned to a wildcard (*) namespace (default false).
    /// - `deletable`: whether the role can be deleted (default true).
    ///
    /// Required permission: ADMIN:ROLE [CREATE]
    ///
    /// POST /iam/v3/admin/roles
    [[nodiscard]] [[deprecated("Deprecated: use create() instead. This is API v3, an older version kept for compatibility.")]] auto create_v3(
        RolesCreateV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonRole, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonRole, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonRole>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_v3 — Retrieves a role by ID
    ///
    /// Returns the specified role details.
    ///
    /// Required permission: ADMIN:ROLE [READ]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// GET /iam/v3/admin/roles/{roleId}
    [[nodiscard]] [[deprecated("Deprecated: use get() instead. This is API v3, an older version kept for compatibility.")]] auto get_v3(
        RolesGetV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}");
            builder = builder.with_path_param("roleId", req.role_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_v3 — Deletes a role
    ///
    /// Deletes the specified role.
    ///
    /// Required permission: ADMIN:ROLE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// DELETE /iam/v3/admin/roles/{roleId}
    [[nodiscard]] [[deprecated("Deprecated: use delete_() instead. This is API v3, an older version kept for compatibility.")]] auto delete_v3(
        RolesDeleteV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}");
            builder = builder.with_path_param("roleId", req.role_id);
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

    /// update_v3 — Updates a role
    ///
    /// Updates the specified role.
    /// - roleName: alphanumeric, no special characters (required).
    /// - isWildcard: whether the role can be assigned to a wildcard (*) namespace (default false).
    /// - `deletable`: whether the role can be deleted (optional).
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// PATCH /iam/v3/admin/roles/{roleId}
    [[nodiscard]] [[deprecated("Deprecated: use update() instead. This is API v3, an older version kept for compatibility.")]] auto update_v3(
        RolesUpdateV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}");
            builder = builder.with_path_param("roleId", req.role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelRoleResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_admin_status — Retrieves the admin status of a role
    ///
    /// Admin roles has its members listed in the role.
    ///
    /// Required permission: ADMIN:ROLE [READ]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// GET /iam/v3/admin/roles/{roleId}/admin
    [[nodiscard]] auto get_admin_status(
        RolesGetAdminStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleAdminStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleAdminStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}/admin");
            builder = builder.with_path_param("roleId", req.role_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleAdminStatusResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_admin_status — Marks a role as an admin role
    ///
    /// Marks a role as an admin role. Admin roles list their members within the role.
    /// A role becomes an admin role only when it has at least one manager.
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// POST /iam/v3/admin/roles/{roleId}/admin
    [[nodiscard]] auto update_admin_status(
        RolesUpdateAdminStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}/admin");
            builder = builder.with_path_param("roleId", req.role_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

    /// remove_admin_status — Removes the admin status from a role
    ///
    /// Code: 10413
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// DELETE /iam/v3/admin/roles/{roleId}/admin
    [[nodiscard]] auto remove_admin_status(
        RolesRemoveAdminStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}/admin");
            builder = builder.with_path_param("roleId", req.role_id);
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

    /// list_managers — Lists the managers of a role
    ///
    /// Lists users who manage this role. Only the role's manager can assign the role to other users.
    ///
    /// Required permission: ADMIN:ROLE [READ]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /iam/v3/admin/roles/{roleId}/managers
    [[nodiscard]] auto list_managers(
        RolesListManagersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleManagersResponses, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleManagersResponses, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}/managers");
            builder = builder.with_path_param("roleId", req.role_id);
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleManagersResponses>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_members — Lists the members of a role
    ///
    /// Admin roles has its members listed in the role.
    ///
    /// Required permission: ADMIN:ROLE [READ]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /iam/v3/admin/roles/{roleId}/members
    [[nodiscard]] auto list_members(
        RolesListMembersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleMembersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleMembersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}/members");
            builder = builder.with_path_param("roleId", req.role_id);
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleMembersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_permissions_v3 — Replaces a role's permissions
    ///
    /// Replaces the role's permissions with those specified.
    ///
    /// Special characters:
    /// 1. *: all values in the fields, e.g. * in seconds fields indicates every second
    /// 1. /: increments of ranges, e.g. 3-59/15 in the minute field indicate the third minute of the hour and every 15 minutes thereafter
    /// 1. ,: separate items of a list, e.g. MON,WED,FRI in day of week
    /// 1. -: range, e.g. 2010-2018 indicates every year between 2010 and 2018, inclusive
    /// 1. L: last, e.g. When used in the day-of-week field, it allows you to specify constructs such as "the last Friday" (5L) of a given month. In the day-of-month field, it specifies the last day of the month.
    /// 1. W: business day, e.g. if you were to specify 15W as the value for the day-of-month field, the meaning is: "the nearest business day to the 15th of the month."
    /// 1. #: requires a number between one and five. It allows you to specify constructs such as "the second Friday" of a given month.
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// PUT /iam/v3/admin/roles/{roleId}/permissions
    [[nodiscard]] [[deprecated("Deprecated: use update_permissions() instead. This is API v3, an older version kept for compatibility.")]] auto update_permissions_v3(
        RolesUpdatePermissionsV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}/permissions");
            builder = builder.with_path_param("roleId", req.role_id);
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

    /// add_permissions_v3 — Adds permissions to the role
    ///
    /// Adds the specified permissions to the role.
    ///
    /// Special characters:
    /// 1. *: all values in the fields, e.g. * in seconds fields indicates every second
    /// 1. /: increments of ranges, e.g. 3-59/15 in the minute field indicate the third minute of the hour and every 15 minutes thereafter
    /// 1. ,: separate items of a list, e.g. MON,WED,FRI in day of week
    /// 1. -: range, e.g. 2010-2018 indicates every year between 2010 and 2018, inclusive
    /// 1. L: last, e.g. When used in the day-of-week field, it allows you to specify constructs such as "the last Friday" (5L) of a given month. In the day-of-month field, it specifies the last day of the month.
    /// 1. W: business day, e.g. if you were to specify 15W as the value for the day-of-month field, the meaning is: "the nearest business day to the 15th of the month."
    /// 1. #: requires a number between one and five. It allows you to specify constructs such as "the second Friday" of a given month.
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// POST /iam/v3/admin/roles/{roleId}/permissions
    [[nodiscard]] [[deprecated("Deprecated: use add_permissions() instead. This is API v3, an older version kept for compatibility.")]] auto add_permissions_v3(
        RolesAddPermissionsV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}/permissions");
            builder = builder.with_path_param("roleId", req.role_id);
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

    /// remove_permissions_v3 — Removes permissions from a role
    ///
    /// Removes the specified permissions from a role.
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// DELETE /iam/v3/admin/roles/{roleId}/permissions
    [[nodiscard]] [[deprecated("Deprecated: use remove_permissions() instead. This is API v3, an older version kept for compatibility.")]] auto remove_permissions_v3(
        RolesRemovePermissionsV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}/permissions");
            builder = builder.with_path_param("roleId", req.role_id);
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

    /// remove_permission — Removes a permission from a role
    ///
    /// Deletes a specific permission from the role.
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `action`: Action, value must be in range 1-15
    /// - `resource`: Resource Name
    /// - `roleId`: IAM role ID
    ///
    /// DELETE /iam/v3/admin/roles/{roleId}/permissions/{resource}/{action}
    [[nodiscard]] auto remove_permission(
        RolesRemovePermissionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/roles/{roleId}/permissions/{resource}/{action}");
            builder = builder.with_path_param("action", std::to_string(req.action));
            builder = builder.with_path_param("resource", req.resource);
            builder = builder.with_path_param("roleId", req.role_id);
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

    /// list — Lists all roles in the namespace
    ///
    /// Lists admin roles available in the system.
    ///
    /// Required permission: ADMIN:ROLE [READ]
    ///
    /// Request fields:
    ///
    /// - `adminRole`: - true if the expected result should only returns records with adminRole = true             - false if the expected result should only returns records with adminRole = false             - empty (omitted) if the expected result should returns records with no wildcard filter at all
    /// - `isWildcard`: - true if the expected result should only returns records with wildcard = true             - false if the expected result should only returns records with wildcard = false             - empty (omitted) if the expected result should returns records with no wildcard filter at all
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /iam/v4/admin/roles
    [[nodiscard]] auto list(
        RolesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListRoleV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListRoleV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles");
            builder = builder.with_bearer_token();
            if (req.admin_role.has_value())
                builder = builder.with_query_param("adminRole", req.admin_role.value() ? "true" : "false");
            if (req.is_wildcard.has_value())
                builder = builder.with_query_param("isWildcard", req.is_wildcard.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListRoleV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new role
    ///
    /// Creates a role with the specified configuration:
    /// - `roleName`: role name, alphanumeric, no special characters allowed (required)
    /// - `adminRole`: whether the role is for admin users (default false)
    /// - `isWildcard`: whether the role is assignable to a wildcard (*) namespace (default false)
    /// - `deletable`: whether the role is deletable (default true)
    ///
    /// Required permission: ADMIN:ROLE [CREATE]
    ///
    /// POST /iam/v4/admin/roles
    [[nodiscard]] auto create(
        RolesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles");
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
                return nlohmann::json::parse(resp.body).get<models::ModelRoleV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a role by ID
    ///
    /// Retrieves the specified admin role.
    ///
    /// Required permission: ADMIN:ROLE [READ]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// GET /iam/v4/admin/roles/{roleId}
    [[nodiscard]] auto get(
        RolesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles/{roleId}");
            builder = builder.with_path_param("roleId", req.role_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a role
    ///
    /// Removes role ID from user's Roles and NamespaceRoles before deleting the role.
    ///
    /// Required permission: ADMIN:ROLE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// DELETE /iam/v4/admin/roles/{roleId}
    [[nodiscard]] auto delete_(
        RolesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles/{roleId}");
            builder = builder.with_path_param("roleId", req.role_id);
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

    /// update — Updates a role
    ///
    /// Updates a role with the specified configuration:
    /// - `roleName`: role name, alphanumeric, no special characters allowed (required)
    /// - `adminRole`: whether the role is for admin users (default false)
    /// - `isWildcard`: whether the role is assignable to a wildcard (*) namespace (default false)
    /// - `deletable`: whether the role is deletable (optional)
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// PATCH /iam/v4/admin/roles/{roleId}
    [[nodiscard]] auto update(
        RolesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles/{roleId}");
            builder = builder.with_path_param("roleId", req.role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelRoleV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_permissions — Replaces all permissions assigned to a role
    ///
    /// Replaces the role's current permissions with the provided list. Permissions can include a schedule using quartz-compatible cron syntax.
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// PUT /iam/v4/admin/roles/{roleId}/permissions
    [[nodiscard]] auto update_permissions(
        RolesUpdatePermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles/{roleId}/permissions");
            builder = builder.with_path_param("roleId", req.role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelRoleV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// add_permissions — Adds permissions to a role
    ///
    /// Attaches the specified permissions to a role.
    ///
    /// Permissions can include a schedule as a cron string or UTC date range. Both schedule types accept quartz-compatible cron syntax. In a ranged schedule, the first element is the start date and the second is the end date. When a schedule is defined, the action value must be between 1 and 15, inclusive.
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// POST /iam/v4/admin/roles/{roleId}/permissions
    [[nodiscard]] auto add_permissions(
        RolesAddPermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles/{roleId}/permissions");
            builder = builder.with_path_param("roleId", req.role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelRoleV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// remove_permissions — Removes permissions from a role
    ///
    /// Removes the specified permissions from the role.
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// DELETE /iam/v4/admin/roles/{roleId}/permissions
    [[nodiscard]] auto remove_permissions(
        RolesRemovePermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles/{roleId}/permissions");
            builder = builder.with_path_param("roleId", req.role_id);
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

    /// list_assigned_users — Lists users assigned to a role
    ///
    /// Query all users that has the specified role.
    ///
    /// Required permission: ADMIN:ROLE [READ]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /iam/v4/admin/roles/{roleId}/users
    [[nodiscard]] auto list_assigned_users(
        RolesListAssignedUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListAssignedUsersV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListAssignedUsersV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles/{roleId}/users");
            builder = builder.with_path_param("roleId", req.role_id);
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelListAssignedUsersV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// assign_user — Assigns a user to a role
    ///
    /// Assigns a user to the role.
    ///
    /// - **userId** (required): the user's ID
    /// - **namespace** (required): the user's namespace
    /// - **assignedNamespaces** (required): namespaces to assign to the user for this role
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// POST /iam/v4/admin/roles/{roleId}/users
    [[nodiscard]] auto assign_user(
        RolesAssignUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelAssignedUserV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelAssignedUserV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles/{roleId}/users");
            builder = builder.with_path_param("roleId", req.role_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelAssignedUserV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_users — Revokes a user from a role
    ///
    /// Current implementation will revoke user from role in all assigned namespaces.
    ///
    /// Parameters:
    /// - userId: string  (required)
    /// - namespace: string (user's namespace)  (required)
    ///
    /// Required permission: ADMIN:ROLE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `roleId`: IAM role ID
    ///
    /// DELETE /iam/v4/admin/roles/{roleId}/users
    [[nodiscard]] auto revoke_users(
        RolesRevokeUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/admin/roles/{roleId}/users");
            builder = builder.with_path_param("roleId", req.role_id);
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

} // namespace admin

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_ROLES_RESOURCE_H_