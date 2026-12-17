// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_CONFIG_RESOURCE_H_
#define ACCELBYTE_CSM_CONFIG_RESOURCE_H_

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

// ConfigListSecretsRequest — Get list of environment secrets (v5)
// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets
struct ConfigListSecretsRequest {
    // Required fields
    std::string app;

    explicit ConfigListSecretsRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ConfigCreateSecretRequest — Save an environment secret (v5)
// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets
struct ConfigCreateSecretRequest {
    // Required fields
    std::string app;
    models::ApimodelSaveSecretV5Request body;

    explicit ConfigCreateSecretRequest(std::string const& app, models::ApimodelSaveSecretV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateSecretRequest — Update an environment secret (v5)
// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets/{configId}
struct ConfigUpdateSecretRequest {
    // Required fields
    std::string app;
    std::string config_id;
    models::ApimodelUpdateSecretV5Request body;

    explicit ConfigUpdateSecretRequest(std::string const& app, std::string const& config_id, models::ApimodelUpdateSecretV5Request const& body)
        : app(app), config_id(config_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigDeleteSecretRequest — Delete an environment secret (v5)
// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets/{configId}
struct ConfigDeleteSecretRequest {
    // Required fields
    std::string app;
    std::string config_id;

    explicit ConfigDeleteSecretRequest(std::string const& app, std::string const& config_id)
        : app(app), config_id(config_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigListVariablesRequest — Get list of environment variables (v5)
// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/variables
struct ConfigListVariablesRequest {
    // Required fields
    std::string app;

    explicit ConfigListVariablesRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ConfigCreateVariableRequest — Save an environment variable (v5)
// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/variables
struct ConfigCreateVariableRequest {
    // Required fields
    std::string app;
    models::ApimodelSaveAppConfigV5Request body;

    explicit ConfigCreateVariableRequest(std::string const& app, models::ApimodelSaveAppConfigV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateVariableRequest — Update an environment variable (v5)
// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/variables/{configId}
struct ConfigUpdateVariableRequest {
    // Required fields
    std::string app;
    std::string config_id;
    models::ApimodelUpdateAppConfigV5Request body;

    explicit ConfigUpdateVariableRequest(std::string const& app, std::string const& config_id, models::ApimodelUpdateAppConfigV5Request const& body)
        : app(app), config_id(config_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigDeleteVariableRequest — Delete an environment variable (v5)
// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/variables/{configId}
struct ConfigDeleteVariableRequest {
    // Required fields
    std::string app;
    std::string config_id;

    explicit ConfigDeleteVariableRequest(std::string const& app, std::string const& config_id)
        : app(app), config_id(config_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigResource handles admin-scoped config operations.
class ConfigResource {
public:
    explicit ConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ConfigResource(ConfigResource const&) = delete;
    ConfigResource(ConfigResource&&) = default;
    auto operator=(ConfigResource const&) -> ConfigResource& = delete;
    auto operator=(ConfigResource&&) -> ConfigResource& = default;
    ~ConfigResource() = default;

    /// list_secrets — Get list of environment secrets (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:SECRET [READ]&lt;/code&gt;
    ///
    /// Get list of environment secrets per app.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    /// - `limit`: Limit
    /// - `offset`: Offset
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets
    [[nodiscard]] auto list_secrets(
        ConfigListSecretsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelGetListOfAppConfigsV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelGetListOfAppConfigsV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelGetListOfAppConfigsV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_secret — Save an environment secret (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:SECRET [CREATE]&lt;/code&gt;
    ///
    /// Save an environment secret. Secret will always be masked.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets
    [[nodiscard]] auto create_secret(
        ConfigCreateSecretRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSaveAppConfigV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSaveAppConfigV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSaveAppConfigV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_secret — Update an environment secret (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:SECRET [UPDATE]&lt;/code&gt;
    ///
    /// Update an environment secret. Secret will always be masked.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `configId`: Config ID
    /// - `namespace`: Game namespace
    ///
    /// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets/{configId}
    [[nodiscard]] auto update_secret(
        ConfigUpdateSecretRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelUpdateAppConfigV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelUpdateAppConfigV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets/{configId}");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("configId", req.config_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelUpdateAppConfigV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_secret — Delete an environment secret (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:SECRET [DELETE]&lt;/code&gt;
    ///
    /// Delete an environment secret by its config id.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `configId`: Config ID
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets/{configId}
    [[nodiscard]] auto delete_secret(
        ConfigDeleteSecretRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/secrets/{configId}");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("configId", req.config_id);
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

    /// list_variables — Get list of environment variables (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:VARIABLE [READ]&lt;/code&gt;
    ///
    /// Get list of environment variables per app.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    /// - `limit`: Limit
    /// - `offset`: Offset
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/variables
    [[nodiscard]] auto list_variables(
        ConfigListVariablesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelGetListOfAppConfigsV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelGetListOfAppConfigsV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/variables");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelGetListOfAppConfigsV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_variable — Save an environment variable (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:VARIABLE [CREATE]&lt;/code&gt;
    ///
    /// Save an environment variable.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/variables
    [[nodiscard]] auto create_variable(
        ConfigCreateVariableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSaveAppConfigV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSaveAppConfigV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/variables");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSaveAppConfigV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_variable — Update an environment variable (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:VARIABLE [UPDATE]&lt;/code&gt;
    ///
    /// Update an environment variable.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `configId`: Config ID
    /// - `namespace`: Game namespace
    ///
    /// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/variables/{configId}
    [[nodiscard]] auto update_variable(
        ConfigUpdateVariableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelUpdateAppConfigV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelUpdateAppConfigV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/variables/{configId}");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("configId", req.config_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelUpdateAppConfigV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_variable — Delete an environment variable (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:VARIABLE [DELETE]&lt;/code&gt;
    ///
    /// Delete an environment variable by its config id.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `configId`: Config ID
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/variables/{configId}
    [[nodiscard]] auto delete_variable(
        ConfigDeleteVariableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/variables/{configId}");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("configId", req.config_id);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_CONFIG_RESOURCE_H_