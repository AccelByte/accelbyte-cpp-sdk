// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_KEY_VALUE_RESOURCE_H_
#define ACCELBYTE_CSM_KEY_VALUE_RESOURCE_H_

#include "models/CsmModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::csm {

namespace admin {

// KeyValueCreateCredentialsRequest — Generates a Key-Value credential for an integrated Extend app
// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/credentials
struct KeyValueCreateCredentialsRequest {
    // Required fields
    std::string app;
    models::ApimodelCreateKeyValueCredentialRequest body;

    explicit KeyValueCreateCredentialsRequest(std::string const& app, models::ApimodelCreateKeyValueCredentialRequest const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueGetIntegrationRequest — Retrieves an Extend app's Key-Value integration
// GET /csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/integrations
struct KeyValueGetIntegrationRequest {
    // Required fields
    std::string app;

    explicit KeyValueGetIntegrationRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueCreateIntegrationRequest — Integrates an Extend app with a Key-Value cluster
// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/integrations
struct KeyValueCreateIntegrationRequest {
    // Required fields
    std::string app;
    models::ApimodelIntegrateAppKeyValueRequest body;

    explicit KeyValueCreateIntegrationRequest(std::string const& app, models::ApimodelIntegrateAppKeyValueRequest const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueDeleteIntegrationRequest — Removes an Extend app's Key-Value integration
// DELETE /csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/integrations
struct KeyValueDeleteIntegrationRequest {
    // Required fields
    std::string app;

    explicit KeyValueDeleteIntegrationRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueGetClusterRequest — Retrieves Key-Value cluster information
// GET /csm/v2/admin/namespaces/{namespace}/keyvalue/cluster/{resourceId}
struct KeyValueGetClusterRequest {
    // Required fields
    std::string resource_id;

    explicit KeyValueGetClusterRequest(std::string const& resource_id)
        : resource_id(resource_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueListClustersRequest — Lists Key-Value clusters
// GET /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters
struct KeyValueListClustersRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> refresh;
};

// KeyValueCreateClusterRequest — Creates Key-Value Cluster
// POST /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters
struct KeyValueCreateClusterRequest {
    // Required fields
    models::DomainKeyValueResourceConfiguration body;

    explicit KeyValueCreateClusterRequest(models::DomainKeyValueResourceConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueGetLimitConfigRequest — Retrieves Key-Value cluster limit configuration
// GET /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters/limitconfig
struct KeyValueGetLimitConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueUpdateClusterRequest — Updates Key-Value cluster configuration
// PUT /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters/{resourceId}
struct KeyValueUpdateClusterRequest {
    // Required fields
    std::string resource_id;
    models::DomainKeyValueUpdateConfiguration body;

    explicit KeyValueUpdateClusterRequest(std::string const& resource_id, models::DomainKeyValueUpdateConfiguration const& body)
        : resource_id(resource_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueDeleteClusterRequest — Deletes the Key-Value cluster
// DELETE /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters/{resourceId}
struct KeyValueDeleteClusterRequest {
    // Required fields
    std::string resource_id;

    explicit KeyValueDeleteClusterRequest(std::string const& resource_id)
        : resource_id(resource_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueListIntegrationsRequest — Lists Extend apps integrated with a Key-Value cluster
// GET /csm/v2/admin/namespaces/{namespace}/keyvalue/{resourceId}/integrations
struct KeyValueListIntegrationsRequest {
    // Required fields
    std::string resource_id;

    explicit KeyValueListIntegrationsRequest(std::string const& resource_id)
        : resource_id(resource_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyValueResource handles admin-scoped key-value operations.
class KeyValueResource {
public:
    explicit KeyValueResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    KeyValueResource(KeyValueResource const&) = delete;
    KeyValueResource(KeyValueResource&&) = default;
    auto operator=(KeyValueResource const&) -> KeyValueResource& = delete;
    auto operator=(KeyValueResource&&) -> KeyValueResource& = default;
    ~KeyValueResource() = default;

    /// create_credentials — Generates a Key-Value credential for an integrated Extend app
    ///
    /// Generates a new credential for an Extend app that is already integrated with a Key-Value cluster.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:CREDENTIALS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/credentials
    [[nodiscard]] auto create_credentials(
        KeyValueCreateCredentialsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelCreateKeyValueCredentialResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelCreateKeyValueCredentialResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/credentials");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelCreateKeyValueCredentialResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_integration — Retrieves an Extend app's Key-Value integration
    ///
    /// Get integration of an extend app with a cluster.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:INTEGRATE [READ]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/integrations
    [[nodiscard]] auto get_integration(
        KeyValueGetIntegrationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelGetIntegrationAppKeyValueResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelGetIntegrationAppKeyValueResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/integrations");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelGetIntegrationAppKeyValueResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_integration — Integrates an Extend app with a Key-Value cluster
    ///
    /// Integrate an Extend App with an existing KeyValue cluster. Injects REDIS_HOST, REDIS_PORT, REDIS_USERNAME, REDIS_PASSWORD to the app config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:INTEGRATE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/integrations
    [[nodiscard]] auto create_integration(
        KeyValueCreateIntegrationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelIntegrateAppKeyValueResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelIntegrateAppKeyValueResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/integrations");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelIntegrateAppKeyValueResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_integration — Removes an Extend app's Key-Value integration
    ///
    /// Remove integration of an extend app with a cluster. Removes key-value env/secret from app, deletes credential and AWS user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:INTEGRATE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/integrations
    [[nodiscard]] auto delete_integration(
        KeyValueDeleteIntegrationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/keyvalue/integrations");
            builder = builder.with_path_param("app", req.app);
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

    /// get_cluster — Retrieves Key-Value cluster information
    ///
    /// Get Key-Value cluster information returns the Key-Value cluster related information by given studio/publisher namespace.
    ///
    /// status field - indicates the Key-Value cluster status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:CLUSTERS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    /// - `resourceId`: Identifier of the Key-Value cluster to retrieve.
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/keyvalue/cluster/{resourceId}
    [[nodiscard]] auto get_cluster(
        KeyValueGetClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelKeyValueResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelKeyValueResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/keyvalue/cluster/{resourceId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("resourceId", req.resource_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelKeyValueResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_clusters — Lists Key-Value clusters
    ///
    /// List Key-Value clusters by studio/publisher namespace.
    /// If `refresh=true`, the service will sync cluster status from the provider (cached).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:CLUSTERS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    /// - `refresh`: Refresh status from provider
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters
    [[nodiscard]] auto list_clusters(
        KeyValueListClustersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelKeyValueResourceListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelKeyValueResourceListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/keyvalue/clusters");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.refresh.has_value())
                builder = builder.with_query_param("refresh", req.refresh.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelKeyValueResourceListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_cluster — Creates Key-Value Cluster
    ///
    /// Provisions a Key-Value cluster (AWS Valkey Serverless) for use by Extend apps in the game namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:CLUSTERS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters
    [[nodiscard]] auto create_cluster(
        KeyValueCreateClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelKeyValueResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelKeyValueResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/keyvalue/clusters");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelKeyValueResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_limit_config — Retrieves Key-Value cluster limit configuration
    ///
    /// Get Key-Value cluster limit config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:CLUSTERS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters/limitconfig
    [[nodiscard]] auto get_limit_config(
        KeyValueGetLimitConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DomainKeyValueClusterConfig, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DomainKeyValueClusterConfig, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/keyvalue/clusters/limitconfig");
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
                return nlohmann::json::parse(resp.body).get<models::DomainKeyValueClusterConfig>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_cluster — Updates Key-Value cluster configuration
    ///
    /// Update Key-Value cluster configuration (maxDataStorageGB, maxECPUPerSecond, profileName).
    /// Only allowed when cluster status is AVAILABLE. Process is asynchronous; poll Get Cluster for updated status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:CLUSTERS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    /// - `resourceId`: Identifier of the Key-Value cluster to update.
    ///
    /// PUT /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters/{resourceId}
    [[nodiscard]] auto update_cluster(
        KeyValueUpdateClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelKeyValueResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelKeyValueResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/keyvalue/clusters/{resourceId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("resourceId", req.resource_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelKeyValueResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_cluster — Deletes the Key-Value cluster
    ///
    /// Delete Key-Value cluster. Only allowed when cluster status is AVAILABLE or CREATE-FAILED.
    /// Force-deletes all active integrations. Returns resource with status DELETING.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:CLUSTERS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    /// - `resourceId`: Identifier of the Key-Value cluster to delete.
    ///
    /// DELETE /csm/v2/admin/namespaces/{namespace}/keyvalue/clusters/{resourceId}
    [[nodiscard]] auto delete_cluster(
        KeyValueDeleteClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelKeyValueResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelKeyValueResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/keyvalue/clusters/{resourceId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("resourceId", req.resource_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelKeyValueResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_integrations — Lists Extend apps integrated with a Key-Value cluster
    ///
    /// Lists the Extend apps integrated with a specific Key-Value cluster in the given namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:KEYVALUE:CLUSTERS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    /// - `resourceId`: Identifier of the Key-Value cluster whose integrated apps are listed.
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/keyvalue/{resourceId}/integrations
    [[nodiscard]] auto list_integrations(
        KeyValueListIntegrationsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelListIntegratedAppsKeyValueResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelListIntegratedAppsKeyValueResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/keyvalue/{resourceId}/integrations");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("resourceId", req.resource_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelListIntegratedAppsKeyValueResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_KEY_VALUE_RESOURCE_H_