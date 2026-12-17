// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_PLATFORM_CREDENTIALS_RESOURCE_H_
#define ACCELBYTE_SESSION_PLATFORM_CREDENTIALS_RESOURCE_H_

#include "models/SessionModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::session {

namespace admin {

// PlatformCredentialsListRequest — Retrieves platform credentials for native session sync
// GET /session/v1/admin/namespaces/{namespace}/platform-credentials
struct PlatformCredentialsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsUpdateRequest — Updates platform credentials for native session sync
// PUT /session/v1/admin/namespaces/{namespace}/platform-credentials
struct PlatformCredentialsUpdateRequest {
    // Required fields
    models::ApimodelsPutPlatformCredentialsRequest body;

    explicit PlatformCredentialsUpdateRequest(models::ApimodelsPutPlatformCredentialsRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsDeleteAllRequest — Deletes all platform credentials for the namespace
// DELETE /session/v1/admin/namespaces/{namespace}/platform-credentials
struct PlatformCredentialsDeleteAllRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsDeleteRequest — Deletes platform credentials for the specified platform
// DELETE /session/v1/admin/namespaces/{namespace}/platform-credentials/{platformId}
struct PlatformCredentialsDeleteRequest {
    // Required fields
    std::string platform_id;

    explicit PlatformCredentialsDeleteRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsSyncRequest — Syncs platform credentials from the platform service
// PUT /session/v1/admin/namespaces/{namespace}/platform-credentials/{platformId}/sync
struct PlatformCredentialsSyncRequest {
    // Required fields
    std::string platform_id;

    explicit PlatformCredentialsSyncRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsUploadRequest — Uploads certificates for the Xbox platform
// PUT /session/v1/admin/namespaces/{namespace}/platform-credentials/{platformId}/upload
struct PlatformCredentialsUploadRequest {
    // Required fields
    std::string platform_id;
    accelbyte::FilePart file;
    std::string password;

    explicit PlatformCredentialsUploadRequest(std::string const& platform_id, accelbyte::FilePart const& file, std::string const& password)
        : platform_id(platform_id), file(file), password(password) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> description;
};

// PlatformCredentialsResource handles admin-scoped platform-credentials operations.
class PlatformCredentialsResource {
public:
    explicit PlatformCredentialsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PlatformCredentialsResource(PlatformCredentialsResource const&) = delete;
    PlatformCredentialsResource(PlatformCredentialsResource&&) = default;
    auto operator=(PlatformCredentialsResource const&) -> PlatformCredentialsResource& = delete;
    auto operator=(PlatformCredentialsResource&&) -> PlatformCredentialsResource& = default;
    ~PlatformCredentialsResource() = default;

    /// list — Retrieves platform credentials for native session sync
    ///
    /// Platform credentials for native session synchronization.
    /// PSN:
    /// - clientID: Auth Server (Client Credential) ClientID
    /// - clientSecret: Auth Server (Client Credential) Secret. For security, only the first few characters are visible.
    /// - scope: should be psn:s2s.service (For Sync non PSN member to PSN Session)
    ///
    /// XBOX:
    /// - namespace: namespace of the configuration
    /// - businessPartnerCertFileName: name of pfx xbox configuration file
    /// - businessPartnerCertFileBytes: the pfx configuration file
    /// - updatedAt: date time of the last record update
    /// - createdAt: creation date and time of the record
    /// - createdBy: the actor who trigger the xbox configuration sync
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLATFORMCREDENTIAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/platform-credentials
    [[nodiscard]] auto list(
        PlatformCredentialsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlatformCredentials, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlatformCredentials, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/platform-credentials");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlatformCredentials>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates platform credentials for native session sync
    ///
    /// Update platform credentials for Native Session sync. Currently supports PSN platform.
    /// Send an empty body to clear data.
    /// PSN:
    /// - clientID: Auth Server (Client Credential) ClientID
    /// - clientSecret: Auth Server (Client Credential) Secret
    /// - scope: psn:s2s.service (For Sync non PSN member to PSN Session)
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLATFORMCREDENTIAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /session/v1/admin/namespaces/{namespace}/platform-credentials
    [[nodiscard]] auto update(
        PlatformCredentialsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlatformCredentials, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlatformCredentials, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/platform-credentials");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlatformCredentials>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_all — Deletes all platform credentials for the namespace
    ///
    /// Delete platform credentials used for Native Session sync.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLATFORMCREDENTIAL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /session/v1/admin/namespaces/{namespace}/platform-credentials
    [[nodiscard]] auto delete_all(
        PlatformCredentialsDeleteAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/platform-credentials");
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

    /// delete — Deletes platform credentials for the specified platform
    ///
    /// Delete platform credentials for specific platform used for Native Session sync. Supported platforms: XBOX, PSN
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLATFORMCREDENTIAL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// DELETE /session/v1/admin/namespaces/{namespace}/platform-credentials/{platformId}
    [[nodiscard]] auto delete_(
        PlatformCredentialsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/platform-credentials/{platformId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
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

    /// sync — Syncs platform credentials from the platform service
    ///
    /// Sync Platform Credentials.
    ///
    /// Supported Platforms:
    /// 1. XBOX
    /// With this method, the service syncs with the platform to retrieve the existing PFX certificate uploaded through the IAP service.
    /// If the API returns Not Found, either:
    /// a. upload PFX file to IAP. You can access it from Admin Portal Admin Portal.
    /// b. upload PFX file through Session API the Xbox certificate upload operation
    /// We recommend approach #a, since you need to only upload the file once, and the service will do the sync.
    /// If you set the PFX through Session service, when you call this operation, the service syncs and replaces the existing PFX file with the one from Platform (IAP).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLATFORMCREDENTIAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// PUT /session/v1/admin/namespaces/{namespace}/platform-credentials/{platformId}/sync
    [[nodiscard]] auto sync(
        PlatformCredentialsSyncRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXblCertificateResponseBody, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXblCertificateResponseBody, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/platform-credentials/{platformId}/sync");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXblCertificateResponseBody>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upload — Uploads certificates for the Xbox platform
    ///
    /// Upload certificates for XBox. Certificate must be in the valid form of PFX format.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLATFORMCREDENTIAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `description`: The description of the uploaded file
    /// - `file`: The file to upload
    /// - `password`: The uploaded file password
    ///
    /// PUT /session/v1/admin/namespaces/{namespace}/platform-credentials/{platformId}/upload
    [[nodiscard]] auto upload(
        PlatformCredentialsUploadRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/platform-credentials/{platformId}/upload");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.description.has_value())
                builder = builder.with_form_param("description", req.description.value());
            builder = builder.with_multipart_file("file", req.file);
            builder = builder.with_form_param("password", req.password);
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

} // namespace accelbyte::session

#endif // !ACCELBYTE_SESSION_PLATFORM_CREDENTIALS_RESOURCE_H_