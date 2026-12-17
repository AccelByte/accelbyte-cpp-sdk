// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SEASON_PASS_PROGRESS_RESOURCE_H_
#define ACCELBYTE_SEASON_PASS_PROGRESS_RESOURCE_H_

#include "models/SeasonPassModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::season_pass {

// ProgressGetCurrentSeasonRequest — Retrieves the current user's season data
// GET /seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/current/data
struct ProgressGetCurrentSeasonRequest {
    // Required fields
    std::string user_id;

    explicit ProgressGetCurrentSeasonRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressClaimRewardsRequest — Claims a tier reward
// POST /seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/current/rewards
struct ProgressClaimRewardsRequest {
    // Required fields
    std::string user_id;
    models::UserRewardClaim body;

    explicit ProgressClaimRewardsRequest(std::string const& user_id, models::UserRewardClaim const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressBulkClaimRewardsRequest — Claims all remaining tier rewards
// POST /seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/current/rewards/bulk
struct ProgressBulkClaimRewardsRequest {
    // Required fields
    std::string user_id;

    explicit ProgressBulkClaimRewardsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressGetSeasonRequest — Retrieves a user's data for a specific season
// GET /seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/{seasonId}/data
struct ProgressGetSeasonRequest {
    // Required fields
    std::string season_id;
    std::string user_id;

    explicit ProgressGetSeasonRequest(std::string const& season_id, std::string const& user_id)
        : season_id(season_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressResource handles public-scoped progress operations.
class ProgressResource {
public:
    explicit ProgressResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ProgressResource(ProgressResource const&) = delete;
    ProgressResource(ProgressResource&&) = default;
    auto operator=(ProgressResource const&) -> ProgressResource& = delete;
    auto operator=(ProgressResource&&) -> ProgressResource& = default;
    ~ProgressResource() = default;

    /// get_current_season — Retrieves the current user's season data
    ///
    /// Retrieves the current season data for the user. Auto-enrolls the user if no active user season exists but a published season is active.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/current/data
    [[nodiscard]] auto get_current_season(
        ProgressGetCurrentSeasonRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClaimableUserSeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClaimableUserSeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/current/data");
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
                return nlohmann::json::parse(resp.body).get<models::ClaimableUserSeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// claim_rewards — Claims a tier reward
    ///
    /// Claims a reward for the specified tier in the current season.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/current/rewards
    [[nodiscard]] auto claim_rewards(
        ProgressClaimRewardsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClaimableRewards, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClaimableRewards, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/current/rewards");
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
                return nlohmann::json::parse(resp.body).get<models::ClaimableRewards>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_claim_rewards — Claims all remaining tier rewards
    ///
    /// Claims all unclaimed rewards across all tiers in the current season.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/current/rewards/bulk
    [[nodiscard]] auto bulk_claim_rewards(
        ProgressBulkClaimRewardsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClaimableRewards, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClaimableRewards, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/current/rewards/bulk");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ClaimableRewards>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_season — Retrieves a user's data for a specific season
    ///
    /// Retrieves season data for the specified user and season.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/{seasonId}/data
    [[nodiscard]] auto get_season(
        ProgressGetSeasonRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClaimableUserSeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClaimableUserSeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/public/namespaces/{namespace}/users/{userId}/seasons/{seasonId}/data");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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
                return nlohmann::json::parse(resp.body).get<models::ClaimableUserSeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ProgressGetBulkRequest — Retrieves current season progression for a batch of users
// POST /seasonpass/admin/namespaces/{namespace}/seasons/current/users/bulk/progression
struct ProgressGetBulkRequest {
    // Required fields
    models::BulkUserProgressionRequest body;

    explicit ProgressGetBulkRequest(models::BulkUserProgressionRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressListParticipatedSeasonsRequest — Retrieves a user's participated season data
// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons
struct ProgressListParticipatedSeasonsRequest {
    // Required fields
    std::string user_id;

    explicit ProgressListParticipatedSeasonsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// ProgressGrantExperienceRequest — Grants experience points to a user
// POST /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/exp
struct ProgressGrantExperienceRequest {
    // Required fields
    std::string user_id;
    models::UserExpGrant body;

    explicit ProgressGrantExperienceRequest(std::string const& user_id, models::UserExpGrant const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressCheckSeasonOwnershipRequest — Checks ownership of any season pass
// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/passes/ownership/any
struct ProgressCheckSeasonOwnershipRequest {
    // Required fields
    std::string user_id;

    explicit ProgressCheckSeasonOwnershipRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> pass_codes;
};

// ProgressGetRequest — Retrieves the current user's season progression
// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/progression
struct ProgressGetRequest {
    // Required fields
    std::string user_id;

    explicit ProgressGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressResetRequest — Resets user data in the current season
// DELETE /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/reset
struct ProgressResetRequest {
    // Required fields
    std::string user_id;

    explicit ProgressResetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressGetExperienceHistoryRequest — Lists a user's season experience acquisition history
// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/exp/history
struct ProgressGetExperienceHistoryRequest {
    // Required fields
    std::string user_id;

    explicit ProgressGetExperienceHistoryRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> from;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> season_id;
    std::optional<std::string> source;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> to;
};

// ProgressListExperienceHistoryTagsRequest — Lists reason tags for a user's experience history
// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/exp/history/tags
struct ProgressListExperienceHistoryTagsRequest {
    // Required fields
    std::string user_id;

    explicit ProgressListExperienceHistoryTagsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> season_id;
};

// ProgressGetSeasonRequest — Retrieves a user's data for a specific season
// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/{seasonId}/data
struct ProgressGetSeasonRequest {
    // Required fields
    std::string season_id;
    std::string user_id;

    explicit ProgressGetSeasonRequest(std::string const& season_id, std::string const& user_id)
        : season_id(season_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressResource handles admin-scoped progress operations.
class ProgressResource {
public:
    explicit ProgressResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ProgressResource(ProgressResource const&) = delete;
    ProgressResource(ProgressResource&&) = default;
    auto operator=(ProgressResource const&) -> ProgressResource& = delete;
    auto operator=(ProgressResource&&) -> ProgressResource& = default;
    ~ProgressResource() = default;

    /// get_bulk — Retrieves current season progression for a batch of users
    ///
    /// Retrieves the current season progression for a batch of users. Excludes publisher namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/seasons/current/users/bulk/progression
    [[nodiscard]] auto get_bulk(
        ProgressGetBulkRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::UserSeasonSummary>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::UserSeasonSummary>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/current/users/bulk/progression");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::UserSeasonSummary>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_participated_seasons — Retrieves a user's participated season data
    ///
    /// Retrieves season data for seasons the user has participated in. Excludes publisher namespaces. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons
    [[nodiscard]] auto list_participated_seasons(
        ProgressListParticipatedSeasonsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ListUserSeasonInfoPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ListUserSeasonInfoPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons");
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
                return nlohmann::json::parse(resp.body).get<models::ListUserSeasonInfoPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant_experience — Grants experience points to a user
    ///
    /// Grants experience points to a user in the current season. Auto-enrolls the user if no active user season exists but a published season is active.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/exp
    [[nodiscard]] auto grant_experience(
        ProgressGrantExperienceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserSeasonSummary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserSeasonSummary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/exp");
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
                return nlohmann::json::parse(resp.body).get<models::UserSeasonSummary>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_season_ownership — Checks ownership of any season pass
    ///
    /// Checks whether the user owns any of the specified pass codes in the current season. Intended for internal service communication only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `passCodes`: List of pass codes to check ownership for.
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/passes/ownership/any
    [[nodiscard]] auto check_season_ownership(
        ProgressCheckSeasonOwnershipRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Ownership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Ownership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/passes/ownership/any");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.pass_codes.has_value()) {
                std::string joined;
                for (auto const& v : req.pass_codes.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("passCodes", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::Ownership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves the current user's season progression
    ///
    /// Retrieves the current season progression for the specified user. Excludes publisher namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/progression
    [[nodiscard]] auto get(
        ProgressGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserSeasonSummary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserSeasonSummary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/progression");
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
                return nlohmann::json::parse(resp.body).get<models::UserSeasonSummary>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset — Resets user data in the current season
    ///
    /// Resets a user's data in the current season. Rewarded entitlements are not revoked. Available in test environments only; not permitted in live namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/reset
    [[nodiscard]] auto reset(
        ProgressResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/reset");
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

    /// get_experience_history — Lists a user's season experience acquisition history
    ///
    /// Lists the user's experience acquisition history. Defaults to the current active season. Excludes publisher namespaces. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `from`: Section active range time start , using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `seasonId`: If not provide, will query current season
    /// - `source`: Exp grant source
    /// - `tags`: Exp grant tags
    /// - `to`: Section active range time end, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/exp/history
    [[nodiscard]] auto get_experience_history(
        ProgressGetExperienceHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ExpGrantHistoryPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ExpGrantHistoryPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/exp/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.from.has_value())
                builder = builder.with_query_param("from", req.from.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.season_id.has_value())
                builder = builder.with_query_param("seasonId", req.season_id.value());
            if (req.source.has_value())
                builder = builder.with_query_param("source", req.source.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            if (req.to.has_value())
                builder = builder.with_query_param("to", req.to.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ExpGrantHistoryPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_experience_history_tags — Lists reason tags for a user's experience history
    ///
    /// Lists the reason tags used in the user's experience acquisition history. Defaults to the current active season.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `seasonId`: If not provide, will query current season
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/exp/history/tags
    [[nodiscard]] auto list_experience_history_tags(
        ProgressListExperienceHistoryTagsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ReasonTagsResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ReasonTagsResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/exp/history/tags");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.season_id.has_value())
                builder = builder.with_query_param("seasonId", req.season_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ReasonTagsResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_season — Retrieves a user's data for a specific season
    ///
    /// Retrieves season data for the specified user and season. Excludes publisher namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/{seasonId}/data
    [[nodiscard]] auto get_season(
        ProgressGetSeasonRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClaimableUserSeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClaimableUserSeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/{seasonId}/data");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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
                return nlohmann::json::parse(resp.body).get<models::ClaimableUserSeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::season_pass

#endif // !ACCELBYTE_SEASON_PASS_PROGRESS_RESOURCE_H_