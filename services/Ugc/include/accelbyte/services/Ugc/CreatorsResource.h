// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_CREATORS_RESOURCE_H_
#define ACCELBYTE_UGC_CREATORS_RESOURCE_H_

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

// CreatorsSearchRequest — Searches for creators in a namespace
// GET /ugc/v1/public/namespaces/{namespace}/users
struct CreatorsSearchRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> orderby;
    std::optional<std::string> sortby;
};

// CreatorsGetRequest — Retrieves stats for a creator including likes, followers, and following counts
// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}
struct CreatorsGetRequest {
    // Required fields
    std::string user_id;

    explicit CreatorsGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CreatorsResource handles public-scoped creators operations.
class CreatorsResource {
public:
    explicit CreatorsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CreatorsResource(CreatorsResource const&) = delete;
    CreatorsResource(CreatorsResource&&) = default;
    auto operator=(CreatorsResource const&) -> CreatorsResource& = delete;
    auto operator=(CreatorsResource&&) -> CreatorsResource& = default;
    ~CreatorsResource() = default;

    /// search — Searches for creators in a namespace
    ///
    /// Searches for creators in the namespace. Use `limit` and `offset` to paginate results.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `orderby`: Sorting order: asc, desc. default=desc
    /// - `sortby`: Sorting criteria: followCount, totalLikedContent. default=object id
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users
    [[nodiscard]] auto search(
        CreatorsSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedCreatorOverviewResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedCreatorOverviewResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.orderby.has_value())
                builder = builder.with_query_param("orderby", req.orderby.value());
            if (req.sortby.has_value())
                builder = builder.with_query_param("sortby", req.sortby.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedCreatorOverviewResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves stats for a creator including likes, followers, and following counts
    ///
    /// Public user can access without token or if token specified, requires valid user token
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}
    [[nodiscard]] auto get(
        CreatorsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreatorResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreatorResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreatorResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_CREATORS_RESOURCE_H_