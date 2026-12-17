// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_INVENTORY_MODELS_H_
#define ACCELBYTE_INVENTORY_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::inventory::models {

/// Request body for updating inventory item fields in bulk.
struct ApimodelsAdminUpdateItemReq {
    /// Custom attributes to store on the updated item.
    std::map<std::string, nlohmann::json> custom_attributes;
    /// Server-managed custom attributes to store on the updated item.
    std::map<std::string, nlohmann::json> server_custom_attributes;
    /// Unique identifier for the slot that contains the item.
    std::string slot_id;
    /// Unique identifier for the source item associated with the inventory item.
    std::string source_item_id;
    /// Tags to assign to the updated inventory item.
    std::vector<std::string> tags;
    /// Inventory item type to apply when updating the item.
    std::optional<std::string> type;
};
struct ApimodelsBulkConsumeItemReq {
    /// Selected item IDs used when consuming an OPTIONBOX item.
    std::optional<std::vector<std::string>> options;
    /// Quantity of the item to consume.
    int32_t qty;
    /// Unique identifier for the slot that contains the item to consume.
    std::string slot_id;
    /// Unique identifier for the source item associated with the inventory item to consume.
    std::string source_item_id;
    /// Optional client-supplied identifier. Retrying this exact item with the same transactionId will not consume it a second time.
    std::optional<std::string> transaction_id;
};
/// Error details for a single item in a bulk save response.
struct ApimodelsBulkSaveItemError {
    /// Application-specific error code returned for the failed bulk save item.
    int32_t error_code;
    /// Human-readable explanation of why the bulk save item failed.
    std::string error_message;
    /// Unique identifier for the slot referenced by the failed bulk save item.
    std::string slot_id;
    /// Unique identifier for the source item referenced by the failed bulk save item.
    std::string source_item_id;
};
/// Request body for consuming an item from an inventory.
struct ApimodelsConsumeItemReq {
    /// Selected item IDs used when consuming an `OPTIONBOX` item.
    std::optional<std::vector<std::string>> options;
    /// Quantity of the item to consume.
    int32_t qty;
    /// Unique identifier for the slot that contains the item to consume.
    std::string slot_id;
    /// Unique identifier for the source item associated with the inventory item to consume.
    std::string source_item_id;
};
/// Request body for creating an inventory integration configuration.
struct ApimodelsCreateIntegrationConfigurationReq {
    /// List of item types that the integration configuration maps to the target inventory.
    std::optional<std::vector<std::string>> map_item_type;
    /// Name of the external service used by this integration configuration.
    std::string service_name;
    /// Inventory configuration code that receives items from this integration.
    std::string target_inventory_code;
};
/// Request body for creating an inventory configuration.
struct ApimodelsCreateInventoryConfigurationReq {
    /// Unique code that identifies the inventory configuration.
    std::string code;
    /// Human-readable description of the inventory configuration.
    std::optional<std::string> description;
    /// Initial slot limit for inventories created from this configuration.
    int32_t initial_max_slots;
    /// Inventory limit per user for this configuration.
    int32_t max_instances_per_user;
    /// Upgrade slot limit for inventories created from this configuration.
    int32_t max_upgrade_slots;
    /// Human-readable name of the inventory configuration.
    std::optional<std::string> name;
};
/// Request body for creating an inventory for a user.
struct ApimodelsCreateInventoryReq {
    /// Inventory configuration code used to create the inventory.
    std::string inventory_configuration_code;
    /// Unique identifier for the user who will own the new inventory.
    std::string user_id;
};
/// Request body for creating an item type.
struct ApimodelsCreateItemTypeReq {
    /// Unique name of the item type to create.
    std::string name;
};
/// Response body returned after creating an item type.
struct ApimodelsCreateItemTypeResp {
    /// Timestamp when this item type was created.
    std::string created_at;
    /// Name of the created item type.
    std::string name;
    /// Namespace that owns the created item type.
    std::string namespace_;
};
/// Request body for creating a tag.
struct ApimodelsCreateTagReq {
    /// Unique name of the tag to create.
    std::string name;
    /// Owner scope of the tag. Valid values are `CLIENT` and `SERVER`.
    std::string owner;
};
/// Response body returned after creating a tag.
struct ApimodelsCreateTagResp {
    /// Timestamp when this tag was created.
    std::string created_at;
    /// Name of the created tag.
    std::string name;
    /// Namespace that owns the created tag.
    std::string namespace_;
    /// Owner scope of the created tag. Valid values are `CLIENT` and `SERVER`.
    std::string owner;
};
/// Request body for deleting an inventory.
struct ApimodelsDeleteInventoryReq {
    /// Reason or audit message recorded for the inventory deletion request.
    std::string message;
};
/// Standard error response returned when an inventory request fails.
struct ApimodelsErrorResponse {
    /// Application-specific numeric error code.
    int32_t error_code;
    /// Human-readable error message describing the failure.
    std::string error_message;
};
/// Response body that describes an inventory integration configuration.
struct ApimodelsIntegrationConfigurationResp {
    /// Timestamp when this integration configuration was created.
    std::string created_at;
    /// Unique identifier for the integration configuration.
    std::string id;
    /// Item types mapped by this integration configuration.
    std::vector<std::string> item_types;
    /// Namespace that owns the integration configuration.
    std::string namespace_;
    /// Name of the external service used by the integration configuration.
    std::string service_name;
    /// Current status of the integration configuration.
    std::string status;
    /// Inventory configuration code that receives items from this integration.
    std::string target_inventory_code;
    /// Timestamp when the integration configuration was last updated.
    std::string updated_at;
};
/// Inventory configuration details included in purchase validation requests.
struct ApimodelsInventoryConfig {
    /// Number of inventory slots used by the item in the referenced inventory configuration.
    std::optional<int32_t> slot_used;
};
/// Request body for updating an inventory configuration.
struct ApimodelsInventoryConfigurationReq {
    /// Unique code that identifies the inventory configuration.
    std::string code;
    /// Human-readable description of the inventory configuration.
    std::optional<std::string> description;
    /// Maximum number of slots available when an inventory of this configuration is first created.
    int32_t initial_max_slots;
    /// Maximum number of inventories of this configuration that a single user can own.
    int32_t max_instances_per_user;
    /// Maximum number of additional slots that inventories of this configuration can gain through upgrades.
    int32_t max_upgrade_slots;
    /// Human-readable name of the inventory configuration.
    std::optional<std::string> name;
};
/// Response body that describes an inventory configuration.
struct ApimodelsInventoryConfigurationResp {
    /// Unique code that identifies the inventory configuration.
    std::string code;
    /// Timestamp when the inventory configuration was created.
    std::string created_at;
    /// Human-readable description of the inventory configuration.
    std::string description;
    /// Unique identifier for the inventory configuration.
    std::string id;
    /// Maximum number of slots available when an inventory of this configuration is first created.
    int32_t initial_max_slots;
    /// Maximum number of inventories of this configuration that a single user can own.
    int32_t max_instances_per_user;
    /// Maximum number of additional slots that inventories of this configuration can gain through upgrades.
    int32_t max_upgrade_slots;
    /// Human-readable name of the inventory configuration.
    std::string name;
    /// Namespace that owns the inventory configuration.
    std::string namespace_;
    /// Current status of the inventory configuration.
    std::string status;
    /// Timestamp when the inventory configuration was last updated.
    std::string updated_at;
};
/// Response body that describes a user's inventory.
struct ApimodelsInventoryResp {
    /// Timestamp when the inventory was created.
    std::string created_at;
    /// Unique identifier for the inventory.
    std::string id;
    /// Inventory configuration code used to create the inventory.
    std::string inventory_configuration_code;
    /// Unique identifier for the inventory configuration associated with the inventory.
    std::string inventory_configuration_id;
    /// Maximum number of slots currently available in the inventory.
    int32_t max_slots;
    /// Maximum number of additional slots that the inventory can gain through upgrades.
    int32_t max_upgrade_slots;
    /// Namespace that owns the inventory.
    std::string namespace_;
    /// Timestamp when the inventory was last updated.
    std::string updated_at;
    /// Number of inventory slots currently occupied.
    int32_t used_count_slots;
    /// Unique identifier for the user who owns the inventory.
    std::string user_id;
};
/// Response body that describes an inventory item.
struct ApimodelsItemResp {
    /// Timestamp when the inventory item was created.
    std::string created_at;
    /// Custom attributes stored on the inventory item.
    std::map<std::string, nlohmann::json> custom_attributes;
    /// Unique identifier of the platform entitlement backing this inventory item. Omitted when the item is not linked to an entitlement.
    std::optional<std::string> entitlement_id;
    /// Unique identifier for the inventory item.
    std::string id;
    /// Unique identifier for the inventory that contains the item.
    std::string inventory_id;
    /// Resolved item metadata associated with the inventory item.
    std::map<std::string, nlohmann::json> item_info;
    /// Namespace that owns the inventory item.
    std::string namespace_;
    /// Whether the inventory item is available on the current platform.
    std::optional<bool> platform_available;
    /// Current quantity stored for the inventory item.
    int32_t qty;
    /// Server-managed custom attributes stored on the inventory item.
    std::map<std::string, nlohmann::json> server_custom_attributes;
    /// Unique identifier for the slot that contains the item.
    std::string slot_id;
    /// Number of slots consumed by the inventory item.
    int32_t slot_used;
    /// Source system that produced the inventory item.
    std::string source;
    /// Unique identifier for the source item associated with the inventory item.
    std::string source_item_id;
    /// Tags assigned to the inventory item.
    std::vector<std::string> tags;
    /// Inventory item type.
    std::string type;
    /// Timestamp when the inventory item was last updated.
    std::string updated_at;
    /// Unique identifier for the user who owns the inventory item.
    std::string user_id;
};
/// Pagination links describing how to navigate between result pages.
struct ApimodelsPaging {
    /// Link or cursor reference for the first page of results.
    std::string first;
    /// Link or cursor reference for the last page of results.
    std::string last;
    /// Link or cursor reference for the next page of results, if available.
    std::string next;
    /// Link or cursor reference for the previous page of results, if available.
    std::string previous;
};
/// Request payload identifying a specific inventory item to remove from an inventory.
struct ApimodelsRemoveInventoryItemReq {
    /// Unique identifier of the slot holding the item to remove.
    std::string slot_id;
    /// Unique identifier of the source item record to remove.
    std::string source_item_id;
};
/// Request payload for saving an item into a user's inventory using an inventory configuration code.
struct ApimodelsSaveItemReq {
    /// Custom item attributes supplied by the caller to store on the saved item.
    std::map<std::string, nlohmann::json> custom_attributes;
    /// Inventory configuration code identifying which inventory type should receive the saved item.
    std::string inventory_configuration_code;
    /// Quantity of the item to save.
    int32_t qty;
    /// Server-managed custom attributes to persist alongside the saved item.
    std::map<std::string, nlohmann::json> server_custom_attributes;
    /// Unique identifier of the slot where the item should be stored.
    std::string slot_id;
    /// Number of inventory slots consumed by the saved item.
    int32_t slot_used;
    /// Origin of the item being saved into inventory.
    std::string source;
    /// Unique identifier of the source item record associated with this save request.
    std::string source_item_id;
    /// Tags to associate with the saved inventory item.
    std::vector<std::string> tags;
    /// Inventory item type to assign to the saved item.
    std::string type;
};
/// Request payload for saving an item into a specific inventory.
struct ApimodelsSaveItemToInventoryReq {
    /// Custom item attributes supplied by the caller to store on the saved item.
    std::map<std::string, nlohmann::json> custom_attributes;
    /// Quantity of the item to save into the target inventory.
    int32_t qty;
    /// Server-managed custom attributes to persist alongside the saved item.
    std::map<std::string, nlohmann::json> server_custom_attributes;
    /// Unique identifier of the slot where the item should be stored.
    std::string slot_id;
    /// Number of inventory slots consumed by the saved item.
    int32_t slot_used;
    /// Origin of the item being saved into inventory.
    std::string source;
    /// Unique identifier of the source item record associated with this save request.
    std::string source_item_id;
    /// Tags to associate with the saved inventory item.
    std::vector<std::string> tags;
    /// Inventory item type to assign to the saved item.
    std::string type;
};
/// Request payload identifying an item and quantity to trade between inventories.
struct ApimodelsTradeItem {
    /// Quantity of the item to include in the trade.
    int32_t qty;
    /// Unique identifier of the inventory slot holding the item being traded.
    std::string slot_id;
    /// Unique identifier of the source item record included in the trade.
    std::string source_item_id;
};
/// Response payload describing an item entry produced by an inventory trade.
struct ApimodelsTradeItemResp {
    /// Unique identifier of the traded inventory item record.
    std::string id;
    /// Quantity of the item represented by this trade response entry.
    int32_t qty;
    /// Unique identifier of the inventory slot associated with the traded item.
    std::string slot_id;
    /// Unique identifier of the source item record associated with the traded item.
    std::string source_item_id;
};
/// Request payload for updating an integration configuration.
struct ApimodelsUpdateIntegrationConfigurationReq {
    /// List of item types that should be mapped to this integration configuration.
    std::optional<std::vector<std::string>> map_item_type;
    /// External service name associated with the integration configuration.
    std::string service_name;
    /// Inventory configuration code that items from this integration should be routed into.
    std::string target_inventory_code;
};
/// Request payload for updating inventory capacity settings.
struct ApimodelsUpdateInventoryReq {
    /// Number of additional item slots to add to the inventory capacity.
    int32_t inc_max_slots;
};
/// Request payload for updating a specific inventory item entry.
struct ApimodelsUpdateItemReq {
    /// Custom item attributes supplied by the caller to update on the inventory item.
    std::map<std::string, nlohmann::json> custom_attributes;
    /// Unique identifier of the slot containing the item to update.
    std::string slot_id;
    /// Unique identifier of the source item record to update.
    std::string source_item_id;
    /// Tags to apply to the updated inventory item.
    std::vector<std::string> tags;
};
/// Request payload for updating the status of an integration configuration.
struct ApimodelsUpdateStatusIntegrationConfigurationReq {
    /// Target status to assign to the integration configuration.
    std::string status;
};
/// Response payload describing the result of an inventory item update attempt.
struct ApimodelsUpdateItemResp {
    std::optional<models::ApimodelsErrorResponse> error_details;
    /// Unique identifier of the slot for the item that was updated.
    std::string slot_id;
    /// Unique identifier of the source item record for the item that was updated.
    std::string source_item_id;
    /// Whether the requested inventory item update completed successfully.
    bool success;
};
/// Individual inventory item to validate during purchase processing.
struct ApimodelsPurchaseValidationItemReq {
    /// Number of units bundled with this purchased item.
    int32_t bundled_qty;
    /// Entitlement category that determines how the purchased item is granted.
    std::string entitlement_type;
    models::ApimodelsInventoryConfig inventory_config;
    /// Unique identifier for the catalog item being validated.
    std::string item_id;
    /// Inventory item type expected for the purchased item.
    std::string item_type;
    /// Store SKU associated with the purchased item entitlement.
    std::string sku;
    /// Whether the granted item can stack with existing inventory entries.
    bool stackable;
    /// Number of uses available when the granted item is consumable.
    std::optional<int32_t> use_count;
};
struct ApimodelsBulkConsumeItemResp {
    std::optional<models::ApimodelsErrorResponse> error_details;
    /// Inventory item after consumption. Present only when success is true.
    std::optional<models::ApimodelsItemResp> item;
    /// Unique identifier of the slot for the item that was updated.
    std::string slot_id;
    /// Unique identifier of the source item record for the item that was updated.
    std::string source_item_id;
    /// Whether the requested inventory item update completed successfully.
    bool success;
};
/// Result entry for a single item in a bulk save response.
struct ApimodelsBulkSaveItemResp {
    std::optional<models::ApimodelsBulkSaveItemError> error_details;
    std::optional<models::ApimodelsItemResp> item;
    /// Whether this bulk save item stores successfully.
    bool success;
};
/// Paginated response containing integration configurations.
struct ApimodelsListIntegrationConfigurationsResp {
    /// List of integration configurations in the current result page.
    std::vector<models::ApimodelsIntegrationConfigurationResp> data;
    models::ApimodelsPaging paging;
};
/// Paginated response containing inventory configurations.
struct ApimodelsListInventoryConfigurationsResp {
    /// List of inventory configurations in the current result page.
    std::vector<models::ApimodelsInventoryConfigurationResp> data;
    models::ApimodelsPaging paging;
};
/// Paginated response containing inventories.
struct ApimodelsListInventoryResp {
    /// List of inventories in the current result page.
    std::vector<models::ApimodelsInventoryResp> data;
    models::ApimodelsPaging paging;
};
/// Paginated response containing inventory items.
struct ApimodelsListItemResp {
    /// List of inventory items in the current result page.
    std::vector<models::ApimodelsItemResp> data;
    models::ApimodelsPaging paging;
};
/// Paginated response containing item types.
struct ApimodelsListItemTypesResp {
    /// List of item types in the current result page.
    std::vector<models::ApimodelsCreateItemTypeResp> data;
    models::ApimodelsPaging paging;
};
/// Paginated response containing tags.
struct ApimodelsListTagsResp {
    /// List of tags in the current result page.
    std::vector<models::ApimodelsCreateTagResp> data;
    models::ApimodelsPaging paging;
};
/// Request body for moving items from one inventory to another.
struct ApimodelsMoveItemsReq {
    /// Items to move from the source inventory to the destination inventory.
    std::vector<models::ApimodelsTradeItem> items;
    /// Unique identifier for the source inventory that currently contains the items.
    std::string src_inventory_id;
};
/// Result of moving items between two inventories.
struct ApimodelsMoveItemsResp {
    /// Timestamp when the item move was processed.
    std::string created_at;
    /// Unique identifier of the destination inventory that received the moved items.
    std::string dst_inventory_id;
    /// List of item records created or updated in the destination inventory as part of the move.
    std::vector<models::ApimodelsTradeItemResp> items;
    /// Namespace that owns the inventories involved in the move.
    std::string namespace_;
    /// Unique identifier for the source inventory.
    std::string src_inventory_id;
};
/// Request payload for validating whether a purchase can be granted into inventory.
struct ApimodelsPurchaseValidationReq {
    /// Entitlement category used to evaluate how the purchase should be granted.
    std::optional<std::string> entitlement_type;
    std::optional<models::ApimodelsInventoryConfig> inventory_config;
    /// Unique identifier of the catalog item being purchased.
    std::string item_id;
    /// Inventory item type expected for the purchased entitlement.
    std::string item_type;
    /// List of individual item grant entries to validate for this purchase.
    std::optional<std::vector<models::ApimodelsPurchaseValidationItemReq>> items;
    /// Quantity requested for the purchase transaction.
    int32_t quantity;
    /// Store SKU associated with the purchase being validated.
    std::string sku;
    /// Whether the purchased item should stack with an existing inventory entry.
    std::optional<bool> stackable;
    /// Number of uses to assign when the purchased item is consumable.
    std::optional<int32_t> use_count;
};

inline void from_json(nlohmann::json const& j, ApimodelsAdminUpdateItemReq& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        j.at("customAttributes").get_to(o.custom_attributes);
    if (j.contains("serverCustomAttributes") && !j.at("serverCustomAttributes").is_null())
        j.at("serverCustomAttributes").get_to(o.server_custom_attributes);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelsAdminUpdateItemReq const& o)
{
    j = nlohmann::json{
        {"customAttributes", o.custom_attributes},
        {"serverCustomAttributes", o.server_custom_attributes},
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id},
        {"tags", o.tags}};
    if (o.type.has_value())
        j["type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsBulkConsumeItemReq& o)
{
    if (j.contains("options") && !j.at("options").is_null())
        o.options = j.at("options").get<std::vector<std::string>>();
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
    if (j.contains("transactionId") && !j.at("transactionId").is_null())
        o.transaction_id = j.at("transactionId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelsBulkConsumeItemReq const& o)
{
    j = nlohmann::json{
        {"qty", o.qty},
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id}};
    if (o.options.has_value())
        j["options"] = o.options.value();
    if (o.transaction_id.has_value())
        j["transactionId"] = o.transaction_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsBulkSaveItemError& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
}
inline void to_json(nlohmann::json& j, ApimodelsBulkSaveItemError const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message},
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsConsumeItemReq& o)
{
    if (j.contains("options") && !j.at("options").is_null())
        o.options = j.at("options").get<std::vector<std::string>>();
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
}
inline void to_json(nlohmann::json& j, ApimodelsConsumeItemReq const& o)
{
    j = nlohmann::json{
        {"qty", o.qty},
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id}};
    if (o.options.has_value())
        j["options"] = o.options.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsCreateIntegrationConfigurationReq& o)
{
    if (j.contains("mapItemType") && !j.at("mapItemType").is_null())
        o.map_item_type = j.at("mapItemType").get<std::vector<std::string>>();
    if (j.contains("serviceName") && !j.at("serviceName").is_null())
        j.at("serviceName").get_to(o.service_name);
    if (j.contains("targetInventoryCode") && !j.at("targetInventoryCode").is_null())
        j.at("targetInventoryCode").get_to(o.target_inventory_code);
}
inline void to_json(nlohmann::json& j, ApimodelsCreateIntegrationConfigurationReq const& o)
{
    j = nlohmann::json{
        {"serviceName", o.service_name},
        {"targetInventoryCode", o.target_inventory_code}};
    if (o.map_item_type.has_value())
        j["mapItemType"] = o.map_item_type.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsCreateInventoryConfigurationReq& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("initialMaxSlots") && !j.at("initialMaxSlots").is_null())
        j.at("initialMaxSlots").get_to(o.initial_max_slots);
    if (j.contains("maxInstancesPerUser") && !j.at("maxInstancesPerUser").is_null())
        j.at("maxInstancesPerUser").get_to(o.max_instances_per_user);
    if (j.contains("maxUpgradeSlots") && !j.at("maxUpgradeSlots").is_null())
        j.at("maxUpgradeSlots").get_to(o.max_upgrade_slots);
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelsCreateInventoryConfigurationReq const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"initialMaxSlots", o.initial_max_slots},
        {"maxInstancesPerUser", o.max_instances_per_user},
        {"maxUpgradeSlots", o.max_upgrade_slots}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsCreateInventoryReq& o)
{
    if (j.contains("inventoryConfigurationCode") && !j.at("inventoryConfigurationCode").is_null())
        j.at("inventoryConfigurationCode").get_to(o.inventory_configuration_code);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ApimodelsCreateInventoryReq const& o)
{
    j = nlohmann::json{
        {"inventoryConfigurationCode", o.inventory_configuration_code},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsCreateItemTypeReq& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApimodelsCreateItemTypeReq const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ApimodelsCreateItemTypeResp& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, ApimodelsCreateItemTypeResp const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"name", o.name},
        {"namespace", o.namespace_}};
}
inline void from_json(nlohmann::json const& j, ApimodelsCreateTagReq& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("owner") && !j.at("owner").is_null())
        j.at("owner").get_to(o.owner);
}
inline void to_json(nlohmann::json& j, ApimodelsCreateTagReq const& o)
{
    j = nlohmann::json{
        {"name", o.name},
        {"owner", o.owner}};
}
inline void from_json(nlohmann::json const& j, ApimodelsCreateTagResp& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("owner") && !j.at("owner").is_null())
        j.at("owner").get_to(o.owner);
}
inline void to_json(nlohmann::json& j, ApimodelsCreateTagResp const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"owner", o.owner}};
}
inline void from_json(nlohmann::json const& j, ApimodelsDeleteInventoryReq& o)
{
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
}
inline void to_json(nlohmann::json& j, ApimodelsDeleteInventoryReq const& o)
{
    j = nlohmann::json{
        {"message", o.message}};
}
inline void from_json(nlohmann::json const& j, ApimodelsErrorResponse& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, ApimodelsErrorResponse const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, ApimodelsIntegrationConfigurationResp& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("itemTypes") && !j.at("itemTypes").is_null())
        j.at("itemTypes").get_to(o.item_types);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("serviceName") && !j.at("serviceName").is_null())
        j.at("serviceName").get_to(o.service_name);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("targetInventoryCode") && !j.at("targetInventoryCode").is_null())
        j.at("targetInventoryCode").get_to(o.target_inventory_code);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelsIntegrationConfigurationResp const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"id", o.id},
        {"itemTypes", o.item_types},
        {"namespace", o.namespace_},
        {"serviceName", o.service_name},
        {"status", o.status},
        {"targetInventoryCode", o.target_inventory_code},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ApimodelsInventoryConfig& o)
{
    if (j.contains("slotUsed") && !j.at("slotUsed").is_null())
        o.slot_used = j.at("slotUsed").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsInventoryConfig const& o)
{
    j = nlohmann::json{};
    if (o.slot_used.has_value())
        j["slotUsed"] = o.slot_used.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsInventoryConfigurationReq& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("initialMaxSlots") && !j.at("initialMaxSlots").is_null())
        j.at("initialMaxSlots").get_to(o.initial_max_slots);
    if (j.contains("maxInstancesPerUser") && !j.at("maxInstancesPerUser").is_null())
        j.at("maxInstancesPerUser").get_to(o.max_instances_per_user);
    if (j.contains("maxUpgradeSlots") && !j.at("maxUpgradeSlots").is_null())
        j.at("maxUpgradeSlots").get_to(o.max_upgrade_slots);
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelsInventoryConfigurationReq const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"initialMaxSlots", o.initial_max_slots},
        {"maxInstancesPerUser", o.max_instances_per_user},
        {"maxUpgradeSlots", o.max_upgrade_slots}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsInventoryConfigurationResp& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("initialMaxSlots") && !j.at("initialMaxSlots").is_null())
        j.at("initialMaxSlots").get_to(o.initial_max_slots);
    if (j.contains("maxInstancesPerUser") && !j.at("maxInstancesPerUser").is_null())
        j.at("maxInstancesPerUser").get_to(o.max_instances_per_user);
    if (j.contains("maxUpgradeSlots") && !j.at("maxUpgradeSlots").is_null())
        j.at("maxUpgradeSlots").get_to(o.max_upgrade_slots);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelsInventoryConfigurationResp const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"createdAt", o.created_at},
        {"description", o.description},
        {"id", o.id},
        {"initialMaxSlots", o.initial_max_slots},
        {"maxInstancesPerUser", o.max_instances_per_user},
        {"maxUpgradeSlots", o.max_upgrade_slots},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"status", o.status},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ApimodelsInventoryResp& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("inventoryConfigurationCode") && !j.at("inventoryConfigurationCode").is_null())
        j.at("inventoryConfigurationCode").get_to(o.inventory_configuration_code);
    if (j.contains("inventoryConfigurationId") && !j.at("inventoryConfigurationId").is_null())
        j.at("inventoryConfigurationId").get_to(o.inventory_configuration_id);
    if (j.contains("maxSlots") && !j.at("maxSlots").is_null())
        j.at("maxSlots").get_to(o.max_slots);
    if (j.contains("maxUpgradeSlots") && !j.at("maxUpgradeSlots").is_null())
        j.at("maxUpgradeSlots").get_to(o.max_upgrade_slots);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("usedCountSlots") && !j.at("usedCountSlots").is_null())
        j.at("usedCountSlots").get_to(o.used_count_slots);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ApimodelsInventoryResp const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"id", o.id},
        {"inventoryConfigurationCode", o.inventory_configuration_code},
        {"inventoryConfigurationId", o.inventory_configuration_id},
        {"maxSlots", o.max_slots},
        {"maxUpgradeSlots", o.max_upgrade_slots},
        {"namespace", o.namespace_},
        {"updatedAt", o.updated_at},
        {"usedCountSlots", o.used_count_slots},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsItemResp& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        j.at("customAttributes").get_to(o.custom_attributes);
    if (j.contains("entitlementId") && !j.at("entitlementId").is_null())
        o.entitlement_id = j.at("entitlementId").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("inventoryId") && !j.at("inventoryId").is_null())
        j.at("inventoryId").get_to(o.inventory_id);
    if (j.contains("itemInfo") && !j.at("itemInfo").is_null())
        j.at("itemInfo").get_to(o.item_info);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platformAvailable") && !j.at("platformAvailable").is_null())
        o.platform_available = j.at("platformAvailable").get<bool>();
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("serverCustomAttributes") && !j.at("serverCustomAttributes").is_null())
        j.at("serverCustomAttributes").get_to(o.server_custom_attributes);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("slotUsed") && !j.at("slotUsed").is_null())
        j.at("slotUsed").get_to(o.slot_used);
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ApimodelsItemResp const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"customAttributes", o.custom_attributes},
        {"id", o.id},
        {"inventoryId", o.inventory_id},
        {"itemInfo", o.item_info},
        {"namespace", o.namespace_},
        {"qty", o.qty},
        {"serverCustomAttributes", o.server_custom_attributes},
        {"slotId", o.slot_id},
        {"slotUsed", o.slot_used},
        {"source", o.source},
        {"sourceItemId", o.source_item_id},
        {"tags", o.tags},
        {"type", o.type},
        {"updatedAt", o.updated_at},
        {"userId", o.user_id}};
    if (o.entitlement_id.has_value())
        j["entitlementId"] = o.entitlement_id.value();
    if (o.platform_available.has_value())
        j["platformAvailable"] = o.platform_available.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsPaging& o)
{
    if (j.contains("first") && !j.at("first").is_null())
        j.at("first").get_to(o.first);
    if (j.contains("last") && !j.at("last").is_null())
        j.at("last").get_to(o.last);
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
}
inline void to_json(nlohmann::json& j, ApimodelsPaging const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ApimodelsRemoveInventoryItemReq& o)
{
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
}
inline void to_json(nlohmann::json& j, ApimodelsRemoveInventoryItemReq const& o)
{
    j = nlohmann::json{
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsSaveItemReq& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        j.at("customAttributes").get_to(o.custom_attributes);
    if (j.contains("inventoryConfigurationCode") && !j.at("inventoryConfigurationCode").is_null())
        j.at("inventoryConfigurationCode").get_to(o.inventory_configuration_code);
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("serverCustomAttributes") && !j.at("serverCustomAttributes").is_null())
        j.at("serverCustomAttributes").get_to(o.server_custom_attributes);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("slotUsed") && !j.at("slotUsed").is_null())
        j.at("slotUsed").get_to(o.slot_used);
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApimodelsSaveItemReq const& o)
{
    j = nlohmann::json{
        {"customAttributes", o.custom_attributes},
        {"inventoryConfigurationCode", o.inventory_configuration_code},
        {"qty", o.qty},
        {"serverCustomAttributes", o.server_custom_attributes},
        {"slotId", o.slot_id},
        {"slotUsed", o.slot_used},
        {"source", o.source},
        {"sourceItemId", o.source_item_id},
        {"tags", o.tags},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ApimodelsSaveItemToInventoryReq& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        j.at("customAttributes").get_to(o.custom_attributes);
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("serverCustomAttributes") && !j.at("serverCustomAttributes").is_null())
        j.at("serverCustomAttributes").get_to(o.server_custom_attributes);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("slotUsed") && !j.at("slotUsed").is_null())
        j.at("slotUsed").get_to(o.slot_used);
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApimodelsSaveItemToInventoryReq const& o)
{
    j = nlohmann::json{
        {"customAttributes", o.custom_attributes},
        {"qty", o.qty},
        {"serverCustomAttributes", o.server_custom_attributes},
        {"slotId", o.slot_id},
        {"slotUsed", o.slot_used},
        {"source", o.source},
        {"sourceItemId", o.source_item_id},
        {"tags", o.tags},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ApimodelsTradeItem& o)
{
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
}
inline void to_json(nlohmann::json& j, ApimodelsTradeItem const& o)
{
    j = nlohmann::json{
        {"qty", o.qty},
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsTradeItemResp& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
}
inline void to_json(nlohmann::json& j, ApimodelsTradeItemResp const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"qty", o.qty},
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateIntegrationConfigurationReq& o)
{
    if (j.contains("mapItemType") && !j.at("mapItemType").is_null())
        o.map_item_type = j.at("mapItemType").get<std::vector<std::string>>();
    if (j.contains("serviceName") && !j.at("serviceName").is_null())
        j.at("serviceName").get_to(o.service_name);
    if (j.contains("targetInventoryCode") && !j.at("targetInventoryCode").is_null())
        j.at("targetInventoryCode").get_to(o.target_inventory_code);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateIntegrationConfigurationReq const& o)
{
    j = nlohmann::json{
        {"serviceName", o.service_name},
        {"targetInventoryCode", o.target_inventory_code}};
    if (o.map_item_type.has_value())
        j["mapItemType"] = o.map_item_type.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateInventoryReq& o)
{
    if (j.contains("incMaxSlots") && !j.at("incMaxSlots").is_null())
        j.at("incMaxSlots").get_to(o.inc_max_slots);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateInventoryReq const& o)
{
    j = nlohmann::json{
        {"incMaxSlots", o.inc_max_slots}};
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateItemReq& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        j.at("customAttributes").get_to(o.custom_attributes);
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateItemReq const& o)
{
    j = nlohmann::json{
        {"customAttributes", o.custom_attributes},
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id},
        {"tags", o.tags}};
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateStatusIntegrationConfigurationReq& o)
{
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateStatusIntegrationConfigurationReq const& o)
{
    j = nlohmann::json{
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateItemResp& o)
{
    if (j.contains("errorDetails") && !j.at("errorDetails").is_null())
        o.error_details = j.at("errorDetails").get<models::ApimodelsErrorResponse>();
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
    if (j.contains("success") && !j.at("success").is_null())
        j.at("success").get_to(o.success);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateItemResp const& o)
{
    j = nlohmann::json{
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id},
        {"success", o.success}};
    if (o.error_details.has_value())
        j["errorDetails"] = o.error_details.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsPurchaseValidationItemReq& o)
{
    if (j.contains("bundledQty") && !j.at("bundledQty").is_null())
        j.at("bundledQty").get_to(o.bundled_qty);
    if (j.contains("entitlementType") && !j.at("entitlementType").is_null())
        j.at("entitlementType").get_to(o.entitlement_type);
    if (j.contains("inventoryConfig") && !j.at("inventoryConfig").is_null())
        j.at("inventoryConfig").get_to(o.inventory_config);
    if (j.contains("itemId") && !j.at("itemId").is_null())
        j.at("itemId").get_to(o.item_id);
    if (j.contains("itemType") && !j.at("itemType").is_null())
        j.at("itemType").get_to(o.item_type);
    if (j.contains("sku") && !j.at("sku").is_null())
        j.at("sku").get_to(o.sku);
    if (j.contains("stackable") && !j.at("stackable").is_null())
        j.at("stackable").get_to(o.stackable);
    if (j.contains("useCount") && !j.at("useCount").is_null())
        o.use_count = j.at("useCount").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsPurchaseValidationItemReq const& o)
{
    j = nlohmann::json{
        {"bundledQty", o.bundled_qty},
        {"entitlementType", o.entitlement_type},
        {"inventoryConfig", o.inventory_config},
        {"itemId", o.item_id},
        {"itemType", o.item_type},
        {"sku", o.sku},
        {"stackable", o.stackable}};
    if (o.use_count.has_value())
        j["useCount"] = o.use_count.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsBulkConsumeItemResp& o)
{
    if (j.contains("errorDetails") && !j.at("errorDetails").is_null())
        o.error_details = j.at("errorDetails").get<models::ApimodelsErrorResponse>();
    if (j.contains("item") && !j.at("item").is_null())
        o.item = j.at("item").get<models::ApimodelsItemResp>();
    if (j.contains("slotId") && !j.at("slotId").is_null())
        j.at("slotId").get_to(o.slot_id);
    if (j.contains("sourceItemId") && !j.at("sourceItemId").is_null())
        j.at("sourceItemId").get_to(o.source_item_id);
    if (j.contains("success") && !j.at("success").is_null())
        j.at("success").get_to(o.success);
}
inline void to_json(nlohmann::json& j, ApimodelsBulkConsumeItemResp const& o)
{
    j = nlohmann::json{
        {"slotId", o.slot_id},
        {"sourceItemId", o.source_item_id},
        {"success", o.success}};
    if (o.error_details.has_value())
        j["errorDetails"] = o.error_details.value();
    if (o.item.has_value())
        j["item"] = o.item.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsBulkSaveItemResp& o)
{
    if (j.contains("errorDetails") && !j.at("errorDetails").is_null())
        o.error_details = j.at("errorDetails").get<models::ApimodelsBulkSaveItemError>();
    if (j.contains("item") && !j.at("item").is_null())
        o.item = j.at("item").get<models::ApimodelsItemResp>();
    if (j.contains("success") && !j.at("success").is_null())
        j.at("success").get_to(o.success);
}
inline void to_json(nlohmann::json& j, ApimodelsBulkSaveItemResp const& o)
{
    j = nlohmann::json{
        {"success", o.success}};
    if (o.error_details.has_value())
        j["errorDetails"] = o.error_details.value();
    if (o.item.has_value())
        j["item"] = o.item.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsListIntegrationConfigurationsResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsListIntegrationConfigurationsResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsListInventoryConfigurationsResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsListInventoryConfigurationsResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsListInventoryResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsListInventoryResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsListItemResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsListItemResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsListItemTypesResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsListItemTypesResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsListTagsResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsListTagsResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsMoveItemsReq& o)
{
    if (j.contains("items") && !j.at("items").is_null())
        j.at("items").get_to(o.items);
    if (j.contains("srcInventoryId") && !j.at("srcInventoryId").is_null())
        j.at("srcInventoryId").get_to(o.src_inventory_id);
}
inline void to_json(nlohmann::json& j, ApimodelsMoveItemsReq const& o)
{
    j = nlohmann::json{
        {"items", o.items},
        {"srcInventoryId", o.src_inventory_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsMoveItemsResp& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("dstInventoryId") && !j.at("dstInventoryId").is_null())
        j.at("dstInventoryId").get_to(o.dst_inventory_id);
    if (j.contains("items") && !j.at("items").is_null())
        j.at("items").get_to(o.items);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("srcInventoryId") && !j.at("srcInventoryId").is_null())
        j.at("srcInventoryId").get_to(o.src_inventory_id);
}
inline void to_json(nlohmann::json& j, ApimodelsMoveItemsResp const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"dstInventoryId", o.dst_inventory_id},
        {"items", o.items},
        {"namespace", o.namespace_},
        {"srcInventoryId", o.src_inventory_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPurchaseValidationReq& o)
{
    if (j.contains("entitlementType") && !j.at("entitlementType").is_null())
        o.entitlement_type = j.at("entitlementType").get<std::string>();
    if (j.contains("inventoryConfig") && !j.at("inventoryConfig").is_null())
        o.inventory_config = j.at("inventoryConfig").get<models::ApimodelsInventoryConfig>();
    if (j.contains("itemId") && !j.at("itemId").is_null())
        j.at("itemId").get_to(o.item_id);
    if (j.contains("itemType") && !j.at("itemType").is_null())
        j.at("itemType").get_to(o.item_type);
    if (j.contains("items") && !j.at("items").is_null())
        o.items = j.at("items").get<std::vector<models::ApimodelsPurchaseValidationItemReq>>();
    if (j.contains("quantity") && !j.at("quantity").is_null())
        j.at("quantity").get_to(o.quantity);
    if (j.contains("sku") && !j.at("sku").is_null())
        j.at("sku").get_to(o.sku);
    if (j.contains("stackable") && !j.at("stackable").is_null())
        o.stackable = j.at("stackable").get<bool>();
    if (j.contains("useCount") && !j.at("useCount").is_null())
        o.use_count = j.at("useCount").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsPurchaseValidationReq const& o)
{
    j = nlohmann::json{
        {"itemId", o.item_id},
        {"itemType", o.item_type},
        {"quantity", o.quantity},
        {"sku", o.sku}};
    if (o.entitlement_type.has_value())
        j["entitlementType"] = o.entitlement_type.value();
    if (o.inventory_config.has_value())
        j["inventoryConfig"] = o.inventory_config.value();
    if (o.items.has_value())
        j["items"] = o.items.value();
    if (o.stackable.has_value())
        j["stackable"] = o.stackable.value();
    if (o.use_count.has_value())
        j["useCount"] = o.use_count.value();
}

} // namespace accelbyte::inventory::models

#endif // !ACCELBYTE_INVENTORY_MODELS_H_