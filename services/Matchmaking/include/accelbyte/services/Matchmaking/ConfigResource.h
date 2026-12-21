// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_CONFIG_RESOURCE_H_
#define ACCELBYTE_MATCHMAKING_CONFIG_RESOURCE_H_

#include "models/MatchmakingModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::matchmaking {

// ConfigGetVersionRequest — Checks the service version
// GET /match2/version
struct ConfigGetVersionRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigResource handles public-scoped config operations.
class ConfigResource {
public:
    explicit ConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ConfigResource(ConfigResource const&) = delete;
    ConfigResource(ConfigResource&&) = default;
    auto operator=(ConfigResource const&) -> ConfigResource& = delete;
    auto operator=(ConfigResource&&) -> ConfigResource& = default;
    ~ConfigResource() = default;

    /// get_version — Checks the service version
    ///
    /// Returns the current version of the Match2 service.
    ///
    /// GET /match2/version
    [[nodiscard]] auto get_version(
        ConfigGetVersionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/version");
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

namespace admin {

// ConfigGetLogRequest — Retrieves the log configuration
// GET /match2/v1/admin/config/log
struct ConfigGetLogRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateLogRequest — Updates the log configuration
// PATCH /match2/v1/admin/config/log
struct ConfigUpdateLogRequest {
    // Required fields
    models::LogconfigConfiguration body;

    explicit ConfigUpdateLogRequest(models::LogconfigConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigListRequest — Lists matchmaking configurations for all namespaces
// GET /match2/v1/config
struct ConfigListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigGetRequest — Retrieves the matchmaking configuration for the namespace
// GET /match2/v1/config/namespaces/{namespace}
struct ConfigGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateRequest — Updates the matchmaking configuration for the namespace
// PATCH /match2/v1/config/namespaces/{namespace}
struct ConfigUpdateRequest {
    // Required fields
    models::ApiPatchNamespaceConfigRequest body;

    explicit ConfigUpdateRequest(models::ApiPatchNamespaceConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigListEnvironmentVariablesRequest — Lists environment variables
// GET /match2/v1/environment-variables
struct ConfigListEnvironmentVariablesRequest {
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

    /// get_log — Retrieves the log configuration
    ///
    /// Returns the log configuration for the service.
    ///
    /// Required permission: ADMIN:CONFIG:LOG [READ]
    ///
    /// GET /match2/v1/admin/config/log
    [[nodiscard]] auto get_log(
        ConfigGetLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/admin/config/log");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::LogconfigConfiguration>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_log — Updates the log configuration
    ///
    /// Updates the log configuration for the service.
    ///
    /// Required permission: ADMIN:CONFIG:LOG [UPDATE]
    ///
    /// PATCH /match2/v1/admin/config/log
    [[nodiscard]] auto update_log(
        ConfigUpdateLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/match2/v1/admin/config/log");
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
                return nlohmann::json::parse(resp.body).get<models::LogconfigConfiguration>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists matchmaking configurations for all namespaces
    ///
    /// Lists matchmaking configurations across all namespaces. Only includes namespaces with a custom configuration applied.
    ///
    /// Required permission: ADMIN:NAMESPACE:*:MATCHMAKING:CONFIG [READ]
    ///
    /// GET /match2/v1/config
    [[nodiscard]] auto list(
        ConfigListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiNamespaceConfigList, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiNamespaceConfigList, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/config");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiNamespaceConfigList>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves the matchmaking configuration for the namespace
    ///
    /// Returns the matchmaking configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /match2/v1/config/namespaces/{namespace}
    [[nodiscard]] auto get(
        ConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ConfigmodelsNamespaceConfig, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ConfigmodelsNamespaceConfig, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/config/namespaces/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<models::ConfigmodelsNamespaceConfig>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates the matchmaking configuration for the namespace
    ///
    /// Partially updates the matchmaking configuration for the namespace. Only fields included in the update take effect; omitted fields are left unchanged.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /match2/v1/config/namespaces/{namespace}
    [[nodiscard]] auto update(
        ConfigUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ConfigmodelsNamespaceConfig, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ConfigmodelsNamespaceConfig, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/match2/v1/config/namespaces/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<models::ConfigmodelsNamespaceConfig>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_environment_variables — Lists environment variables
    ///
    /// Lists all environment variables available to the service.
    ///
    /// Required permission: ADMIN:MATCHMAKING:CONFIGURATION:ENVIRONMENTVARIABLE [READ]
    ///
    /// GET /match2/v1/environment-variables
    [[nodiscard]] auto list_environment_variables(
        ConfigListEnvironmentVariablesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiListEnvironmentVariablesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiListEnvironmentVariablesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/environment-variables");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiListEnvironmentVariablesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::matchmaking

#endif // !ACCELBYTE_MATCHMAKING_CONFIG_RESOURCE_H_