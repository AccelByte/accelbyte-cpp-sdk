// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_TAGS_RESOURCE_H_
#define ACCELBYTE_IAM_TAGS_RESOURCE_H_

#include "models/IamModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::iam {

namespace admin {

// TagsListRequest — Queries account identifier tags
// GET /iam/v3/admin/namespaces/{namespace}/tags
struct TagsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> tag_name;
};

// TagsCreateRequest — Creates an account identifier tag
// POST /iam/v3/admin/namespaces/{namespace}/tags
struct TagsCreateRequest {
    // Required fields
    models::ModelTagCreateRequest body;

    explicit TagsCreateRequest(models::ModelTagCreateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TagsUpdateRequest — Updates an account identifier tag
// PUT /iam/v3/admin/namespaces/{namespace}/tags/{tagId}
struct TagsUpdateRequest {
    // Required fields
    std::string tag_id;
    models::ModelTagUpdateRequest body;

    explicit TagsUpdateRequest(std::string const& tag_id, models::ModelTagUpdateRequest const& body)
        : tag_id(tag_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TagsDeleteRequest — Deletes an account identifier tag
// DELETE /iam/v3/admin/namespaces/{namespace}/tags/{tagId}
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

    /// list — Queries account identifier tags
    ///
    /// Retrieves account identifier tags for the namespace. Filter results by tag name using partial matching. Supports offset-based pagination using the limit and offset parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACCOUNT:TAGS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `tagName`: Tag name to filter by. Supports partial matching.
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/tags
    [[nodiscard]] auto list(
        TagsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonTagsGetResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonTagsGetResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/tags");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.tag_name.has_value())
                builder = builder.with_query_param("tagName", req.tag_name.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AccountcommonTagsGetResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an account identifier tag
    ///
    /// Creates a new account identifier tag for identifying and categorizing user accounts.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACCOUNT:TAGS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/tags
    [[nodiscard]] auto create(
        TagsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonTagResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonTagResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/tags");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonTagResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates an account identifier tag
    ///
    /// Updates the details of the specified account identifier tag.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACCOUNT:TAGS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `tagId`: Tag ID, should follow UUID version 4 without hyphen
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/tags/{tagId}
    [[nodiscard]] auto update(
        TagsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonTagResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonTagResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/tags/{tagId}");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonTagResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an account identifier tag
    ///
    /// Deletes the specified account identifier tag.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACCOUNT:TAGS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `tagId`: Tag ID, should follow UUID version 4 without hyphen
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/tags/{tagId}
    [[nodiscard]] auto delete_(
        TagsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/tags/{tagId}");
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

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_TAGS_RESOURCE_H_