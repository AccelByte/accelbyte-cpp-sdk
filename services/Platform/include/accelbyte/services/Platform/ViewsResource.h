// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_VIEWS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_VIEWS_RESOURCE_H_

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

// ViewsListRequest — Lists all views for a user
// GET /platform/public/namespaces/{namespace}/users/{userId}/views
struct ViewsListRequest {
    // Required fields
    std::string user_id;

    explicit ViewsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language;
    std::optional<std::string> store_id;
};

// ViewsResource handles public-scoped views operations.
class ViewsResource {
public:
    explicit ViewsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ViewsResource(ViewsResource const&) = delete;
    ViewsResource(ViewsResource&&) = default;
    auto operator=(ViewsResource const&) -> ViewsResource& = delete;
    auto operator=(ViewsResource&&) -> ViewsResource& = default;
    ~ViewsResource() = default;

    /// list — Lists all views for a user
    ///
    /// Lists all store views available to a user. Users with PREVIEW permission can view draft views.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `language`: Language code for localized content.
    /// - `storeId`: Store to retrieve views from; defaults to the published store.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/views
    [[nodiscard]] auto list(
        ViewsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ViewInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ViewInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/views");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ViewInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ViewsListRequest — Lists all views in a store
// GET /platform/admin/namespaces/{namespace}/views
struct ViewsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> store_id;
};

// ViewsCreateRequest — Creates a view
// POST /platform/admin/namespaces/{namespace}/views
struct ViewsCreateRequest {
    // Required fields
    std::string store_id;
    models::ViewCreate body;

    explicit ViewsCreateRequest(std::string const& store_id, models::ViewCreate const& body)
        : store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ViewsGetRequest — Retrieves a view
// GET /platform/admin/namespaces/{namespace}/views/{viewId}
struct ViewsGetRequest {
    // Required fields
    std::string view_id;

    explicit ViewsGetRequest(std::string const& view_id)
        : view_id(view_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> store_id;
};

// ViewsUpdateRequest — Updates a view
// PUT /platform/admin/namespaces/{namespace}/views/{viewId}
struct ViewsUpdateRequest {
    // Required fields
    std::string view_id;
    std::string store_id;
    models::ViewUpdate body;

    explicit ViewsUpdateRequest(std::string const& view_id, std::string const& store_id, models::ViewUpdate const& body)
        : view_id(view_id), store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ViewsDeleteRequest — Deletes a view
// DELETE /platform/admin/namespaces/{namespace}/views/{viewId}
struct ViewsDeleteRequest {
    // Required fields
    std::string view_id;
    std::string store_id;

    explicit ViewsDeleteRequest(std::string const& view_id, std::string const& store_id)
        : view_id(view_id), store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ViewsResource handles admin-scoped views operations.
class ViewsResource {
public:
    explicit ViewsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ViewsResource(ViewsResource const&) = delete;
    ViewsResource(ViewsResource&&) = default;
    auto operator=(ViewsResource const&) -> ViewsResource& = delete;
    auto operator=(ViewsResource&&) -> ViewsResource& = default;
    ~ViewsResource() = default;

    /// list — Lists all views in a store
    ///
    /// Lists all views in the specified store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store to query. Defaults to the published store.
    ///
    /// GET /platform/admin/namespaces/{namespace}/views
    [[nodiscard]] auto list(
        ViewsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ListViewInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ListViewInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/views");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ListViewInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a view
    ///
    /// Creates a view in the specified store. Localization key restrictions: keys cannot contain '.' (e.g., 'data.2') or start with '$' (e.g., '$data').
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store to add the view to. Defaults to the draft store.
    ///
    /// POST /platform/admin/namespaces/{namespace}/views
    [[nodiscard]] auto create(
        ViewsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullViewInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullViewInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/views");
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
                return nlohmann::json::parse(resp.body).get<models::FullViewInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a view
    ///
    /// Retrieves a view by its identifier.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `viewId`: View identifier.
    /// - `storeId`: Store to query. Defaults to the published store.
    ///
    /// GET /platform/admin/namespaces/{namespace}/views/{viewId}
    [[nodiscard]] auto get(
        ViewsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullViewInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullViewInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/views/{viewId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("viewId", req.view_id);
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
                return nlohmann::json::parse(resp.body).get<models::FullViewInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a view
    ///
    /// Updates a view. Localization key restrictions: keys cannot contain '.' (e.g., 'data.2') or start with '$' (e.g., '$data').
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `viewId`: View identifier.
    /// - `storeId`: Store containing the view. Defaults to the draft store.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/views/{viewId}
    [[nodiscard]] auto update(
        ViewsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullViewInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullViewInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/views/{viewId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("viewId", req.view_id);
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
                return nlohmann::json::parse(resp.body).get<models::FullViewInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a view
    ///
    /// Deletes a view and all its related sections.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `viewId`: View identifier.
    /// - `storeId`: Store containing the view. Defaults to the draft store.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/views/{viewId}
    [[nodiscard]] auto delete_(
        ViewsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/views/{viewId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("viewId", req.view_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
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

#endif // !ACCELBYTE_PLATFORM_VIEWS_RESOURCE_H_