// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_GOOGLE_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_GOOGLE_RESOURCE_H_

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

// IapGoogleGrantRequest — Verifies a Google IAP receipt and fulfills the item
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/google/receipt
struct IapGoogleGrantRequest {
    // Required fields
    std::string user_id;
    models::GoogleIAPReceipt body;

    explicit IapGoogleGrantRequest(std::string const& user_id, models::GoogleIAPReceipt const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapGoogleResource handles public-scoped iap-google operations.
class IapGoogleResource {
public:
    explicit IapGoogleResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapGoogleResource(IapGoogleResource const&) = delete;
    IapGoogleResource(IapGoogleResource&&) = default;
    auto operator=(IapGoogleResource const&) -> IapGoogleResource& = delete;
    auto operator=(IapGoogleResource&&) -> IapGoogleResource& = default;
    ~IapGoogleResource() = default;

    /// grant — Verifies a Google IAP receipt and fulfills the item
    ///
    /// Verifies a Google Play IAP receipt and fulfills the corresponding item.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/google/receipt
    [[nodiscard]] auto grant(
        IapGoogleGrantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GoogleReceiptResolveResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GoogleReceiptResolveResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/google/receipt");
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
                return nlohmann::json::parse(resp.body).get<models::GoogleReceiptResolveResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// IapGoogleGetConfigRequest — Retrieves the Google IAP configuration
// GET /platform/admin/namespaces/{namespace}/iap/config/google
struct IapGoogleGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapGoogleUpdateConfigRequest — Updates the Google IAP configuration
// PUT /platform/admin/namespaces/{namespace}/iap/config/google
struct IapGoogleUpdateConfigRequest {
    // Required fields
    models::GoogleIAPConfigRequest body;

    explicit IapGoogleUpdateConfigRequest(models::GoogleIAPConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapGoogleDeleteConfigRequest — Deletes the Google IAP configuration
// DELETE /platform/admin/namespaces/{namespace}/iap/config/google
struct IapGoogleDeleteConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapGoogleUploadCertificateRequest — Uploads a Google Play p12 certificate file
// PUT /platform/admin/namespaces/{namespace}/iap/config/google/cert
struct IapGoogleUploadCertificateRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
};

// IapGoogleResource handles admin-scoped iap-google operations.
class IapGoogleResource {
public:
    explicit IapGoogleResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapGoogleResource(IapGoogleResource const&) = delete;
    IapGoogleResource(IapGoogleResource&&) = default;
    auto operator=(IapGoogleResource const&) -> IapGoogleResource& = delete;
    auto operator=(IapGoogleResource&&) -> IapGoogleResource& = default;
    ~IapGoogleResource() = default;

    /// get_config — Retrieves the Google IAP configuration
    ///
    /// Get google iap config. Other detail info: Returns: google iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/google
    [[nodiscard]] auto get_config(
        IapGoogleGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GoogleIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GoogleIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/google");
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
                return nlohmann::json::parse(resp.body).get<models::GoogleIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the Google IAP configuration
    ///
    /// Update google iap config. Other detail info: Returns: updated google iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/google
    [[nodiscard]] auto update_config(
        IapGoogleUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GoogleIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GoogleIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/google");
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
                return nlohmann::json::parse(resp.body).get<models::GoogleIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_config — Deletes the Google IAP configuration
    ///
    /// Delete google iap config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/google
    [[nodiscard]] auto delete_config(
        IapGoogleDeleteConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/google");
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

    /// upload_certificate — Uploads a Google Play p12 certificate file
    ///
    /// Upload google play p12 file. Other detail info: Returns: updated google iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `file`: The p12 certificate file to upload.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/google/cert
    [[nodiscard]] auto upload_certificate(
        IapGoogleUploadCertificateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GoogleIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GoogleIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/google/cert");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::GoogleIAPConfigInfo>();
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

#endif // !ACCELBYTE_PLATFORM_IAP_GOOGLE_RESOURCE_H_