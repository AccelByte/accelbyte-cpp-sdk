// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_ITEMS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_ITEMS_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

// ItemsGetByAppIdRequest — Retrieves an item by its app ID
// GET /platform/public/namespaces/{namespace}/items/byAppId
struct ItemsGetByAppIdRequest {
    // Required fields
    std::string app_id;

    explicit ItemsGetByAppIdRequest(std::string const& app_id)
        : app_id(app_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsListRequest — Queries store items by criteria
// GET /platform/public/namespaces/{namespace}/items/byCriteria
struct ItemsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_type;
    std::optional<bool> auto_calc_estimated_price;
    std::optional<std::string> base_app_id;
    std::optional<std::string> category_path;
    std::optional<std::string> features;
    std::optional<bool> include_sub_category_item;
    std::optional<std::string> item_type;
    std::optional<std::string> language;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> region;
    std::optional<std::vector<std::string>> sort_by;
    std::optional<std::string> store_id;
    std::optional<std::string> tags;
};

// ItemsGetBySkuRequest — Retrieves an item by its SKU
// GET /platform/public/namespaces/{namespace}/items/bySku
struct ItemsGetBySkuRequest {
    // Required fields
    std::string sku;

    explicit ItemsGetBySkuRequest(std::string const& sku)
        : sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> auto_calc_estimated_price;
    std::optional<std::string> language;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsGetEstimatedPriceRequest — Retrieves estimated prices for items
// GET /platform/public/namespaces/{namespace}/items/estimatedPrice
struct ItemsGetEstimatedPriceRequest {
    // Required fields
    std::string item_ids;

    explicit ItemsGetEstimatedPriceRequest(std::string const& item_ids)
        : item_ids(item_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsListLocaleRequest — Retrieves locale-specific item details in bulk
// GET /platform/public/namespaces/{namespace}/items/locale/byIds
struct ItemsListLocaleRequest {
    // Required fields
    std::string item_ids;

    explicit ItemsListLocaleRequest(std::string const& item_ids)
        : item_ids(item_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> auto_calc_estimated_price;
    std::optional<std::string> language;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsValidatePurchaseConditionRequest — Validates whether a user meets the purchase conditions for items
// POST /platform/public/namespaces/{namespace}/items/purchase/conditions/validate
struct ItemsValidatePurchaseConditionRequest {
    // Required fields
    models::ItemPurchaseConditionValidateRequest body;

    explicit ItemsValidatePurchaseConditionRequest(models::ItemPurchaseConditionValidateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsSearchRequest — Searches store items by keyword
// GET /platform/public/namespaces/{namespace}/items/search
struct ItemsSearchRequest {
    // Required fields
    std::string keyword;
    std::string language;

    explicit ItemsSearchRequest(std::string const& keyword, std::string const& language)
        : keyword(keyword), language(language) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> auto_calc_estimated_price;
    std::optional<std::string> item_type;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsGetAppRequest — Retrieves an app item with locale-specific details
// GET /platform/public/namespaces/{namespace}/items/{itemId}/app/locale
struct ItemsGetAppRequest {
    // Required fields
    std::string item_id;

    explicit ItemsGetAppRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsGetDynamicDataRequest — Retrieves dynamic data for an item
// GET /platform/public/namespaces/{namespace}/items/{itemId}/dynamic
struct ItemsGetDynamicDataRequest {
    // Required fields
    std::string item_id;

    explicit ItemsGetDynamicDataRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsGetRequest — Retrieves an item with locale-specific details
// GET /platform/public/namespaces/{namespace}/items/{itemId}/locale
struct ItemsGetRequest {
    // Required fields
    std::string item_id;

    explicit ItemsGetRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> auto_calc_estimated_price;
    std::optional<std::string> language;
    std::optional<bool> populate_bundle;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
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

    /// get_by_app_id — Retrieves an item by its app ID
    ///
    /// Retrieves an item by its application ID. Users with PREVIEW or SANDBOX permissions can view draft store items.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `language`: Language code for localizing item text.
    /// - `region`: Region code for applying regional pricing.
    /// - `storeId`: Store to query. Defaults to the published store.
    /// - `appId`: Application ID to look up.
    ///
    /// GET /platform/public/namespaces/{namespace}/items/byAppId
    [[nodiscard]] auto get_by_app_id(
        ItemsGetByAppIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/byAppId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("appId", req.app_id);
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Queries store items by criteria
    ///
    /// Queries items within a store by criteria. Falls back to the default region item if the requested region has no match. Users with PREVIEW or SANDBOX permissions can view draft store items. Returns paginated results using offset and limit.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `appType`: Filters items by application type (e.g., GAME, DLC, SOFTWARE).
    /// - `autoCalcEstimatedPrice`: When true, includes estimated price calculation for items.
    /// - `baseAppId`: Filters items by base application ID.
    /// - `categoryPath`: Catalog category path to filter items by. Must match the full path exactly.
    /// - `features`: Item features to filter by, comma-separated.
    /// - `includeSubCategoryItem`: When true, returns all items under the specified category path and its subcategories. Defaults to false. Only applies when filtering by category path.
    /// - `itemType`: Filters items by item type (e.g., APP, COINS, INGAMEITEM, BUNDLE, CODE, SUBSCRIPTION).
    /// - `language`: Language code for localizing item text.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `region`: Region code for applying regional pricing.
    /// - `sortBy`: Default is name:asc,displayOrder:asc, allow values: [name, name:asc, name:desc, createdAt, createdAt:asc, createdAt:desc, updatedAt, updatedAt:asc, updatedAt:desc, displayOrder, displayOrder:asc, displayOrder:desc],and support sort group, eg: sortBy=name:asc,createdAt:desc. Make sure to always use more than one sort if the first sort is not an unique value for example, if you wish to sort by displayOrder, make sure to include other sort such as name or createdAt after the first sort, eg: displayOrder:asc,name:asc
    /// - `storeId`: Store to query. Defaults to the published store.
    /// - `tags`: Tags to filter by, comma-separated.
    ///
    /// GET /platform/public/namespaces/{namespace}/items/byCriteria
    [[nodiscard]] auto list(
        ItemsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/byCriteria");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.app_type.has_value())
                builder = builder.with_query_param("appType", req.app_type.value());
            if (req.auto_calc_estimated_price.has_value())
                builder = builder.with_query_param("autoCalcEstimatedPrice", req.auto_calc_estimated_price.value() ? "true" : "false");
            if (req.base_app_id.has_value())
                builder = builder.with_query_param("baseAppId", req.base_app_id.value());
            if (req.category_path.has_value())
                builder = builder.with_query_param("categoryPath", req.category_path.value());
            if (req.features.has_value())
                builder = builder.with_query_param("features", req.features.value());
            if (req.include_sub_category_item.has_value())
                builder = builder.with_query_param("includeSubCategoryItem", req.include_sub_category_item.value() ? "true" : "false");
            if (req.item_type.has_value())
                builder = builder.with_query_param("itemType", req.item_type.value());
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.sort_by.has_value()) {
                std::string joined;
                for (auto const& v : req.sort_by.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("sortBy", joined);
            }
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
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
                return nlohmann::json::parse(resp.body).get<models::ItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_sku — Retrieves an item by its SKU
    ///
    /// Retrieves an item by its SKU. Users with PREVIEW or SANDBOX permissions can view draft store items.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `autoCalcEstimatedPrice`: When true, includes estimated price calculation for the item.
    /// - `language`: Language code for localizing item text.
    /// - `region`: Region code for applying regional pricing.
    /// - `storeId`: Store to query. Defaults to the published store.
    /// - `sku`: Item SKU to look up.
    ///
    /// GET /platform/public/namespaces/{namespace}/items/bySku
    [[nodiscard]] auto get_by_sku(
        ItemsGetBySkuRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/bySku");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("sku", req.sku);
            if (req.auto_calc_estimated_price.has_value())
                builder = builder.with_query_param("autoCalcEstimatedPrice", req.auto_calc_estimated_price.value() ? "true" : "false");
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_estimated_price — Retrieves estimated prices for items
    ///
    /// Retrieves estimated prices for one or more items.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `region`: Region code for applying regional pricing.
    /// - `storeId`: Use published store id by default
    /// - `itemIds`: Commas separated item ids
    ///
    /// GET /platform/public/namespaces/{namespace}/items/estimatedPrice
    [[nodiscard]] auto get_estimated_price(
        ItemsGetEstimatedPriceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::EstimatedPriceInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::EstimatedPriceInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/estimatedPrice");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemIds", req.item_ids);
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::EstimatedPriceInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_locale — Retrieves locale-specific item details in bulk
    ///
    /// Retrieves locale-specific details for multiple items. Falls back to the default region item if the requested region has no match. Users with PREVIEW or SANDBOX permissions can view draft store items.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `autoCalcEstimatedPrice`: When true, includes estimated price calculation for items.
    /// - `language`: Language code for localizing item text.
    /// - `region`: Region code for applying regional pricing.
    /// - `storeId`: Store to query. Defaults to the published store.
    /// - `itemIds`: Commas separated item ids
    ///
    /// GET /platform/public/namespaces/{namespace}/items/locale/byIds
    [[nodiscard]] auto list_locale(
        ItemsListLocaleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ItemInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ItemInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/locale/byIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemIds", req.item_ids);
            if (req.auto_calc_estimated_price.has_value())
                builder = builder.with_query_param("autoCalcEstimatedPrice", req.auto_calc_estimated_price.value() ? "true" : "false");
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ItemInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// validate_purchase_condition — Validates whether a user meets the purchase conditions for items
    ///
    /// Validates whether a user meets the purchase conditions for the specified items.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/public/namespaces/{namespace}/items/purchase/conditions/validate
    [[nodiscard]] auto validate_purchase_condition(
        ItemsValidatePurchaseConditionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ItemPurchaseConditionValidateResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ItemPurchaseConditionValidateResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/purchase/conditions/validate");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ItemPurchaseConditionValidateResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// search — Searches store items by keyword
    ///
    /// Searches items by keyword across title, description, and long description. Results are language-constrained and fall back to the default region if the requested region has no match. Users with PREVIEW or SANDBOX permissions can view draft store items. Returns paginated results using offset and limit.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `autoCalcEstimatedPrice`: When true, includes estimated price calculation for items.
    /// - `itemType`: Filters results by item type (e.g., APP, COINS, INGAMEITEM).
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `region`: Region code for applying regional pricing and filtering.
    /// - `storeId`: Store to search. Defaults to the published store.
    /// - `keyword`: Keyword to search for across item title, description, and long description.
    /// - `language`: Language code for localizing item text and constraining keyword search.
    ///
    /// GET /platform/public/namespaces/{namespace}/items/search
    [[nodiscard]] auto search(
        ItemsSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/search");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("keyword", req.keyword);
            builder = builder.with_query_param("language", req.language);
            if (req.auto_calc_estimated_price.has_value())
                builder = builder.with_query_param("autoCalcEstimatedPrice", req.auto_calc_estimated_price.value() ? "true" : "false");
            if (req.item_type.has_value())
                builder = builder.with_query_param("itemType", req.item_type.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_app — Retrieves an app item with locale-specific details
    ///
    /// Retrieves an app item with locale-specific details. Falls back to the default region if the requested region has no match. Users with PREVIEW or SANDBOX permissions can view draft store apps.
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier.
    /// - `namespace`: Game namespace
    /// - `language`: Language code for localizing item text.
    /// - `region`: Region code for applying regional pricing.
    /// - `storeId`: Store to query. Defaults to the published store.
    ///
    /// GET /platform/public/namespaces/{namespace}/items/{itemId}/app/locale
    [[nodiscard]] auto get_app(
        ItemsGetAppRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AppInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AppInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/{itemId}/app/locale");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AppInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_dynamic_data — Retrieves dynamic data for an item
    ///
    /// Get item dynamic data for a published item. Other detail info: Returns: item dynamic data
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/public/namespaces/{namespace}/items/{itemId}/dynamic
    [[nodiscard]] auto get_dynamic_data(
        ItemsGetDynamicDataRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemDynamicDataInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemDynamicDataInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/{itemId}/dynamic");
            builder = builder.with_path_param("itemId", req.item_id);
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
                return nlohmann::json::parse(resp.body).get<models::ItemDynamicDataInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an item with locale-specific details
    ///
    /// Retrieves an item with locale-specific details. Falls back to the default region if the requested region has no match. Users with PREVIEW or SANDBOX permissions can view draft store items.
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier.
    /// - `namespace`: Game namespace
    /// - `autoCalcEstimatedPrice`: When true, calculates and includes the estimated price in the response.
    /// - `language`: Language code for localizing item text.
    /// - `populateBundle`: Whether populate bundled items if it's a bundle
    /// - `region`: Region code for applying regional pricing.
    /// - `storeId`: Store to query. Defaults to the published store.
    ///
    /// GET /platform/public/namespaces/{namespace}/items/{itemId}/locale
    [[nodiscard]] auto get(
        ItemsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PopulatedItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PopulatedItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/items/{itemId}/locale");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.auto_calc_estimated_price.has_value())
                builder = builder.with_query_param("autoCalcEstimatedPrice", req.auto_calc_estimated_price.value() ? "true" : "false");
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.populate_bundle.has_value())
                builder = builder.with_query_param("populateBundle", req.populate_bundle.value() ? "true" : "false");
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PopulatedItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ItemsListTypeConfigRequest — Lists all item type configurations
// GET /platform/admin/items/configs
struct ItemsListTypeConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsCreateTypeConfigRequest — Creates an item type configuration
// POST /platform/admin/items/configs
struct ItemsCreateTypeConfigRequest {
    // Required fields
    models::ItemTypeConfigCreate body;

    explicit ItemsCreateTypeConfigRequest(models::ItemTypeConfigCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsSearchTypeConfigRequest — Searches for an item type configuration by item type and class
// GET /platform/admin/items/configs/search
struct ItemsSearchTypeConfigRequest {
    // Required fields
    std::string item_type;

    explicit ItemsSearchTypeConfigRequest(std::string const& item_type)
        : item_type(item_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> clazz;
};

// ItemsGetTypeConfigRequest — Retrieves an item type configuration by ID
// GET /platform/admin/items/configs/{id}
struct ItemsGetTypeConfigRequest {
    // Required fields
    std::string id;

    explicit ItemsGetTypeConfigRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsUpdateTypeConfigRequest — Updates an item type configuration
// PUT /platform/admin/items/configs/{id}
struct ItemsUpdateTypeConfigRequest {
    // Required fields
    std::string id;
    models::ItemTypeConfigUpdate body;

    explicit ItemsUpdateTypeConfigRequest(std::string const& id, models::ItemTypeConfigUpdate const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsDeleteTypeConfigRequest — Deletes an item type configuration permanently
// DELETE /platform/admin/items/configs/{id}
struct ItemsDeleteTypeConfigRequest {
    // Required fields
    std::string id;

    explicit ItemsDeleteTypeConfigRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsSyncInGameRequest — Syncs an in-game item
// PUT /platform/admin/namespaces/{namespace}/items
struct ItemsSyncInGameRequest {
    // Required fields
    std::string store_id;
    models::InGameItemSync body;

    explicit ItemsSyncInGameRequest(std::string const& store_id, models::InGameItemSync const& body)
        : store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsCreateRequest — Creates an item in the store
// POST /platform/admin/namespaces/{namespace}/items
struct ItemsCreateRequest {
    // Required fields
    std::string store_id;
    models::ItemCreate body;

    explicit ItemsCreateRequest(std::string const& store_id, models::ItemCreate const& body)
        : store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsGetByAppIdRequest — Retrieves an item by its application identifier
// GET /platform/admin/namespaces/{namespace}/items/byAppId
struct ItemsGetByAppIdRequest {
    // Required fields
    std::string app_id;

    explicit ItemsGetByAppIdRequest(std::string const& app_id)
        : app_id(app_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> store_id;
};

// ItemsListV1Request — Queries items by criteria within a store
// GET /platform/admin/namespaces/{namespace}/items/byCriteria
struct ItemsListV1Request {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> app_type;
    std::optional<std::string> available_date;
    std::optional<std::string> base_app_id;
    std::optional<std::string> category_path;
    std::optional<std::string> features;
    std::optional<bool> include_sub_category_item;
    std::optional<std::string> item_type;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> region;
    std::optional<std::vector<std::string>> sort_by;
    std::optional<std::string> store_id;
    std::optional<std::string> tags;
    std::optional<std::string> target_namespace;
};

// ItemsListBasicByFeaturesRequest — Lists basic items filtered by features
// GET /platform/admin/namespaces/{namespace}/items/byFeatures/basic
struct ItemsListBasicByFeaturesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::vector<std::string>> features;
};

// ItemsListByUserIdRequest — Retrieves items by their identifiers
// GET /platform/admin/namespaces/{namespace}/items/byIds
struct ItemsListByUserIdRequest {
    // Required fields
    std::string item_ids;

    explicit ItemsListByUserIdRequest(std::string const& item_ids)
        : item_ids(item_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> store_id;
};

// ItemsGetBySkuRequest — Retrieves an item by its SKU
// GET /platform/admin/namespaces/{namespace}/items/bySku
struct ItemsGetBySkuRequest {
    // Required fields
    std::string sku;

    explicit ItemsGetBySkuRequest(std::string const& sku)
        : sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> store_id;
};

// ItemsGetLocaleBySkuRequest — Retrieves an item by SKU with locale-specific content
// GET /platform/admin/namespaces/{namespace}/items/bySku/locale
struct ItemsGetLocaleBySkuRequest {
    // Required fields
    std::string sku;

    explicit ItemsGetLocaleBySkuRequest(std::string const& sku)
        : sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> language;
    std::optional<bool> populate_bundle;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsGetEstimatedPriceRequest — Retrieves estimated prices for flexible pricing bundle items
// GET /platform/admin/namespaces/{namespace}/items/estimatedPrice
struct ItemsGetEstimatedPriceRequest {
    // Required fields
    std::string item_ids;
    std::string user_id;

    explicit ItemsGetEstimatedPriceRequest(std::string const& item_ids, std::string const& user_id)
        : item_ids(item_ids), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> platform;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsGetIdBySkuRequest — Retrieves an item identifier by SKU
// GET /platform/admin/namespaces/{namespace}/items/itemId/bySku
struct ItemsGetIdBySkuRequest {
    // Required fields
    std::string sku;

    explicit ItemsGetIdBySkuRequest(std::string const& sku)
        : sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> store_id;
};

// ItemsListIdBySkusRequest — Retrieves item IDs for a list of SKUs within a store
// GET /platform/admin/namespaces/{namespace}/items/itemId/bySkus
struct ItemsListIdBySkusRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> sku;
    std::optional<std::string> store_id;
};

// ItemsListLocaleRequest — Retrieves multiple items with localized content for a specific language and region
// GET /platform/admin/namespaces/{namespace}/items/locale/byIds
struct ItemsListLocaleRequest {
    // Required fields
    std::string item_ids;

    explicit ItemsListLocaleRequest(std::string const& item_ids)
        : item_ids(item_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> language;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsListPredicateTypesRequest — Retrieves available predicate types for items
// GET /platform/admin/namespaces/{namespace}/items/predicate/types
struct ItemsListPredicateTypesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsValidatePurchaseConditionRequest — Validates purchase conditions for a user
// POST /platform/admin/namespaces/{namespace}/items/purchase/conditions/validate
struct ItemsValidatePurchaseConditionRequest {
    // Required fields
    std::string user_id;
    models::ItemPurchaseConditionValidateRequest body;

    explicit ItemsValidatePurchaseConditionRequest(std::string const& user_id, models::ItemPurchaseConditionValidateRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> platform;
};

// ItemsBulkUpdateRegionDataRequest — Updates region data for items in bulk
// PUT /platform/admin/namespaces/{namespace}/items/regiondata
struct ItemsBulkUpdateRegionDataRequest {
    // Required fields
    std::string store_id;
    models::BulkRegionDataChangeRequest body;

    explicit ItemsBulkUpdateRegionDataRequest(std::string const& store_id, models::BulkRegionDataChangeRequest const& body)
        : store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsSearchRequest — Searches items by keyword
// GET /platform/admin/namespaces/{namespace}/items/search
struct ItemsSearchRequest {
    // Required fields
    std::string keyword;
    std::string language;

    explicit ItemsSearchRequest(std::string const& keyword, std::string const& language)
        : keyword(keyword), language(language) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> item_type;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> store_id;
};

// ItemsListUncategorizedRequest — Queries uncategorized items in a store
// GET /platform/admin/namespaces/{namespace}/items/uncategorized
struct ItemsListUncategorizedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::vector<std::string>> sort_by;
    std::optional<std::string> store_id;
};

// ItemsGetRequest — Retrieves an item by identifier
// GET /platform/admin/namespaces/{namespace}/items/{itemId}
struct ItemsGetRequest {
    // Required fields
    std::string item_id;

    explicit ItemsGetRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> store_id;
};

// ItemsUpdateRequest — Updates an item in the store
// PUT /platform/admin/namespaces/{namespace}/items/{itemId}
struct ItemsUpdateRequest {
    // Required fields
    std::string item_id;
    std::string store_id;
    models::ItemUpdate body;

    explicit ItemsUpdateRequest(std::string const& item_id, std::string const& store_id, models::ItemUpdate const& body)
        : item_id(item_id), store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsDeleteRequest — Deletes an item permanently
// DELETE /platform/admin/namespaces/{namespace}/items/{itemId}
struct ItemsDeleteRequest {
    // Required fields
    std::string item_id;

    explicit ItemsDeleteRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> features_to_check;
    std::optional<bool> force;
    std::optional<std::string> store_id;
};

// ItemsAcquireRequest — Acquires a published item and decrements its available sale count
// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/acquire
struct ItemsAcquireRequest {
    // Required fields
    std::string item_id;
    models::ItemAcquireRequest body;

    explicit ItemsAcquireRequest(std::string const& item_id, models::ItemAcquireRequest const& body)
        : item_id(item_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsGetAppRequest — Retrieves app info for an item
// GET /platform/admin/namespaces/{namespace}/items/{itemId}/app
struct ItemsGetAppRequest {
    // Required fields
    std::string item_id;

    explicit ItemsGetAppRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> store_id;
};

// ItemsUpdateAppRequest — Updates app properties for an item
// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/app
struct ItemsUpdateAppRequest {
    // Required fields
    std::string item_id;
    std::string store_id;
    models::AppUpdate body;

    explicit ItemsUpdateAppRequest(std::string const& item_id, std::string const& store_id, models::AppUpdate const& body)
        : item_id(item_id), store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsDisableRequest — Disables an item in the store
// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/disable
struct ItemsDisableRequest {
    // Required fields
    std::string item_id;
    std::string store_id;
    models::ChangeStatusItemRequest body;

    explicit ItemsDisableRequest(std::string const& item_id, std::string const& store_id, models::ChangeStatusItemRequest const& body)
        : item_id(item_id), store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsGetDynamicDataRequest — Retrieves dynamic data for a published item
// GET /platform/admin/namespaces/{namespace}/items/{itemId}/dynamic
struct ItemsGetDynamicDataRequest {
    // Required fields
    std::string item_id;

    explicit ItemsGetDynamicDataRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsEnableRequest — Enables an item in the store
// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/enable
struct ItemsEnableRequest {
    // Required fields
    std::string item_id;
    std::string store_id;

    explicit ItemsEnableRequest(std::string const& item_id, std::string const& store_id)
        : item_id(item_id), store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsAddFeatureRequest — Adds a feature tag to an item
// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/features/{feature}
struct ItemsAddFeatureRequest {
    // Required fields
    std::string feature;
    std::string item_id;
    std::string store_id;

    explicit ItemsAddFeatureRequest(std::string const& feature, std::string const& item_id, std::string const& store_id)
        : feature(feature), item_id(item_id), store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsRemoveFeatureRequest — Removes a feature tag from an item
// DELETE /platform/admin/namespaces/{namespace}/items/{itemId}/features/{feature}
struct ItemsRemoveFeatureRequest {
    // Required fields
    std::string feature;
    std::string item_id;
    std::string store_id;

    explicit ItemsRemoveFeatureRequest(std::string const& feature, std::string const& item_id, std::string const& store_id)
        : feature(feature), item_id(item_id), store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsGetLocaleRequest — Retrieves an item in the specified locale
// GET /platform/admin/namespaces/{namespace}/items/{itemId}/locale
struct ItemsGetLocaleRequest {
    // Required fields
    std::string item_id;

    explicit ItemsGetLocaleRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> language;
    std::optional<bool> populate_bundle;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
};

// ItemsUpdatePurchaseConditionRequest — Updates the purchase condition for an item
// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/purchase/condition
struct ItemsUpdatePurchaseConditionRequest {
    // Required fields
    std::string item_id;
    std::string store_id;
    models::PurchaseConditionUpdate body;

    explicit ItemsUpdatePurchaseConditionRequest(std::string const& item_id, std::string const& store_id, models::PurchaseConditionUpdate const& body)
        : item_id(item_id), store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsListReferencesRequest — Retrieves references for an item
// GET /platform/admin/namespaces/{namespace}/items/{itemId}/references
struct ItemsListReferencesRequest {
    // Required fields
    std::string item_id;

    explicit ItemsListReferencesRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> features_to_check;
    std::optional<std::string> store_id;
};

// ItemsReturnRequest — Returns a purchased item and increments its available sale count
// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/return
struct ItemsReturnRequest {
    // Required fields
    std::string item_id;
    models::ItemReturnRequest body;

    explicit ItemsReturnRequest(std::string const& item_id, models::ItemReturnRequest const& body)
        : item_id(item_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ItemsListRequest — Queries items by criteria within a store
// GET /platform/v2/admin/namespaces/{namespace}/items/byCriteria
struct ItemsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_type;
    std::optional<std::string> available_date;
    std::optional<std::string> base_app_id;
    std::optional<std::string> category_path;
    std::optional<std::string> features;
    std::optional<bool> include_sub_category_item;
    std::optional<std::string> item_name;
    std::optional<std::string> item_status;
    std::optional<std::vector<std::string>> item_type;
    std::optional<std::string> keyword;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> region;
    std::optional<std::string> search_by;
    std::optional<bool> section_exclusive;
    std::optional<std::vector<std::string>> sort_by;
    std::optional<std::string> store_id;
    std::optional<std::string> tags;
    std::optional<std::string> target_namespace;
    std::optional<bool> with_total;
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

    /// list_type_config — Lists all item type configurations
    ///
    /// [Not supported yet in AGS Shared Cloud] Retrieves all item type configurations.
    ///
    /// Required permission: ADMIN:ITEM:CONFIG [READ]
    ///
    /// GET /platform/admin/items/configs
    [[nodiscard]] auto list_type_config(
        ItemsListTypeConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ItemTypeConfigInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ItemTypeConfigInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/items/configs");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ItemTypeConfigInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_type_config — Creates an item type configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Creates an item type configuration.
    ///
    /// Required permission: ADMIN:ITEM:CONFIG [CREATE]
    ///
    /// POST /platform/admin/items/configs
    [[nodiscard]] auto create_type_config(
        ItemsCreateTypeConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/items/configs");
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

    /// search_type_config — Searches for an item type configuration by item type and class
    ///
    /// [Not supported yet in AGS Shared Cloud] Retrieves an item type configuration matching the specified item type and optional class.
    ///
    /// Required permission: ADMIN:ITEM:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `clazz`: Custom item class to filter by.
    /// - `itemType`: Item type to search for. Valid values: APP, BUNDLE, CODE, COINS, EXTENSION, INGAMEITEM, LOOTBOX, MEDIA, OPTIONBOX, SEASON, SUBSCRIPTION.
    ///
    /// GET /platform/admin/items/configs/search
    [[nodiscard]] auto search_type_config(
        ItemsSearchTypeConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemTypeConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemTypeConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/items/configs/search");
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemType", req.item_type);
            if (req.clazz.has_value())
                builder = builder.with_query_param("clazz", req.clazz.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ItemTypeConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_type_config — Retrieves an item type configuration by ID
    ///
    /// [Not supported yet in AGS Shared Cloud] Retrieves an item type configuration by its ID.
    ///
    /// Required permission: ADMIN:ITEM:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Item type configuration ID.
    ///
    /// GET /platform/admin/items/configs/{id}
    [[nodiscard]] auto get_type_config(
        ItemsGetTypeConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemTypeConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemTypeConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/items/configs/{id}");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ItemTypeConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_type_config — Updates an item type configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Updates an item type configuration.
    ///
    /// Required permission: ADMIN:ITEM:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Item type configuration ID.
    ///
    /// PUT /platform/admin/items/configs/{id}
    [[nodiscard]] auto update_type_config(
        ItemsUpdateTypeConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemTypeConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemTypeConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/items/configs/{id}");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::ItemTypeConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_type_config — Deletes an item type configuration permanently
    ///
    /// [Not supported yet in AGS Shared Cloud] Deletes an item type configuration permanently.
    ///
    /// Required permission: ADMIN:ITEM:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `id`: Item type configuration ID.
    ///
    /// DELETE /platform/admin/items/configs/{id}
    [[nodiscard]] auto delete_type_config(
        ItemsDeleteTypeConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/items/configs/{id}");
            builder = builder.with_path_param("id", req.id);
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

    /// sync_in_game — Syncs an in-game item
    ///
    /// [Not supported yet in AGS Shared Cloud] Syncs an in-game item from a game namespace to the publisher namespace. Supported item types: INGAMEITEM, CODE, COINS, and SEASON. The synced item carries a targetItemId field in addition to targetNamespace and should not be modified manually after syncing.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store to sync the item into. Defaults to the primary store if omitted.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items
    [[nodiscard]] auto sync_in_game(
        ItemsSyncInGameRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an item in the store
    ///
    /// Creates an item in the specified store. APP items can only be created in the publisher namespace. Supported item types: APP, COINS, INGAMEITEM, CODE, BUNDLE, LOOT_BOX, OPTION_BOX, and EXTENSION. At least one region with pricing data is required. Key names in item extension, localization extension, and inventory config custom attributes cannot start with '$' or contain '.'.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store to create the item in. Defaults to the primary store if omitted.
    ///
    /// POST /platform/admin/namespaces/{namespace}/items
    [[nodiscard]] auto create(
        ItemsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_app_id — Retrieves an item by its application identifier
    ///
    /// Retrieves the item associated with the specified application identifier.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    /// - `appId`: Application identifier to look up.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/byAppId
    [[nodiscard]] auto get_by_app_id(
        ItemsGetByAppIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/byAppId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("appId", req.app_id);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_v1 — Queries items by criteria within a store
    ///
    /// Queries items by criteria within a store. Supports filtering by category, item type, features, tags, and region. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `appType`: Application type to filter items by.
    /// - `availableDate`: Allowed format: \d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z , filter date include(purchaseAt, expireAt)
    /// - `baseAppId`: Base application identifier to filter items by.
    /// - `categoryPath`: Category path to filter items by.
    /// - `features`: Comma-separated list of features to filter items by.
    /// - `includeSubCategoryItem`: When true, includes items from sub-categories. Only available when filtering by category path. Defaults to false.
    /// - `itemType`: Item type to filter results by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `region`: Exist in region
    /// - `sortBy`: Default is name:asc,displayOrder:asc, allow values: [name, name:asc, name:desc, createdAt, createdAt:asc, createdAt:desc, updatedAt, updatedAt:asc, updatedAt:desc, displayOrder, displayOrder:asc, displayOrder:desc],and support sort group, eg: sortBy=name:asc,createdAt:desc. Make sure to always use more than one sort if the first sort is not an unique valuefor example, if you wish to sort by displayOrder, make sure to include other sort such as name or createdAt after the first sort, eg: displayOrder:asc,name:asc
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    /// - `tags`: Comma-separated list of tags to filter items by.
    /// - `targetNamespace`: Target namespace to cross-query items from.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/byCriteria
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v1, an older version kept for compatibility.")]] auto list_v1(
        ItemsListV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/byCriteria");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.app_type.has_value())
                builder = builder.with_query_param("appType", req.app_type.value());
            if (req.available_date.has_value())
                builder = builder.with_query_param("availableDate", req.available_date.value());
            if (req.base_app_id.has_value())
                builder = builder.with_query_param("baseAppId", req.base_app_id.value());
            if (req.category_path.has_value())
                builder = builder.with_query_param("categoryPath", req.category_path.value());
            if (req.features.has_value())
                builder = builder.with_query_param("features", req.features.value());
            if (req.include_sub_category_item.has_value())
                builder = builder.with_query_param("includeSubCategoryItem", req.include_sub_category_item.value() ? "true" : "false");
            if (req.item_type.has_value())
                builder = builder.with_query_param("itemType", req.item_type.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.sort_by.has_value()) {
                std::string joined;
                for (auto const& v : req.sort_by.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("sortBy", joined);
            }
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            if (req.tags.has_value())
                builder = builder.with_query_param("tags", req.tags.value());
            if (req.target_namespace.has_value())
                builder = builder.with_query_param("targetNamespace", req.target_namespace.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_basic_by_features — Lists basic items filtered by features
    ///
    /// [SERVICE COMMUNICATION ONLY] Lists basic items that match the specified features.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `features`: Comma-separated list of features to filter items by.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/byFeatures/basic
    [[nodiscard]] auto list_basic_by_features(
        ItemsListBasicByFeaturesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BasicItem>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BasicItem>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/byFeatures/basic");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.features.has_value()) {
                std::string joined;
                for (auto const& v : req.features.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("features", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::BasicItem>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_by_user_id — Retrieves items by their identifiers
    ///
    /// Retrieves a list of items by their identifiers.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    /// - `itemIds`: Commas separated item ids
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/byIds
    [[nodiscard]] auto list_by_user_id(
        ItemsListByUserIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::FullItemInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::FullItemInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/byIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemIds", req.item_ids);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::FullItemInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_sku — Retrieves an item by its SKU
    ///
    /// Retrieves the item with the specified SKU.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    /// - `sku`: Stock keeping unit to look up.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/bySku
    [[nodiscard]] auto get_by_sku(
        ItemsGetBySkuRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/bySku");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("sku", req.sku);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_locale_by_sku — Retrieves an item by SKU with locale-specific content
    ///
    /// Retrieves an item by SKU with content localised to the specified language and region. Falls back to the default region if the item does not exist in the requested region.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `language`: Language code for localised content, e.g. en, id.
    /// - `populateBundle`: Whether populate bundled items if it's a bundle
    /// - `region`: Region code for locale-specific pricing, e.g. US, ID.
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    /// - `sku`: Stock keeping unit to look up.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/bySku/locale
    [[nodiscard]] auto get_locale_by_sku(
        ItemsGetLocaleBySkuRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PopulatedItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PopulatedItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/bySku/locale");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("sku", req.sku);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.populate_bundle.has_value())
                builder = builder.with_query_param("populateBundle", req.populate_bundle.value() ? "true" : "false");
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PopulatedItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_estimated_price — Retrieves estimated prices for flexible pricing bundle items
    ///
    /// Retrieves estimated prices for items in a flexible pricing bundle, taking into account user-specific pricing and regional rates.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: Platform to apply platform-specific pricing for.
    /// - `region`: Region code to apply regional pricing for.
    /// - `storeId`: Use published store id by default
    /// - `itemIds`: Commas separated item ids
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/estimatedPrice
    [[nodiscard]] auto get_estimated_price(
        ItemsGetEstimatedPriceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::EstimatedPriceInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::EstimatedPriceInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/estimatedPrice");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemIds", req.item_ids);
            builder = builder.with_query_param("userId", req.user_id);
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::EstimatedPriceInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_id_by_sku — Retrieves an item identifier by SKU
    ///
    /// [SERVICE COMMUNICATION ONLY] Retrieves the item ID for the item matching the specified SKU.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    /// - `sku`: Stock keeping unit to look up.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/itemId/bySku
    [[nodiscard]] auto get_id_by_sku(
        ItemsGetIdBySkuRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemId, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemId, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/itemId/bySku");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("sku", req.sku);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ItemId>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_id_by_skus — Retrieves item IDs for a list of SKUs within a store
    ///
    /// Retrieves a list of item identifiers for the provided SKUs.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sku`: Comma-separated list of SKUs to look up.
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/itemId/bySkus
    [[nodiscard]] auto list_id_by_skus(
        ItemsListIdBySkusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ItemId>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ItemId>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/itemId/bySkus");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.sku.has_value()) {
                std::string joined;
                for (auto const& v : req.sku.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("sku", joined);
            }
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ItemId>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_locale — Retrieves multiple items with localized content for a specific language and region
    ///
    /// Retrieves multiple items with content localized to the specified language and region. Falls back to the default region for items not offered in the requested region.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `language`: Language code for localised content, e.g. en, id.
    /// - `region`: Region code for locale-specific pricing, e.g. US, ID.
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    /// - `itemIds`: Commas separated item ids
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/locale/byIds
    [[nodiscard]] auto list_locale(
        ItemsListLocaleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ItemInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ItemInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/locale/byIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemIds", req.item_ids);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ItemInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_predicate_types — Retrieves available predicate types for items
    ///
    /// Get available predicate types. Other detail info: Returns: available predicate types
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/predicate/types
    [[nodiscard]] auto list_predicate_types(
        ItemsListPredicateTypesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::AvailablePredicate>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::AvailablePredicate>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/predicate/types");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::AvailablePredicate>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// validate_purchase_condition — Validates purchase conditions for a user
    ///
    /// Validates whether a user meets the purchase conditions for the specified items.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: The platform to apply when evaluating purchase conditions.
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/items/purchase/conditions/validate
    [[nodiscard]] auto validate_purchase_condition(
        ItemsValidatePurchaseConditionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ItemPurchaseConditionValidateResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ItemPurchaseConditionValidateResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/purchase/conditions/validate");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("userId", req.user_id);
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ItemPurchaseConditionValidateResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_region_data — Updates region data for items in bulk
    ///
    /// Updates region pricing and availability data for multiple items in a single request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier where the items reside.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items/regiondata
    [[nodiscard]] auto bulk_update_region_data(
        ItemsBulkUpdateRegionDataRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/regiondata");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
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

    /// search — Searches items by keyword
    ///
    /// Searches items by keyword across title, description, and long description within a store. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `itemType`: Item type to filter results by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Default is name:asc,createdAt:asc, allow values: [name, name:asc, name:desc, createdAt, createdAt:asc, createdAt:desc, updatedAt, updatedAt:asc, updatedAt:desc, displayOrder, displayOrder:asc, displayOrder:desc],and support sort group, eg: sortBy=name:asc,createdAt:desc. Make sure to always use more than one sort if the first sort is not an unique valuefor example, if you wish to sort by displayOrder, make sure to include other sort such as name or createdAt after the first sort, eg: displayOrder:asc,name:asc
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    /// - `keyword`: Keyword to search for in item titles, descriptions, and long descriptions.
    /// - `language`: Language code to search localised content in, e.g. en, id.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/search
    [[nodiscard]] auto search(
        ItemsSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/search");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("keyword", req.keyword);
            builder = builder.with_query_param("language", req.language);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.item_type.has_value())
                builder = builder.with_query_param("itemType", req.item_type.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_uncategorized — Queries uncategorized items in a store
    ///
    /// Lists items that have no category assignment within a store. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active items only when true.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Default is name:asc, allow values: [name, name:asc, name:desc, createdAt, createdAt:asc, createdAt:desc, updatedAt, updatedAt:asc, updatedAt:desc, displayOrder, displayOrder:asc, displayOrder:desc],and support sort group, eg: sortBy=name:asc,createdAt:desc Make sure to always use more than one sort if the first sort is not an unique valuefor example, if you wish to sort by displayOrder, make sure to include other sort such as name or createdAt after the first sort, eg: displayOrder:asc,name:asc
    /// - `storeId`: Store identifier to search in. Defaults to the published store.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/uncategorized
    [[nodiscard]] auto list_uncategorized(
        ItemsListUncategorizedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/uncategorized");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value()) {
                std::string joined;
                for (auto const& v : req.sort_by.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("sortBy", joined);
            }
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an item by identifier
    ///
    /// Retrieves a single item from the specified store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to retrieve.
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to return only active items when set to true.
    /// - `storeId`: Store identifier to query. Defaults to the published store.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/{itemId}
    [[nodiscard]] auto get(
        ItemsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates an item in the store
    ///
    /// Updates item properties such as category, localizations, pricing, images, and availability. Submit only the fields to change.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to update.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier where the item resides. Defaults to the published store.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items/{itemId}
    [[nodiscard]] auto update(
        ItemsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an item permanently
    ///
    /// Permanently deletes an item from the store. Set force to true to bypass safety checks.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [DELETE]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to delete.
    /// - `namespace`: Game namespace
    /// - `featuresToCheck`: Default is empty list
    /// - `force`: Default is false
    /// - `storeId`: Store identifier where the item resides. Defaults to the published store.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/items/{itemId}
    [[nodiscard]] auto delete_(
        ItemsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.features_to_check.has_value()) {
                std::string joined;
                for (auto const& v : req.features_to_check.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("featuresToCheck", joined);
            }
            if (req.force.has_value())
                builder = builder.with_query_param("force", req.force.value() ? "true" : "false");
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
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

    /// acquire — Acquires a published item and decrements its available sale count
    ///
    /// Acquires a published item that has a maxCount limit, decreasing the available sale count. For internal service use only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Store containing the item to acquire.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/acquire
    [[nodiscard]] auto acquire(
        ItemsAcquireRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemAcquireResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemAcquireResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/acquire");
            builder = builder.with_path_param("itemId", req.item_id);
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
                return nlohmann::json::parse(resp.body).get<models::ItemAcquireResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_app — Retrieves app info for an item
    ///
    /// Retrieves the app information associated with the specified item.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to retrieve app info for.
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to return only active items when set to true.
    /// - `storeId`: Store identifier to query. Defaults to the published store.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/{itemId}/app
    [[nodiscard]] auto get_app(
        ItemsGetAppRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullAppInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullAppInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/app");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullAppInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_app — Updates app properties for an item
    ///
    /// Updates app properties for the specified item, including developer info, platform availability, release date, and website URLs.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to update.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier where the item resides. Defaults to the published store.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/app
    [[nodiscard]] auto update_app(
        ItemsUpdateAppRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullAppInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullAppInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/app");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullAppInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// disable — Disables an item in the store
    ///
    /// Disable an item. Other detail info: Returns: updated item
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to disable.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier where the item resides. Defaults to the published store.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/disable
    [[nodiscard]] auto disable(
        ItemsDisableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/disable");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_dynamic_data — Retrieves dynamic data for a published item
    ///
    /// Get item dynamic data for published item. Other detail info: Returns: item dynamic data
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to retrieve dynamic data for.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/{itemId}/dynamic
    [[nodiscard]] auto get_dynamic_data(
        ItemsGetDynamicDataRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemDynamicDataInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemDynamicDataInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/dynamic");
            builder = builder.with_path_param("itemId", req.item_id);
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
                return nlohmann::json::parse(resp.body).get<models::ItemDynamicDataInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// enable — Enables an item in the store
    ///
    /// Enable an item. Other detail info: Returns: updated item
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to enable.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier where the item resides. Defaults to the published store.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/enable
    [[nodiscard]] auto enable(
        ItemsEnableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/enable");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// add_feature — Adds a feature tag to an item
    ///
    /// Add a feature to an item. Other detail info: Returns: updated item
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `feature`: Feature tag to add.
    /// - `itemId`: Item identifier to add the feature to.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier where the item resides. Defaults to the published store.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/features/{feature}
    [[nodiscard]] auto add_feature(
        ItemsAddFeatureRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/features/{feature}");
            builder = builder.with_path_param("feature", req.feature);
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// remove_feature — Removes a feature tag from an item
    ///
    /// Remove a feature from an item. Other detail info: Returns: updated item
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `feature`: Feature tag to remove.
    /// - `itemId`: Item identifier to remove the feature from.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier where the item resides. Defaults to the published store.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/items/{itemId}/features/{feature}
    [[nodiscard]] auto remove_feature(
        ItemsRemoveFeatureRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/features/{feature}");
            builder = builder.with_path_param("feature", req.feature);
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_locale — Retrieves an item in the specified locale
    ///
    /// Retrieves an item in the specified locale. Returns the default region item if the item does not exist in the requested region.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to retrieve.
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to return only active items when set to true.
    /// - `language`: BCP 47 language code for localization (e.g., en, fr, de).
    /// - `populateBundle`: Whether populate bundled items if it's a bundle
    /// - `region`: Region code for item localization (e.g., US, EU).
    /// - `storeId`: Store identifier to query. Defaults to the published store.
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/{itemId}/locale
    [[nodiscard]] auto get_locale(
        ItemsGetLocaleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PopulatedItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PopulatedItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/locale");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.populate_bundle.has_value())
                builder = builder.with_query_param("populateBundle", req.populate_bundle.value() ? "true" : "false");
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PopulatedItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_purchase_condition — Updates the purchase condition for an item
    ///
    /// Updates the purchase eligibility condition for the specified item.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to update.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier where the item resides. Defaults to the published store.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/purchase/condition
    [[nodiscard]] auto update_purchase_condition(
        ItemsUpdatePurchaseConditionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/purchase/condition");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_references — Retrieves references for an item
    ///
    /// Retrieves all references to the specified item across the store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to retrieve references for.
    /// - `namespace`: Game namespace
    /// - `featuresToCheck`: Default is empty list
    /// - `storeId`: Use published store id by default
    ///
    /// GET /platform/admin/namespaces/{namespace}/items/{itemId}/references
    [[nodiscard]] auto list_references(
        ItemsListReferencesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ItemDependency, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ItemDependency, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/references");
            builder = builder.with_path_param("itemId", req.item_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.features_to_check.has_value()) {
                std::string joined;
                for (auto const& v : req.features_to_check.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("featuresToCheck", joined);
            }
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ItemDependency>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// return — Returns a purchased item and increments its available sale count
    ///
    /// Returns a published item that has a maxCount limit, increasing the available sale count. For internal service use only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `itemId`: Item identifier to return.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/items/{itemId}/return
    [[nodiscard]] auto return_(
        ItemsReturnRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/items/{itemId}/return");
            builder = builder.with_path_param("itemId", req.item_id);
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

    /// list — Queries items by criteria within a store
    ///
    /// Queries items by criteria within a store. For itemStatus: true returns only ACTIVE items, false returns only INACTIVE items, and omitting the parameter returns both. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `appType`: App type to filter items by.
    /// - `availableDate`: Allowed format: \d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z , filter date include(purchaseAt, expireAt)
    /// - `baseAppId`: Base app ID to filter items by.
    /// - `categoryPath`: Category path to filter items by.
    /// - `features`: Comma-separated list of feature flags to filter items by.
    /// - `includeSubCategoryItem`: Whether to include items from subcategories when filtering by category path; defaults to false.
    /// - `itemName`: ItemName, fuzzy matching
    /// - `itemStatus`: Item status to filter by (true = ACTIVE, false = INACTIVE).
    /// - `itemType`: Item type to filter by.
    /// - `keyword`: keyword matched against the field chosen by searchBy. For NAME, only the first 500 matches are paged
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `region`: Exist in region
    /// - `searchBy`: field the keyword searches, ignored when keyword is not set: NAME (contains, case-insensitive, ranked by relevance), SKU (prefix, case-sensitive) or ITEM_ID (exact)
    /// - `sectionExclusive`: Whether to exclude items that belong exclusively to a section.
    /// - `sortBy`: Default is name:asc,displayOrder:asc, allow values: [name, name:asc, name:desc, createdAt, createdAt:asc, createdAt:desc, updatedAt, updatedAt:asc, updatedAt:desc, displayOrder, displayOrder:asc, displayOrder:desc],and support sort group, eg: sortBy=name:asc,createdAt:desc. Make sure to always use more than one sort if the first sort is not an unique valuefor example, if you wish to sort by displayOrder, make sure to include other sort such as name or createdAt after the first sort, eg: displayOrder:asc,name:asc
    /// - `storeId`: Store to query items from; defaults to the published store.
    /// - `tags`: Comma-separated list of tags to filter items by.
    /// - `targetNamespace`: Namespace to search items in.
    /// - `withTotal`: Whether to include the total item count in the response.
    ///
    /// GET /platform/v2/admin/namespaces/{namespace}/items/byCriteria
    [[nodiscard]] auto list(
        ItemsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullItemPagingResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullItemPagingResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/v2/admin/namespaces/{namespace}/items/byCriteria");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.app_type.has_value())
                builder = builder.with_query_param("appType", req.app_type.value());
            if (req.available_date.has_value())
                builder = builder.with_query_param("availableDate", req.available_date.value());
            if (req.base_app_id.has_value())
                builder = builder.with_query_param("baseAppId", req.base_app_id.value());
            if (req.category_path.has_value())
                builder = builder.with_query_param("categoryPath", req.category_path.value());
            if (req.features.has_value())
                builder = builder.with_query_param("features", req.features.value());
            if (req.include_sub_category_item.has_value())
                builder = builder.with_query_param("includeSubCategoryItem", req.include_sub_category_item.value() ? "true" : "false");
            if (req.item_name.has_value())
                builder = builder.with_query_param("itemName", req.item_name.value());
            if (req.item_status.has_value())
                builder = builder.with_query_param("itemStatus", req.item_status.value());
            if (req.item_type.has_value()) {
                std::string joined;
                for (auto const& v : req.item_type.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemType", joined);
            }
            if (req.keyword.has_value())
                builder = builder.with_query_param("keyword", req.keyword.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.search_by.has_value())
                builder = builder.with_query_param("searchBy", req.search_by.value());
            if (req.section_exclusive.has_value())
                builder = builder.with_query_param("sectionExclusive", req.section_exclusive.value() ? "true" : "false");
            if (req.sort_by.has_value()) {
                std::string joined;
                for (auto const& v : req.sort_by.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("sortBy", joined);
            }
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            if (req.tags.has_value())
                builder = builder.with_query_param("tags", req.tags.value());
            if (req.target_namespace.has_value())
                builder = builder.with_query_param("targetNamespace", req.target_namespace.value());
            if (req.with_total.has_value())
                builder = builder.with_query_param("withTotal", req.with_total.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullItemPagingResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_ITEMS_RESOURCE_H_