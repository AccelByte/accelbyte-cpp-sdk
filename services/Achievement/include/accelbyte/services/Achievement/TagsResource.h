// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_ACHIEVEMENT_TAGS_RESOURCE_H_
#define ACCELBYTE_ACHIEVEMENT_TAGS_RESOURCE_H_

#include "models/AchievementModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::achievement {

// TagsListRequest — Lists tags
// GET /achievement/v1/public/namespaces/{namespace}/tags
struct TagsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// TagsResource handles public-scoped tags operations.
class TagsResource {
public:
    explicit TagsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TagsResource(TagsResource const&) = delete;
    TagsResource(TagsResource&&) = default;
    auto operator=(TagsResource const&) -> TagsResource& = delete;
    auto operator=(TagsResource&&) -> TagsResource& = default;
    ~TagsResource() = default;

    /// list — Lists tags
    ///
    /// Lists achievement tags in the namespace. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Tag name filter.
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Default: `name:asc`. Valid values: `name`, `name:asc`, `name:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`.
    ///
    /// GET /achievement/v1/public/namespaces/{namespace}/tags
    [[nodiscard]] auto list(
        TagsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedTagResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedTagResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/tags");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedTagResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// TagsListRequest — Lists tags
// GET /achievement/v1/admin/namespaces/{namespace}/tags
struct TagsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// TagsResource handles admin-scoped tags operations.
class TagsResource {
public:
    explicit TagsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TagsResource(TagsResource const&) = delete;
    TagsResource(TagsResource&&) = default;
    auto operator=(TagsResource const&) -> TagsResource& = delete;
    auto operator=(TagsResource&&) -> TagsResource& = default;
    ~TagsResource() = default;

    /// list — Lists tags
    ///
    /// Lists achievement tags in the namespace. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Tag name filter.
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Default: `name:asc`. Valid values: `name`, `name:asc`, `name:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`.
    ///
    /// GET /achievement/v1/admin/namespaces/{namespace}/tags
    [[nodiscard]] auto list(
        TagsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedTagResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedTagResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/tags");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedTagResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::achievement

#endif // !ACCELBYTE_ACHIEVEMENT_TAGS_RESOURCE_H_