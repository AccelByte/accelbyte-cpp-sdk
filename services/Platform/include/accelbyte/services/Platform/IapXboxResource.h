// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_XBOX_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_XBOX_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

// IapXboxSyncInventoryRequest — Syncs Xbox inventory items for a user
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/xbl/sync
struct IapXboxSyncInventoryRequest {
    // Required fields
    std::string user_id;
    models::XblReconcileRequest body;

    explicit IapXboxSyncInventoryRequest(std::string const& user_id, models::XblReconcileRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapXboxResource handles public-scoped iap-xbox operations.
class IapXboxResource {
public:
    explicit IapXboxResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapXboxResource(IapXboxResource const&) = delete;
    IapXboxResource(IapXboxResource&&) = default;
    auto operator=(IapXboxResource const&) -> IapXboxResource& = delete;
    auto operator=(IapXboxResource&&) -> IapXboxResource& = default;
    ~IapXboxResource() = default;

    /// sync_inventory — Syncs Xbox inventory items for a user
    ///
    /// Syncs Xbox inventory items and fulfills any unmapped entitlements.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/xbl/sync
    [[nodiscard]] auto sync_inventory(
        IapXboxSyncInventoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::XblReconcileResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::XblReconcileResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/xbl/sync");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::XblReconcileResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// IapXboxGetConfigRequest — Retrieves the Xbox Live IAP configuration
// GET /platform/admin/namespaces/{namespace}/iap/config/xbl
struct IapXboxGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapXboxUpdateConfigRequest — Updates the Xbox Live IAP configuration
// PUT /platform/admin/namespaces/{namespace}/iap/config/xbl
struct IapXboxUpdateConfigRequest {
    // Required fields
    models::XblIAPConfigRequest body;

    explicit IapXboxUpdateConfigRequest(models::XblIAPConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapXboxDeleteConfigRequest — Deletes the Xbox Live IAP configuration
// DELETE /platform/admin/namespaces/{namespace}/iap/config/xbl
struct IapXboxDeleteConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapXboxUploadCertificateRequest — Uploads an Xbox Live business partner certificate file
// PUT /platform/admin/namespaces/{namespace}/iap/config/xbl/cert
struct IapXboxUploadCertificateRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
    std::optional<std::string> password;
};

// IapXboxResource handles admin-scoped iap-xbox operations.
class IapXboxResource {
public:
    explicit IapXboxResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapXboxResource(IapXboxResource const&) = delete;
    IapXboxResource(IapXboxResource&&) = default;
    auto operator=(IapXboxResource const&) -> IapXboxResource& = delete;
    auto operator=(IapXboxResource&&) -> IapXboxResource& = default;
    ~IapXboxResource() = default;

    /// get_config — Retrieves the Xbox Live IAP configuration
    ///
    /// Get xbox iap config. Other detail info: Returns: xbox iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/xbl
    [[nodiscard]] auto get_config(
        IapXboxGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::XblIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::XblIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/xbl");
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
                return nlohmann::json::parse(resp.body).get<models::XblIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the Xbox Live IAP configuration
    ///
    /// Update xbl iap config. Other detail info: Returns: updated xbl iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/xbl
    [[nodiscard]] auto update_config(
        IapXboxUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::XblIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::XblIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/xbl");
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
                return nlohmann::json::parse(resp.body).get<models::XblIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_config — Deletes the Xbox Live IAP configuration
    ///
    /// Delete xbl iap config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/xbl
    [[nodiscard]] auto delete_config(
        IapXboxDeleteConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/xbl");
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

    /// upload_certificate — Uploads an Xbox Live business partner certificate file
    ///
    /// Upload xbl business partner cert file. Other detail info: Returns: updated xbl iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `file`: The business partner certificate file to upload.
    /// - `password`: Password for the certificate file.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/xbl/cert
    [[nodiscard]] auto upload_certificate(
        IapXboxUploadCertificateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::XblIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::XblIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/xbl/cert");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            if (req.password.has_value())
                builder = builder.with_form_param("password", req.password.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::XblIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_IAP_XBOX_RESOURCE_H_