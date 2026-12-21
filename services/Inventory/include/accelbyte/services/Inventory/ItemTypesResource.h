// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_INVENTORY_ITEM_TYPES_RESOURCE_H_
#define ACCELBYTE_INVENTORY_ITEM_TYPES_RESOURCE_H_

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

// ItemTypesListRequest — Lists item types
// GET /inventory/v1/public/namespaces/{namespace}/itemtypes
struct ItemTypesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// ItemTypesResource handles public-scoped item-types operations.
class ItemTypesResource {
public:
    explicit ItemTypesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ItemTypesResource(ItemTypesResource const&) = delete;
    ItemTypesResource(ItemTypesResource&&) = default;
    auto operator=(ItemTypesResource const&) -> ItemTypesResource& = delete;
    auto operator=(ItemTypesResource&&) -> ItemTypesResource& = default;
    ~ItemTypesResource() = default;

    /// list — Lists item types
    ///
    /// Lists item types in the namespace. The response uses the standard paginated format.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY:ITEMTYPE [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Field and direction used to sort the returned item types. Defaults to `createdAt`.
    ///
    /// GET /inventory/v1/public/namespaces/{namespace}/itemtypes
    [[nodiscard]] auto list(
        ItemTypesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListItemTypesResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListItemTypesResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/itemtypes");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListItemTypesResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ItemTypesListRequest — Lists item types
// GET /inventory/v1/admin/namespaces/{namespace}/itemtypes
struct ItemTypesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// ItemTypesCreateRequest — Creates an item type
// POST /inventory/v1/admin/namespaces/{namespace}/itemtypes
struct ItemTypesCreateRequest {
    // Required fields
    models::ApimodelsCreateItemTypeReq body;

    explicit ItemTypesCreateRequest(models::ApimodelsCreateItemTypeReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemTypesDeleteRequest — Deletes an item type
// DELETE /inventory/v1/admin/namespaces/{namespace}/itemtypes/{itemTypeName}
struct ItemTypesDeleteRequest {
    // Required fields
    std::string item_type_name;

    explicit ItemTypesDeleteRequest(std::string const& item_type_name)
        : item_type_name(item_type_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemTypesResource handles admin-scoped item-types operations.
class ItemTypesResource {
public:
    explicit ItemTypesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ItemTypesResource(ItemTypesResource const&) = delete;
    ItemTypesResource(ItemTypesResource&&) = default;
    auto operator=(ItemTypesResource const&) -> ItemTypesResource& = delete;
    auto operator=(ItemTypesResource&&) -> ItemTypesResource& = default;
    ~ItemTypesResource() = default;

    /// list — Lists item types
    ///
    /// Lists item types in the namespace. Results use standard offset-based pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:ITEMTYPE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for the results. Valid values are `createdAt`, `createdAt:asc`, `createdAt:desc`, `name`, `name:asc`, and `name:desc`. Defaults to `createdAt`.
    ///
    /// GET /inventory/v1/admin/namespaces/{namespace}/itemtypes
    [[nodiscard]] auto list(
        ItemTypesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListItemTypesResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListItemTypesResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/itemtypes");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListItemTypesResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an item type
    ///
    /// Creates a new item type in the namespace. The item type name must be unique within the namespace, and you can call this operation safely even if the item type already exists.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:ITEMTYPE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/itemtypes
    [[nodiscard]] auto create(
        ItemTypesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsCreateItemTypeResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsCreateItemTypeResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/itemtypes");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsCreateItemTypeResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an item type
    ///
    /// Deletes the specified item type from the namespace. If the item type does not exist in the namespace, the operation returns `404 Not Found`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:ITEMTYPE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `itemTypeName`: Name of the item type to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /inventory/v1/admin/namespaces/{namespace}/itemtypes/{itemTypeName}
    [[nodiscard]] auto delete_(
        ItemTypesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/itemtypes/{itemTypeName}");
            builder = builder.with_path_param("itemTypeName", req.item_type_name);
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

#endif // !ACCELBYTE_INVENTORY_ITEM_TYPES_RESOURCE_H_