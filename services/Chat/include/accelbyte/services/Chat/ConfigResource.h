// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHAT_CONFIG_RESOURCE_H_
#define ACCELBYTE_CHAT_CONFIG_RESOURCE_H_

#include "models/ChatModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::chat {

// ConfigGetRequest — Retrieves the public chat configuration for a namespace
// GET /chat/v1/public/config/namespaces/{namespace}
struct ConfigGetRequest {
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

    /// get — Retrieves the public chat configuration for a namespace
    ///
    /// Get chat config of a namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/v1/public/config/namespaces/{namespace}
    [[nodiscard]] auto get(
        ConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPublicConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPublicConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/public/config/namespaces/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPublicConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ConfigListRequest — Retrieves configuration for all namespaces
// GET /chat/v1/admin/config
struct ConfigListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigGetLogRequest — Retrieves the log configuration
// GET /chat/v1/admin/config/log
struct ConfigGetLogRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateLogRequest — Updates the log configuration
// PATCH /chat/v1/admin/config/log
struct ConfigUpdateLogRequest {
    // Required fields
    models::LogconfigConfiguration body;

    explicit ConfigUpdateLogRequest(models::LogconfigConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigGetRequest — Retrieves the chat configuration for a namespace
// GET /chat/v1/admin/config/namespaces/{namespace}
struct ConfigGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateRequest — Updates the chat configuration for a namespace
// PUT /chat/v1/admin/config/namespaces/{namespace}
struct ConfigUpdateRequest {
    // Required fields
    models::ModelsConfigResponse body;

    explicit ConfigUpdateRequest(models::ModelsConfigResponse const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigExportRequest — Exports the chat configuration to a JSON file
// GET /chat/v1/admin/config/namespaces/{namespace}/export
struct ConfigExportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigImportRequest — Imports chat configuration from a JSON file
// POST /chat/v1/admin/config/namespaces/{namespace}/import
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
    /// Get chat config of all namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:*:CHAT:CONFIG [READ]
    ///
    /// GET /chat/v1/admin/config
    [[nodiscard]] auto list(
        ConfigListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsConfigList, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsConfigList, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/config");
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

    /// get_log — Retrieves the log configuration
    ///
    /// Returns the current log configuration for the chat service, including log levels, socket logging, and database query logging settings.
    ///
    /// Required permission: ADMIN:CONFIG:LOG [READ]
    ///
    /// GET /chat/v1/admin/config/log
    [[nodiscard]] auto get_log(
        ConfigGetLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/config/log");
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
    /// Updates the log configuration for the chat service. Omit fields to perform a partial update.
    ///
    /// Required permission: ADMIN:CONFIG:LOG [UPDATE]
    ///
    /// PATCH /chat/v1/admin/config/log
    [[nodiscard]] auto update_log(
        ConfigUpdateLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/chat/v1/admin/config/log");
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

    /// get — Retrieves the chat configuration for a namespace
    ///
    /// Get chat config of a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/v1/admin/config/namespaces/{namespace}
    [[nodiscard]] auto get(
        ConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/config/namespaces/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates the chat configuration for a namespace
    ///
    /// Update chat config of a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /chat/v1/admin/config/namespaces/{namespace}
    [[nodiscard]] auto update(
        ConfigUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/chat/v1/admin/config/namespaces/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// export — Exports the chat configuration to a JSON file
    ///
    /// Exports the chat configuration for a namespace as a JSON file. The exported file can be re-imported using the import operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/v1/admin/config/namespaces/{namespace}/export
    [[nodiscard]] auto export_(
        ConfigExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsConfigExport, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsConfigExport, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/config/namespaces/{namespace}/export");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsConfigExport>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// import — Imports chat configuration from a JSON file
    ///
    /// Imports chat configuration from a JSON file, replacing the existing configuration. Use the export operation to download a file in the correct format.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `file`: The JSON configuration file to import.
    ///
    /// POST /chat/v1/admin/config/namespaces/{namespace}/import
    [[nodiscard]] auto import(
        ConfigImportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsImportConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsImportConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/v1/admin/config/namespaces/{namespace}/import");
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

} // namespace accelbyte::chat

#endif // !ACCELBYTE_CHAT_CONFIG_RESOURCE_H_