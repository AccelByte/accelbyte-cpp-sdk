// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_ROLE_OVERRIDE_RESOURCE_H_
#define ACCELBYTE_IAM_ROLE_OVERRIDE_RESOURCE_H_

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

namespace admin {

// RoleOverrideGetRequest — Retrieves role override configuration
// GET /iam/v3/admin/namespaces/{namespace}/roleoverride
struct RoleOverrideGetRequest {
    // Required fields
    std::string identity;

    explicit RoleOverrideGetRequest(std::string const& identity)
        : identity(identity) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RoleOverrideUpdateRequest — Updates role override configuration
// PATCH /iam/v3/admin/namespaces/{namespace}/roleoverride
struct RoleOverrideUpdateRequest {
    // Required fields
    std::string identity;
    models::ModelRoleOverrideUpdateRequest body;

    explicit RoleOverrideUpdateRequest(std::string const& identity, models::ModelRoleOverrideUpdateRequest const& body)
        : identity(identity), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RoleOverrideGetSourceRequest — Retrieves the source permission set for role overrides
// GET /iam/v3/admin/namespaces/{namespace}/roleoverride/source
struct RoleOverrideGetSourceRequest {
    // Required fields
    std::string identity;

    explicit RoleOverrideGetSourceRequest(std::string const& identity)
        : identity(identity) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RoleOverrideUpdateStatusRequest — Updates the active status of role override configuration
// PATCH /iam/v3/admin/namespaces/{namespace}/roleoverride/status
struct RoleOverrideUpdateStatusRequest {
    // Required fields
    std::string identity;
    models::ModelRoleOverrideStatsUpdateRequest body;

    explicit RoleOverrideUpdateStatusRequest(std::string const& identity, models::ModelRoleOverrideStatsUpdateRequest const& body)
        : identity(identity), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RoleOverrideGetPermissionsRequest — Retrieves namespace permissions for a role override
// GET /iam/v3/admin/namespaces/{namespace}/roleoverride/{roleId}/permissions
struct RoleOverrideGetPermissionsRequest {
    // Required fields
    std::string role_id;

    explicit RoleOverrideGetPermissionsRequest(std::string const& role_id)
        : role_id(role_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RoleOverrideResource handles admin-scoped role-override operations.
class RoleOverrideResource {
public:
    explicit RoleOverrideResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RoleOverrideResource(RoleOverrideResource const&) = delete;
    RoleOverrideResource(RoleOverrideResource&&) = default;
    auto operator=(RoleOverrideResource const&) -> RoleOverrideResource& = delete;
    auto operator=(RoleOverrideResource&&) -> RoleOverrideResource& = default;
    ~RoleOverrideResource() = default;

    /// get — Retrieves role override configuration
    ///
    /// Get role override config.
    /// This API has upsert behavior, if there is no config yet, it will create a new one with inactive status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ROLE:OVERRIDE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `identity`: Role identity
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/roleoverride
    [[nodiscard]] auto get(
        RoleOverrideGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleOverrideResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleOverrideResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/roleoverride");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("identity", req.identity);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleOverrideResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates role override configuration
    ///
    /// Is for updating role override config.
    /// Note:
    /// This API has upsert behavior, if there is no config yet, it will create a new one first.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ROLE:OVERRIDE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `identity`: Role identity
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/roleoverride
    [[nodiscard]] auto update(
        RoleOverrideUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleOverrideResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleOverrideResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/roleoverride");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("identity", req.identity);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleOverrideResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_source — Retrieves the source permission set for role overrides
    ///
    /// Get role source permission set.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ROLE:OVERRIDE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `identity`: Role identity
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/roleoverride/source
    [[nodiscard]] auto get_source(
        RoleOverrideGetSourceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleOverrideSourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleOverrideSourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/roleoverride/source");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("identity", req.identity);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleOverrideSourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_status — Updates the active status of role override configuration
    ///
    /// Enable or disable the target role override feature in path namespace.
    /// Note:
    /// This API has upsert behavior, if there is no config yet, it will create a new one first.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ROLE:OVERRIDE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `identity`: Role identity
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/roleoverride/status
    [[nodiscard]] auto update_status(
        RoleOverrideUpdateStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRoleOverrideResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRoleOverrideResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/roleoverride/status");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("identity", req.identity);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRoleOverrideResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_permissions — Retrieves namespace permissions for a role override
    ///
    /// Get role namespace permission set.
    ///
    /// Required permission: ADMIN:ROLE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `roleId`: IAM role ID
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/roleoverride/{roleId}/permissions
    [[nodiscard]] auto get_permissions(
        RoleOverrideGetPermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRolePermissionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRolePermissionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/roleoverride/{roleId}/permissions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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
                return nlohmann::json::parse(resp.body).get<models::ModelRolePermissionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_ROLE_OVERRIDE_RESOURCE_H_