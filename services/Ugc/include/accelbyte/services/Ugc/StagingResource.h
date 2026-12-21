// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_STAGING_RESOURCE_H_
#define ACCELBYTE_UGC_STAGING_RESOURCE_H_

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

// StagingListRequest — Lists staging content for a user
// GET /ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents
struct StagingListRequest {
    // Required fields
    std::string user_id;

    explicit StagingListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
};

// StagingGetRequest — Retrieves a staging content entry by ID
// GET /ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents/{contentId}
struct StagingGetRequest {
    // Required fields
    std::string content_id;
    std::string user_id;

    explicit StagingGetRequest(std::string const& content_id, std::string const& user_id)
        : content_id(content_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StagingUpdateRequest — Updates a staging content entry
// PUT /ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents/{contentId}
struct StagingUpdateRequest {
    // Required fields
    std::string content_id;
    std::string user_id;
    models::ModelsUpdateStagingContentRequest body;

    explicit StagingUpdateRequest(std::string const& content_id, std::string const& user_id, models::ModelsUpdateStagingContentRequest const& body)
        : content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StagingDeleteRequest — Deletes a user staging content entry by ID
// DELETE /ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents/{contentId}
struct StagingDeleteRequest {
    // Required fields
    std::string content_id;
    std::string user_id;

    explicit StagingDeleteRequest(std::string const& content_id, std::string const& user_id)
        : content_id(content_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StagingResource handles public-scoped staging operations.
class StagingResource {
public:
    explicit StagingResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StagingResource(StagingResource const&) = delete;
    StagingResource(StagingResource&&) = default;
    auto operator=(StagingResource const&) -> StagingResource& = delete;
    auto operator=(StagingResource&&) -> StagingResource& = default;
    ~StagingResource() = default;

    /// list — Lists staging content for a user
    ///
    /// Lists staging content for a user. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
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
    /// GET /ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents
    [[nodiscard]] auto list(
        StagingListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedListStagingContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedListStagingContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents");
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

    /// get — Retrieves a staging content entry by ID
    ///
    /// Get user staging content by ID
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents/{contentId}
    [[nodiscard]] auto get(
        StagingGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsStagingContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsStagingContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents/{contentId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

    /// update — Updates a staging content entry
    ///
    /// Update staging content
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents/{contentId}
    [[nodiscard]] auto update(
        StagingUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsStagingContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsStagingContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents/{contentId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

    /// delete — Deletes a user staging content entry by ID
    ///
    /// Delete user staging content by ID
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents/{contentId}
    [[nodiscard]] auto delete_(
        StagingDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/staging-contents/{contentId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_STAGING_RESOURCE_H_