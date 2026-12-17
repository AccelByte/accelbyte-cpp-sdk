// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOBBY_CONFIG_RESOURCE_H_
#define ACCELBYTE_LOBBY_CONFIG_RESOURCE_H_

#include "models/LobbyModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::lobby {

namespace admin {

// ConfigListRequest — Retrieves configuration for all namespaces
// GET /lobby/v1/admin/config
struct ConfigListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigGetLogRequest — Retrieves the current log configuration
// GET /lobby/v1/admin/config/log
struct ConfigGetLogRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateLogRequest — Updates the log configuration
// PATCH /lobby/v1/admin/config/log
struct ConfigUpdateLogRequest {
    // Required fields
    models::LogconfigConfiguration body;

    explicit ConfigUpdateLogRequest(models::LogconfigConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigGetRequest — Retrieves the configuration for a specified namespace
// GET /lobby/v1/admin/config/namespaces/{namespace}
struct ConfigGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateRequest — Updates the configuration for a specified namespace
// PUT /lobby/v1/admin/config/namespaces/{namespace}
struct ConfigUpdateRequest {
    // Required fields
    models::ModelsConfigReq body;

    explicit ConfigUpdateRequest(models::ModelsConfigReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigExportRequest — Exports the lobby configuration to a JSON file
// GET /lobby/v1/admin/config/namespaces/{namespace}/export
struct ConfigExportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigImportRequest — Imports lobby configuration from a JSON file
// POST /lobby/v1/admin/config/namespaces/{namespace}/import
struct ConfigImportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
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

    /// list — Retrieves configuration for all namespaces
    ///
    /// Get lobby config of all namespaces. default MaxDSWaitTime is 120 (second)
    ///
    /// Required permission: ADMIN:NAMESPACE:*:LOBBY:CONFIG [READ]
    ///
    /// GET /lobby/v1/admin/config
    [[nodiscard]] auto list(
        ConfigListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsConfigList, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsConfigList, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/config");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsConfigList>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_log — Retrieves the current log configuration
    ///
    /// Get Log Configuration
    /// 			logLevel use for logging in service, the value can use is trace|debug|info|warning|error|fatal|panic
    /// 			socketLogEnabled is use for enable socket log
    /// 			logLevelDB use for logging in DB, the value can use is trace|debug|info|warning|error|fatal|panic
    /// 			slowQueryThreshold use for logging slow threshold in time measure is nano second
    ///
    /// Required permission: ADMIN:CONFIG:LOG [READ]
    ///
    /// GET /lobby/v1/admin/config/log
    [[nodiscard]] auto get_log(
        ConfigGetLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/config/log");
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
    /// Update Log Configuration
    /// 				logLevel use for logging in service, the value can use is trace|debug|info|warning|error|fatal|panic
    /// 				socketLogEnabled is use for enable socket log
    /// 				logLevelDB use for logging in DB, the value can use is trace|debug|info|warning|error|fatal|panic
    /// 				slowQueryThreshold use for logging slow threshold in time measure is nano second
    ///
    /// Required permission: ADMIN:CONFIG:LOG [UPDATE]
    ///
    /// PATCH /lobby/v1/admin/config/log
    [[nodiscard]] auto update_log(
        ConfigUpdateLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/config/log");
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

    /// get — Retrieves the configuration for a specified namespace
    ///
    /// Get lobby config of a namespace. default MaxDSWaitTime is 120 (second)
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LOBBY:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /lobby/v1/admin/config/namespaces/{namespace}
    [[nodiscard]] auto get(
        ConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsConfigReq, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsConfigReq, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/config/namespaces/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsConfigReq>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates the configuration for a specified namespace
    ///
    /// Updates the lobby configuration for a namespace. MaxDSWaitTime must not be less than 1; if null, it defaults to 120 seconds.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LOBBY:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /lobby/v1/admin/config/namespaces/{namespace}
    [[nodiscard]] auto update(
        ConfigUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsConfigReq, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsConfigReq, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/config/namespaces/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsConfigReq>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// export — Exports the lobby configuration to a JSON file
    ///
    /// Exports the lobby configuration for the namespace to a JSON file. The exported file can be re-imported using the import operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LOBBY:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /lobby/v1/admin/config/namespaces/{namespace}/export
    [[nodiscard]] auto export_(
        ConfigExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/config/namespaces/{namespace}/export");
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
                return nlohmann::json::parse(resp.body).get<std::vector<uint8_t>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// import — Imports lobby configuration from a JSON file
    ///
    /// Imports lobby configuration from a JSON file, replacing the existing configuration. Use the export operation to generate the import file. The `MaxDSWaitTime` value must be at least 1; if omitted, it defaults to 120 seconds.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LOBBY:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `file`: Configuration JSON file to import.
    ///
    /// POST /lobby/v1/admin/config/namespaces/{namespace}/import
    [[nodiscard]] auto import(
        ConfigImportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsImportConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsImportConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/config/namespaces/{namespace}/import");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsImportConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_LOBBY_CONFIG_RESOURCE_H_