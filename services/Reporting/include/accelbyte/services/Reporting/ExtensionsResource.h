// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_REPORTING_EXTENSIONS_RESOURCE_H_
#define ACCELBYTE_REPORTING_EXTENSIONS_RESOURCE_H_

#include "models/ReportingModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::reporting {

namespace admin {

// ExtensionsListActionsRequest — Retrieves all auto moderation actions
// GET /reporting/v1/admin/extensionActions
struct ExtensionsListActionsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ExtensionsCreateActionRequest — Creates an auto moderation action
// POST /reporting/v1/admin/extensionActions
struct ExtensionsCreateActionRequest {
    // Required fields
    models::RestapiActionApiRequest body;

    explicit ExtensionsCreateActionRequest(models::RestapiActionApiRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ExtensionsListCategoriesRequest — Retrieves all extension categories
// GET /reporting/v1/admin/extensionCategories
struct ExtensionsListCategoriesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> order;
    std::optional<std::string> sort_by;
};

// ExtensionsCreateCategoryRequest — Creates an extension category
// POST /reporting/v1/admin/extensionCategories
struct ExtensionsCreateCategoryRequest {
    // Required fields
    models::RestapiExtensionCategoryApiRequest body;

    explicit ExtensionsCreateCategoryRequest(models::RestapiExtensionCategoryApiRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ExtensionsResource handles admin-scoped extensions operations.
class ExtensionsResource {
public:
    explicit ExtensionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ExtensionsResource(ExtensionsResource const&) = delete;
    ExtensionsResource(ExtensionsResource&&) = default;
    auto operator=(ExtensionsResource const&) -> ExtensionsResource& = delete;
    auto operator=(ExtensionsResource&&) -> ExtensionsResource& = default;
    ~ExtensionsResource() = default;

    /// list_actions — Retrieves all auto moderation actions
    ///
    /// Returns all auto moderation actions available in the system.
    ///
    /// Required permission: ADMIN:REPORTINGCONFIG [READ]
    ///
    /// GET /reporting/v1/admin/extensionActions
    [[nodiscard]] auto list_actions(
        ExtensionsListActionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiActionListApiResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiActionListApiResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/extensionActions");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiActionListApiResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_action — Creates an auto moderation action
    ///
    /// Creates a new auto moderation action in the system.
    ///
    /// Required permission: ADMIN:REPORTINGCONFIG [CREATE]
    ///
    /// POST /reporting/v1/admin/extensionActions
    [[nodiscard]] auto create_action(
        ExtensionsCreateActionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiActionApiResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiActionApiResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/extensionActions");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiActionApiResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_categories — Retrieves all extension categories
    ///
    /// Returns all extension categories, optionally filtered by name.
    ///
    /// Required permission: ADMIN:REPORTINGCONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `order`: Sort order for results. Valid values: asc or desc. Defaults to asc.
    /// - `sortBy`: Sort field for results. Valid values: extensionCategory or extensionCategoryName. Defaults to extensionCategory.
    ///
    /// GET /reporting/v1/admin/extensionCategories
    [[nodiscard]] auto list_categories(
        ExtensionsListCategoriesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiExtensionCategoryListApiResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiExtensionCategoryListApiResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/extensionCategories");
            builder = builder.with_bearer_token();
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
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
                return nlohmann::json::parse(resp.body).get<models::RestapiExtensionCategoryListApiResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_category — Creates an extension category
    ///
    /// Creates a new extension category in the system.
    ///
    /// Required permission: ADMIN:REPORTINGCONFIG [CREATE]
    ///
    /// POST /reporting/v1/admin/extensionCategories
    [[nodiscard]] auto create_category(
        ExtensionsCreateCategoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiExtensionCategoryApiResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiExtensionCategoryApiResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/extensionCategories");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiExtensionCategoryApiResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::reporting

#endif // !ACCELBYTE_REPORTING_EXTENSIONS_RESOURCE_H_