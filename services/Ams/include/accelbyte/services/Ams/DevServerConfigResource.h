// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_DEV_SERVER_CONFIG_RESOURCE_H_
#define ACCELBYTE_AMS_DEV_SERVER_CONFIG_RESOURCE_H_

#include "models/AmsModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::ams {

namespace admin {

// DevServerConfigListRequest — Lists development server configurations with pagination
// GET /ams/v1/admin/namespaces/{namespace}/development/server-configurations
struct DevServerConfigListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> count;
    std::optional<std::string> image_id;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> sort_direction;
};

// DevServerConfigCreateRequest — Creates a new development server configuration
// POST /ams/v1/admin/namespaces/{namespace}/development/server-configurations
struct DevServerConfigCreateRequest {
    // Required fields
    models::ApiDevelopmentServerConfigurationCreateRequest body;

    explicit DevServerConfigCreateRequest(models::ApiDevelopmentServerConfigurationCreateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevServerConfigGetRequest — Retrieves a development server configuration
// GET /ams/v1/admin/namespaces/{namespace}/development/server-configurations/{developmentServerConfigID}
struct DevServerConfigGetRequest {
    // Required fields
    std::string development_server_config_id;

    explicit DevServerConfigGetRequest(std::string const& development_server_config_id)
        : development_server_config_id(development_server_config_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevServerConfigDeleteRequest — Deletes a development server configuration
// DELETE /ams/v1/admin/namespaces/{namespace}/development/server-configurations/{developmentServerConfigID}
struct DevServerConfigDeleteRequest {
    // Required fields
    std::string development_server_config_id;

    explicit DevServerConfigDeleteRequest(std::string const& development_server_config_id)
        : development_server_config_id(development_server_config_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevServerConfigUpdateRequest — Updates a development server configuration
// PATCH /ams/v1/admin/namespaces/{namespace}/development/server-configurations/{developmentServerConfigID}
struct DevServerConfigUpdateRequest {
    // Required fields
    std::string development_server_config_id;
    models::ApiDevelopmentServerConfigurationUpdateRequest body;

    explicit DevServerConfigUpdateRequest(std::string const& development_server_config_id, models::ApiDevelopmentServerConfigurationUpdateRequest const& body)
        : development_server_config_id(development_server_config_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevServerConfigResource handles admin-scoped dev-server-config operations.
class DevServerConfigResource {
public:
    explicit DevServerConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DevServerConfigResource(DevServerConfigResource const&) = delete;
    DevServerConfigResource(DevServerConfigResource&&) = default;
    auto operator=(DevServerConfigResource const&) -> DevServerConfigResource& = delete;
    auto operator=(DevServerConfigResource&&) -> DevServerConfigResource& = default;
    ~DevServerConfigResource() = default;

    /// list — Lists development server configurations with pagination
    ///
    /// Lists development server configurations for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `count`: Defines the largest number of records returned in one page.
    /// - `imageId`: Filter by image ID
    /// - `name`: Filter by config name
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort records by the given field
    /// - `sortDirection`: Sort direction (ascending or descending)
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/development/server-configurations
    [[nodiscard]] auto list(
        DevServerConfigListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiDevelopmentServerConfigurationListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiDevelopmentServerConfigurationListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/development/server-configurations");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.count.has_value())
                builder = builder.with_query_param("count", std::to_string(req.count.value()));
            if (req.image_id.has_value())
                builder = builder.with_query_param("imageId", req.image_id.value());
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.sort_direction.has_value())
                builder = builder.with_query_param("sortDirection", req.sort_direction.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiDevelopmentServerConfigurationListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new development server configuration
    ///
    /// Creates a development server configuration for the namespace. Configuration names can be up to 128 characters and must match `^[.a-zA-Z0-9_-]+$`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ams/v1/admin/namespaces/{namespace}/development/server-configurations
    [[nodiscard]] auto create(
        DevServerConfigCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiDevelopmentServerConfigurationCreateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiDevelopmentServerConfigurationCreateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/development/server-configurations");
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
                return nlohmann::json::parse(resp.body).get<models::ApiDevelopmentServerConfigurationCreateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a development server configuration
    ///
    /// Retrieves the specified development server configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [READ]
    ///
    /// Request fields:
    ///
    /// - `developmentServerConfigID`: The name of the development server configuration
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/development/server-configurations/{developmentServerConfigID}
    [[nodiscard]] auto get(
        DevServerConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiDevelopmentServerConfigurationGetResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiDevelopmentServerConfigurationGetResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/development/server-configurations/{developmentServerConfigID}");
            builder = builder.with_path_param("developmentServerConfigID", req.development_server_config_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApiDevelopmentServerConfigurationGetResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a development server configuration
    ///
    /// Deletes the specified development server configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [DELETE]
    ///
    /// Request fields:
    ///
    /// - `developmentServerConfigID`: The name of the development server configuration
    /// - `namespace`: Game namespace
    ///
    /// DELETE /ams/v1/admin/namespaces/{namespace}/development/server-configurations/{developmentServerConfigID}
    [[nodiscard]] auto delete_(
        DevServerConfigDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/development/server-configurations/{developmentServerConfigID}");
            builder = builder.with_path_param("developmentServerConfigID", req.development_server_config_id);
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

    /// update — Updates a development server configuration
    ///
    /// Updates the specified development server configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `developmentServerConfigID`: The name of the development server configuration
    /// - `namespace`: Game namespace
    ///
    /// PATCH /ams/v1/admin/namespaces/{namespace}/development/server-configurations/{developmentServerConfigID}
    [[nodiscard]] auto update(
        DevServerConfigUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/development/server-configurations/{developmentServerConfigID}");
            builder = builder.with_path_param("developmentServerConfigID", req.development_server_config_id);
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::ams

#endif // !ACCELBYTE_AMS_DEV_SERVER_CONFIG_RESOURCE_H_