// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_NOSQL_RESOURCE_H_
#define ACCELBYTE_CSM_NOSQL_RESOURCE_H_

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

// NosqlCreateCredentialsRequest — Creates a NoSQL database credential for an Extend app
// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/credentials
struct NosqlCreateCredentialsRequest {
    // Required fields
    std::string app;
    models::ApimodelCreateNoSQLDatabaseCredentialRequest body;

    explicit NosqlCreateCredentialsRequest(std::string const& app, models::ApimodelCreateNoSQLDatabaseCredentialRequest const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlGetRequest — Retrieves the NoSQL database for the extend app
// GET /csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/databases
struct NosqlGetRequest {
    // Required fields
    std::string app;

    explicit NosqlGetRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlCreateRequest — Creates NoSQL Database for Extend App
// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/databases
struct NosqlCreateRequest {
    // Required fields
    std::string app;
    models::ApimodelCreateNoSQLAppDatabaseRequest body;

    explicit NosqlCreateRequest(std::string const& app, models::ApimodelCreateNoSQLAppDatabaseRequest const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlDeleteRequest — Deletes NoSQL Database for Extend App
// DELETE /csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/databases
struct NosqlDeleteRequest {
    // Required fields
    std::string app;

    explicit NosqlDeleteRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlGetClusterRequest — Retrieves NoSQL cluster information
// GET /csm/v2/admin/namespaces/{namespace}/nosql/clusters
struct NosqlGetClusterRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlUpdateClusterRequest — Updates the NoSQL cluster configuration
// PUT /csm/v2/admin/namespaces/{namespace}/nosql/clusters
struct NosqlUpdateClusterRequest {
    // Required fields
    models::NosqlresourceNoSQLResourceConfiguration body;

    explicit NosqlUpdateClusterRequest(models::NosqlresourceNoSQLResourceConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlCreateClusterRequest — Creates NoSQL Cluster
// POST /csm/v2/admin/namespaces/{namespace}/nosql/clusters
struct NosqlCreateClusterRequest {
    // Required fields
    models::NosqlresourceNoSQLResourceConfiguration body;

    explicit NosqlCreateClusterRequest(models::NosqlresourceNoSQLResourceConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlDeleteClusterRequest — Deletes the NoSQL cluster
// DELETE /csm/v2/admin/namespaces/{namespace}/nosql/clusters
struct NosqlDeleteClusterRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlStartClusterRequest — Starts the NoSQL cluster
// PUT /csm/v2/admin/namespaces/{namespace}/nosql/clusters/start
struct NosqlStartClusterRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlStopClusterRequest — Stops the NoSQL cluster
// PUT /csm/v2/admin/namespaces/{namespace}/nosql/clusters/stop
struct NosqlStopClusterRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlGetAccessTunnelRequest — Retrieves the NoSQL access tunnel information
// GET /csm/v2/admin/namespaces/{namespace}/nosql/tunnels
struct NosqlGetAccessTunnelRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NosqlListAppsRequest — Lists extend apps using the NoSQL cluster
// GET /csm/v2/admin/namespaces/{studioName}/nosql/{resourceId}/apps
struct NosqlListAppsRequest {
    // Required fields
    std::string resource_id;
    std::string studio_name;

    explicit NosqlListAppsRequest(std::string const& resource_id, std::string const& studio_name)
        : resource_id(resource_id), studio_name(studio_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_name;
    std::optional<std::string> game_namespace;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// NosqlResource handles admin-scoped nosql operations.
class NosqlResource {
public:
    explicit NosqlResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    NosqlResource(NosqlResource const&) = delete;
    NosqlResource(NosqlResource&&) = default;
    auto operator=(NosqlResource const&) -> NosqlResource& = delete;
    auto operator=(NosqlResource&&) -> NosqlResource& = default;
    ~NosqlResource() = default;

    /// create_credentials — Creates a NoSQL database credential for an Extend app
    ///
    /// Creates a new database credential for the given Extend app, soft-deleting the previous credential.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:DATABASECREDENTIALS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/credentials
    [[nodiscard]] auto create_credentials(
        NosqlCreateCredentialsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelNoSQLDatabaseCredentialResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelNoSQLDatabaseCredentialResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/credentials");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelNoSQLDatabaseCredentialResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves the NoSQL database for the extend app
    ///
    /// Returns NoSQL database details for the given extend app and game namespace. The `resourceStatus` field indicates the current cluster state: `available` (accessible), `creating` (provisioning), `updating` (applying changes), `starting` (resuming), `stopping` (becoming inaccessible), `stopped` (inaccessible), `deleting` (removal in progress), `maintenance` (under maintenance), `failed` (error state), or `unknown`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:DATABASES [READ]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/databases
    [[nodiscard]] auto get(
        NosqlGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelNoSQLDatabaseResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelNoSQLDatabaseResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/databases");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelNoSQLDatabaseResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates NoSQL Database for Extend App
    ///
    /// Creates a NoSQL database and its credentials for the given extend app, provisioning it in the shared NoSQL cluster.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:DATABASES [CREATE]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/databases
    [[nodiscard]] auto create(
        NosqlCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelNoSQLDatabaseResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelNoSQLDatabaseResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/databases");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelNoSQLDatabaseResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes NoSQL Database for Extend App
    ///
    /// Deletes the NoSQL database and its credentials for the given extend app, removing it from the provisioned NoSQL cluster.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:DATABASES [DELETE]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/databases
    [[nodiscard]] auto delete_(
        NosqlDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelNoSQLDatabaseDeleteResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelNoSQLDatabaseDeleteResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/nosql/databases");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelNoSQLDatabaseDeleteResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_cluster — Retrieves NoSQL cluster information
    ///
    /// Returns NoSQL cluster details for the studio namespace. The `status` field indicates the current cluster state: `available`, `creating`, `updating`, `starting`, `stopping`, `stopped`, `deleting`, `maintenance`, `failed`, or `unknown`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:CLUSTERS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/nosql/clusters
    [[nodiscard]] auto get_cluster(
        NosqlGetClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelNoSQLResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelNoSQLResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/nosql/clusters");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelNoSQLResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_cluster — Updates the NoSQL cluster configuration
    ///
    /// Required permission : `ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:CLUSTERS [UPDATE]`
    ///
    /// Update NoSQL cluster configurations such as min/max DCU (Database Capacity Units) for the NoSQL cluster in the given studio/publisher namespace.
    /// The cluster must be in an available state to allow configuration updates.
    ///
    /// Configuration update process may take some time to complete, you can check the updated status from the `status` field of the resource response.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /csm/v2/admin/namespaces/{namespace}/nosql/clusters
    [[nodiscard]] auto update_cluster(
        NosqlUpdateClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelNoSQLResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelNoSQLResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/nosql/clusters");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelNoSQLResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_cluster — Creates NoSQL Cluster
    ///
    /// Provisions a NoSQL database cluster for use by extend apps in the studio. Only one cluster can be created per studio namespace. The provisioning runs asynchronously; check the `status` field for current state.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:CLUSTERS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/nosql/clusters
    [[nodiscard]] auto create_cluster(
        NosqlCreateClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelNoSQLResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelNoSQLResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/nosql/clusters");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelNoSQLResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_cluster — Deletes the NoSQL cluster
    ///
    /// Required permission : `ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:CLUSTERS [DELETE]`
    ///
    /// You can only delete the cluster when its status is "available".
    ///
    /// Deleting the cluster will:
    /// - Remove NoSQL integration.
    /// - Remove all the data from the NoSQL
    /// - Remove all the credentials, including the Extend App’s credentials.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v2/admin/namespaces/{namespace}/nosql/clusters
    [[nodiscard]] auto delete_cluster(
        NosqlDeleteClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelDeleteNoSQLResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelDeleteNoSQLResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/nosql/clusters");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelDeleteNoSQLResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// start_cluster — Starts the NoSQL cluster
    ///
    /// Required permission : `ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:CLUSTERS [UPDATE]`
    ///
    /// Start NoSQL cluster.
    /// You can only start the cluster when its status is "stopped".
    ///
    /// Cluster starting process may take some time to complete.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /csm/v2/admin/namespaces/{namespace}/nosql/clusters/start
    [[nodiscard]] auto start_cluster(
        NosqlStartClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/nosql/clusters/start");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

    /// stop_cluster — Stops the NoSQL cluster
    ///
    /// Required permission : `ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:CLUSTERS [UPDATE]`
    ///
    /// Stop NoSQL cluster.
    /// You can only start the cluster when its status is "available".
    ///
    /// Cluster stopping process may take some time to complete.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /csm/v2/admin/namespaces/{namespace}/nosql/clusters/stop
    [[nodiscard]] auto stop_cluster(
        NosqlStopClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/nosql/clusters/stop");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

    /// get_access_tunnel — Retrieves the NoSQL access tunnel information
    ///
    /// Returns the NoSQL access tunnel information for a specified game namespace
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:TUNNELS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/nosql/tunnels
    [[nodiscard]] auto get_access_tunnel(
        NosqlGetAccessTunnelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelTunnelInfoResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelTunnelInfoResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/nosql/tunnels");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelTunnelInfoResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_apps — Lists extend apps using the NoSQL cluster
    ///
    /// Lists extend apps using the NoSQL cluster in the given studio namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:NOSQL:CLUSTERS [READ]
    ///
    /// Request fields:
    ///
    /// - `resourceId`: Unique identifier of the NoSQL cluster resource.
    /// - `studioName`: Studio name
    /// - `appName`: Filter by app name.
    /// - `gameNamespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /csm/v2/admin/namespaces/{studioName}/nosql/{resourceId}/apps
    [[nodiscard]] auto list_apps(
        NosqlListAppsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelNoSQLAppListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelNoSQLAppListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{studioName}/nosql/{resourceId}/apps");
            builder = builder.with_path_param("resourceId", req.resource_id);
            builder = builder.with_path_param("studioName", req.studio_name);
            builder = builder.with_bearer_token();
            if (req.app_name.has_value())
                builder = builder.with_query_param("appName", req.app_name.value());
            if (req.game_namespace.has_value())
                builder = builder.with_query_param("gameNamespace", req.game_namespace.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelNoSQLAppListResponse>();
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

#endif // !ACCELBYTE_CSM_NOSQL_RESOURCE_H_