// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_INVENTORY_INTEGRATIONS_RESOURCE_H_
#define ACCELBYTE_INVENTORY_INTEGRATIONS_RESOURCE_H_

#include "models/InventoryModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::inventory {

namespace admin {

// IntegrationsListRequest — Lists integration configurations
// GET /inventory/v1/admin/namespaces/{namespace}/integrationConfigurations
struct IntegrationsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// IntegrationsCreateRequest — Creates an integration configuration
// POST /inventory/v1/admin/namespaces/{namespace}/integrationConfigurations
struct IntegrationsCreateRequest {
    // Required fields
    models::ApimodelsCreateIntegrationConfigurationReq body;

    explicit IntegrationsCreateRequest(models::ApimodelsCreateIntegrationConfigurationReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IntegrationsUpdateRequest — Updates an integration configuration
// PUT /inventory/v1/admin/namespaces/{namespace}/integrationConfigurations/{integrationConfigurationId}
struct IntegrationsUpdateRequest {
    // Required fields
    std::string integration_configuration_id;
    models::ApimodelsUpdateIntegrationConfigurationReq body;

    explicit IntegrationsUpdateRequest(std::string const& integration_configuration_id, models::ApimodelsUpdateIntegrationConfigurationReq const& body)
        : integration_configuration_id(integration_configuration_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IntegrationsUpdateStatusRequest — Updates integration configuration status
// PUT /inventory/v1/admin/namespaces/{namespace}/integrationConfigurations/{integrationConfigurationId}/status
struct IntegrationsUpdateStatusRequest {
    // Required fields
    std::string integration_configuration_id;
    models::ApimodelsUpdateStatusIntegrationConfigurationReq body;

    explicit IntegrationsUpdateStatusRequest(std::string const& integration_configuration_id, models::ApimodelsUpdateStatusIntegrationConfigurationReq const& body)
        : integration_configuration_id(integration_configuration_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IntegrationsResource handles admin-scoped integrations operations.
class IntegrationsResource {
public:
    explicit IntegrationsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IntegrationsResource(IntegrationsResource const&) = delete;
    IntegrationsResource(IntegrationsResource&&) = default;
    auto operator=(IntegrationsResource const&) -> IntegrationsResource& = delete;
    auto operator=(IntegrationsResource&&) -> IntegrationsResource& = default;
    ~IntegrationsResource() = default;

    /// list — Lists integration configurations
    ///
    /// Lists integration configurations in the namespace. Results use standard offset-based pagination. You can filter them with `limit`, `offset`, and `sortBy`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:INTEGRATIONCONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for the results. Valid values are `createdAt`, `createdAt:asc`, and `createdAt:desc`. Defaults to `createdAt`.
    ///
    /// GET /inventory/v1/admin/namespaces/{namespace}/integrationConfigurations
    [[nodiscard]] auto list(
        IntegrationsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListIntegrationConfigurationsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListIntegrationConfigurationsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/integrationConfigurations");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListIntegrationConfigurationsResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an integration configuration
    ///
    /// Creates an integration configuration in the namespace. Each namespace can have only one configuration for a given `serviceName`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:INTEGRATIONCONFIGURATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/integrationConfigurations
    [[nodiscard]] auto create(
        IntegrationsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsIntegrationConfigurationResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsIntegrationConfigurationResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/integrationConfigurations");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsIntegrationConfigurationResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates an integration configuration
    ///
    /// Updates an integration configuration in the namespace. Each namespace can have only one configuration for a given `serviceName`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:INTEGRATIONCONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `integrationConfigurationId`: Unique identifier for the integration configuration to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /inventory/v1/admin/namespaces/{namespace}/integrationConfigurations/{integrationConfigurationId}
    [[nodiscard]] auto update(
        IntegrationsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsIntegrationConfigurationResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsIntegrationConfigurationResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/integrationConfigurations/{integrationConfigurationId}");
            builder = builder.with_path_param("integrationConfigurationId", req.integration_configuration_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsIntegrationConfigurationResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_status — Updates integration configuration status
    ///
    /// Updates the status of an integration configuration in the namespace. Each namespace can have only one configuration for a given `serviceName`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:INTEGRATIONCONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `integrationConfigurationId`: Unique identifier for the integration configuration to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /inventory/v1/admin/namespaces/{namespace}/integrationConfigurations/{integrationConfigurationId}/status
    [[nodiscard]] auto update_status(
        IntegrationsUpdateStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsIntegrationConfigurationResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsIntegrationConfigurationResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/integrationConfigurations/{integrationConfigurationId}/status");
            builder = builder.with_path_param("integrationConfigurationId", req.integration_configuration_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsIntegrationConfigurationResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::inventory

#endif // !ACCELBYTE_INVENTORY_INTEGRATIONS_RESOURCE_H_