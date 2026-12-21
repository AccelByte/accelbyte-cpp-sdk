// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_CONFIG_RESOURCE_H_
#define ACCELBYTE_SESSION_CONFIG_RESOURCE_H_

#include "models/SessionModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::session {

namespace admin {

// ConfigGetLogRequest — Retrieves the log configuration
// GET /session/v1/admin/config/log
struct ConfigGetLogRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateLogRequest — Updates the log configuration
// PATCH /session/v1/admin/config/log
struct ConfigUpdateLogRequest {
    // Required fields
    models::LogconfigConfiguration body;

    explicit ConfigUpdateLogRequest(models::LogconfigConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigListEnvironmentVariablesRequest — Lists environment variables for the session service
// GET /session/v1/admin/environment-variables
struct ConfigListEnvironmentVariablesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigListRequest — Retrieves global configuration data
// GET /session/v1/admin/global-configurations
struct ConfigListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateRequest — Creates or updates global configuration data
// PUT /session/v1/admin/global-configurations
struct ConfigUpdateRequest {
    // Required fields
    models::ApimodelsPutGlobalConfigurationRequest body;

    explicit ConfigUpdateRequest(models::ApimodelsPutGlobalConfigurationRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigDeleteRequest — Deletes global configuration data
// DELETE /session/v1/admin/global-configurations
struct ConfigDeleteRequest {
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
    /// Returns the current log level and configuration for the session service.
    ///
    /// Required permission: ADMIN:CONFIG:LOG [READ]
    ///
    /// GET /session/v1/admin/config/log
    [[nodiscard]] auto get_log(
        ConfigGetLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/config/log");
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
    /// Updates the log level and configuration for the session service.
    ///
    /// Required permission: ADMIN:CONFIG:LOG [UPDATE]
    ///
    /// PATCH /session/v1/admin/config/log
    [[nodiscard]] auto update_log(
        ConfigUpdateLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/session/v1/admin/config/log");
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

    /// list_environment_variables — Lists environment variables for the session service
    ///
    /// List of environment variables.
    ///
    /// Required permission: ADMIN:SESSION:CONFIGURATION:ENVIRONMENTVARIABLE [READ]
    ///
    /// GET /session/v1/admin/environment-variables
    [[nodiscard]] auto list_environment_variables(
        ConfigListEnvironmentVariablesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsEnvironmentVariableListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsEnvironmentVariableListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/environment-variables");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsEnvironmentVariableListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Retrieves global configuration data
    ///
    /// Record of global configuration data.
    ///
    /// Required permission: ADMIN:NAMESPACE:SESSION:CONFIGURATION [READ]
    ///
    /// GET /session/v1/admin/global-configurations
    [[nodiscard]] auto list(
        ConfigListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGlobalConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGlobalConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/global-configurations");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGlobalConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Creates or updates global configuration data
    ///
    /// Creates a new global configuration or replaces the existing one if it already exists.
    ///
    /// Required permission: ADMIN:NAMESPACE:SESSION:CONFIGURATION [UPDATE]
    ///
    /// PUT /session/v1/admin/global-configurations
    [[nodiscard]] auto update(
        ConfigUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGlobalConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGlobalConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/admin/global-configurations");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGlobalConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes global configuration data
    ///
    /// Delete of global configuration data.
    ///
    /// Required permission: ADMIN:NAMESPACE:SESSION:CONFIGURATION [DELETE]
    ///
    /// DELETE /session/v1/admin/global-configurations
    [[nodiscard]] auto delete_(
        ConfigDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::string, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::string, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/admin/global-configurations");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::string>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::session

#endif // !ACCELBYTE_SESSION_CONFIG_RESOURCE_H_