// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_SSO_CREDENTIALS_RESOURCE_H_
#define ACCELBYTE_IAM_SSO_CREDENTIALS_RESOURCE_H_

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

// SsoCredentialsListRequest — Lists all SSO platform credentials
// GET /iam/v3/admin/namespaces/{namespace}/platforms/sso
struct SsoCredentialsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// SsoCredentialsGetRequest — Retrieves SSO platform credentials
// GET /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso
struct SsoCredentialsGetRequest {
    // Required fields
    std::string platform_id;

    explicit SsoCredentialsGetRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SsoCredentialsCreateRequest — Adds SSO platform credentials
// POST /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso
struct SsoCredentialsCreateRequest {
    // Required fields
    std::string platform_id;
    models::ModelSSOPlatformCredentialRequest body;

    explicit SsoCredentialsCreateRequest(std::string const& platform_id, models::ModelSSOPlatformCredentialRequest const& body)
        : platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SsoCredentialsDeleteRequest — Deletes SSO platform credentials
// DELETE /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso
struct SsoCredentialsDeleteRequest {
    // Required fields
    std::string platform_id;

    explicit SsoCredentialsDeleteRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SsoCredentialsUpdateRequest — Updates SSO platform credentials
// PATCH /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso
struct SsoCredentialsUpdateRequest {
    // Required fields
    std::string platform_id;
    models::ModelSSOPlatformCredentialRequest body;

    explicit SsoCredentialsUpdateRequest(std::string const& platform_id, models::ModelSSOPlatformCredentialRequest const& body)
        : platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SsoCredentialsResource handles admin-scoped sso-credentials operations.
class SsoCredentialsResource {
public:
    explicit SsoCredentialsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SsoCredentialsResource(SsoCredentialsResource const&) = delete;
    SsoCredentialsResource(SsoCredentialsResource&&) = default;
    auto operator=(SsoCredentialsResource const&) -> SsoCredentialsResource& = delete;
    auto operator=(SsoCredentialsResource&&) -> SsoCredentialsResource& = default;
    ~SsoCredentialsResource() = default;

    /// list — Lists all SSO platform credentials
    ///
    /// Returns all active SSO platform credentials. Supports offset-based pagination using the limit and offset parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:*:SSO [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/platforms/sso
    [[nodiscard]] auto list(
        SsoCredentialsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelSSOPlatformCredentialResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelSSOPlatformCredentialResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/sso");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelSSOPlatformCredentialResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves SSO platform credentials
    ///
    /// This is the API to Get SSO Platform Credential.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:{platformId}:SSO [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso
    [[nodiscard]] auto get(
        SsoCredentialsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelSSOPlatformCredentialResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelSSOPlatformCredentialResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelSSOPlatformCredentialResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Adds SSO platform credentials
    ///
    /// Adds SSO platform credentials for the specified namespace and platform.
    ///
    /// ## Supported platforms:
    /// - **discourse**: The ssoUrl is the discourse forum URL. Example: https://forum.example.com
    /// - **azure with SAML**: **appId** is the application identifier in the IdP (EntityID in Azure). **acsUrl** is the service provider URL where the identity provider redirects with its authentication response. **federationMetadataUrl** is the IdP metadata URL used to establish a trust relationship.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:{platformId}:SSO [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso
    [[nodiscard]] auto create(
        SsoCredentialsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelSSOPlatformCredentialResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelSSOPlatformCredentialResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelSSOPlatformCredentialResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes SSO platform credentials
    ///
    /// This is the API to Delete SSO Platform Credential.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:{platformId}:SSO [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso
    [[nodiscard]] auto delete_(
        SsoCredentialsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso");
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

    /// update — Updates SSO platform credentials
    ///
    /// This is the API to Delete SSO Platform Credential.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:{platformId}:SSO [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso
    [[nodiscard]] auto update(
        SsoCredentialsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelSSOPlatformCredentialResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelSSOPlatformCredentialResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/sso");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelSSOPlatformCredentialResponse>();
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

#endif // !ACCELBYTE_IAM_SSO_CREDENTIALS_RESOURCE_H_