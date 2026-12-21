// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SOCIAL_USER_STAT_CYCLES_RESOURCE_H_
#define ACCELBYTE_SOCIAL_USER_STAT_CYCLES_RESOURCE_H_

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

// UserStatCyclesListMyRequest — Lists the current user's stat cycle items for a cycle
// GET /social/v1/public/namespaces/{namespace}/users/me/statCycles/{cycleId}/statCycleitems
struct UserStatCyclesListMyRequest {
    // Required fields
    std::string cycle_id;

    explicit UserStatCyclesListMyRequest(std::string const& cycle_id)
        : cycle_id(cycle_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> stat_codes;
};

// UserStatCyclesListRequest — Lists a user's stat cycle items for a cycle
// GET /social/v1/public/namespaces/{namespace}/users/{userId}/statCycles/{cycleId}/statCycleitems
struct UserStatCyclesListRequest {
    // Required fields
    std::string cycle_id;
    std::string user_id;

    explicit UserStatCyclesListRequest(std::string const& cycle_id, std::string const& user_id)
        : cycle_id(cycle_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> stat_codes;
};

// UserStatCyclesResource handles public-scoped user-stat-cycles operations.
class UserStatCyclesResource {
public:
    explicit UserStatCyclesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserStatCyclesResource(UserStatCyclesResource const&) = delete;
    UserStatCyclesResource(UserStatCyclesResource&&) = default;
    auto operator=(UserStatCyclesResource const&) -> UserStatCyclesResource& = delete;
    auto operator=(UserStatCyclesResource&&) -> UserStatCyclesResource& = default;
    ~UserStatCyclesResource() = default;

    /// list_my — Lists the current user's stat cycle items for a cycle
    ///
    /// Lists stat cycle items for the current user in the specified cycle. Supports pagination, filtering by stat code, and sorting.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: The unique identifier of the stat cycle.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for results. Allowed values: `statCode`, `statCode:asc`, `statCode:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, `updatedAt:desc`. Sort fields combine with commas. Defaults to unsorted.
    /// - `statCodes`: Filters results to the specified stat codes.
    ///
    /// GET /social/v1/public/namespaces/{namespace}/users/me/statCycles/{cycleId}/statCycleitems
    [[nodiscard]] auto list_my(
        UserStatCyclesListMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserStatCycleItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserStatCycleItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/me/statCycles/{cycleId}/statCycleitems");
            builder = builder.with_path_param("cycleId", req.cycle_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.stat_codes.has_value()) {
                std::string joined;
                for (auto const& v : req.stat_codes.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("statCodes", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::UserStatCycleItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists a user's stat cycle items for a cycle
    ///
    /// Lists stat cycle items for the specified user in the specified cycle. Supports pagination, filtering by stat code, and sorting.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: The unique identifier of the stat cycle.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for results. Allowed values: `statCode`, `statCode:asc`, `statCode:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, `updatedAt:desc`. Sort fields combine with commas. Defaults to unsorted.
    /// - `statCodes`: Comma separated stat codes
    ///
    /// GET /social/v1/public/namespaces/{namespace}/users/{userId}/statCycles/{cycleId}/statCycleitems
    [[nodiscard]] auto list(
        UserStatCyclesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserStatCycleItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserStatCycleItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/statCycles/{cycleId}/statCycleitems");
            builder = builder.with_path_param("cycleId", req.cycle_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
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
                return nlohmann::json::parse(resp.body).get<models::UserStatCycleItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// UserStatCyclesListRequest — Lists a user's stat cycle items for a stat cycle
// GET /social/v1/admin/namespaces/{namespace}/users/{userId}/statCycles/{cycleId}/statCycleitems
struct UserStatCyclesListRequest {
    // Required fields
    std::string cycle_id;
    std::string user_id;

    explicit UserStatCyclesListRequest(std::string const& cycle_id, std::string const& user_id)
        : cycle_id(cycle_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_public;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> stat_codes;
};

// UserStatCyclesResource handles admin-scoped user-stat-cycles operations.
class UserStatCyclesResource {
public:
    explicit UserStatCyclesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserStatCyclesResource(UserStatCyclesResource const&) = delete;
    UserStatCyclesResource(UserStatCyclesResource&&) = default;
    auto operator=(UserStatCyclesResource const&) -> UserStatCyclesResource& = delete;
    auto operator=(UserStatCyclesResource&&) -> UserStatCyclesResource& = default;
    ~UserStatCyclesResource() = default;

    /// list — Lists a user's stat cycle items for a stat cycle
    ///
    /// Lists a user's stat cycle items for the specified stat cycle, returning paginated results. Use `limit` and `offset` to navigate pages.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: The unique identifier of the stat cycle.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `isPublic`: Filters results by visibility. When omitted, returns all stat items. Set to `false` to return only private stat items; set to `true` to return only public stat items.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for results. Allowed values: `statCode`, `statCode:asc`, `statCode:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, `updatedAt:desc`. Sort fields combine with commas. Defaults to unsorted.
    /// - `statCodes`: Comma separated stat codes
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/users/{userId}/statCycles/{cycleId}/statCycleitems
    [[nodiscard]] auto list(
        UserStatCyclesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserStatCycleItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserStatCycleItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/statCycles/{cycleId}/statCycleitems");
            builder = builder.with_path_param("cycleId", req.cycle_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.is_public.has_value())
                builder = builder.with_query_param("isPublic", req.is_public.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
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
                return nlohmann::json::parse(resp.body).get<models::UserStatCycleItemPagingSlicedResult>();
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

#endif // !ACCELBYTE_SOCIAL_USER_STAT_CYCLES_RESOURCE_H_