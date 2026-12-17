// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_SQL_RESOURCE_H_
#define ACCELBYTE_CSM_SQL_RESOURCE_H_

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

// SqlCreateCredentialsRequest — Creates a SQL database credential for an Extend app
// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/credentials
struct SqlCreateCredentialsRequest {
    // Required fields
    std::string app;
    models::ApimodelCreateSQLDatabaseCredentialRequest body;

    explicit SqlCreateCredentialsRequest(std::string const& app, models::ApimodelCreateSQLDatabaseCredentialRequest const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlGetRequest — Retrieves the SQL database for an Extend app
// GET /csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/databases
struct SqlGetRequest {
    // Required fields
    std::string app;

    explicit SqlGetRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlCreateRequest — Creates SQL Database for Extend App
// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/databases
struct SqlCreateRequest {
    // Required fields
    std::string app;
    models::ApimodelCreateSQLAppDatabaseRequest body;

    explicit SqlCreateRequest(std::string const& app, models::ApimodelCreateSQLAppDatabaseRequest const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlDeleteRequest — Deletes SQL Database for Extend App
// DELETE /csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/databases
struct SqlDeleteRequest {
    // Required fields
    std::string app;

    explicit SqlDeleteRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlGetClusterRequest — Retrieves SQL cluster information
// GET /csm/v2/admin/namespaces/{namespace}/sql/clusters
struct SqlGetClusterRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlUpdateClusterRequest — Updates SQL cluster configuration
// PUT /csm/v2/admin/namespaces/{namespace}/sql/clusters
struct SqlUpdateClusterRequest {
    // Required fields
    models::SqlresourceSQLResourceConfiguration body;

    explicit SqlUpdateClusterRequest(models::SqlresourceSQLResourceConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlCreateClusterRequest — Creates SQL Cluster
// POST /csm/v2/admin/namespaces/{namespace}/sql/clusters
struct SqlCreateClusterRequest {
    // Required fields
    models::SqlresourceSQLResourceConfiguration body;

    explicit SqlCreateClusterRequest(models::SqlresourceSQLResourceConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlDeleteClusterRequest — Deletes the SQL cluster
// DELETE /csm/v2/admin/namespaces/{namespace}/sql/clusters
struct SqlDeleteClusterRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlStartClusterRequest — Starts the SQL cluster
// PUT /csm/v2/admin/namespaces/{namespace}/sql/clusters/start
struct SqlStartClusterRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlStopClusterRequest — Stops the SQL cluster
// PUT /csm/v2/admin/namespaces/{namespace}/sql/clusters/stop
struct SqlStopClusterRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// SqlListAppsRequest — Lists Extend apps using a SQL cluster
// GET /csm/v2/admin/namespaces/{namespace}/sql/{resourceId}/apps
struct SqlListAppsRequest {
    // Required fields
    std::string resource_id;

    explicit SqlListAppsRequest(std::string const& resource_id)
        : resource_id(resource_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_name;
    std::optional<std::string> game_namespace;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// SqlResource handles admin-scoped sql operations.
class SqlResource {
public:
    explicit SqlResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SqlResource(SqlResource const&) = delete;
    SqlResource(SqlResource&&) = default;
    auto operator=(SqlResource const&) -> SqlResource& = delete;
    auto operator=(SqlResource&&) -> SqlResource& = default;
    ~SqlResource() = default;

    /// create_credentials — Creates a SQL database credential for an Extend app
    ///
    /// Creates a new database credential for the customer. This will soft-delete the old credential and create a new one.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:DATABASECREDENTIALS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/credentials
    [[nodiscard]] auto create_credentials(
        SqlCreateCredentialsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSQLDatabaseCredentialResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSQLDatabaseCredentialResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/credentials");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSQLDatabaseCredentialResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves the SQL database for an Extend app
    ///
    /// Returns information about the SQL database associated with the given Extend app.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:DATABASES [READ]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/databases
    [[nodiscard]] auto get(
        SqlGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSQLDatabaseResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSQLDatabaseResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/databases");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSQLDatabaseResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates SQL Database for Extend App
    ///
    /// Creates a SQL database and its credentials for the given Extend app.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:DATABASES [CREATE]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/databases
    [[nodiscard]] auto create(
        SqlCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSQLDatabaseResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSQLDatabaseResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/databases");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSQLDatabaseResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes SQL Database for Extend App
    ///
    /// Deletes the SQL database and its credentials for the given Extend app.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:DATABASES [DELETE]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/databases
    [[nodiscard]] auto delete_(
        SqlDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSQLDatabaseDeleteResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSQLDatabaseDeleteResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/sql/databases");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSQLDatabaseDeleteResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_cluster — Retrieves SQL cluster information
    ///
    /// Returns information about the SQL cluster for the studio or publisher namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:CLUSTERS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/sql/clusters
    [[nodiscard]] auto get_cluster(
        SqlGetClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSQLResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSQLResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/sql/clusters");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSQLResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_cluster — Updates SQL cluster configuration
    ///
    /// Update SQL cluster configurations such as min/max ACU (AuroraDB Capacity Units) for the SQL cluster in the given studio/publisher namespace.
    /// The cluster must be in an available state to allow configuration updates.
    ///
    /// Configuration update process may take some time to complete, you can check the updated status from the `status` field of the resource response.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:CLUSTERS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    ///
    /// PUT /csm/v2/admin/namespaces/{namespace}/sql/clusters
    [[nodiscard]] auto update_cluster(
        SqlUpdateClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSQLResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSQLResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/sql/clusters");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSQLResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_cluster — Creates SQL Cluster
    ///
    /// Provisions a SQL database cluster and its instances for use by Extend apps in the game namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:CLUSTERS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/sql/clusters
    [[nodiscard]] auto create_cluster(
        SqlCreateClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSQLResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSQLResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/sql/clusters");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSQLResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_cluster — Deletes the SQL cluster
    ///
    /// You can only delete the cluster when its status is &#34;available&#34;.
    ///
    /// Deleting the cluster will:
    /// - Remove SQL integration.
    /// - Remove all the data from the SQL
    /// - Remove all the credentials, including the Extend App’s credentials.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:CLUSTERS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    ///
    /// DELETE /csm/v2/admin/namespaces/{namespace}/sql/clusters
    [[nodiscard]] auto delete_cluster(
        SqlDeleteClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelDeleteSQLResourceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelDeleteSQLResourceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/sql/clusters");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelDeleteSQLResourceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// start_cluster — Starts the SQL cluster
    ///
    /// Start SQL cluster.
    /// You can only start the cluster when its status is &#34;stopped&#34;.
    ///
    /// Cluster starting process may take some time to complete.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:CLUSTERS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    ///
    /// PUT /csm/v2/admin/namespaces/{namespace}/sql/clusters/start
    [[nodiscard]] auto start_cluster(
        SqlStartClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/sql/clusters/start");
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

    /// stop_cluster — Stops the SQL cluster
    ///
    /// Stop SQL cluster.
    /// You can only start the cluster when its status is &#34;available&#34;.
    ///
    /// Cluster stopping process may take some time to complete.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:CLUSTERS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    ///
    /// PUT /csm/v2/admin/namespaces/{namespace}/sql/clusters/stop
    [[nodiscard]] auto stop_cluster(
        SqlStopClusterRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/sql/clusters/stop");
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

    /// list_apps — Lists Extend apps using a SQL cluster
    ///
    /// Lists the Extend apps using a SQL database in the given namespace and SQL cluster. Results are paginated with the limit and offset parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:SQL:CLUSTERS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Studio name
    /// - `resourceId`: Identifier of the SQL cluster whose Extend apps are listed.
    /// - `appName`: Filter by app name.
    /// - `gameNamespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/sql/{resourceId}/apps
    [[nodiscard]] auto list_apps(
        SqlListAppsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSQLAppListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSQLAppListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/sql/{resourceId}/apps");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("resourceId", req.resource_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSQLAppListResponse>();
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

#endif // !ACCELBYTE_CSM_SQL_RESOURCE_H_