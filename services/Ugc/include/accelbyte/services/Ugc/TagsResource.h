// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_TAGS_RESOURCE_H_
#define ACCELBYTE_UGC_TAGS_RESOURCE_H_

#include "models/UgcModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::ugc {

// TagsListRequest — Lists available tags in a namespace
// GET /ugc/v1/public/namespaces/{namespace}/tags
struct TagsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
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

    /// list — Lists available tags in a namespace
    ///
    /// Get available tags paginated
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/tags
    [[nodiscard]] auto list(
        TagsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGetTagResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGetTagResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/tags");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGetTagResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// TagsListRequest — Lists available tags in a namespace
// GET /ugc/v1/admin/namespaces/{namespace}/tags
struct TagsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// TagsCreateRequest — Creates a tag in the namespace
// POST /ugc/v1/admin/namespaces/{namespace}/tags
struct TagsCreateRequest {
    // Required fields
    models::ModelsCreateTagRequest body;

    explicit TagsCreateRequest(models::ModelsCreateTagRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TagsUpdateRequest — Updates an existing tag
// PUT /ugc/v1/admin/namespaces/{namespace}/tags/{tagId}
struct TagsUpdateRequest {
    // Required fields
    std::string tag_id;
    models::ModelsCreateTagRequest body;

    explicit TagsUpdateRequest(std::string const& tag_id, models::ModelsCreateTagRequest const& body)
        : tag_id(tag_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TagsDeleteRequest — Deletes a tag by ID
// DELETE /ugc/v1/admin/namespaces/{namespace}/tags/{tagId}
struct TagsDeleteRequest {
    // Required fields
    std::string tag_id;

    explicit TagsDeleteRequest(std::string const& tag_id)
        : tag_id(tag_id) {}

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

    /// list — Lists available tags in a namespace
    ///
    /// Get available tags paginated
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:UGCCONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/tags
    [[nodiscard]] auto list(
        TagsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGetTagResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGetTagResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/tags");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGetTagResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a tag in the namespace
    ///
    /// Creates a new tag
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:UGCCONFIG [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/admin/namespaces/{namespace}/tags
    [[nodiscard]] auto create(
        TagsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateTagResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateTagResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/tags");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateTagResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates an existing tag
    ///
    /// Update existing tag
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:UGCCONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `tagId`: Unique identifier of the tag to update.
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/tags/{tagId}
    [[nodiscard]] auto update(
        TagsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateTagResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateTagResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/tags/{tagId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("tagId", req.tag_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateTagResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a tag by ID
    ///
    /// Delete existing tag
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:UGCCONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `tagId`: Unique identifier of the tag to delete.
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/tags/{tagId}
    [[nodiscard]] auto delete_(
        TagsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/tags/{tagId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("tagId", req.tag_id);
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

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_TAGS_RESOURCE_H_