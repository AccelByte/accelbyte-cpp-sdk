// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_STAGING_CONTENT_RESOURCE_H_
#define ACCELBYTE_UGC_STAGING_CONTENT_RESOURCE_H_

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

namespace admin {

// StagingContentListRequest — Lists staging content pending approval
// GET /ugc/v2/admin/namespaces/{namespace}/staging-contents
struct StagingContentListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
};

// StagingContentGetRequest — Retrieves a staging content entry by ID
// GET /ugc/v2/admin/namespaces/{namespace}/staging-contents/{contentId}
struct StagingContentGetRequest {
    // Required fields
    std::string content_id;

    explicit StagingContentGetRequest(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StagingContentApproveRequest — Approves or rejects a staging content entry
// POST /ugc/v2/admin/namespaces/{namespace}/staging-contents/{contentId}/approve
struct StagingContentApproveRequest {
    // Required fields
    std::string content_id;
    models::ModelsApproveStagingContentRequest body;

    explicit StagingContentApproveRequest(std::string const& content_id, models::ModelsApproveStagingContentRequest const& body)
        : content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StagingContentListUserRequest — Lists staging content for a user pending approval
// GET /ugc/v2/admin/namespaces/{namespace}/users/{userId}/staging-contents
struct StagingContentListUserRequest {
    // Required fields
    std::string user_id;

    explicit StagingContentListUserRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
};

// StagingContentResource handles admin-scoped staging-content operations.
class StagingContentResource {
public:
    explicit StagingContentResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StagingContentResource(StagingContentResource const&) = delete;
    StagingContentResource(StagingContentResource&&) = default;
    auto operator=(StagingContentResource const&) -> StagingContentResource& = delete;
    auto operator=(StagingContentResource&&) -> StagingContentResource& = default;
    ~StagingContentResource() = default;

    /// list — Lists staging content pending approval
    ///
    /// Lists staging content that requires admin approval. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort query result available value: - createdTime - createdTime:desc - createdTime:asc - updatedTime - updatedTime:desc - updatedTime:asc
    /// - `status`: Filter by content status [*PENDING*, *REJECTED*]
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/staging-contents
    [[nodiscard]] auto list(
        StagingContentListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedListStagingContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedListStagingContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/staging-contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedListStagingContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a staging content entry by ID
    ///
    /// Get staging content by ID
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the staging content.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/staging-contents/{contentId}
    [[nodiscard]] auto get(
        StagingContentGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsStagingContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsStagingContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/staging-contents/{contentId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsStagingContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// approve — Approves or rejects a staging content entry
    ///
    /// Approves or rejects a staging content entry. Approved content is visible to all players; rejected content remains in the staging area.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CONTENT:APPROVAL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the staging content.
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v2/admin/namespaces/{namespace}/staging-contents/{contentId}/approve
    [[nodiscard]] auto approve(
        StagingContentApproveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsStagingContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsStagingContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/staging-contents/{contentId}/approve");
            builder = builder.with_path_param("contentId", req.content_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsStagingContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_user — Lists staging content for a user pending approval
    ///
    /// Lists a user's staging content that requires admin approval. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort query result available value: - createdTime - createdTime:desc - createdTime:asc - updatedTime - updatedTime:desc - updatedTime:asc
    /// - `status`: Filter by content status [*PENDING*, *REJECTED*]
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/users/{userId}/staging-contents
    [[nodiscard]] auto list_user(
        StagingContentListUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedListStagingContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedListStagingContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/staging-contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedListStagingContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_STAGING_CONTENT_RESOURCE_H_