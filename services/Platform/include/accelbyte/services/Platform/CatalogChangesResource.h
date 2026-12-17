// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_CATALOG_CHANGES_RESOURCE_H_
#define ACCELBYTE_PLATFORM_CATALOG_CHANGES_RESOURCE_H_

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

namespace admin {

// CatalogChangesListRequest — Queries catalog changes
// GET /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/byCriteria
struct CatalogChangesListRequest {
    // Required fields
    std::string store_id;

    explicit CatalogChangesListRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> action;
    std::optional<std::string> item_sku;
    std::optional<std::string> item_type;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<bool> selected;
    std::optional<std::vector<std::string>> sort_by;
    std::optional<std::string> status;
    std::optional<std::string> type;
    std::optional<std::string> updated_at_end;
    std::optional<std::string> updated_at_start;
    std::optional<bool> with_total;
};

// CatalogChangesPublishAllRequest — Publishes all unpublished changes
// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/publishAll
struct CatalogChangesPublishAllRequest {
    // Required fields
    std::string store_id;

    explicit CatalogChangesPublishAllRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CatalogChangesPublishSelectedRequest — Publishes selected unpublished changes
// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/publishSelected
struct CatalogChangesPublishSelectedRequest {
    // Required fields
    std::string store_id;

    explicit CatalogChangesPublishSelectedRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CatalogChangesSelectAllRequest — Selects all catalog changes
// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/selectAll
struct CatalogChangesSelectAllRequest {
    // Required fields
    std::string store_id;

    explicit CatalogChangesSelectAllRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CatalogChangesSelectAllByCriteriaRequest — Selects all catalog changes matching criteria
// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/selectAllByCriteria
struct CatalogChangesSelectAllByCriteriaRequest {
    // Required fields
    std::string store_id;

    explicit CatalogChangesSelectAllByCriteriaRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> action;
    std::optional<std::string> item_sku;
    std::optional<std::string> item_type;
    std::optional<bool> selected;
    std::optional<std::string> type;
    std::optional<std::string> updated_at_end;
    std::optional<std::string> updated_at_start;
};

// CatalogChangesGetStatisticsRequest — Retrieves catalog changes statistics
// GET /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/statistics
struct CatalogChangesGetStatisticsRequest {
    // Required fields
    std::string store_id;

    explicit CatalogChangesGetStatisticsRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> action;
    std::optional<std::string> item_sku;
    std::optional<std::string> item_type;
    std::optional<std::string> type;
    std::optional<std::string> updated_at_end;
    std::optional<std::string> updated_at_start;
};

// CatalogChangesUnselectAllRequest — Unselects all catalog changes
// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/unselectAll
struct CatalogChangesUnselectAllRequest {
    // Required fields
    std::string store_id;

    explicit CatalogChangesUnselectAllRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CatalogChangesSelectRequest — Selects a catalog change for partial publish
// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/{changeId}/select
struct CatalogChangesSelectRequest {
    // Required fields
    std::string change_id;
    std::string store_id;

    explicit CatalogChangesSelectRequest(std::string const& change_id, std::string const& store_id)
        : change_id(change_id), store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CatalogChangesUnselectRequest — Unselects a catalog change
// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/{changeId}/unselect
struct CatalogChangesUnselectRequest {
    // Required fields
    std::string change_id;
    std::string store_id;

    explicit CatalogChangesUnselectRequest(std::string const& change_id, std::string const& store_id)
        : change_id(change_id), store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CatalogChangesResource handles admin-scoped catalog-changes operations.
class CatalogChangesResource {
public:
    explicit CatalogChangesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CatalogChangesResource(CatalogChangesResource const&) = delete;
    CatalogChangesResource(CatalogChangesResource&&) = default;
    auto operator=(CatalogChangesResource const&) -> CatalogChangesResource& = delete;
    auto operator=(CatalogChangesResource&&) -> CatalogChangesResource& = default;
    ~CatalogChangesResource() = default;

    /// list — Queries catalog changes
    ///
    /// Queries catalog changes by criteria with pagination support.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier to query.
    /// - `action`: Action type filter.
    /// - `itemSku`: Item SKU filter.
    /// - `itemType`: Item type filter.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `selected`: When true, returns only selected changes.
    /// - `sortBy`: Default is updatedAt:desc, allow values: [createdAt, createdAt:asc, createdAt:desc, updatedAt, updatedAt:asc, updatedAt:desc],and support sort group, eg: sortBy=title:asc,createdAt:desc. Make sure to always use more than one sort if the first sort is not an unique valuefor example, if you wish to sort by title, make sure to include other sort such as sku or createdAt after the first sort, eg: title:asc,updatedAt:desc
    /// - `status`: Change status filter. Defaults to UNPUBLISHED.
    /// - `type`: Change type filter.
    /// - `updatedAtEnd`: Updated at end , using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `updatedAtStart`: Updated at start , using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `withTotal`: When true, includes the total count of catalog changes in the response.
    ///
    /// GET /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/byCriteria
    [[nodiscard]] auto list(
        CatalogChangesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CatalogChangePagingResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CatalogChangePagingResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/byCriteria");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            if (req.action.has_value())
                builder = builder.with_query_param("action", req.action.value());
            if (req.item_sku.has_value())
                builder = builder.with_query_param("itemSku", req.item_sku.value());
            if (req.item_type.has_value())
                builder = builder.with_query_param("itemType", req.item_type.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.selected.has_value())
                builder = builder.with_query_param("selected", req.selected.value() ? "true" : "false");
            if (req.sort_by.has_value()) {
                std::string joined;
                for (auto const& v : req.sort_by.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("sortBy", joined);
            }
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            if (req.updated_at_end.has_value())
                builder = builder.with_query_param("updatedAtEnd", req.updated_at_end.value());
            if (req.updated_at_start.has_value())
                builder = builder.with_query_param("updatedAtStart", req.updated_at_start.value());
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
                return nlohmann::json::parse(resp.body).get<models::CatalogChangePagingResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// publish_all — Publishes all unpublished changes
    ///
    /// Publishes all unpublished catalog changes for the specified store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier whose changes to publish.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/publishAll
    [[nodiscard]] auto publish_all(
        CatalogChangesPublishAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/publishAll");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// publish_selected — Publishes selected unpublished changes
    ///
    /// Publishes only the selected unpublished catalog changes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier whose selected changes to publish.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/publishSelected
    [[nodiscard]] auto publish_selected(
        CatalogChangesPublishSelectedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/publishSelected");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// select_all — Selects all catalog changes
    ///
    /// Select all changes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier whose changes to select.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/selectAll
    [[nodiscard]] auto select_all(
        CatalogChangesSelectAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/selectAll");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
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

    /// select_all_by_criteria — Selects all catalog changes matching criteria
    ///
    /// Select all changes by criteria
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier whose changes to select.
    /// - `action`: Action type filter.
    /// - `itemSku`: Item SKU filter.
    /// - `itemType`: Item type filter.
    /// - `selected`: When true, returns only selected changes.
    /// - `type`: Change type filter.
    /// - `updatedAtEnd`: Updated at end , using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `updatedAtStart`: Updated at start , using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/selectAllByCriteria
    [[nodiscard]] auto select_all_by_criteria(
        CatalogChangesSelectAllByCriteriaRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/selectAllByCriteria");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            if (req.action.has_value())
                builder = builder.with_query_param("action", req.action.value());
            if (req.item_sku.has_value())
                builder = builder.with_query_param("itemSku", req.item_sku.value());
            if (req.item_type.has_value())
                builder = builder.with_query_param("itemType", req.item_type.value());
            if (req.selected.has_value())
                builder = builder.with_query_param("selected", req.selected.value() ? "true" : "false");
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            if (req.updated_at_end.has_value())
                builder = builder.with_query_param("updatedAtEnd", req.updated_at_end.value());
            if (req.updated_at_start.has_value())
                builder = builder.with_query_param("updatedAtStart", req.updated_at_start.value());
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

    /// get_statistics — Retrieves catalog changes statistics
    ///
    /// Retrieves statistics for catalog changes matching the specified criteria.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier to query statistics for.
    /// - `action`: Action type filter.
    /// - `itemSku`: Item SKU filter.
    /// - `itemType`: Item type filter.
    /// - `type`: Change type filter.
    /// - `updatedAtEnd`: Updated at end , using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `updatedAtStart`: Updated at start , using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    ///
    /// GET /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/statistics
    [[nodiscard]] auto get_statistics(
        CatalogChangesGetStatisticsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CatalogChangeStatistics, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CatalogChangeStatistics, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/statistics");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            if (req.action.has_value())
                builder = builder.with_query_param("action", req.action.value());
            if (req.item_sku.has_value())
                builder = builder.with_query_param("itemSku", req.item_sku.value());
            if (req.item_type.has_value())
                builder = builder.with_query_param("itemType", req.item_type.value());
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            if (req.updated_at_end.has_value())
                builder = builder.with_query_param("updatedAtEnd", req.updated_at_end.value());
            if (req.updated_at_start.has_value())
                builder = builder.with_query_param("updatedAtStart", req.updated_at_start.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::CatalogChangeStatistics>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unselect_all — Unselects all catalog changes
    ///
    /// Unselect all change.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier whose changes to unselect.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/unselectAll
    [[nodiscard]] auto unselect_all(
        CatalogChangesUnselectAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/unselectAll");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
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

    /// select — Selects a catalog change for partial publish
    ///
    /// Selects a catalog change to include it in the next partial publish.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `changeId`: Change identifier to select.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier containing the change.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/{changeId}/select
    [[nodiscard]] auto select(
        CatalogChangesSelectRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/{changeId}/select");
            builder = builder.with_path_param("changeId", req.change_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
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

    /// unselect — Unselects a catalog change
    ///
    /// Unselects a catalog change, excluding it from the next partial publish.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `changeId`: Change identifier to unselect.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier containing the change.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/{changeId}/unselect
    [[nodiscard]] auto unselect(
        CatalogChangesUnselectRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/catalogChanges/{changeId}/unselect");
            builder = builder.with_path_param("changeId", req.change_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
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

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_CATALOG_CHANGES_RESOURCE_H_