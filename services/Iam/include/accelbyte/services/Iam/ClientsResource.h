// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_CLIENTS_RESOURCE_H_
#define ACCELBYTE_IAM_CLIENTS_RESOURCE_H_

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

// ClientsListRequest — Lists OAuth 2.0 clients in a namespace
// GET /iam/v3/admin/namespaces/{namespace}/clients
struct ClientsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> client_id;
    std::optional<std::string> client_name;
    std::optional<std::string> client_type;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<bool> skip_login_queue;
};

// ClientsBulkUpdateRequest — Updates a set of OAuth 2.0 clients
// PUT /iam/v3/admin/namespaces/{namespace}/clients
struct ClientsBulkUpdateRequest {
    // Required fields
    models::ClientmodelClientsUpdateRequest body;

    explicit ClientsBulkUpdateRequest(models::ClientmodelClientsUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientsCreateRequest — Creates a new OAuth 2.0 client
// POST /iam/v3/admin/namespaces/{namespace}/clients
struct ClientsCreateRequest {
    // Required fields
    models::ClientmodelClientCreationV3Request body;

    explicit ClientsCreateRequest(models::ClientmodelClientCreationV3Request const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientsGetRequest — Retrieves an OAuth 2.0 client by ID
// GET /iam/v3/admin/namespaces/{namespace}/clients/{clientId}
struct ClientsGetRequest {
    // Required fields
    std::string client_id;

    explicit ClientsGetRequest(std::string const& client_id)
        : client_id(client_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientsDeleteRequest — Deletes an OAuth 2.0 client
// DELETE /iam/v3/admin/namespaces/{namespace}/clients/{clientId}
struct ClientsDeleteRequest {
    // Required fields
    std::string client_id;

    explicit ClientsDeleteRequest(std::string const& client_id)
        : client_id(client_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientsUpdateRequest — Updates an OAuth 2.0 client
// PATCH /iam/v3/admin/namespaces/{namespace}/clients/{clientId}
struct ClientsUpdateRequest {
    // Required fields
    std::string client_id;
    models::ClientmodelClientUpdateV3Request body;

    explicit ClientsUpdateRequest(std::string const& client_id, models::ClientmodelClientUpdateV3Request const& body)
        : client_id(client_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientsUpdatePermissionsRequest — Replaces all permissions for an OAuth 2.0 client
// PUT /iam/v3/admin/namespaces/{namespace}/clients/{clientId}/permissions
struct ClientsUpdatePermissionsRequest {
    // Required fields
    std::string client_id;
    models::AccountcommonClientPermissions body;

    explicit ClientsUpdatePermissionsRequest(std::string const& client_id, models::AccountcommonClientPermissions const& body)
        : client_id(client_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientsAddPermissionsRequest — Adds permissions to an OAuth 2.0 client
// POST /iam/v3/admin/namespaces/{namespace}/clients/{clientId}/permissions
struct ClientsAddPermissionsRequest {
    // Required fields
    std::string client_id;
    models::AccountcommonClientPermissions body;

    explicit ClientsAddPermissionsRequest(std::string const& client_id, models::AccountcommonClientPermissions const& body)
        : client_id(client_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientsDeletePermissionRequest — Deletes a specific permission from an OAuth 2.0 client
// DELETE /iam/v3/admin/namespaces/{namespace}/clients/{clientId}/permissions/{resource}/{action}
struct ClientsDeletePermissionRequest {
    // Required fields
    int64_t action;
    std::string client_id;
    std::string resource;

    explicit ClientsDeletePermissionRequest(int64_t const& action, std::string const& client_id, std::string const& resource)
        : action(action), client_id(client_id), resource(resource) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientsUpdateSecretRequest — Updates the secret for an OAuth client
// PUT /iam/v3/admin/namespaces/{namespace}/{clientId}/secret
struct ClientsUpdateSecretRequest {
    // Required fields
    std::string client_id;
    models::ClientmodelV3ClientUpdateSecretRequest body;

    explicit ClientsUpdateSecretRequest(std::string const& client_id, models::ClientmodelV3ClientUpdateSecretRequest const& body)
        : client_id(client_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClientsResource handles admin-scoped clients operations.
class ClientsResource {
public:
    explicit ClientsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ClientsResource(ClientsResource const&) = delete;
    ClientsResource(ClientsResource&&) = default;
    auto operator=(ClientsResource const&) -> ClientsResource& = delete;
    auto operator=(ClientsResource&&) -> ClientsResource& = default;
    ~ClientsResource() = default;

    /// list — Lists OAuth 2.0 clients in a namespace
    ///
    /// Lists OAuth 2.0 clients in a namespace with optional filters. Supports offset-based pagination using the limit and offset parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `clientId`: OAuth client ID
    /// - `clientName`: Client name, support fuzzy query
    /// - `clientType`: OAuth 2.0 client type to filter by. Valid values: 'Public' for browser or mobile clients, 'Confidential' for server-side clients.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `skipLoginQueue`: Filters results to clients exempted from the login queue. When not specified, results include both exempted and non-exempted clients.
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/clients
    [[nodiscard]] auto list(
        ClientsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClientmodelClientsV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClientmodelClientsV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/clients");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.client_id.has_value())
                builder = builder.with_query_param("clientId", req.client_id.value());
            if (req.client_name.has_value())
                builder = builder.with_query_param("clientName", req.client_name.value());
            if (req.client_type.has_value())
                builder = builder.with_query_param("clientType", req.client_type.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.skip_login_queue.has_value())
                builder = builder.with_query_param("skipLoginQueue", req.skip_login_queue.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ClientmodelClientsV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update — Updates a set of OAuth 2.0 clients
    ///
    /// Updates a set of OAuth 2.0 clients. Specify only the fields to update, e.g. {"ClientName":"E-commerce", "BaseUri":"https://example.net"}
    ///
    /// **Note for Multi Tenant Mode (Confidential Client):**
    /// Only Super admin can set permission with resource & action.
    /// Studio admin & game admin need set permission with permission module.
    ///
    /// **Fields Description:**
    /// - **clientName** : The client name. Must not be empty if included. e.g E-commerce
    /// - **namespace** : The namespace where the client lives. e.g sample-game
    /// - **redirectUri** : Contains the redirect URI used in OAuth callback. Must not be empty if included. e.g https://example.net/platform
    /// - **audiences** : List of target client IDs intended to receive the token. e.g ["eaaa65618fe24293b00a61454182b435", "40073ee9bc3446d3a051a71b48509a5d"]
    /// - **baseUri** : A base URI of the application, used to verify the token targets the correct resource server. Required for server-type applications. e.g https://example.net/platform
    /// - **clientPermissions** : Contains the client permissions.
    /// - **`deletable`** : Whether the client can be deleted (optional). e.g. true
    /// - **clientPlatform** : Available client platform (optional). Default value: "".
    /// - Playstation
    /// - Xbox
    /// - Steam
    /// - Epic
    /// - IOS
    /// - GooglePlay
    /// - Nintendo
    /// - Oculus
    /// - **twoFactorEnabled**: Whether 2FA validation is enabled for this client. Default value: false.
    /// - **oauthAccessTokenExpiration**: Configurable expiration time for access_token. Default value: 0 (uses environment variable).
    /// - **oauthRefreshTokenExpiration**: Configurable expiration time for refresh_token. Default value: 0 (uses environment variable).
    /// - **oauthAccessTokenExpirationTimeUnit**: Configurable expiration time unit for access_token; uses previous value if not specified.
    /// - **oauthRefreshTokenExpirationTimeUnit**: Configurable expiration time unit for refresh_token; uses previous value if not specified.
    /// - **skipLoginQueue**: Whether this client is exempted from the login queue.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/clients
    [[nodiscard]] auto bulk_update(
        ClientsBulkUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/clients");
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

    /// create — Creates a new OAuth 2.0 client
    ///
    /// Creates a new OAuth 2.0 client. New clients automatically receive these scopes: commerce, account, analytics, publishing, social.
    ///
    /// **Note for Multi Tenant Mode (Confidential Client):**
    /// Only Super admin can set permission with resource & action.
    /// Studio admin & game admin need set permission with permission module.
    ///
    /// **Fields Description:**
    /// - **`clientId`** : The client ID. e.g f815e5c44f364993961be3b3f26a7bf4
    /// - **clientName** : The client name. e.g E-commerce
    /// - **secret** : The client secret. Empty for public clients; required for confidential clients.
    /// - **namespace** : The namespace where the client lives. e.g sample-game
    /// - **redirectUri** : Contains the redirect URI used in OAuth callback. e.g https://example.net/platform
    /// - **oauthClientType** : The OAuth 2.0 client type. Determines whether authorization requires Proof of Key Exchange (PKCE).
    /// A public client type does not have a client secret and should use PKCE flow.
    /// A confidential client type has a client secret and does not use PKCE flow.
    /// Supported oAuthClientType :
    /// - **Public**
    /// - **Confidential**
    /// - **audiences** : List of target client IDs intended to receive the token. e.g ["eaaa65618fe24293b00a61454182b435", "40073ee9bc3446d3a051a71b48509a5d"]
    /// - **baseUri** : A base URI of the application, used to verify the token targets this client. e.g https://example.net/platform
    /// - **clientPermissions** : Contains the client permissions.
    /// - **deletable** : Whether the client is deletable (optional). Default value: true.
    /// - **clientPlatform**: Available client platform (optional). Default value: "".
    /// - Playstation
    /// - Xbox
    /// - Steam
    /// - Epic
    /// - IOS
    /// - GooglePlay
    /// - Nintendo
    /// - Oculus
    /// - **twoFactorEnabled**: Whether 2FA validation is enabled for this client. Default value: false.
    /// - **oauthAccessTokenExpiration**: Configurable expiration time for access_token. Default value: 0 (uses environment variable).
    /// - **oauthRefreshTokenExpiration**: Configurable expiration time for refresh_token. Default value: 0 (uses environment variable).
    /// - **oauthAccessTokenExpirationTimeUnit**: Configurable expiration time unit for access_token. Default value: SECONDS.
    /// - **oauthRefreshTokenExpirationTimeUnit**: Configurable expiration time unit for refresh_token. Default value: SECONDS.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/clients
    [[nodiscard]] auto create(
        ClientsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClientmodelClientV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClientmodelClientV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/clients");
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
                return nlohmann::json::parse(resp.body).get<models::ClientmodelClientV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an OAuth 2.0 client by ID
    ///
    /// Returns the configuration details for a specific OAuth 2.0 client.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [READ]
    ///
    /// Request fields:
    ///
    /// - `clientId`: OAuth client ID
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/clients/{clientId}
    [[nodiscard]] auto get(
        ClientsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClientmodelClientV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClientmodelClientV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/clients/{clientId}");
            builder = builder.with_path_param("clientId", req.client_id);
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
                return nlohmann::json::parse(resp.body).get<models::ClientmodelClientV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an OAuth 2.0 client
    ///
    /// Deletes a specific OAuth 2.0 client from the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `clientId`: OAuth client ID
    /// - `namespace`: Game namespace
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/clients/{clientId}
    [[nodiscard]] auto delete_(
        ClientsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/clients/{clientId}");
            builder = builder.with_path_param("clientId", req.client_id);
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

    /// update — Updates an OAuth 2.0 client
    ///
    /// Updates an OAuth 2.0 client. Specify only the fields to update, e.g. {"ClientName":"E-commerce", "BaseUri":"https://example.net"}
    ///
    /// **Note for Multi Tenant Mode (Confidential Client):**
    /// Only Super admin can set permission with resource & action.
    /// Studio admin & game admin need set permission with permission module.
    ///
    /// **Fields Description:**
    /// - **clientName** : The client name. Must not be empty if included. e.g E-commerce
    /// - **namespace** : The namespace where the client lives. e.g sample-game
    /// - **redirectUri** : Contains the redirect URI used in OAuth callback. Must not be empty if included. e.g https://example.net/platform
    /// - **audiences** : List of target client IDs intended to receive the token. e.g ["eaaa65618fe24293b00a61454182b435", "40073ee9bc3446d3a051a71b48509a5d"]
    /// - **baseUri** : A base URI of the application, used to verify the token targets the correct resource server. Required for server-type applications. e.g https://example.net/platform
    /// - **clientPermissions** : Contains the client permissions.
    /// - **`deletable`** : Whether the client can be deleted (optional). e.g. true
    /// - **clientPlatform** : Available client platform (optional). Default value: "".
    /// - Playstation
    /// - Xbox
    /// - Steam
    /// - Epic
    /// - IOS
    /// - GooglePlay
    /// - Nintendo
    /// - Oculus
    /// - **twoFactorEnabled**: Whether 2FA validation is enabled for this client. Default value: false.
    /// - **oauthAccessTokenExpiration**: Configurable expiration time for access_token. Default value: 0 (uses environment variable).
    /// - **oauthRefreshTokenExpiration**: Configurable expiration time for refresh_token. Default value: 0 (uses environment variable).
    /// - **oauthAccessTokenExpirationTimeUnit**: Configurable expiration time unit for access_token; uses previous value if not specified.
    /// - **oauthRefreshTokenExpirationTimeUnit**: Configurable expiration time unit for refresh_token; uses previous value if not specified.
    /// - **skipLoginQueue**: Whether this client is exempted from the login queue.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `clientId`: OAuth client ID
    /// - `namespace`: Game namespace
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/clients/{clientId}
    [[nodiscard]] auto update(
        ClientsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClientmodelClientV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClientmodelClientV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/clients/{clientId}");
            builder = builder.with_path_param("clientId", req.client_id);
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
                return nlohmann::json::parse(resp.body).get<models::ClientmodelClientV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_permissions — Replaces all permissions for an OAuth 2.0 client
    ///
    /// **Note for Multi Tenant Mode:**
    /// This is for super admin only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `clientId`: OAuth client ID
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/clients/{clientId}/permissions
    [[nodiscard]] auto update_permissions(
        ClientsUpdatePermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/clients/{clientId}/permissions");
            builder = builder.with_path_param("clientId", req.client_id);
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

    /// add_permissions — Adds permissions to an OAuth 2.0 client
    ///
    /// **Note for Multi Tenant Mode:**
    /// This is for super admin only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `clientId`: OAuth client ID
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/clients/{clientId}/permissions
    [[nodiscard]] auto add_permissions(
        ClientsAddPermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/clients/{clientId}/permissions");
            builder = builder.with_path_param("clientId", req.client_id);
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

    /// delete_permission — Deletes a specific permission from an OAuth 2.0 client
    ///
    /// **Note for Multi Tenant Mode:**
    /// This is for super admin only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `action`: Action, value must be in range 1-15
    /// - `clientId`: OAuth client ID
    /// - `namespace`: Game namespace
    /// - `resource`: Resource Name
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/clients/{clientId}/permissions/{resource}/{action}
    [[nodiscard]] auto delete_permission(
        ClientsDeletePermissionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/clients/{clientId}/permissions/{resource}/{action}");
            builder = builder.with_path_param("action", std::to_string(req.action));
            builder = builder.with_path_param("clientId", req.client_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("resource", req.resource);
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

    /// update_secret — Updates the secret for an OAuth client
    ///
    /// Update Client Secret
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLIENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `clientId`: OAuth client ID
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/{clientId}/secret
    [[nodiscard]] auto update_secret(
        ClientsUpdateSecretRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/{clientId}/secret");
            builder = builder.with_path_param("clientId", req.client_id);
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

} // namespace admin

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_CLIENTS_RESOURCE_H_