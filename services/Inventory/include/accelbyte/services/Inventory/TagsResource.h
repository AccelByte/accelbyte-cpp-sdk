// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_INVENTORY_TAGS_RESOURCE_H_
#define ACCELBYTE_INVENTORY_TAGS_RESOURCE_H_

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

// TagsListRequest — Lists tags
// GET /inventory/v1/public/namespaces/{namespace}/tags
struct TagsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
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
    /// Lists tags in the namespace. The response uses the standard paginated format.
    ///
    /// Required permission: NAMESPACE:{namespace}:INVENTORY:TAG [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Field and direction used to sort the returned tags. Defaults to `createdAt`.
    ///
    /// GET /inventory/v1/public/namespaces/{namespace}/tags
    [[nodiscard]] auto list(
        TagsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListTagsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListTagsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/public/namespaces/{namespace}/tags");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListTagsResp>();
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
// GET /inventory/v1/admin/namespaces/{namespace}/tags
struct TagsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> owner;
    std::optional<std::string> sort_by;
};

// TagsCreateRequest — Creates a tag
// POST /inventory/v1/admin/namespaces/{namespace}/tags
struct TagsCreateRequest {
    // Required fields
    models::ApimodelsCreateTagReq body;

    explicit TagsCreateRequest(models::ApimodelsCreateTagReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TagsDeleteRequest — Deletes a tag
// DELETE /inventory/v1/admin/namespaces/{namespace}/tags/{tagName}
struct TagsDeleteRequest {
    // Required fields
    std::string tag_name;

    explicit TagsDeleteRequest(std::string const& tag_name)
        : tag_name(tag_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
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
    /// Lists tags in the namespace. Results use standard offset-based pagination. You can filter them by owner.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:TAG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `owner`: Owner filter for the returned tags. Valid values are `SERVER` and `CLIENT`.
    /// - `sortBy`: Sort order for the results. Valid values are `createdAt`, `createdAt:asc`, `createdAt:desc`, `name`, `name:asc`, and `name:desc`. Defaults to `createdAt`.
    ///
    /// GET /inventory/v1/admin/namespaces/{namespace}/tags
    [[nodiscard]] auto list(
        TagsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsListTagsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsListTagsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/tags");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.owner.has_value())
                builder = builder.with_query_param("owner", req.owner.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsListTagsResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a tag
    ///
    /// Creates a new tag in the namespace. The tag name must be unique within the namespace, and you can call this operation safely even if the tag already exists.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:TAG [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /inventory/v1/admin/namespaces/{namespace}/tags
    [[nodiscard]] auto create(
        TagsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsCreateTagResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsCreateTagResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/tags");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsCreateTagResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a tag
    ///
    /// Deletes the specified tag from the namespace. If the tag does not exist in the namespace, the operation returns `404 Not Found`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INVENTORY:TAG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `tagName`: Name of the tag to delete.
    ///
    /// DELETE /inventory/v1/admin/namespaces/{namespace}/tags/{tagName}
    [[nodiscard]] auto delete_(
        TagsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/inventory/v1/admin/namespaces/{namespace}/tags/{tagName}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("tagName", req.tag_name);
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

#endif // !ACCELBYTE_INVENTORY_TAGS_RESOURCE_H_