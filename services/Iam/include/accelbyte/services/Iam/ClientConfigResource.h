// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_CLIENT_CONFIG_RESOURCE_H_
#define ACCELBYTE_IAM_CLIENT_CONFIG_RESOURCE_H_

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

// ClientConfigListPermissionsRequest — Lists available client configuration permissions
// GET /iam/v3/admin/clientConfig/permissions
struct ClientConfigListPermissionsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> exclude_permissions;
};

// ClientConfigUpsertPermissionsRequest — Updates or creates client permission modules
// PUT /iam/v3/admin/clientConfig/permissions
struct ClientConfigUpsertPermissionsRequest {
    // Required fields
    models::ClientmodelListUpsertModulesRequest body;

    explicit ClientConfigUpsertPermissionsRequest(models::ClientmodelListUpsertModulesRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> force_delete;
};

// ClientConfigDeletePermissionRequest — Deletes client configuration permissions by module and group
// DELETE /iam/v3/admin/clientConfig/permissions
struct ClientConfigDeletePermissionRequest {
    // Required fields
    models::ClientmodelPermissionSetDeleteGroupRequest body;

    explicit ClientConfigDeletePermissionRequest(models::ClientmodelPermissionSetDeleteGroupRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> force_delete;
};

// ClientConfigUpdateModulePackageRequest — Set permission module package info
// PATCH /iam/v3/admin/clientConfig/permissions/package
struct ClientConfigUpdateModulePackageRequest {
    // Required fields
    models::ClientmodelUpsertPermissionModulePackageRequest body;

    explicit ClientConfigUpdateModulePackageRequest(models::ClientmodelUpsertPermissionModulePackageRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientConfigListTemplatesRequest — Lists available client configuration templates
// GET /iam/v3/admin/clientConfig/templates
struct ClientConfigListTemplatesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientConfigResource handles admin-scoped client-config operations.
class ClientConfigResource {
public:
    explicit ClientConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ClientConfigResource(ClientConfigResource const&) = delete;
    ClientConfigResource(ClientConfigResource&&) = default;
    auto operator=(ClientConfigResource const&) -> ClientConfigResource& = delete;
    auto operator=(ClientConfigResource&&) -> ClientConfigResource& = default;
    ~ClientConfigResource() = default;

    /// list_permissions — Lists available client configuration permissions
    ///
    /// List Client available permissions
    ///
    /// Request fields:
    ///
    /// - `excludePermissions`: If exclude permissions
    ///
    /// GET /iam/v3/admin/clientConfig/permissions
    [[nodiscard]] auto list_permissions(
        ClientConfigListPermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClientmodelListClientPermissionSet, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClientmodelListClientPermissionSet, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/clientConfig/permissions");
            builder = builder.with_bearer_token();
            if (req.exclude_permissions.has_value())
                builder = builder.with_query_param("excludePermissions", req.exclude_permissions.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ClientmodelListClientPermissionSet>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upsert_permissions — Updates or creates client permission modules
    ///
    /// Update Client available permissions, if module or group not exists, it will auto create.
    ///
    /// Required permission: ADMIN:CLIENTCONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `forceDelete`: Forces update even when deletions affect groups or modules currently assigned to a client. When false, the request fails if any deletion target is in use.
    ///
    /// PUT /iam/v3/admin/clientConfig/permissions
    [[nodiscard]] auto upsert_permissions(
        ClientConfigUpsertPermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/clientConfig/permissions");
            builder = builder.with_bearer_token();
            if (req.force_delete.has_value())
                builder = builder.with_query_param("forceDelete", req.force_delete.value() ? "true" : "false");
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

    /// delete_permission — Deletes client configuration permissions by module and group
    ///
    /// Delete Client config permissions by module and group.
    ///
    /// Required permission: ADMIN:CLIENTCONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `forceDelete`: Forces deletion even if the target group or module is currently assigned to a client. When false, the request fails if the group or module is in use.
    ///
    /// DELETE /iam/v3/admin/clientConfig/permissions
    [[nodiscard]] auto delete_permission(
        ClientConfigDeletePermissionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/clientConfig/permissions");
            builder = builder.with_bearer_token();
            if (req.force_delete.has_value())
                builder = builder.with_query_param("forceDelete", req.force_delete.value() ? "true" : "false");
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

    /// update_module_package — Set permission module package info
    ///
    /// Sets the package info for a permission module. Ignores the module if it is not found.
    ///
    /// Required permission: ADMIN:CLIENTCONFIG [UPDATE]
    ///
    /// PATCH /iam/v3/admin/clientConfig/permissions/package
    [[nodiscard]] auto update_module_package(
        ClientConfigUpdateModulePackageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/clientConfig/permissions/package");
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

    /// list_templates — Lists available client configuration templates
    ///
    /// List client templates
    ///
    /// GET /iam/v3/admin/clientConfig/templates
    [[nodiscard]] auto list_templates(
        ClientConfigListTemplatesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClientmodelListTemplatesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClientmodelListTemplatesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/clientConfig/templates");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ClientmodelListTemplatesResponse>();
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

#endif // !ACCELBYTE_IAM_CLIENT_CONFIG_RESOURCE_H_