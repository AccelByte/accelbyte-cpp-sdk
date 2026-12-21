// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_APPLE_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_APPLE_RESOURCE_H_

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

// IapAppleGetConfigVersionRequest — Retrieves the Apple IAP configuration version
// GET /platform/public/namespaces/{namespace}/iap/apple/config/version
struct IapAppleGetConfigVersionRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapAppleGrantV1Request — Verifies an Apple IAP receipt and fulfills the item
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/apple/receipt
struct IapAppleGrantV1Request {
    // Required fields
    std::string user_id;
    models::AppleIAPReceipt body;

    explicit IapAppleGrantV1Request(std::string const& user_id, models::AppleIAPReceipt const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapAppleGrantRequest — Verifies an Apple IAP transaction and fulfills the item
// PUT /platform/v2/public/namespaces/{namespace}/users/{userId}/iap/apple/receipt
struct IapAppleGrantRequest {
    // Required fields
    std::string user_id;
    models::AppleIAPRequest body;

    explicit IapAppleGrantRequest(std::string const& user_id, models::AppleIAPRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapAppleResource handles public-scoped iap-apple operations.
class IapAppleResource {
public:
    explicit IapAppleResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapAppleResource(IapAppleResource const&) = delete;
    IapAppleResource(IapAppleResource&&) = default;
    auto operator=(IapAppleResource const&) -> IapAppleResource& = delete;
    auto operator=(IapAppleResource&&) -> IapAppleResource& = default;
    ~IapAppleResource() = default;

    /// get_config_version — Retrieves the Apple IAP configuration version
    ///
    /// Get apple config version.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/public/namespaces/{namespace}/iap/apple/config/version
    [[nodiscard]] auto get_config_version(
        IapAppleGetConfigVersionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AppleIAPConfigVersionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AppleIAPConfigVersionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/iap/apple/config/version");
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
                return nlohmann::json::parse(resp.body).get<models::AppleIAPConfigVersionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant_v1 — Verifies an Apple IAP receipt and fulfills the item
    ///
    /// Verifies an Apple IAP receipt and fulfills the corresponding item. Subscription purchases are not supported.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/apple/receipt
    [[nodiscard]] [[deprecated("Deprecated: use grant() instead. This is API v1, an older version kept for compatibility.")]] auto grant_v1(
        IapAppleGrantV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/apple/receipt");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// grant — Verifies an Apple IAP transaction and fulfills the item
    ///
    /// Verifies an Apple IAP transaction and fulfills the corresponding item, including subscription purchases.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/v2/public/namespaces/{namespace}/users/{userId}/iap/apple/receipt
    [[nodiscard]] auto grant(
        IapAppleGrantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/v2/public/namespaces/{namespace}/users/{userId}/iap/apple/receipt");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// IapAppleGetConfigRequest — Retrieves the Apple IAP configuration
// GET /platform/admin/namespaces/{namespace}/iap/config/apple
struct IapAppleGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapAppleUpdateConfigRequest — Updates the Apple IAP configuration
// PUT /platform/admin/namespaces/{namespace}/iap/config/apple
struct IapAppleUpdateConfigRequest {
    // Required fields
    models::AppleIAPConfigRequest body;

    explicit IapAppleUpdateConfigRequest(models::AppleIAPConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapAppleDeleteConfigRequest — Deletes the Apple IAP configuration
// DELETE /platform/admin/namespaces/{namespace}/iap/config/apple
struct IapAppleDeleteConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapAppleUploadCertificateRequest — Uploads an Apple Store p8 certificate file
// PUT /platform/admin/namespaces/{namespace}/iap/config/apple/cert
struct IapAppleUploadCertificateRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
};

// IapAppleResource handles admin-scoped iap-apple operations.
class IapAppleResource {
public:
    explicit IapAppleResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapAppleResource(IapAppleResource const&) = delete;
    IapAppleResource(IapAppleResource&&) = default;
    auto operator=(IapAppleResource const&) -> IapAppleResource& = delete;
    auto operator=(IapAppleResource&&) -> IapAppleResource& = default;
    ~IapAppleResource() = default;

    /// get_config — Retrieves the Apple IAP configuration
    ///
    /// Get apple iap config. Other detail info: Returns: apple iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/apple
    [[nodiscard]] auto get_config(
        IapAppleGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AppleIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AppleIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/apple");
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
                return nlohmann::json::parse(resp.body).get<models::AppleIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the Apple IAP configuration
    ///
    /// Update apple iap config. Other detail info: Returns: updated apple iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/apple
    [[nodiscard]] auto update_config(
        IapAppleUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AppleIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AppleIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/apple");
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
                return nlohmann::json::parse(resp.body).get<models::AppleIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_config — Deletes the Apple IAP configuration
    ///
    /// Delete apple iap config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/apple
    [[nodiscard]] auto delete_config(
        IapAppleDeleteConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/apple");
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

    /// upload_certificate — Uploads an Apple Store p8 certificate file
    ///
    /// Upload Apple Store p8 file. Other detail info: Returns: updated apple iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `file`: The p8 certificate file to upload.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/apple/cert
    [[nodiscard]] auto upload_certificate(
        IapAppleUploadCertificateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AppleIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AppleIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/apple/cert");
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
                return nlohmann::json::parse(resp.body).get<models::AppleIAPConfigInfo>();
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

#endif // !ACCELBYTE_PLATFORM_IAP_APPLE_RESOURCE_H_