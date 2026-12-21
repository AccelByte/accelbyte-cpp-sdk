// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CLOUD_SAVE_PLUGIN_CONFIG_RESOURCE_H_
#define ACCELBYTE_CLOUD_SAVE_PLUGIN_CONFIG_RESOURCE_H_

#include "models/CloudSaveModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::cloud_save {

namespace admin {

// PluginConfigGetRequest — Retrieves the plugin configuration
// GET /cloudsave/v1/admin/namespaces/{namespace}/plugins
struct PluginConfigGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigCreateRequest — Creates the plugin configuration
// POST /cloudsave/v1/admin/namespaces/{namespace}/plugins
struct PluginConfigCreateRequest {
    // Required fields
    models::ModelsPluginRequest body;

    explicit PluginConfigCreateRequest(models::ModelsPluginRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigDeleteRequest — Deletes the plugin configuration
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/plugins
struct PluginConfigDeleteRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigUpdateRequest — Updates the plugin configuration
// PATCH /cloudsave/v1/admin/namespaces/{namespace}/plugins
struct PluginConfigUpdateRequest {
    // Required fields
    models::ModelsPluginRequest body;

    explicit PluginConfigUpdateRequest(models::ModelsPluginRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigResource handles admin-scoped plugin-config operations.
class PluginConfigResource {
public:
    explicit PluginConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PluginConfigResource(PluginConfigResource const&) = delete;
    PluginConfigResource(PluginConfigResource&&) = default;
    auto operator=(PluginConfigResource const&) -> PluginConfigResource& = delete;
    auto operator=(PluginConfigResource&&) -> PluginConfigResource& = default;
    ~PluginConfigResource() = default;

    /// get — Retrieves the plugin configuration
    ///
    /// Returns the gRPC plugin configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:PLUGINS [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/plugins
    [[nodiscard]] auto get(
        PluginConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPluginResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPluginResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/plugins");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPluginResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates the plugin configuration
    ///
    /// Creates a new gRPC plugin configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:PLUGINS [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/plugins
    [[nodiscard]] auto create(
        PluginConfigCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPluginResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPluginResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/plugins");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPluginResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes the plugin configuration
    ///
    /// Removes the gRPC plugin configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:PLUGINS [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/plugins
    [[nodiscard]] auto delete_(
        PluginConfigDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/plugins");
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

    /// update — Updates the plugin configuration
    ///
    /// Updates the gRPC plugin configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:PLUGINS [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /cloudsave/v1/admin/namespaces/{namespace}/plugins
    [[nodiscard]] auto update(
        PluginConfigUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPluginResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPluginResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/plugins");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPluginResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::cloud_save

#endif // !ACCELBYTE_CLOUD_SAVE_PLUGIN_CONFIG_RESOURCE_H_