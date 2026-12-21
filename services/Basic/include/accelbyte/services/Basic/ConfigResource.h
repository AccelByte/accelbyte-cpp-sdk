// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_BASIC_CONFIG_RESOURCE_H_
#define ACCELBYTE_BASIC_CONFIG_RESOURCE_H_

#include "models/BasicModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::basic {

namespace admin {

// ConfigCreateRequest — Creates a config
// POST /basic/v1/admin/namespaces/{namespace}/configs
struct ConfigCreateRequest {
    // Required fields
    models::ConfigCreate body;

    explicit ConfigCreateRequest(models::ConfigCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigGetRequest — Retrieves a config
// GET /basic/v1/admin/namespaces/{namespace}/configs/{configKey}
struct ConfigGetRequest {
    // Required fields
    std::string config_key;

    explicit ConfigGetRequest(std::string const& config_key)
        : config_key(config_key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigDeleteRequest — Deletes a config
// DELETE /basic/v1/admin/namespaces/{namespace}/configs/{configKey}
struct ConfigDeleteRequest {
    // Required fields
    std::string config_key;

    explicit ConfigDeleteRequest(std::string const& config_key)
        : config_key(config_key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateRequest — Updates a config
// PATCH /basic/v1/admin/namespaces/{namespace}/configs/{configKey}
struct ConfigUpdateRequest {
    // Required fields
    std::string config_key;
    models::ConfigUpdate body;

    explicit ConfigUpdateRequest(std::string const& config_key, models::ConfigUpdate const& body)
        : config_key(config_key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigGetPublisherRequest — Retrieves a publisher config
// GET /basic/v1/admin/namespaces/{namespace}/publisher/configs/{configKey}
struct ConfigGetPublisherRequest {
    // Required fields
    std::string config_key;

    explicit ConfigGetPublisherRequest(std::string const& config_key)
        : config_key(config_key) {}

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

    /// create — Creates a config
    ///
    /// Creates a namespace configuration entry with a key-value pair.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BASIC:CONFIG [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /basic/v1/admin/namespaces/{namespace}/configs
    [[nodiscard]] auto create(
        ConfigCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/configs");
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
                return nlohmann::json::parse(resp.body).get<models::ConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a config
    ///
    /// Retrieves a configuration entry by key from the specified namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BASIC:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `configKey`: Configuration key to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/configs/{configKey}
    [[nodiscard]] auto get(
        ConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/configs/{configKey}");
            builder = builder.with_path_param("configKey", req.config_key);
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
                return nlohmann::json::parse(resp.body).get<models::ConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a config
    ///
    /// Deletes the specified configuration entry from the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BASIC:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `configKey`: Configuration key to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /basic/v1/admin/namespaces/{namespace}/configs/{configKey}
    [[nodiscard]] auto delete_(
        ConfigDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/configs/{configKey}");
            builder = builder.with_path_param("configKey", req.config_key);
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

    /// update — Updates a config
    ///
    /// Updates the value of the specified configuration entry in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BASIC:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `configKey`: Configuration key to update.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /basic/v1/admin/namespaces/{namespace}/configs/{configKey}
    [[nodiscard]] auto update(
        ConfigUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/configs/{configKey}");
            builder = builder.with_path_param("configKey", req.config_key);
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
                return nlohmann::json::parse(resp.body).get<models::ConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_publisher — Retrieves a publisher config
    ///
    /// Retrieves a configuration entry from the publisher namespace by key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BASIC:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `configKey`: Configuration key to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/publisher/configs/{configKey}
    [[nodiscard]] auto get_publisher(
        ConfigGetPublisherRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/publisher/configs/{configKey}");
            builder = builder.with_path_param("configKey", req.config_key);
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
                return nlohmann::json::parse(resp.body).get<models::ConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::basic

#endif // !ACCELBYTE_BASIC_CONFIG_RESOURCE_H_