// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_CATEGORIES_RESOURCE_H_
#define ACCELBYTE_PLATFORM_CATEGORIES_RESOURCE_H_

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

// CategoriesListRequest — Retrieves root categories
// GET /platform/public/namespaces/{namespace}/categories
struct CategoriesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language;
    std::optional<std::string> store_id;
};

// CategoriesDownloadRequest — Downloads the store's full category structure
// GET /platform/public/namespaces/{namespace}/categories/download
struct CategoriesDownloadRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language;
    std::optional<std::string> store_id;
};

// CategoriesGetRequest — Retrieves a category by path
// GET /platform/public/namespaces/{namespace}/categories/{categoryPath}
struct CategoriesGetRequest {
    // Required fields
    std::string category_path;

    explicit CategoriesGetRequest(std::string const& category_path)
        : category_path(category_path) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language;
    std::optional<std::string> store_id;
};

// CategoriesListChildrenRequest — Retrieves child categories for a given category path
// GET /platform/public/namespaces/{namespace}/categories/{categoryPath}/children
struct CategoriesListChildrenRequest {
    // Required fields
    std::string category_path;

    explicit CategoriesListChildrenRequest(std::string const& category_path)
        : category_path(category_path) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language;
    std::optional<std::string> store_id;
};

// CategoriesListDescendantsRequest — Retrieves all descendant categories for a given category path
// GET /platform/public/namespaces/{namespace}/categories/{categoryPath}/descendants
struct CategoriesListDescendantsRequest {
    // Required fields
    std::string category_path;

    explicit CategoriesListDescendantsRequest(std::string const& category_path)
        : category_path(category_path) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language;
    std::optional<std::string> store_id;
};

// CategoriesResource handles public-scoped categories operations.
class CategoriesResource {
public:
    explicit CategoriesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CategoriesResource(CategoriesResource const&) = delete;
    CategoriesResource(CategoriesResource&&) = default;
    auto operator=(CategoriesResource const&) -> CategoriesResource& = delete;
    auto operator=(CategoriesResource&&) -> CategoriesResource& = default;
    ~CategoriesResource() = default;

    /// list — Retrieves root categories
    ///
    /// Retrieves root categories from a store. Users with PREVIEW or SANDBOX permissions can view draft store categories.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `language`: Language code for localizing category display names.
    /// - `storeId`: Store to query. Defaults to the published store.
    ///
    /// GET /platform/public/namespaces/{namespace}/categories
    [[nodiscard]] auto list(
        CategoriesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::CategoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::CategoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/categories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::CategoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// download — Downloads the store's full category structure
    ///
    /// Downloads the store's full category hierarchy. Users with PREVIEW or SANDBOX permissions can view draft store content.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `language`: Language code for localizing category display names.
    /// - `storeId`: Store to query. Defaults to the published store.
    ///
    /// GET /platform/public/namespaces/{namespace}/categories/download
    [[nodiscard]] auto download(
        CategoriesDownloadRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::HierarchicalCategoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::HierarchicalCategoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/categories/download");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::HierarchicalCategoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a category by path
    ///
    /// Retrieves a category by its path. Users with PREVIEW or SANDBOX permissions can view draft store categories.
    ///
    /// Request fields:
    ///
    /// - `categoryPath`: URL-encoded category path (e.g., '/electronics/phones').
    /// - `namespace`: Game namespace
    /// - `language`: Language code for localizing category display names.
    /// - `storeId`: Store to query. Defaults to the published store.
    ///
    /// GET /platform/public/namespaces/{namespace}/categories/{categoryPath}
    [[nodiscard]] auto get(
        CategoriesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CategoryInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CategoryInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/categories/{categoryPath}");
            builder = builder.with_path_param("categoryPath", req.category_path);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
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
                return nlohmann::json::parse(resp.body).get<models::CategoryInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_children — Retrieves child categories for a given category path
    ///
    /// Retrieves the direct child categories of a given category path. Users with PREVIEW or SANDBOX permissions can view draft store categories.
    ///
    /// Request fields:
    ///
    /// - `categoryPath`: URL-encoded category path.
    /// - `namespace`: Game namespace
    /// - `language`: Language code for localizing category display names.
    /// - `storeId`: Store to query. Defaults to the published store.
    ///
    /// GET /platform/public/namespaces/{namespace}/categories/{categoryPath}/children
    [[nodiscard]] auto list_children(
        CategoriesListChildrenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::CategoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::CategoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/categories/{categoryPath}/children");
            builder = builder.with_path_param("categoryPath", req.category_path);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::CategoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_descendants — Retrieves all descendant categories for a given category path
    ///
    /// Retrieves all descendant categories (at any depth) of a given category path. Users with PREVIEW or SANDBOX permissions can view draft store categories.
    ///
    /// Request fields:
    ///
    /// - `categoryPath`: URL-encoded category path.
    /// - `namespace`: Game namespace
    /// - `language`: Language code for localizing category display names.
    /// - `storeId`: Store to query. Defaults to the published store.
    ///
    /// GET /platform/public/namespaces/{namespace}/categories/{categoryPath}/descendants
    [[nodiscard]] auto list_descendants(
        CategoriesListDescendantsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::CategoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::CategoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/categories/{categoryPath}/descendants");
            builder = builder.with_path_param("categoryPath", req.category_path);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::CategoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// CategoriesListRequest — Retrieves root categories
// GET /platform/admin/namespaces/{namespace}/categories
struct CategoriesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> store_id;
};

// CategoriesCreateRequest — Creates a category
// POST /platform/admin/namespaces/{namespace}/categories
struct CategoriesCreateRequest {
    // Required fields
    std::string store_id;
    models::CategoryCreate body;

    explicit CategoriesCreateRequest(std::string const& store_id, models::CategoryCreate const& body)
        : store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CategoriesListBasicRequest — Lists all categories with basic information
// GET /platform/admin/namespaces/{namespace}/categories/basic
struct CategoriesListBasicRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> store_id;
};

// CategoriesGetRequest — Retrieves a category by path
// GET /platform/admin/namespaces/{namespace}/categories/{categoryPath}
struct CategoriesGetRequest {
    // Required fields
    std::string category_path;

    explicit CategoriesGetRequest(std::string const& category_path)
        : category_path(category_path) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> store_id;
};

// CategoriesUpdateRequest — Updates a category
// PUT /platform/admin/namespaces/{namespace}/categories/{categoryPath}
struct CategoriesUpdateRequest {
    // Required fields
    std::string category_path;
    std::string store_id;
    models::CategoryUpdate body;

    explicit CategoriesUpdateRequest(std::string const& category_path, std::string const& store_id, models::CategoryUpdate const& body)
        : category_path(category_path), store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CategoriesDeleteRequest — Deletes a category by path
// DELETE /platform/admin/namespaces/{namespace}/categories/{categoryPath}
struct CategoriesDeleteRequest {
    // Required fields
    std::string category_path;
    std::string store_id;

    explicit CategoriesDeleteRequest(std::string const& category_path, std::string const& store_id)
        : category_path(category_path), store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CategoriesListChildrenRequest — Retrieves child categories by parent path
// GET /platform/admin/namespaces/{namespace}/categories/{categoryPath}/children
struct CategoriesListChildrenRequest {
    // Required fields
    std::string category_path;

    explicit CategoriesListChildrenRequest(std::string const& category_path)
        : category_path(category_path) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> store_id;
};

// CategoriesListDescendantsRequest — Retrieves all descendant categories by path
// GET /platform/admin/namespaces/{namespace}/categories/{categoryPath}/descendants
struct CategoriesListDescendantsRequest {
    // Required fields
    std::string category_path;

    explicit CategoriesListDescendantsRequest(std::string const& category_path)
        : category_path(category_path) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> store_id;
};

// CategoriesResource handles admin-scoped categories operations.
class CategoriesResource {
public:
    explicit CategoriesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CategoriesResource(CategoriesResource const&) = delete;
    CategoriesResource(CategoriesResource&&) = default;
    auto operator=(CategoriesResource const&) -> CategoriesResource& = delete;
    auto operator=(CategoriesResource&&) -> CategoriesResource& = default;
    ~CategoriesResource() = default;

    /// list — Retrieves root categories
    ///
    /// Retrieves root categories for the specified store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CATEGORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store ID to query. Defaults to the published store ID when not specified.
    ///
    /// GET /platform/admin/namespaces/{namespace}/categories
    [[nodiscard]] auto list(
        CategoriesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::FullCategoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::FullCategoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/categories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::FullCategoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a category
    ///
    /// Creates a category identified by a slash-delimited path. Categories support localized display names.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CATEGORY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store ID to add the category to. Defaults to the published store ID when not specified.
    ///
    /// POST /platform/admin/namespaces/{namespace}/categories
    [[nodiscard]] auto create(
        CategoriesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullCategoryInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullCategoryInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/categories");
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
                return nlohmann::json::parse(resp.body).get<models::FullCategoryInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_basic — Lists all categories with basic information
    ///
    /// Lists all categories in the store ordered by category path.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CATEGORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store ID to query. Defaults to the published store ID when not specified.
    ///
    /// GET /platform/admin/namespaces/{namespace}/categories/basic
    [[nodiscard]] auto list_basic(
        CategoriesListBasicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BasicCategoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BasicCategoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/categories/basic");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BasicCategoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a category by path
    ///
    /// Retrieves a category by its path.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CATEGORY [READ]
    ///
    /// Request fields:
    ///
    /// - `categoryPath`: URL-encoded category path.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store ID to query. Defaults to the published store ID when not specified.
    ///
    /// GET /platform/admin/namespaces/{namespace}/categories/{categoryPath}
    [[nodiscard]] auto get(
        CategoriesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullCategoryInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullCategoryInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/categories/{categoryPath}");
            builder = builder.with_path_param("categoryPath", req.category_path);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::FullCategoryInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a category
    ///
    /// Updates a category's localized display names.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CATEGORY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `categoryPath`: URL-encoded category path.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store ID to update in. Defaults to the published store ID when not specified.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/categories/{categoryPath}
    [[nodiscard]] auto update(
        CategoriesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullCategoryInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullCategoryInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/categories/{categoryPath}");
            builder = builder.with_path_param("categoryPath", req.category_path);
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
                return nlohmann::json::parse(resp.body).get<models::FullCategoryInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a category by path
    ///
    /// Deletes a category by its path.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CATEGORY [DELETE]
    ///
    /// Request fields:
    ///
    /// - `categoryPath`: URL-encoded category path.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store ID to delete from. Defaults to the published store ID when not specified.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/categories/{categoryPath}
    [[nodiscard]] auto delete_(
        CategoriesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullCategoryInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullCategoryInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/categories/{categoryPath}");
            builder = builder.with_path_param("categoryPath", req.category_path);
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
                return nlohmann::json::parse(resp.body).get<models::FullCategoryInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_children — Retrieves child categories by parent path
    ///
    /// Retrieves direct child categories of the specified parent category path.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CATEGORY [READ]
    ///
    /// Request fields:
    ///
    /// - `categoryPath`: URL-encoded parent category path.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store ID to query. Defaults to the published store ID when not specified.
    ///
    /// GET /platform/admin/namespaces/{namespace}/categories/{categoryPath}/children
    [[nodiscard]] auto list_children(
        CategoriesListChildrenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::FullCategoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::FullCategoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/categories/{categoryPath}/children");
            builder = builder.with_path_param("categoryPath", req.category_path);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::FullCategoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_descendants — Retrieves all descendant categories by path
    ///
    /// Retrieves all descendant categories of the specified ancestor category path.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CATEGORY [READ]
    ///
    /// Request fields:
    ///
    /// - `categoryPath`: URL-encoded ancestor category path.
    /// - `namespace`: Game namespace
    /// - `storeId`: Store ID to query. Defaults to the published store ID when not specified.
    ///
    /// GET /platform/admin/namespaces/{namespace}/categories/{categoryPath}/descendants
    [[nodiscard]] auto list_descendants(
        CategoriesListDescendantsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::FullCategoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::FullCategoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/categories/{categoryPath}/descendants");
            builder = builder.with_path_param("categoryPath", req.category_path);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::FullCategoryInfo>>();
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

#endif // !ACCELBYTE_PLATFORM_CATEGORIES_RESOURCE_H_