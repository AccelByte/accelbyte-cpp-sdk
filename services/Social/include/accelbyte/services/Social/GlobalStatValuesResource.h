// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SOCIAL_GLOBAL_STAT_VALUES_RESOURCE_H_
#define ACCELBYTE_SOCIAL_GLOBAL_STAT_VALUES_RESOURCE_H_

#include "models/SocialModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::social {

// GlobalStatValuesListRequest — Lists global stat items
// GET /social/v1/public/namespaces/{namespace}/globalstatitems
struct GlobalStatValuesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> stat_codes;
};

// GlobalStatValuesGetRequest — Retrieves a global stat item by stat code
// GET /social/v1/public/namespaces/{namespace}/globalstatitems/{statCode}
struct GlobalStatValuesGetRequest {
    // Required fields
    std::string stat_code;

    explicit GlobalStatValuesGetRequest(std::string const& stat_code)
        : stat_code(stat_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GlobalStatValuesResource handles public-scoped global-stat-values operations.
class GlobalStatValuesResource {
public:
    explicit GlobalStatValuesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GlobalStatValuesResource(GlobalStatValuesResource const&) = delete;
    GlobalStatValuesResource(GlobalStatValuesResource&&) = default;
    auto operator=(GlobalStatValuesResource const&) -> GlobalStatValuesResource& = delete;
    auto operator=(GlobalStatValuesResource&&) -> GlobalStatValuesResource& = default;
    ~GlobalStatValuesResource() = default;

    /// list — Lists global stat items
    ///
    /// Lists global stat items by pagination.
    ///
    /// Required permission: NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `statCodes`: Comma separated stat codes
    ///
    /// GET /social/v1/public/namespaces/{namespace}/globalstatitems
    [[nodiscard]] auto list(
        GlobalStatValuesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GlobalStatItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GlobalStatItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/globalstatitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.stat_codes.has_value())
                builder = builder.with_query_param("statCodes", req.stat_codes.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::GlobalStatItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a global stat item by stat code
    ///
    /// Retrieves a global stat item by its stat code.
    ///
    /// Required permission: NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The unique code identifying the global stat item.
    ///
    /// GET /social/v1/public/namespaces/{namespace}/globalstatitems/{statCode}
    [[nodiscard]] auto get(
        GlobalStatValuesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GlobalStatItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GlobalStatItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/globalstatitems/{statCode}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::GlobalStatItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// GlobalStatValuesListRequest — Lists global stat items
// GET /social/v1/admin/namespaces/{namespace}/globalstatitems
struct GlobalStatValuesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> stat_codes;
};

// GlobalStatValuesGetRequest — Retrieves a global stat item by stat code
// GET /social/v1/admin/namespaces/{namespace}/globalstatitems/{statCode}
struct GlobalStatValuesGetRequest {
    // Required fields
    std::string stat_code;

    explicit GlobalStatValuesGetRequest(std::string const& stat_code)
        : stat_code(stat_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GlobalStatValuesResource handles admin-scoped global-stat-values operations.
class GlobalStatValuesResource {
public:
    explicit GlobalStatValuesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GlobalStatValuesResource(GlobalStatValuesResource const&) = delete;
    GlobalStatValuesResource(GlobalStatValuesResource&&) = default;
    auto operator=(GlobalStatValuesResource const&) -> GlobalStatValuesResource& = delete;
    auto operator=(GlobalStatValuesResource&&) -> GlobalStatValuesResource& = default;
    ~GlobalStatValuesResource() = default;

    /// list — Lists global stat items
    ///
    /// Lists global stat items by pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `statCodes`: Comma separated stat codes
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/globalstatitems
    [[nodiscard]] auto list(
        GlobalStatValuesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GlobalStatItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GlobalStatItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/globalstatitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.stat_codes.has_value())
                builder = builder.with_query_param("statCodes", req.stat_codes.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::GlobalStatItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a global stat item by stat code
    ///
    /// Retrieves a global stat item by its stat code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The unique code identifying the global stat item.
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/globalstatitems/{statCode}
    [[nodiscard]] auto get(
        GlobalStatValuesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GlobalStatItemInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GlobalStatItemInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/globalstatitems/{statCode}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::GlobalStatItemInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::social

#endif // !ACCELBYTE_SOCIAL_GLOBAL_STAT_VALUES_RESOURCE_H_