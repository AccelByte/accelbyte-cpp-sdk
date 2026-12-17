// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_PLATFORM_CREDENTIALS_RESOURCE_H_
#define ACCELBYTE_IAM_PLATFORM_CREDENTIALS_RESOURCE_H_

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

// PlatformCredentialsListActiveOidcRequest — Retrieves active third-party platform credentials for public use
// GET /iam/v3/public/namespaces/{namespace}/platforms/clients/active
struct PlatformCredentialsListActiveOidcRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsListOidcRequest — Retrieves the active OIDC platform credential for a client
// GET /iam/v3/public/namespaces/{namespace}/platforms/clients/oidc
struct PlatformCredentialsListOidcRequest {
    // Required fields
    std::string client_id;

    explicit PlatformCredentialsListOidcRequest(std::string const& client_id)
        : client_id(client_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsResource handles public-scoped platform-credentials operations.
class PlatformCredentialsResource {
public:
    explicit PlatformCredentialsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PlatformCredentialsResource(PlatformCredentialsResource const&) = delete;
    PlatformCredentialsResource(PlatformCredentialsResource&&) = default;
    auto operator=(PlatformCredentialsResource const&) -> PlatformCredentialsResource& = delete;
    auto operator=(PlatformCredentialsResource&&) -> PlatformCredentialsResource& = default;
    ~PlatformCredentialsResource() = default;

    /// list_active_oidc — Retrieves active third-party platform credentials for public use
    ///
    /// This is the Public API to Get All Active 3rd Platform Credential.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/platforms/clients/active
    [[nodiscard]] auto list_active_oidc(
        PlatformCredentialsListActiveOidcRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelPublicThirdPartyPlatformInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelPublicThirdPartyPlatformInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/platforms/clients/active");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelPublicThirdPartyPlatformInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_oidc — Retrieves the active OIDC platform credential for a client
    ///
    /// This is the Public API to Get All Active OIDC Platform Credential By Client ID
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `clientId`: OAuth client ID
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/platforms/clients/oidc
    [[nodiscard]] auto list_oidc(
        PlatformCredentialsListOidcRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelPublicThirdPartyPlatformInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelPublicThirdPartyPlatformInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/platforms/clients/oidc");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("clientId", req.client_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelPublicThirdPartyPlatformInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// PlatformCredentialsListRequest — Lists all third-party platform credentials
// GET /iam/v3/admin/namespaces/{namespace}/platforms/all/clients
struct PlatformCredentialsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsListActiveRequest — Lists all active third-party platform credentials
// GET /iam/v3/admin/namespaces/{namespace}/platforms/all/clients/active
struct PlatformCredentialsListActiveRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsGetRequest — Retrieves third-party platform credentials
// GET /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients
struct PlatformCredentialsGetRequest {
    // Required fields
    std::string platform_id;

    explicit PlatformCredentialsGetRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsCreateRequest — Adds third-party platform credentials
// POST /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients
struct PlatformCredentialsCreateRequest {
    // Required fields
    std::string platform_id;
    models::ModelThirdPartyLoginPlatformCredentialRequest body;

    explicit PlatformCredentialsCreateRequest(std::string const& platform_id, models::ModelThirdPartyLoginPlatformCredentialRequest const& body)
        : platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsDeleteRequest — Deletes third-party platform credentials
// DELETE /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients
struct PlatformCredentialsDeleteRequest {
    // Required fields
    std::string platform_id;

    explicit PlatformCredentialsDeleteRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsUpdateRequest — Updates third-party platform credentials
// PATCH /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients
struct PlatformCredentialsUpdateRequest {
    // Required fields
    std::string platform_id;
    models::ModelThirdPartyLoginPlatformCredentialRequest body;

    explicit PlatformCredentialsUpdateRequest(std::string const& platform_id, models::ModelThirdPartyLoginPlatformCredentialRequest const& body)
        : platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsSetDomainRequest — Sets third-party platform domain configuration
// PUT /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients/domain
struct PlatformCredentialsSetDomainRequest {
    // Required fields
    std::string platform_id;
    models::ModelPlatformDomainUpdateRequest body;

    explicit PlatformCredentialsSetDomainRequest(std::string const& platform_id, models::ModelPlatformDomainUpdateRequest const& body)
        : platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsDeleteDomainRequest — Removes a third-party platform domain
// DELETE /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients/domain
struct PlatformCredentialsDeleteDomainRequest {
    // Required fields
    std::string platform_id;
    models::ModelPlatformDomainDeleteRequest body;

    explicit PlatformCredentialsDeleteDomainRequest(std::string const& platform_id, models::ModelPlatformDomainDeleteRequest const& body)
        : platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsUpdateDomainRequest — Updates third-party platform domain configuration
// PATCH /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients/domain
struct PlatformCredentialsUpdateDomainRequest {
    // Required fields
    std::string platform_id;
    models::ModelPlatformDomainPatchRequest body;

    explicit PlatformCredentialsUpdateDomainRequest(std::string const& platform_id, models::ModelPlatformDomainPatchRequest const& body)
        : platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsCheckAvailabilityRequest — Checks the availability of a third-party platform
// GET /iam/v3/admin/platforms/{platformId}/availability
struct PlatformCredentialsCheckAvailabilityRequest {
    // Required fields
    std::string platform_id;

    explicit PlatformCredentialsCheckAvailabilityRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformCredentialsGetDefaultsRequest — Get Third Party Platform Defaults
// GET /iam/v3/admin/platforms/{platformId}/defaults
struct PlatformCredentialsGetDefaultsRequest {
    // Required fields
    std::string platform_id;

    explicit PlatformCredentialsGetDefaultsRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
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

    /// list — Lists all third-party platform credentials
    ///
    /// This is the API to Get All Active 3rd Platform Credential.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:*:CLIENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/platforms/all/clients
    [[nodiscard]] auto list(
        PlatformCredentialsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelThirdPartyLoginPlatformCredentialResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelThirdPartyLoginPlatformCredentialResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/all/clients");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelThirdPartyLoginPlatformCredentialResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_active — Lists all active third-party platform credentials
    ///
    /// This is the API to Get All Active 3rd Platform Credential.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:*:CLIENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/platforms/all/clients/active
    [[nodiscard]] auto list_active(
        PlatformCredentialsListActiveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelThirdPartyLoginPlatformCredentialResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelThirdPartyLoginPlatformCredentialResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/all/clients/active");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelThirdPartyLoginPlatformCredentialResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves third-party platform credentials
    ///
    /// This is the API to Get 3rd Platform Credential.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:{platformId}:CLIENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients
    [[nodiscard]] auto get(
        PlatformCredentialsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelThirdPartyLoginPlatformCredentialResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelThirdPartyLoginPlatformCredentialResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients");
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
                return nlohmann::json::parse(resp.body).get<models::ModelThirdPartyLoginPlatformCredentialResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Adds third-party platform credentials
    ///
    /// Adds a third-party platform credential. Configuration varies by platform:
    /// - The secret for **apple** is a base64-encoded private key.
    /// - No secret for **awscognito**; configure AWS Cognito Region and User Pool.
    /// - The secret for **discord** is the client secret of the twitch client ID.
    /// - The secret for **epicgames** is the client secret of the epicgames client ID.
    /// - The secret for **facebook** is the client secret of the facebook client ID.
    /// - The secret for **google** is the client secret of the google OAuth client.
    /// - No secret for **nintendo**; configure the app ID of the game.
    /// - No secret for **netflix**; configure the Root, Public, Private Key certificate PEM file and target environment. Values: [sandbox, production].
    /// - The secret for **oculus** is the app secret of the oculus app.
    /// - The secret for **ps4, ps5, and ps4web** is the client secret of the PSN web server.
    /// - The secret for **steam** is the Steam Web API Key.
    /// - The secret for **steamopenid** is the Steam Web API Key.
    /// - The secret for **twitch** is the client secret of the twitch client.
    /// - The secret for **live** is the Relying Party Private Key in base64-encoded PEM format.
    /// - The secret for **xblwebapi** is the client secret of the XBL client.
    ///
    /// When generic OAuth flow is enabled:
    /// - Supported values for TokenAuthenticationType: **code, idToken and bearerToken**
    /// - `TokenClaimsMapping` extracts user info from idToken claims or user info accessed using bearerToken.
    /// It is a JSON format where keys must be `name`, `email` and `avatarUrl`,
    /// since the service looks up these keys when extracting user info. Default claims keys: userIdentity/sub, name, email and avatarUrl/picture.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:{platformId}:CLIENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients
    [[nodiscard]] auto create(
        PlatformCredentialsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelThirdPartyLoginPlatformCredentialResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelThirdPartyLoginPlatformCredentialResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients");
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
                return nlohmann::json::parse(resp.body).get<models::ModelThirdPartyLoginPlatformCredentialResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes third-party platform credentials
    ///
    /// This is the API to Delete 3rd Platform Credential.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:{platformId}:CLIENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients
    [[nodiscard]] auto delete_(
        PlatformCredentialsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients");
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

    /// update — Updates third-party platform credentials
    ///
    /// Updates a third-party platform credential. Configuration varies by platform:
    /// - The secret for **apple** is a base64-encoded private key.
    /// - No secret for **awscognito**; configure AWS Cognito Region and User Pool.
    /// - The secret for **discord** is the client secret of the twitch client ID.
    /// - The secret for **epicgames** is the client secret of the epicgames client ID.
    /// - The secret for **facebook** is the client secret of the facebook client ID.
    /// - The secret for **google** is the client secret of the google OAuth client.
    /// - No secret for **nintendo**; configure the app ID of the game.
    /// - No secret for **netflix**; configure the Root, Public, Private Key certificate PEM file and target environment. Values: [sandbox, production].
    /// - The secret for **oculus** is the app secret of the oculus app.
    /// - The secret for **ps4, ps5, and ps4web** is the client secret of the PSN web server.
    /// - The secret for **steam** is the Steam Web API Key.
    /// - The secret for **steamopenid** is the Steam Web API Key.
    /// - The secret for **twitch** is the client secret of the twitch client.
    /// - The secret for **live** is the Relying Party Private Key in base64-encoded PEM format.
    /// - The secret for **xblwebapi** is the client secret of the XBL client.
    ///
    /// When generic OAuth flow is enabled:
    /// - Supported values for TokenAuthenticationType: **code, idToken and bearerToken**
    /// - `TokenClaimsMapping` extracts user info from idToken claims or user info accessed using bearerToken.
    /// It is a JSON format where keys must be `name`, `email` and `avatarUrl`,
    /// since the service looks up these keys when extracting user info. Default claims keys: userIdentity/sub, name, email and avatarUrl/picture.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLATFORM:{platformId}:CLIENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients
    [[nodiscard]] auto update(
        PlatformCredentialsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelThirdPartyLoginPlatformCredentialResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelThirdPartyLoginPlatformCredentialResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients");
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
                return nlohmann::json::parse(resp.body).get<models::ModelThirdPartyLoginPlatformCredentialResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_domain — Sets third-party platform domain configuration
    ///
    /// Creates or replaces a third-party platform domain. When updating an existing domain, replaces the entire configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENTDOMAIN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients/domain
    [[nodiscard]] auto set_domain(
        PlatformCredentialsSetDomainRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPlatformDomainResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPlatformDomainResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients/domain");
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
                return nlohmann::json::parse(resp.body).get<models::ModelPlatformDomainResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_domain — Removes a third-party platform domain
    ///
    /// Removes a third-party platform domain. When `ssoGroups` is specified, the service removes only the SSO group from the domain without deleting the domain itself.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENTDOMAIN [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients/domain
    [[nodiscard]] auto delete_domain(
        PlatformCredentialsDeleteDomainRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients/domain");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// update_domain — Updates third-party platform domain configuration
    ///
    /// Creates or partially updates a third-party platform domain. When updating an existing domain, applies a partial update.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENTDOMAIN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients/domain
    [[nodiscard]] auto update_domain(
        PlatformCredentialsUpdateDomainRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPlatformDomainResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPlatformDomainResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/clients/domain");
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
                return nlohmann::json::parse(resp.body).get<models::ModelPlatformDomainResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_availability — Checks the availability of a third-party platform
    ///
    /// This is the API to check specific 3rd party platform availability.
    /// Passing platform group name or it's member will return same platform availability data
    /// Supported third party platform and platform group:
    /// - PSN group(psn)
    /// - ps4web
    /// - ps4
    /// - ps5
    ///
    /// Required permission: ADMIN:PLATFORM [READ]
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    ///
    /// GET /iam/v3/admin/platforms/{platformId}/availability
    [[nodiscard]] auto check_availability(
        PlatformCredentialsCheckAvailabilityRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelCheckAvailabilityResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelCheckAvailabilityResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/platforms/{platformId}/availability");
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
                return nlohmann::json::parse(resp.body).get<models::ModelCheckAvailabilityResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_defaults — Get Third Party Platform Defaults
    ///
    /// Returns the built-in default configuration values for a given platform.
    ///
    /// Request fields:
    ///
    /// - `platformId`: Platform ID
    ///
    /// GET /iam/v3/admin/platforms/{platformId}/defaults
    [[nodiscard]] auto get_defaults(
        PlatformCredentialsGetDefaultsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPlatformDefaultsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPlatformDefaultsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/platforms/{platformId}/defaults");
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
                return nlohmann::json::parse(resp.body).get<models::ModelPlatformDefaultsResponse>();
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

#endif // !ACCELBYTE_IAM_PLATFORM_CREDENTIALS_RESOURCE_H_