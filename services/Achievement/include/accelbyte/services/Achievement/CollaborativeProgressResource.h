// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_ACHIEVEMENT_COLLABORATIVE_PROGRESS_RESOURCE_H_
#define ACCELBYTE_ACHIEVEMENT_COLLABORATIVE_PROGRESS_RESOURCE_H_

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

// CollaborativeProgressListRequest — Lists global achievements
// GET /achievement/v1/public/namespaces/{namespace}/global/achievements
struct CollaborativeProgressListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> achievement_codes;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
    std::optional<std::vector<std::string>> tags;
};

// CollaborativeProgressListContributorsRequest — Lists global achievement contributors
// GET /achievement/v1/public/namespaces/{namespace}/global/achievements/{achievementCode}/contributors
struct CollaborativeProgressListContributorsRequest {
    // Required fields
    std::string achievement_code;

    explicit CollaborativeProgressListContributorsRequest(std::string const& achievement_code)
        : achievement_code(achievement_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// CollaborativeProgressListContributionsRequest — Lists user global achievement contributions
// GET /achievement/v1/public/namespaces/{namespace}/users/{userId}/global/achievements
struct CollaborativeProgressListContributionsRequest {
    // Required fields
    std::string user_id;

    explicit CollaborativeProgressListContributionsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> achievement_codes;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> tags;
};

// CollaborativeProgressClaimRewardRequest — Claims a global achievement reward
// POST /achievement/v1/public/namespaces/{namespace}/users/{userId}/global/achievements/{achievementCode}/claim
struct CollaborativeProgressClaimRewardRequest {
    // Required fields
    std::string achievement_code;
    std::string user_id;

    explicit CollaborativeProgressClaimRewardRequest(std::string const& achievement_code, std::string const& user_id)
        : achievement_code(achievement_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CollaborativeProgressResource handles public-scoped collaborative-progress operations.
class CollaborativeProgressResource {
public:
    explicit CollaborativeProgressResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CollaborativeProgressResource(CollaborativeProgressResource const&) = delete;
    CollaborativeProgressResource(CollaborativeProgressResource&&) = default;
    auto operator=(CollaborativeProgressResource const&) -> CollaborativeProgressResource& = delete;
    auto operator=(CollaborativeProgressResource&&) -> CollaborativeProgressResource& = default;
    ~CollaborativeProgressResource() = default;

    /// list — Lists global achievements
    ///
    /// Lists global achievements in the namespace, including achievements that are in progress or unlocked. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `achievementCodes`: Comma-separated achievement codes to filter by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Valid values: `achievedAt`, `achievedAt:asc`, `achievedAt:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`.
    /// - `status`: Filter by achievement status. Valid values: `in_progress`, `unlocked`.
    /// - `tags`: Tags used to filter global achievements.
    ///
    /// GET /achievement/v1/public/namespaces/{namespace}/global/achievements
    [[nodiscard]] auto list(
        CollaborativeProgressListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGlobalAchievementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGlobalAchievementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/global/achievements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.achievement_codes.has_value())
                builder = builder.with_query_param("achievementCodes", req.achievement_codes.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGlobalAchievementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_contributors — Lists global achievement contributors
    ///
    /// Lists contributors for a global achievement in the namespace. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to list contributors for.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Default: `contributedValue:desc`. Valid values: `contributedValue`, `contributedValue:asc`, `contributedValue:desc`.
    ///
    /// GET /achievement/v1/public/namespaces/{namespace}/global/achievements/{achievementCode}/contributors
    [[nodiscard]] auto list_contributors(
        CollaborativeProgressListContributorsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContributorResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContributorResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/global/achievements/{achievementCode}/contributors");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContributorResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_contributions — Lists user global achievement contributions
    ///
    /// Lists global achievements that the user has contributed to in the namespace. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `achievementCodes`: Comma-separated achievement codes to filter by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Default: `contributedValue:desc`. Valid values: `contributedValue`, `contributedValue:asc`, `contributedValue:desc`.
    /// - `tags`: Tags used to filter contributed global achievements.
    ///
    /// GET /achievement/v1/public/namespaces/{namespace}/users/{userId}/global/achievements
    [[nodiscard]] auto list_contributions(
        CollaborativeProgressListContributionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedUserContributionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedUserContributionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/users/{userId}/global/achievements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.achievement_codes.has_value())
                builder = builder.with_query_param("achievementCodes", req.achievement_codes.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedUserContributionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// claim_reward — Claims a global achievement reward
    ///
    /// Claims the reward for a global achievement. The user must unlock the achievement first and must be one of its contributors.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to claim the reward for.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /achievement/v1/public/namespaces/{namespace}/users/{userId}/global/achievements/{achievementCode}/claim
    [[nodiscard]] auto claim_reward(
        CollaborativeProgressClaimRewardRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/users/{userId}/global/achievements/{achievementCode}/claim");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

namespace admin {

// CollaborativeProgressListRequest — Lists global achievements
// GET /achievement/v1/admin/namespaces/{namespace}/global/achievements
struct CollaborativeProgressListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> achievement_codes;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
    std::optional<std::vector<std::string>> tags;
};

// CollaborativeProgressListContributorsRequest — Lists global achievement contributors
// GET /achievement/v1/admin/namespaces/{namespace}/global/achievements/{achievementCode}/contributors
struct CollaborativeProgressListContributorsRequest {
    // Required fields
    std::string achievement_code;

    explicit CollaborativeProgressListContributorsRequest(std::string const& achievement_code)
        : achievement_code(achievement_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// CollaborativeProgressResetRequest — Resets a global achievement
// DELETE /achievement/v1/admin/namespaces/{namespace}/global/achievements/{achievementCode}/reset
struct CollaborativeProgressResetRequest {
    // Required fields
    std::string achievement_code;

    explicit CollaborativeProgressResetRequest(std::string const& achievement_code)
        : achievement_code(achievement_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CollaborativeProgressListContributionsRequest — Lists user global achievement contributions
// GET /achievement/v1/admin/namespaces/{namespace}/users/{userId}/global/achievements
struct CollaborativeProgressListContributionsRequest {
    // Required fields
    std::string user_id;

    explicit CollaborativeProgressListContributionsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> achievement_codes;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> tags;
};

// CollaborativeProgressResource handles admin-scoped collaborative-progress operations.
class CollaborativeProgressResource {
public:
    explicit CollaborativeProgressResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CollaborativeProgressResource(CollaborativeProgressResource const&) = delete;
    CollaborativeProgressResource(CollaborativeProgressResource&&) = default;
    auto operator=(CollaborativeProgressResource const&) -> CollaborativeProgressResource& = delete;
    auto operator=(CollaborativeProgressResource&&) -> CollaborativeProgressResource& = default;
    ~CollaborativeProgressResource() = default;

    /// list — Lists global achievements
    ///
    /// Lists global achievements in the namespace, including achievements that are in progress or unlocked. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `achievementCodes`: Comma-separated achievement codes to filter by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Valid values: `achievedAt`, `achievedAt:asc`, `achievedAt:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`.
    /// - `status`: Filter by achievement status. Valid values: `in_progress`, `unlocked`.
    /// - `tags`: Tags used to filter global achievements.
    ///
    /// GET /achievement/v1/admin/namespaces/{namespace}/global/achievements
    [[nodiscard]] auto list(
        CollaborativeProgressListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGlobalAchievementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGlobalAchievementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/global/achievements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.achievement_codes.has_value())
                builder = builder.with_query_param("achievementCodes", req.achievement_codes.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGlobalAchievementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_contributors — Lists global achievement contributors
    ///
    /// Lists contributors for a global achievement in the namespace. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to list contributors for.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Default: `contributedValue:desc`. Valid values: `contributedValue`, `contributedValue:asc`, `contributedValue:desc`.
    ///
    /// GET /achievement/v1/admin/namespaces/{namespace}/global/achievements/{achievementCode}/contributors
    [[nodiscard]] auto list_contributors(
        CollaborativeProgressListContributorsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContributorResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContributorResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/global/achievements/{achievementCode}/contributors");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContributorResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset — Resets a global achievement
    ///
    /// [TEST FACILITY ONLY] Resets progress for the global achievement in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to reset.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /achievement/v1/admin/namespaces/{namespace}/global/achievements/{achievementCode}/reset
    [[nodiscard]] auto reset(
        CollaborativeProgressResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/global/achievements/{achievementCode}/reset");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

    /// list_contributions — Lists user global achievement contributions
    ///
    /// Lists global achievements that the user has contributed to in the namespace. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `achievementCodes`: Comma-separated achievement codes to filter by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Default: `contributedValue:desc`. Valid values: `contributedValue`, `contributedValue:asc`, `contributedValue:desc`.
    /// - `tags`: Tags used to filter contributed global achievements.
    ///
    /// GET /achievement/v1/admin/namespaces/{namespace}/users/{userId}/global/achievements
    [[nodiscard]] auto list_contributions(
        CollaborativeProgressListContributionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedUserContributionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedUserContributionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/users/{userId}/global/achievements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.achievement_codes.has_value())
                builder = builder.with_query_param("achievementCodes", req.achievement_codes.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedUserContributionResponse>();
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

#endif // !ACCELBYTE_ACHIEVEMENT_COLLABORATIVE_PROGRESS_RESOURCE_H_