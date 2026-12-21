// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_INVENTORY_ITEMS_RESOURCE_H_
#define ACCELBYTE_INVENTORY_ITEMS_RESOURCE_H_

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

// ItemsConsumeMyRequest — Updates the current user's inventory by consuming an item
// POST /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/consume
struct ItemsConsumeMyRequest {
    // Required fields
    std::string inventory_id;
    models::ApimodelsConsumeItemReq body;

    explicit ItemsConsumeMyRequest(std::string const& inventory_id, models::ApimodelsConsumeItemReq const& body)
        : inventory_id(inventory_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsListRequest — Lists items in the current user's inventory
// GET /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items
struct ItemsListRequest {
    // Required fields
    std::string inventory_id;

    explicit ItemsListRequest(std::string const& inventory_id)
        : inventory_id(inventory_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> source_item_id;
    std::optional<std::string> tags;
};

// ItemsBulkUpdateMyRequest — Updates items in the current user's inventory
// PUT /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items
struct ItemsBulkUpdateMyRequest {
    // Required fields
    std::string inventory_id;
    std::vector<models::ApimodelsUpdateItemReq> body;

    explicit ItemsBulkUpdateMyRequest(std::string const& inventory_id, std::vector<models::ApimodelsUpdateItemReq> const& body)
        : inventory_id(inventory_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsBulkRemoveMyRequest — Removes items from the current user's inventory
// DELETE /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items
struct ItemsBulkRemoveMyRequest {
    // Required fields
    std::string inventory_id;
    std::vector<models::ApimodelsRemoveInventoryItemReq> body;

    explicit ItemsBulkRemoveMyRequest(std::string const& inventory_id, std::vector<models::ApimodelsRemoveInventoryItemReq> const& body)
        : inventory_id(inventory_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsBulkConsumeMyRequest — Consumes items from the current user's inventory
// POST /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items/consume
struct ItemsBulkConsumeMyRequest {
    // Required fields
    std::string inventory_id;
    std::vector<models::ApimodelsBulkConsumeItemReq> body;

    explicit ItemsBulkConsumeMyRequest(std::string const& inventory_id, std::vector<models::ApimodelsBulkConsumeItemReq> const& body)
        : inventory_id(inventory_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsMoveMyRequest — Moves items between the current user's inventories
// POST /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items/movement
struct ItemsMoveMyRequest {
    // Required fields
    std::string inventory_id;
    models::ApimodelsMoveItemsReq body;

    explicit ItemsMoveMyRequest(std::string const& inventory_id, models::ApimodelsMoveItemsReq const& body)
        : inventory_id(inventory_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsGetRequest — Gets an item from the current user's inventory
// GET /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/slots/{slotId}/sourceItems/{sourceItemId}
struct ItemsGetRequest {
    // Required fields
    std::string inventory_id;
    std::string slot_id;
    std::string source_item_id;

    explicit ItemsGetRequest(std::string const& inventory_id, std::string const& slot_id, std::string const& source_item_id)
        : inventory_id(inventory_id), slot_id(slot_id), source_item_id(source_item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsResource handles public-scoped items operations.
class ItemsResource {
public:
    explicit ItemsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ItemsResource(ItemsResource const&) = delete;
    ItemsResource(ItemsResource&&) = default;
    auto operator=(ItemsResource const&) -> ItemsResource& = delete;
    auto operator=(ItemsResource&&) -> ItemsResource& = default;
    ~ItemsResource() = default;

    /// consume_my — Updates the current user's inventory by consuming an item
    ///
    /// Consumes an item from the current user's inventory. If the item type is `OPTIONBOX`, include the selected item ID in `options`.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY:ITEM [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the item to consume.
    /// - `namespace`: Game namespace
    ///
    /// POST /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/consume
    [[nodiscard]] auto consume_my(
        ItemsConsumeMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/consume");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsItemResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists items in the current user's inventory
    ///
    /// Lists items owned by the current user in the specified inventory. The response uses the standard paginated format.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY:ITEM [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory whose items to list.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Field and direction used to sort the returned inventory items. Defaults to `createdAt`.
    /// - `sourceItemId`: Source item identifier filter for the returned inventory items.
    /// - `tags`: Comma-separated tag filter for the returned inventory items.
    ///
    /// GET /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items
    [[nodiscard]] auto list(
        ItemsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListItemResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListItemResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.source_item_id.has_value())
                builder = builder.with_query_param("sourceItemId", req.source_item_id.value());
            if (req.tags.has_value())
                builder = builder.with_query_param("tags", req.tags.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListItemResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_my — Updates items in the current user's inventory
    ///
    /// Updates one or more items in the current user's inventory in a single request.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY:ITEM [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the items to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items
    [[nodiscard]] auto bulk_update_my(
        ItemsBulkUpdateMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsUpdateItemResp>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsUpdateItemResp>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsUpdateItemResp>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_remove_my — Removes items from the current user's inventory
    ///
    /// Removes one or more items from the current user's inventory in a single request.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY:ITEM [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the items to remove.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items
    [[nodiscard]] auto bulk_remove_my(
        ItemsBulkRemoveMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsUpdateItemResp>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsUpdateItemResp>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsUpdateItemResp>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_consume_my — Consumes items from the current user's inventory
    ///
    /// Consumes one or more items from the current user's inventory in a single request. If an item's type is `OPTIONBOX`, include the selected item ID in that item's `options`. This operation is not atomic: each item is consumed independently, so partial success is expected, and items already consumed are not rolled back if another item in the same request fails. Do not retry the entire batch after a timeout or network error without first confirming item state, since already-consumed items would be consumed again. Request parsing and validation failures return HTTP 400 with a single error body before any item is processed; item-level failures (not found, forbidden, insufficient quantity, etc.) are instead reported per item inside the HTTP 200 response body's `errorDetails` field, so the documented HTTP 404 and 500 responses are not expected in practice for this operation. Each successful entry also includes `item`, the inventory item after consumption, with the same fields the single consume endpoint returns; its `qty` is the quantity left, which is 0 when the item was fully consumed and removed from the inventory. `item` is omitted for failed entries, and also when a retry with the same `transactionId` finds that the item was already fully consumed.
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the items to consume.
    /// - `namespace`: Game namespace
    ///
    /// POST /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items/consume
    [[nodiscard]] auto bulk_consume_my(
        ItemsBulkConsumeMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsBulkConsumeItemResp>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsBulkConsumeItemResp>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items/consume");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsBulkConsumeItemResp>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// move_my — Moves items between the current user's inventories
    ///
    /// Moves items between inventories owned by the same user. For `ECOMMERCE` items, `qty` represents the entitlement `useCount`. For example, moving a quantity of 2 moves 2 units of the entitlement use count.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY:ITEM [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the source inventory that contains the items to move.
    /// - `namespace`: Game namespace
    ///
    /// POST /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items/movement
    [[nodiscard]] auto move_my(
        ItemsMoveMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsMoveItemsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsMoveItemsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/items/movement");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsMoveItemsResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Gets an item from the current user's inventory
    ///
    /// Retrieves details of a specific item in the current user's inventory.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY:ITEM [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the item.
    /// - `namespace`: Game namespace
    /// - `slotId`: Unique identifier for the slot that contains the item.
    /// - `sourceItemId`: Unique identifier for the source item associated with the inventory item.
    ///
    /// GET /inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/slots/{slotId}/sourceItems/{sourceItemId}
    [[nodiscard]] auto get(
        ItemsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/users/me/inventories/{inventoryId}/slots/{slotId}/sourceItems/{sourceItemId}");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("slotId", req.slot_id);
            builder = builder.with_path_param("sourceItemId", req.source_item_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsItemResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ItemsListRequest — Lists inventory items
// GET /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}/items
struct ItemsListRequest {
    // Required fields
    std::string inventory_id;

    explicit ItemsListRequest(std::string const& inventory_id)
        : inventory_id(inventory_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> source_item_id;
    std::optional<std::string> tags;
};

// ItemsGetRequest — Retrieves an inventory item
// GET /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}/slots/{slotId}/sourceItems/{sourceItemId}
struct ItemsGetRequest {
    // Required fields
    std::string inventory_id;
    std::string slot_id;
    std::string source_item_id;

    explicit ItemsGetRequest(std::string const& inventory_id, std::string const& slot_id, std::string const& source_item_id)
        : inventory_id(inventory_id), slot_id(slot_id), source_item_id(source_item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsConsumeUserRequest — Consumes an item from a user's inventory
// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/consume
struct ItemsConsumeUserRequest {
    // Required fields
    std::string inventory_id;
    std::string user_id;
    models::ApimodelsConsumeItemReq body;

    explicit ItemsConsumeUserRequest(std::string const& inventory_id, std::string const& user_id, models::ApimodelsConsumeItemReq const& body)
        : inventory_id(inventory_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> date_range_validation;
};

// ItemsBulkUpdateRequest — Updates inventory items
// PUT /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items
struct ItemsBulkUpdateRequest {
    // Required fields
    std::string inventory_id;
    std::string user_id;
    std::vector<models::ApimodelsAdminUpdateItemReq> body;

    explicit ItemsBulkUpdateRequest(std::string const& inventory_id, std::string const& user_id, std::vector<models::ApimodelsAdminUpdateItemReq> const& body)
        : inventory_id(inventory_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsAddRequest — Saves items to a specific inventory
// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items
struct ItemsAddRequest {
    // Required fields
    std::string inventory_id;
    std::string user_id;
    models::ApimodelsSaveItemToInventoryReq body;

    explicit ItemsAddRequest(std::string const& inventory_id, std::string const& user_id, models::ApimodelsSaveItemToInventoryReq const& body)
        : inventory_id(inventory_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsBulkRemoveRequest — Removes inventory items
// DELETE /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items
struct ItemsBulkRemoveRequest {
    // Required fields
    std::string inventory_id;
    std::string user_id;
    std::vector<models::ApimodelsRemoveInventoryItemReq> body;

    explicit ItemsBulkRemoveRequest(std::string const& inventory_id, std::string const& user_id, std::vector<models::ApimodelsRemoveInventoryItemReq> const& body)
        : inventory_id(inventory_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsBulkAddRequest — Saves items to a specific inventory
// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items/bulk
struct ItemsBulkAddRequest {
    // Required fields
    std::string inventory_id;
    std::string user_id;
    std::vector<models::ApimodelsSaveItemToInventoryReq> body;

    explicit ItemsBulkAddRequest(std::string const& inventory_id, std::string const& user_id, std::vector<models::ApimodelsSaveItemToInventoryReq> const& body)
        : inventory_id(inventory_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsBulkConsumeRequest — Consumes items from a user's inventory
// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items/consume
struct ItemsBulkConsumeRequest {
    // Required fields
    std::string inventory_id;
    std::string user_id;
    std::vector<models::ApimodelsBulkConsumeItemReq> body;

    explicit ItemsBulkConsumeRequest(std::string const& inventory_id, std::string const& user_id, std::vector<models::ApimodelsBulkConsumeItemReq> const& body)
        : inventory_id(inventory_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsAddUserRequest — Saves an item to the user's inventory
// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/items
struct ItemsAddUserRequest {
    // Required fields
    std::string user_id;
    models::ApimodelsSaveItemReq body;

    explicit ItemsAddUserRequest(std::string const& user_id, models::ApimodelsSaveItemReq const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsBulkAddUserRequest — Saves items to the user's inventory
// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/items/bulk
struct ItemsBulkAddUserRequest {
    // Required fields
    std::string user_id;
    std::vector<models::ApimodelsSaveItemReq> body;

    explicit ItemsBulkAddUserRequest(std::string const& user_id, std::vector<models::ApimodelsSaveItemReq> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsSyncEntitlementsRequest — Updates inventory from user entitlements
// PUT /inventory/v1/admin/namespaces/{namespace}/users/{userId}/items/entitlements/sync
struct ItemsSyncEntitlementsRequest {
    // Required fields
    std::string user_id;

    explicit ItemsSyncEntitlementsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsResource handles admin-scoped items operations.
class ItemsResource {
public:
    explicit ItemsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ItemsResource(ItemsResource const&) = delete;
    ItemsResource(ItemsResource&&) = default;
    auto operator=(ItemsResource const&) -> ItemsResource& = delete;
    auto operator=(ItemsResource&&) -> ItemsResource& = default;
    ~ItemsResource() = default;

    /// list — Lists inventory items
    ///
    /// Lists items in the specified inventory. Results use standard offset-based pagination. You can filter them by source item and tags.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory whose items to list.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for the results. Valid values are `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, and `updatedAt:desc`. Defaults to `createdAt`.
    /// - `sourceItemId`: Source item identifier used to filter the returned inventory items.
    /// - `tags`: Tag filter applied when listing inventory items.
    ///
    /// GET /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}/items
    [[nodiscard]] auto list(
        ItemsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListItemResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListItemResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}/items");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.source_item_id.has_value())
                builder = builder.with_query_param("sourceItemId", req.source_item_id.value());
            if (req.tags.has_value())
                builder = builder.with_query_param("tags", req.tags.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListItemResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an inventory item
    ///
    /// Retrieves the inventory item that matches the specified inventory, slot, and source item identifiers.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the item.
    /// - `namespace`: Game namespace
    /// - `slotId`: Unique identifier for the slot that contains the item.
    /// - `sourceItemId`: Unique identifier for the source item associated with the inventory item.
    ///
    /// GET /inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}/slots/{slotId}/sourceItems/{sourceItemId}
    [[nodiscard]] auto get(
        ItemsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/inventories/{inventoryId}/slots/{slotId}/sourceItems/{sourceItemId}");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("slotId", req.slot_id);
            builder = builder.with_path_param("sourceItemId", req.source_item_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsItemResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// consume_user — Consumes an item from a user's inventory
    ///
    /// Consumes an item from the user's inventory. If the item type is `OPTIONBOX`, include the selected item ID in `options`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the item to consume.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `dateRangeValidation`: Whether to check the item's date-range restrictions. Defaults to `false`.
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/consume
    [[nodiscard]] auto consume_user(
        ItemsConsumeUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/consume");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.date_range_validation.has_value())
                builder = builder.with_query_param("dateRangeValidation", req.date_range_validation.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsItemResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update — Updates inventory items
    ///
    /// Updates items in the user's inventory in a single request. The operation creates referenced tags automatically when needed.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the items to update.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items
    [[nodiscard]] auto bulk_update(
        ItemsBulkUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsUpdateItemResp>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsUpdateItemResp>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsUpdateItemResp>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// add — Saves items to a specific inventory
    ///
    /// Saves items to a specific inventory for the user. For `ECOMMERCE` items, store-configured values can override fields such as `slotUsed`, `serverCustomAttributes`, `customAttributes`, and `type`, and the item's configured `useCount` multiplies the stored quantity. For `OTHER` items, you can define the item type directly in the request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [CREATE]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that will receive the saved items.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items
    [[nodiscard]] auto add(
        ItemsAddRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsItemResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_remove — Removes inventory items
    ///
    /// Removes items from the user's inventory in a single request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [DELETE]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the items to remove.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items
    [[nodiscard]] auto bulk_remove(
        ItemsBulkRemoveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsUpdateItemResp>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsUpdateItemResp>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsUpdateItemResp>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_add — Saves items to a specific inventory
    ///
    /// Saves items to a specific inventory for the user in one bulk request. For `ECOMMERCE` items, store-configured values can override fields such as `slotUsed`, `serverCustomAttributes`, `customAttributes`, and `type`, and the item's configured `useCount` multiplies the stored quantity. For `OTHER` items, you can define the item type directly in each request item. A single bulk request can save up to 10 items.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [CREATE]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that will receive the saved items.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items/bulk
    [[nodiscard]] auto bulk_add(
        ItemsBulkAddRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsBulkSaveItemResp>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsBulkSaveItemResp>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items/bulk");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsBulkSaveItemResp>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_consume — Consumes items from a user's inventory
    ///
    /// Consumes one or more items from the user's inventory in a single request. If an item's type is `OPTIONBOX`, include the selected item ID in that item's `options`. This operation is not atomic: each item is consumed independently, so partial success is expected, and items already consumed are not rolled back if another item in the same request fails. Do not retry the entire batch after a timeout or network error without first confirming item state, since already-consumed items would be consumed again. Request parsing and validation failures return HTTP 400 with a single error body before any item is processed; item-level failures (not found, forbidden, insufficient quantity, etc.) are instead reported per item inside the HTTP 200 response body's `errorDetails` field, so the documented HTTP 404 and 500 responses are not expected in practice for this operation. Each successful entry also includes `item`, the inventory item after consumption, with the same fields the single consume endpoint returns; its `qty` is the quantity left, which is 0 when the item was fully consumed and removed from the inventory. `item` is omitted for failed entries, and also when a retry with the same `transactionId` finds that the item was already fully consumed.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `inventoryId`: Unique identifier for the inventory that contains the items to consume.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items/consume
    [[nodiscard]] auto bulk_consume(
        ItemsBulkConsumeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsBulkConsumeItemResp>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsBulkConsumeItemResp>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/inventories/{inventoryId}/items/consume");
            builder = builder.with_path_param("inventoryId", req.inventory_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsBulkConsumeItemResp>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// add_user — Saves an item to the user's inventory
    ///
    /// Saves an item to the user's inventory using the provided `inventoryConfigurationCode`. If the user does not already have an inventory for that configuration, the service creates one. If the item already exists, the quantity increases. When an inventory is full, the service checks the user's other inventories in creation order for an available slot. For `ECOMMERCE` items, store-configured values can override fields such as `slotUsed`, `serverCustomAttributes`, `customAttributes`, and `type`, and the item's configured `useCount` multiplies the stored quantity.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/items
    [[nodiscard]] auto add_user(
        ItemsAddUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsItemResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/items");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsItemResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_add_user — Saves items to the user's inventory
    ///
    /// Saves items to the user's inventory in a bulk request using the provided `inventoryConfigurationCode` values. If the user does not already have an inventory for a configuration, the service creates one. If an item already exists, the quantity increases. When an inventory is full, the service checks the user's other inventories in creation order for an available slot. For `ECOMMERCE` items, store-configured values can override fields such as `slotUsed`, `serverCustomAttributes`, `customAttributes`, and `type`, and the item's configured `useCount` multiplies the stored quantity. A single bulk request can save up to 10 items.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/users/{userId}/items/bulk
    [[nodiscard]] auto bulk_add_user(
        ItemsBulkAddUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsBulkSaveItemResp>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsBulkSaveItemResp>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/items/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsBulkSaveItemResp>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_entitlements — Updates inventory from user entitlements
    ///
    /// Synchronizes entitlements from the e-commerce service into the user's inventory for items that do not already exist there. The operation skips existing inventory items.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INVENTORY:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /inventory/v1/admin/namespaces/{namespace}/users/{userId}/items/entitlements/sync
    [[nodiscard]] auto sync_entitlements(
        ItemsSyncEntitlementsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/users/{userId}/items/entitlements/sync");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

#endif // !ACCELBYTE_INVENTORY_ITEMS_RESOURCE_H_