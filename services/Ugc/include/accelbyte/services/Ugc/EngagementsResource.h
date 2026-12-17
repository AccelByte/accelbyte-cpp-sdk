// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_ENGAGEMENTS_RESOURCE_H_
#define ACCELBYTE_UGC_ENGAGEMENTS_RESOURCE_H_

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

// EngagementsListContentFollowedRequest — Lists contents from followed creators
// GET /ugc/v1/public/namespaces/{namespace}/contents/followed
struct EngagementsListContentFollowedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// EngagementsListLikedRequest — Lists liked contents
// GET /ugc/v1/public/namespaces/{namespace}/contents/liked
struct EngagementsListLikedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> isofficial;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> orderby;
    std::optional<std::string> sortby;
    std::optional<std::string> subtype;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> type;
};

// EngagementsSetDownloadCountV1Request — Adds a unique download count to a content entry
// POST /ugc/v1/public/namespaces/{namespace}/contents/{contentId}/downloadcount
struct EngagementsSetDownloadCountV1Request {
    // Required fields
    std::string content_id;

    explicit EngagementsSetDownloadCountV1Request(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EngagementsLikeV1Request — Updates the like status for a content entry
// PUT /ugc/v1/public/namespaces/{namespace}/contents/{contentId}/like
struct EngagementsLikeV1Request {
    // Required fields
    std::string content_id;
    models::ModelsContentLikeRequest body;

    explicit EngagementsLikeV1Request(std::string const& content_id, models::ModelsContentLikeRequest const& body)
        : content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EngagementsListCreatorsFollowedRequest — Lists followed creators
// GET /ugc/v1/public/namespaces/{namespace}/users/followed
struct EngagementsListCreatorsFollowedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// EngagementsFollowRequest — Updates the follow status for a user
// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/follow
struct EngagementsFollowRequest {
    // Required fields
    std::string user_id;
    models::ModelsUserFollowRequest body;

    explicit EngagementsFollowRequest(std::string const& user_id, models::ModelsUserFollowRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EngagementsListFollowersRequest — Lists followers of a user
// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/followers
struct EngagementsListFollowersRequest {
    // Required fields
    std::string user_id;

    explicit EngagementsListFollowersRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// EngagementsListFollowedRequest — Lists users followed by a user
// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/following
struct EngagementsListFollowedRequest {
    // Required fields
    std::string user_id;

    explicit EngagementsListFollowedRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// EngagementsSetDownloadCountRequest — Adds a download count to a content entry
// POST /ugc/v2/public/namespaces/{namespace}/contents/{contentId}/downloadcount
struct EngagementsSetDownloadCountRequest {
    // Required fields
    std::string content_id;

    explicit EngagementsSetDownloadCountRequest(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EngagementsListDownloadersRequest — Lists users who downloaded a content entry
// GET /ugc/v2/public/namespaces/{namespace}/contents/{contentId}/downloader
struct EngagementsListDownloadersRequest {
    // Required fields
    std::string content_id;

    explicit EngagementsListDownloadersRequest(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> user_id;
};

// EngagementsListLikersRequest — Lists users who have liked a content entry
// GET /ugc/v2/public/namespaces/{namespace}/contents/{contentId}/like
struct EngagementsListLikersRequest {
    // Required fields
    std::string content_id;

    explicit EngagementsListLikersRequest(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// EngagementsLikeRequest — Updates the like status for a content entry
// PUT /ugc/v2/public/namespaces/{namespace}/contents/{contentId}/like
struct EngagementsLikeRequest {
    // Required fields
    std::string content_id;
    models::ModelsContentLikeRequest body;

    explicit EngagementsLikeRequest(std::string const& content_id, models::ModelsContentLikeRequest const& body)
        : content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EngagementsResource handles public-scoped engagements operations.
class EngagementsResource {
public:
    explicit EngagementsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    EngagementsResource(EngagementsResource const&) = delete;
    EngagementsResource(EngagementsResource&&) = default;
    auto operator=(EngagementsResource const&) -> EngagementsResource& = delete;
    auto operator=(EngagementsResource&&) -> EngagementsResource& = default;
    ~EngagementsResource() = default;

    /// list_content_followed — Lists contents from followed creators
    ///
    /// Lists content from users the current user follows. Use `limit` and `offset` to paginate results.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/contents/followed
    [[nodiscard]] auto list_content_followed(
        EngagementsListContentFollowedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents/followed");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_liked — Lists liked contents
    ///
    /// Lists UGC content liked by the current user. Supports advanced tag filtering with `&` (AND) and `|` (OR) operators and parentheses for priority; for example, `tags=red&(animal|wild)`. AND takes precedence over OR when parentheses are absent. Operands may be alphanumeric, underscore `_`, or dash `-`; operators are `&`, `|`, `(`, `)`. Tag values must be URL-encoded. Use `limit` and `offset` to paginate results.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `isofficial`: Filter content by official or community
    /// - `limit`: Number of results to return
    /// - `name`: Content name
    /// - `offset`: Number of results to skip for pagination
    /// - `orderby`: Sorting order: asc, desc. default=desc
    /// - `sortby`: Sorting criteria: name,download,like,date. default=date
    /// - `subtype`: Content subtype to filter by.
    /// - `tags`: Content tags to filter by.
    /// - `type`: Content type to filter by.
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/contents/liked
    [[nodiscard]] auto list_liked(
        EngagementsListLikedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents/liked");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.isofficial.has_value())
                builder = builder.with_query_param("isofficial", req.isofficial.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.orderby.has_value())
                builder = builder.with_query_param("orderby", req.orderby.value());
            if (req.sortby.has_value())
                builder = builder.with_query_param("sortby", req.sortby.value());
            if (req.subtype.has_value())
                builder = builder.with_query_param("subtype", req.subtype.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_download_count_v1 — Adds a unique download count to a content entry
    ///
    /// Records a unique download event for the specified content.
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content.
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/public/namespaces/{namespace}/contents/{contentId}/downloadcount
    [[nodiscard]] [[deprecated("Deprecated: use set_download_count() instead. This is API v1, an older version kept for compatibility.")]] auto set_download_count_v1(
        EngagementsSetDownloadCountV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAddDownloadCountResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAddDownloadCountResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents/{contentId}/downloadcount");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsAddDownloadCountResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// like_v1 — Updates the like status for a content entry
    ///
    /// Updates the like or unlike state for the specified content.
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ugc/v1/public/namespaces/{namespace}/contents/{contentId}/like
    [[nodiscard]] [[deprecated("Deprecated: use like() instead. This is API v1, an older version kept for compatibility.")]] auto like_v1(
        EngagementsLikeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentLikeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentLikeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents/{contentId}/like");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsContentLikeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_creators_followed — Lists followed creators
    ///
    /// Lists users followed by the current user. Use `limit` and `offset` to paginate results.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users/followed
    [[nodiscard]] auto list_creators_followed(
        EngagementsListCreatorsFollowedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedCreatorOverviewResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedCreatorOverviewResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/followed");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedCreatorOverviewResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// follow — Updates the follow status for a user
    ///
    /// Requires valid user token
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/follow
    [[nodiscard]] auto follow(
        EngagementsFollowRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserFollowResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserFollowResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/follow");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUserFollowResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_followers — Lists followers of a user
    ///
    /// Lists users who follow the specified creator. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/followers
    [[nodiscard]] auto list_followers(
        EngagementsListFollowersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedCreatorOverviewResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedCreatorOverviewResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/followers");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedCreatorOverviewResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_followed — Lists users followed by a user
    ///
    /// Lists users that the specified user follows. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/following
    [[nodiscard]] auto list_followed(
        EngagementsListFollowedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedCreatorOverviewResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedCreatorOverviewResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/following");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedCreatorOverviewResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_download_count — Adds a download count to a content entry
    ///
    /// Increments the download count for a content entry.
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v2/public/namespaces/{namespace}/contents/{contentId}/downloadcount
    [[nodiscard]] auto set_download_count(
        EngagementsSetDownloadCountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAddDownloadCountResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAddDownloadCountResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/contents/{contentId}/downloadcount");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsAddDownloadCountResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_downloaders — Lists users who downloaded a content entry
    ///
    /// Lists users who have downloaded the content using the v2 operation. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort the result.    available value: - *createdTime* - *createdTime:desc* - *createdTime:asc*
    /// - `userId`: AccelByte user ID
    ///
    /// GET /ugc/v2/public/namespaces/{namespace}/contents/{contentId}/downloader
    [[nodiscard]] auto list_downloaders(
        EngagementsListDownloadersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloaderResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloaderResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/contents/{contentId}/downloader");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloaderResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_likers — Lists users who have liked a content entry
    ///
    /// Lists users who have liked the content using the v2 operation. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order of query result available value:  - *createdTime* - *createdTime:desc* - *createdTime:asc*
    ///
    /// GET /ugc/v2/public/namespaces/{namespace}/contents/{contentId}/like
    [[nodiscard]] auto list_likers(
        EngagementsListLikersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentLikersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentLikersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/contents/{contentId}/like");
            builder = builder.with_path_param("contentId", req.content_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentLikersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// like — Updates the like status for a content entry
    ///
    /// Updates the like status for a content entry. Set to true to like or false to unlike.
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ugc/v2/public/namespaces/{namespace}/contents/{contentId}/like
    [[nodiscard]] auto like(
        EngagementsLikeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentLikeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentLikeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/contents/{contentId}/like");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsContentLikeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_ENGAGEMENTS_RESOURCE_H_