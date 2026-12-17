// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_INVENTORY_INVENTORY_DEFINITIONS_RESOURCE_H_
#define ACCELBYTE_INVENTORY_INVENTORY_DEFINITIONS_RESOURCE_H_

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

// InventoryDefinitionsListRequest — Lists inventory configurations
// GET /inventory/v1/public/namespaces/{namespace}/inventoryConfigurations
struct InventoryDefinitionsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// InventoryDefinitionsResource handles public-scoped inventory-definitions operations.
class InventoryDefinitionsResource {
public:
    explicit InventoryDefinitionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InventoryDefinitionsResource(InventoryDefinitionsResource const&) = delete;
    InventoryDefinitionsResource(InventoryDefinitionsResource&&) = default;
    auto operator=(InventoryDefinitionsResource const&) -> InventoryDefinitionsResource& = delete;
    auto operator=(InventoryDefinitionsResource&&) -> InventoryDefinitionsResource& = default;
    ~InventoryDefinitionsResource() = default;

    /// list — Lists inventory configurations
    ///
    /// Lists inventory configurations in the namespace. The response uses the standard paginated format.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY:CONFIGURATION [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `code`: Will partially match inventoryConfigurationCode
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Field and direction used to sort the returned inventory configurations. Defaults to `createdAt`.
    ///
    /// GET /inventory/v1/public/namespaces/{namespace}/inventoryConfigurations
    [[nodiscard]] auto list(
        InventoryDefinitionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListInventoryConfigurationsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListInventoryConfigurationsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/inventoryConfigurations");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.code.has_value())
                builder = builder.with_query_param("code", req.code.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListInventoryConfigurationsResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// InventoryDefinitionsListRequest — Lists inventory configurations
// GET /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations
struct InventoryDefinitionsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// InventoryDefinitionsCreateRequest — Creates an inventory configuration
// POST /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations
struct InventoryDefinitionsCreateRequest {
    // Required fields
    models::ApimodelsCreateInventoryConfigurationReq body;

    explicit InventoryDefinitionsCreateRequest(models::ApimodelsCreateInventoryConfigurationReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoryDefinitionsGetRequest — Retrieves an inventory configuration
// GET /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations/{inventoryConfigurationId}
struct InventoryDefinitionsGetRequest {
    // Required fields
    std::string inventory_configuration_id;

    explicit InventoryDefinitionsGetRequest(std::string const& inventory_configuration_id)
        : inventory_configuration_id(inventory_configuration_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoryDefinitionsUpdateRequest — Updates an inventory configuration
// PUT /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations/{inventoryConfigurationId}
struct InventoryDefinitionsUpdateRequest {
    // Required fields
    std::string inventory_configuration_id;
    models::ApimodelsInventoryConfigurationReq body;

    explicit InventoryDefinitionsUpdateRequest(std::string const& inventory_configuration_id, models::ApimodelsInventoryConfigurationReq const& body)
        : inventory_configuration_id(inventory_configuration_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoryDefinitionsDeleteRequest — Deletes an inventory configuration
// DELETE /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations/{inventoryConfigurationId}
struct InventoryDefinitionsDeleteRequest {
    // Required fields
    std::string inventory_configuration_id;

    explicit InventoryDefinitionsDeleteRequest(std::string const& inventory_configuration_id)
        : inventory_configuration_id(inventory_configuration_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoryDefinitionsResource handles admin-scoped inventory-definitions operations.
class InventoryDefinitionsResource {
public:
    explicit InventoryDefinitionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InventoryDefinitionsResource(InventoryDefinitionsResource const&) = delete;
    InventoryDefinitionsResource(InventoryDefinitionsResource&&) = default;
    auto operator=(InventoryDefinitionsResource const&) -> InventoryDefinitionsResource& = delete;
    auto operator=(InventoryDefinitionsResource&&) -> InventoryDefinitionsResource& = default;
    ~InventoryDefinitionsResource() = default;

    /// list — Lists inventory configurations
    ///
    /// Lists inventory configurations in the namespace. Results use standard offset-based pagination. You can filter them by configuration code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `code`: Configuration code filter. Matches inventory configurations whose code contains the provided value.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for the results. Valid values are `code`, `code:asc`, `code:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, and `updatedAt:desc`. Defaults to `createdAt`.
    ///
    /// GET /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations
    [[nodiscard]] auto list(
        InventoryDefinitionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListInventoryConfigurationsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListInventoryConfigurationsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.code.has_value())
                builder = builder.with_query_param("code", req.code.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListInventoryConfigurationsResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an inventory configuration
    ///
    /// Creates an inventory configuration in the namespace. Each namespace can have only one configuration with a given code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:CONFIGURATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations
    [[nodiscard]] auto create(
        InventoryDefinitionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsInventoryConfigurationResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsInventoryConfigurationResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsInventoryConfigurationResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an inventory configuration
    ///
    /// Retrieves the specified inventory configuration in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `inventoryConfigurationId`: Unique identifier for the inventory configuration to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations/{inventoryConfigurationId}
    [[nodiscard]] auto get(
        InventoryDefinitionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsInventoryConfigurationResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsInventoryConfigurationResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations/{inventoryConfigurationId}");
            builder = builder.with_path_param("inventoryConfigurationId", req.inventory_configuration_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsInventoryConfigurationResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates an inventory configuration
    ///
    /// Updates an inventory configuration in the namespace. Each namespace can have only one configuration with a given code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `inventoryConfigurationId`: Unique identifier for the inventory configuration to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations/{inventoryConfigurationId}
    [[nodiscard]] auto update(
        InventoryDefinitionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsInventoryConfigurationResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsInventoryConfigurationResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations/{inventoryConfigurationId}");
            builder = builder.with_path_param("inventoryConfigurationId", req.inventory_configuration_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsInventoryConfigurationResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an inventory configuration
    ///
    /// Deletes an inventory configuration from the namespace. You cannot delete a configuration while any inventory still references it, such as when its status is `TIED`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:CONFIGURATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `inventoryConfigurationId`: Unique identifier for the inventory configuration to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations/{inventoryConfigurationId}
    [[nodiscard]] auto delete_(
        InventoryDefinitionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventoryConfigurations/{inventoryConfigurationId}");
            builder = builder.with_path_param("inventoryConfigurationId", req.inventory_configuration_id);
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

} // namespace accelbyte::inventory

#endif // !ACCELBYTE_INVENTORY_INVENTORY_DEFINITIONS_RESOURCE_H_