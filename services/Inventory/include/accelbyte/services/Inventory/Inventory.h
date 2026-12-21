// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_INVENTORY_H_
#define ACCELBYTE_INVENTORY_H_

#include "IntegrationsResource.h"
#include "InventoriesResource.h"
#include "ItemsResource.h"
#include "InventoryDefinitionsResource.h"
#include "ItemTypesResource.h"
#include "TagsResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::inventory {

// ---------------------------------------------------------------------------
// InventoryAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class InventoryAdminAccessor {
public:
    explicit InventoryAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InventoryAdminAccessor(InventoryAdminAccessor const&) = delete;
    InventoryAdminAccessor(InventoryAdminAccessor&&) = default;
    auto operator=(InventoryAdminAccessor const&) -> InventoryAdminAccessor& = delete;
    auto operator=(InventoryAdminAccessor&&) -> InventoryAdminAccessor& = default;
    ~InventoryAdminAccessor() = default;

    [[nodiscard]] auto integrations() -> admin::IntegrationsResource { return admin::IntegrationsResource(sdk_); }
    [[nodiscard]] auto inventories() -> admin::InventoriesResource { return admin::InventoriesResource(sdk_); }
    [[nodiscard]] auto items() -> admin::ItemsResource { return admin::ItemsResource(sdk_); }
    [[nodiscard]] auto inventory_definitions() -> admin::InventoryDefinitionsResource { return admin::InventoryDefinitionsResource(sdk_); }
    [[nodiscard]] auto item_types() -> admin::ItemTypesResource { return admin::ItemTypesResource(sdk_); }
    [[nodiscard]] auto tags() -> admin::TagsResource { return admin::TagsResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// InventoryAccessor — top-level entry point for Inventory service.
// Usage:
//   sdk->inventory().[resource]().[method](req, on_success, on_error)         // public
//   sdk->inventory().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class InventoryAccessor {
public:
    explicit InventoryAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InventoryAccessor(InventoryAccessor const&) = delete;
    InventoryAccessor(InventoryAccessor&&) = default;
    auto operator=(InventoryAccessor const&) -> InventoryAccessor& = delete;
    auto operator=(InventoryAccessor&&) -> InventoryAccessor& = default;
    ~InventoryAccessor() = default;

    [[nodiscard]] auto inventories() -> InventoriesResource { return InventoriesResource(sdk_); }
    [[nodiscard]] auto items() -> ItemsResource { return ItemsResource(sdk_); }
    [[nodiscard]] auto inventory_definitions() -> InventoryDefinitionsResource { return InventoryDefinitionsResource(sdk_); }
    [[nodiscard]] auto item_types() -> ItemTypesResource { return ItemTypesResource(sdk_); }
    [[nodiscard]] auto tags() -> TagsResource { return TagsResource(sdk_); }

    [[nodiscard]] auto admin() -> InventoryAdminAccessor { return InventoryAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Inventory / InventoryAdmin instead of the verbose Accessor names.
using Inventory = InventoryAccessor;
using InventoryAdmin = InventoryAdminAccessor;

} // namespace accelbyte::inventory

#endif // !ACCELBYTE_INVENTORY_H_