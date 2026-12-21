// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_INVENTORY_INVENTORIES_RESOURCE_H_
#define ACCELBYTE_INVENTORY_INVENTORIES_RESOURCE_H_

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

// InventoriesListRequest — Lists the current user's inventories
// GET /inventory/v1/public/namespaces/{namespace}/users/me/inventories
struct InventoriesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> inventory_configuration_code;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// InventoriesResource handles public-scoped inventories operations.
class InventoriesResource {
public:
    explicit InventoriesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InventoriesResource(InventoriesResource const&) = delete;
    InventoriesResource(InventoriesResource&&) = default;
    auto operator=(InventoriesResource const&) -> InventoriesResource& = delete;
    auto operator=(InventoriesResource&&) -> InventoriesResource& = default;
    ~InventoriesResource() = default;

    /// list — Lists the current user's inventories
    ///
    /// Lists the current user's inventories in the namespace. The response uses the standard paginated format.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `inventoryConfigurationCode`: Inventory configuration code filter for the returned inventories.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Field and direction used to sort the returned inventories. Defaults to `createdAt`.
    ///
    /// GET /inventory/v1/public/namespaces/{namespace}/users/me/inventories
    [[nodiscard]] auto list(
        InventoriesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListInventoryResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListInventoryResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/users/me/inventories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.inventory_configuration_code.has_value())
                builder = builder.with_query_param("inventoryConfigurationCode", req.inventory_configuration_code.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListInventoryResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// InventoriesListRequest — Lists inventories
// GET /inventory/v1/admin/namespaces/{namespace}/inventories
struct InventoriesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> inventory_configuration_code;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> user_id;
};

// InventoriesCreateRequest — Creates an inventory
// POST /inventory/v1/admin/namespaces/{namespace}/inventories
struct InventoriesCreateRequest {
    // Required fields
    models::ApimodelsCreateInventoryReq body;

    explicit InventoriesCreateRequest(models::ApimodelsCreateInventoryReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoriesGetRequest — Retrieves an inventory
// GET /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}
struct InventoriesGetRequest {
    // Required fields
    std::string inventory_id;

    explicit InventoriesGetRequest(std::string const& inventory_id)
        : inventory_id(inventory_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoriesUpdateRequest — Updates an inventory
// PUT /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}
struct InventoriesUpdateRequest {
    // Required fields
    std::string inventory_id;
    models::ApimodelsUpdateInventoryReq body;

    explicit InventoriesUpdateRequest(std::string const& inventory_id, models::ApimodelsUpdateInventoryReq const& body)
        : inventory_id(inventory_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoriesDeleteRequest — Deletes an inventory
// DELETE /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}
struct InventoriesDeleteRequest {
    // Required fields
    std::string inventory_id;
    models::ApimodelsDeleteInventoryReq body;

    explicit InventoriesDeleteRequest(std::string const& inventory_id, models::ApimodelsDeleteInventoryReq const& body)
        : inventory_id(inventory_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoriesUpdateUserRequest — Updates user inventories by inventory configuration code
// PUT /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventoryConfigurations/{inventoryConfigurationCode}/inventories
struct InventoriesUpdateUserRequest {
    // Required fields
    std::string inventory_configuration_code;
    std::string user_id;
    models::ApimodelsUpdateInventoryReq body;

    explicit InventoriesUpdateUserRequest(std::string const& inventory_configuration_code, std::string const& user_id, models::ApimodelsUpdateInventoryReq const& body)
        : inventory_configuration_code(inventory_configuration_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoriesCheckPurchasableRequest — Checks user inventory capacity for an e-commerce order
// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/purchaseable
struct InventoriesCheckPurchasableRequest {
    // Required fields
    std::string user_id;
    models::ApimodelsPurchaseValidationReq body;

    explicit InventoriesCheckPurchasableRequest(std::string const& user_id, models::ApimodelsPurchaseValidationReq const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InventoriesResource handles admin-scoped inventories operations.
class InventoriesResource {
public:
    explicit InventoriesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InventoriesResource(InventoriesResource const&) = delete;
    InventoriesResource(InventoriesResource&&) = default;
    auto operator=(InventoriesResource const&) -> InventoriesResource& = delete;
    auto operator=(InventoriesResource&&) -> InventoriesResource& = default;
    ~InventoriesResource() = default;

    /// list — Lists inventories
    ///
    /// Lists inventories in the namespace. Results use standard offset-based pagination. You can filter them by inventory configuration, user, and sort order.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `inventoryConfigurationCode`: Inventory configuration code used to filter the returned inventories.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for the results. Valid values are `createdAt`, `createdAt:asc`, `createdAt:desc`, `inventoryConfigurationCode`, `inventoryConfigurationCode:asc`, `inventoryConfigurationCode:desc`, `updatedAt`, `updatedAt:asc`, and `updatedAt:desc`. Defaults to `createdAt`.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /inventory/v1/admin/namespaces/{namespace}/inventories
    [[nodiscard]] auto list(
        InventoriesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListInventoryResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListInventoryResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.inventory_configuration_code.has_value())
                builder = builder.with_query_param("inventoryConfigurationCode", req.inventory_configuration_code.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListInventoryResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an inventory
    ///
    /// Creates an inventory for a user in the namespace. The referenced inventory configuration must already exist and sets the initial slot and upgrade-slot limits for the new inventory. You can update those limits later with the inventory update operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/inventories
    [[nodiscard]] auto create(
        InventoriesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsInventoryResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsInventoryResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventories");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsInventoryResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an inventory
    ///
    /// Retrieves inventory details for the specified inventory in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}
    [[nodiscard]] auto get(
        InventoriesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsInventoryResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsInventoryResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsInventoryResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates an inventory
    ///
    /// Updates the slot capacity for an inventory. Positive `incMaxSlots` values increase the current slot limit, and negative values reduce it. You cannot switch between limited and unlimited slots through this operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}
    [[nodiscard]] auto update(
        InventoriesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsInventoryResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsInventoryResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsInventoryResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an inventory
    ///
    /// Deletes an inventory from the namespace. Remove all items from the inventory before calling this operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY [DELETE]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}
    [[nodiscard]] auto delete_(
        InventoriesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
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

    /// update_user — Updates user inventories by inventory configuration code
    ///
    /// Updates the user's inventories that use the specified inventory configuration code. Positive values increase `maxSlots`, negative values decrease it, and you cannot switch between limited and unlimited slot modes with this update.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `inventoryConfigurationCode`: Inventory configuration code shared by the user's inventories to update.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventoryConfigurations/{inventoryConfigurationCode}/inventories
    [[nodiscard]] auto update_user(
        InventoriesUpdateUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsInventoryResp>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsInventoryResp>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventoryConfigurations/{inventoryConfigurationCode}/inventories");
            builder = builder.with_path_param("inventoryConfigurationCode", req.inventory_configuration_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsInventoryResp>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_purchasable — Checks user inventory capacity for an e-commerce order
    ///
    /// Checks whether the user's inventory has enough capacity for the requested e-commerce item order.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/purchaseable
    [[nodiscard]] auto check_purchasable(
        InventoriesCheckPurchasableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/purchaseable");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

} // namespace accelbyte::inventory

#endif // !ACCELBYTE_INVENTORY_INVENTORIES_RESOURCE_H_