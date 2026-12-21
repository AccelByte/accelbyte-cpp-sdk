// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHALLENGE_PROGRESS_RESOURCE_H_
#define ACCELBYTE_CHALLENGE_PROGRESS_RESOURCE_H_

#include "models/ChallengeModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::challenge {

// ProgressRestoreMyCycleRequest — Recovers a missed cycle of the current user
// POST /challenge/v1/public/namespaces/{namespace}/users/me/challenges/{challengeCode}/cycles/{cycleStart}/recover
struct ProgressRestoreMyCycleRequest {
    // Required fields
    std::string challenge_code;
    std::string cycle_start;

    explicit ProgressRestoreMyCycleRequest(std::string const& challenge_code, std::string const& cycle_start)
        : challenge_code(challenge_code), cycle_start(cycle_start) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressClaimMyRewardsByChallengeCodeRequest — Claims the current user's rewards by goal code
// POST /challenge/v1/public/namespaces/{namespace}/users/me/challenges/{challengeCode}/rewards/claim
struct ProgressClaimMyRewardsByChallengeCodeRequest {
    // Required fields
    std::string challenge_code;
    models::ModelClaimUserRewardsByGoalCodeRequest body;

    explicit ProgressClaimMyRewardsByChallengeCodeRequest(std::string const& challenge_code, models::ModelClaimUserRewardsByGoalCodeRequest const& body)
        : challenge_code(challenge_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressResetMyStreakRequest — Starts the held streak of the current user over
// POST /challenge/v1/public/namespaces/{namespace}/users/me/challenges/{challengeCode}/streak-restart
struct ProgressResetMyStreakRequest {
    // Required fields
    std::string challenge_code;

    explicit ProgressResetMyStreakRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressEvaluateRequest — Triggers progression evaluation for the current user
// POST /challenge/v1/public/namespaces/{namespace}/users/me/progress/evaluate
struct ProgressEvaluateRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> challenge_code;
    std::optional<bool> include_one_time_event;
};

// ProgressListMyRequest — Lists the current user's goal progressions
// GET /challenge/v1/public/namespaces/{namespace}/users/me/progress/{challengeCode}
struct ProgressListMyRequest {
    // Required fields
    std::string challenge_code;

    explicit ProgressListMyRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> date_time;
    std::optional<std::string> goal_code;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::vector<std::string>> tags;
};

// ProgressListPastRequest — Lists the current user's progressions in a previous rotation
// GET /challenge/v1/public/namespaces/{namespace}/users/me/progress/{challengeCode}/index/{index}
struct ProgressListPastRequest {
    // Required fields
    std::string challenge_code;
    int64_t index;

    explicit ProgressListPastRequest(std::string const& challenge_code, int64_t const& index)
        : challenge_code(challenge_code), index(index) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> goal_code;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::vector<std::string>> tags;
};

// ProgressListMyRewardsRequest — Lists the current user's earned rewards
// GET /challenge/v1/public/namespaces/{namespace}/users/me/rewards
struct ProgressListMyRewardsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> challenge_code;
    std::optional<std::string> goal_progression_id;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
};

// ProgressClaimMyRewardsRequest — Claims the current user's rewards
// POST /challenge/v1/public/namespaces/{namespace}/users/me/rewards/claim
struct ProgressClaimMyRewardsRequest {
    // Required fields
    models::ModelClaimUserRewardsReq body;

    explicit ProgressClaimMyRewardsRequest(models::ModelClaimUserRewardsReq const& body)
        : body(body) {}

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

    /// restore_my_cycle — Recovers a missed cycle of the current user
    ///
    /// - Required permission: NAMESPACE:{namespace}:CHALLENGE:REWARD [UPDATE]
    /// The cost is read from the challenge config; the request has no body. Every reason a cycle cannot be recovered returns the same 422.
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `cycleStart`: Start of the missed cycle (RFC 3339, UTC), as listed in the cycles of the progress response.
    /// - `namespace`: Game namespace
    ///
    /// POST /challenge/v1/public/namespaces/{namespace}/users/me/challenges/{challengeCode}/cycles/{cycleStart}/recover
    [[nodiscard]] auto restore_my_cycle(
        ProgressRestoreMyCycleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRecoverCycleResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRecoverCycleResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/users/me/challenges/{challengeCode}/cycles/{cycleStart}/recover");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("cycleStart", req.cycle_start);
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
                return nlohmann::json::parse(resp.body).get<models::ModelRecoverCycleResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// claim_my_rewards_by_challenge_code — Claims the current user's rewards by goal code
    ///
    /// Claims the current user's rewards from completed goals within a specific challenge.
    ///
    /// Required permission: NAMESPACE:{namespace}:CHALLENGE:REWARD [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    ///
    /// POST /challenge/v1/public/namespaces/{namespace}/users/me/challenges/{challengeCode}/rewards/claim
    [[nodiscard]] auto claim_my_rewards_by_challenge_code(
        ProgressClaimMyRewardsByChallengeCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelUserReward>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelUserReward>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/users/me/challenges/{challengeCode}/rewards/claim");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelUserReward>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset_my_streak — Starts the held streak of the current user over
    ///
    /// - Required permission: NAMESPACE:{namespace}:CHALLENGE:REWARD [UPDATE]
    /// The request has no body. A streak break that can still be recovered is held; this ends the hold as a new run whose Day 1 is the held cycle (recoveries already applied keep their rewards). Without a hold it returns 422.
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    ///
    /// POST /challenge/v1/public/namespaces/{namespace}/users/me/challenges/{challengeCode}/streak-restart
    [[nodiscard]] auto reset_my_streak(
        ProgressResetMyStreakRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelStreakRestartResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelStreakRestartResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/users/me/challenges/{challengeCode}/streak-restart");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelStreakRestartResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// evaluate — Triggers progression evaluation for the current user
    ///
    /// Evaluates the current user's progressions for the specified challenges.
    ///
    /// Required permission: NAMESPACE:{namespace}:CHALLENGE:PROGRESSION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `challengeCode`: Challenge codes to assess, supplied as a comma-separated list.
    /// - `includeOneTimeEvent`: Include one-time events (e.g. user achievement unlocks, platform linking). Normally this flag should be disabled and is only used to recover from failed one-time event processing.
    ///
    /// POST /challenge/v1/public/namespaces/{namespace}/users/me/progress/evaluate
    [[nodiscard]] auto evaluate(
        ProgressEvaluateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/users/me/progress/evaluate");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.challenge_code.has_value()) {
                std::string joined;
                for (auto const& v : req.challenge_code.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("challengeCode", joined);
            }
            if (req.include_one_time_event.has_value())
                builder = builder.with_query_param("includeOneTimeEvent", req.include_one_time_event.value() ? "true" : "false");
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

    /// list_my — Lists the current user's goal progressions
    ///
    /// Lists the current user's goal progressions within a challenge. Supports filtering by goal code, date, and tags. Supports offset/limit pagination.
    ///
    /// Required permission: NAMESPACE:{namespace}:CHALLENGE:PROGRESSION [READ]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    /// - `dateTime`: Specific schedule date time. use RFC3339 format(2006-01-02T15:04:05Z).
    /// - `goalCode`: Unique code of the goal to filter progressions by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `tags`: Filter goals by tags, comma separated value
    ///
    /// GET /challenge/v1/public/namespaces/{namespace}/users/me/progress/{challengeCode}
    [[nodiscard]] auto list_my(
        ProgressListMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserProgressionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserProgressionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/users/me/progress/{challengeCode}");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.date_time.has_value())
                builder = builder.with_query_param("dateTime", req.date_time.value());
            if (req.goal_code.has_value())
                builder = builder.with_query_param("goalCode", req.goal_code.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserProgressionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_past — Lists the current user's progressions in a previous rotation
    ///
    /// Lists the current user's goal progressions from a previous rotation of the challenge. Supports offset/limit pagination.
    ///
    /// Required permission: NAMESPACE:{namespace}:CHALLENGE:PROGRESSION [READ]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `index`: Rotation index. Treat rotation as an array sorted by the start time of a rotation in descending manner. positive integer. 0 indicates current or latest active rotation. increment the value to refer to specific past rotation.
    /// - `namespace`: Game namespace
    /// - `goalCode`: Unique code of the goal to filter progressions by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `tags`: Filter goals by tags, comma separated value
    ///
    /// GET /challenge/v1/public/namespaces/{namespace}/users/me/progress/{challengeCode}/index/{index}
    [[nodiscard]] auto list_past(
        ProgressListPastRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserProgressionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserProgressionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/users/me/progress/{challengeCode}/index/{index}");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("index", std::to_string(req.index));
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.goal_code.has_value())
                builder = builder.with_query_param("goalCode", req.goal_code.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserProgressionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_rewards — Lists the current user's earned rewards
    ///
    /// Lists rewards earned by the current user, optionally filtered by challenge, goal progression, or status. Supports offset/limit pagination.
    ///
    /// Required permission: NAMESPACE:{namespace}:CHALLENGE:REWARD [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `challengeCode`: Reward's challenge code
    /// - `goalProgressionId`: Reward's goal progression id
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort list by attributes. 			default value: updatedAt:desc.
    /// - `status`: User reward status
    ///
    /// GET /challenge/v1/public/namespaces/{namespace}/users/me/rewards
    [[nodiscard]] auto list_my_rewards(
        ProgressListMyRewardsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListUserRewardsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListUserRewardsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/users/me/rewards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.challenge_code.has_value())
                builder = builder.with_query_param("challengeCode", req.challenge_code.value());
            if (req.goal_progression_id.has_value())
                builder = builder.with_query_param("goalProgressionId", req.goal_progression_id.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelListUserRewardsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// claim_my_rewards — Claims the current user's rewards
    ///
    /// Claims pending rewards for the current user from completed challenge goals.
    ///
    /// Required permission: NAMESPACE:{namespace}:CHALLENGE:REWARD [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /challenge/v1/public/namespaces/{namespace}/users/me/rewards/claim
    [[nodiscard]] auto claim_my_rewards(
        ProgressClaimMyRewardsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelUserReward>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelUserReward>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/users/me/rewards/claim");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelUserReward>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ProgressEvaluateRequest — Triggers progression evaluation for users
// POST /challenge/v1/admin/namespaces/{namespace}/progress/evaluate
struct ProgressEvaluateRequest {
    // Required fields
    models::ModelEvaluatePlayerProgressionRequest body;

    explicit ProgressEvaluateRequest(models::ModelEvaluatePlayerProgressionRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> challenge_code;
    std::optional<bool> include_one_time_event;
};

// ProgressListFailedGrantsRequest — Lists the rewards whose grant failed
// GET /challenge/v1/admin/namespaces/{namespace}/rewards/failed-grants
struct ProgressListFailedGrantsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> ambiguous;
    std::optional<std::string> challenge_code;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> user_id;
};

// ProgressClaimRewardsByUserIdsRequest — Claims rewards for a group of users
// POST /challenge/v1/admin/namespaces/{namespace}/users/rewards/claim
struct ProgressClaimRewardsByUserIdsRequest {
    // Required fields
    std::vector<models::ModelClaimUsersRewardsRequest> body;

    explicit ProgressClaimRewardsByUserIdsRequest(std::vector<models::ModelClaimUsersRewardsRequest> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressClaimRewardsByChallengeCodeRequest — Claims rewards for a user by goal code
// POST /challenge/v1/admin/namespaces/{namespace}/users/{userId}/challenges/{challengeCode}/rewards/claim
struct ProgressClaimRewardsByChallengeCodeRequest {
    // Required fields
    std::string challenge_code;
    std::string user_id;
    models::ModelClaimUserRewardsByGoalCodeRequest body;

    explicit ProgressClaimRewardsByChallengeCodeRequest(std::string const& challenge_code, std::string const& user_id, models::ModelClaimUserRewardsByGoalCodeRequest const& body)
        : challenge_code(challenge_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressUpdateStreakRequest — Fixes the streak of a player
// PUT /challenge/v1/admin/namespaces/{namespace}/users/{userId}/challenges/{challengeCode}/streak
struct ProgressUpdateStreakRequest {
    // Required fields
    std::string challenge_code;
    std::string user_id;
    models::ModelFixStreakReq body;

    explicit ProgressUpdateStreakRequest(std::string const& challenge_code, std::string const& user_id, models::ModelFixStreakReq const& body)
        : challenge_code(challenge_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressListRequest — Lists a user's goal progressions
// GET /challenge/v1/admin/namespaces/{namespace}/users/{userId}/progress/{challengeCode}
struct ProgressListRequest {
    // Required fields
    std::string challenge_code;
    std::string user_id;

    explicit ProgressListRequest(std::string const& challenge_code, std::string const& user_id)
        : challenge_code(challenge_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> date_time;
    std::optional<std::string> goal_code;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::vector<std::string>> tags;
};

// ProgressListUserRewardsRequest — Lists a user's earned rewards
// GET /challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards
struct ProgressListUserRewardsRequest {
    // Required fields
    std::string user_id;

    explicit ProgressListUserRewardsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> challenge_code;
    std::optional<std::string> goal_progression_id;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
};

// ProgressClaimRewardsRequest — Claims rewards for a user
// POST /challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards/claim
struct ProgressClaimRewardsRequest {
    // Required fields
    std::string user_id;
    models::ModelClaimUserRewardsReq body;

    explicit ProgressClaimRewardsRequest(std::string const& user_id, models::ModelClaimUserRewardsReq const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressGrantFailedRewardsRequest — Grants the failed rewards of a user again
// POST /challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards/regrant
struct ProgressGrantFailedRewardsRequest {
    // Required fields
    std::string user_id;
    models::ModelRegrantRewardsReq body;

    explicit ProgressGrantFailedRewardsRequest(std::string const& user_id, models::ModelRegrantRewardsReq const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProgressCancelFailedRewardsRequest — Resolves failed rewards of a user without granting them
// POST /challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards/resolve
struct ProgressCancelFailedRewardsRequest {
    // Required fields
    std::string user_id;
    models::ModelResolveFailedGrantsReq body;

    explicit ProgressCancelFailedRewardsRequest(std::string const& user_id, models::ModelResolveFailedGrantsReq const& body)
        : user_id(user_id), body(body) {}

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

    /// evaluate — Triggers progression evaluation for users
    ///
    /// Evaluates progressions for up to 10 users in the specified challenges. Recalculates goal completion status based on current user statistics and activity.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:PROGRESSION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `challengeCode`: Challenge codes to assess, supplied as a comma-separated list.
    /// - `includeOneTimeEvent`: Include one-time events (e.g. user achievement unlocks, platform linking). Normally this flag should be disabled and is only used to recover from failed one-time event processing.
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/progress/evaluate
    [[nodiscard]] auto evaluate(
        ProgressEvaluateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/progress/evaluate");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.challenge_code.has_value()) {
                std::string joined;
                for (auto const& v : req.challenge_code.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("challengeCode", joined);
            }
            if (req.include_one_time_event.has_value())
                builder = builder.with_query_param("includeOneTimeEvent", req.include_one_time_event.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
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

    /// list_failed_grants — Lists the rewards whose grant failed
    ///
    /// - Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:REWARD [READ]
    /// Lists the GRANT_FAILED rows of the namespace, oldest update first. A statistic grant that was sent and whose outcome is unknown is flagged ambiguous.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ambiguous`: true: only ambiguous statistic grants, false: only the others
    /// - `challengeCode`: Only the rewards of this challenge
    /// - `limit`: Number of results to return, 1 to 100 (a larger value returns 100); 0 is rejected
    /// - `offset`: Number of results to skip for pagination
    /// - `userId`: Only the rewards of this user
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/rewards/failed-grants
    [[nodiscard]] auto list_failed_grants(
        ProgressListFailedGrantsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListFailedGrantsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListFailedGrantsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/rewards/failed-grants");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.ambiguous.has_value())
                builder = builder.with_query_param("ambiguous", req.ambiguous.value() ? "true" : "false");
            if (req.challenge_code.has_value())
                builder = builder.with_query_param("challengeCode", req.challenge_code.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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
                return nlohmann::json::parse(resp.body).get<models::ModelListFailedGrantsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// claim_rewards_by_user_ids — Claims rewards for a group of users
    ///
    /// Claims rewards for a group of users from their completed challenge goals.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:REWARD [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/users/rewards/claim
    [[nodiscard]] auto claim_rewards_by_user_ids(
        ProgressClaimRewardsByUserIdsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelClaimUsersRewardsResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelClaimUsersRewardsResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/users/rewards/claim");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelClaimUsersRewardsResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// claim_rewards_by_challenge_code — Claims rewards for a user by goal code
    ///
    /// Claims rewards for a single user from completed goals within a specific challenge.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:REWARD [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/users/{userId}/challenges/{challengeCode}/rewards/claim
    [[nodiscard]] auto claim_rewards_by_challenge_code(
        ProgressClaimRewardsByChallengeCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelUserReward>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelUserReward>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/users/{userId}/challenges/{challengeCode}/rewards/claim");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelUserReward>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_streak — Fixes the streak of a player
    ///
    /// - Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:PROGRESSION [UPDATE]
    /// Support tool for a streak challenge: sets the player&#39;s streak (step) in the current run and the cycle of its latest step, and clears a held break. With grantRewards the corrected steps complete and pay (a step paid before is never paid again). Refused with 409 while a recovery of the player is in flight. Every call is audit logged with the admin, the states and the reason.
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /challenge/v1/admin/namespaces/{namespace}/users/{userId}/challenges/{challengeCode}/streak
    [[nodiscard]] auto update_streak(
        ProgressUpdateStreakRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelFixStreakResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelFixStreakResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/users/{userId}/challenges/{challengeCode}/streak");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelFixStreakResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists a user's goal progressions
    ///
    /// Lists goal progressions for the specified user within a challenge. Supports filtering by goal code, date, and tags. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:PROGRESSION [READ]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `dateTime`: Specific schedule date time. use RFC3339 format(2006-01-02T15:04:05Z).
    /// - `goalCode`: Unique code of the goal to filter progressions by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `tags`: Filter goals by tags, comma separated value
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/users/{userId}/progress/{challengeCode}
    [[nodiscard]] auto list(
        ProgressListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserProgressionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserProgressionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/users/{userId}/progress/{challengeCode}");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.date_time.has_value())
                builder = builder.with_query_param("dateTime", req.date_time.value());
            if (req.goal_code.has_value())
                builder = builder.with_query_param("goalCode", req.goal_code.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserProgressionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_user_rewards — Lists a user's earned rewards
    ///
    /// Lists rewards earned by the specified user, optionally filtered by challenge, goal progression, or status. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:REWARD [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `challengeCode`: Reward's challenge code
    /// - `goalProgressionId`: Reward's goal progression id
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort list by attributes. 			default value: updatedAt:desc.
    /// - `status`: User reward status
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards
    [[nodiscard]] auto list_user_rewards(
        ProgressListUserRewardsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListUserRewardsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListUserRewardsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.challenge_code.has_value())
                builder = builder.with_query_param("challengeCode", req.challenge_code.value());
            if (req.goal_progression_id.has_value())
                builder = builder.with_query_param("goalProgressionId", req.goal_progression_id.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelListUserRewardsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// claim_rewards — Claims rewards for a user
    ///
    /// Claims pending rewards for the specified user from completed challenge goals.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:REWARD [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards/claim
    [[nodiscard]] auto claim_rewards(
        ProgressClaimRewardsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelUserReward>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelUserReward>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards/claim");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelUserReward>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant_failed_rewards — Grants the failed rewards of a user again
    ///
    /// - Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:REWARD [UPDATE]
    /// Takes the row lease of each reward and runs the claim path. A statistic grant of unknown outcome needs confirmAmbiguous=true. Audit logged.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards/regrant
    [[nodiscard]] auto grant_failed_rewards(
        ProgressGrantFailedRewardsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRegrantRewardsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRegrantRewardsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards/regrant");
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
                return nlohmann::json::parse(resp.body).get<models::ModelRegrantRewardsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel_failed_rewards — Resolves failed rewards of a user without granting them
    ///
    /// - Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:REWARD [UPDATE]
    /// Sets each GRANT_FAILED reward to VOIDED: it is no longer owed, claimed, retried by the grant worker or listed, and is kept by its retention date. Nothing is granted. A reward whose grant is in flight is left as it is (GRANT_IN_PROGRESS); while a claim of the user runs the call is 409 and changes nothing. A grant that was already in flight and succeeds afterwards turns the reward into CLAIMED. In the progress cycle states the cycle of a voided reward counts as claimed. VOIDED is a new value of the reward status. Audit logged with the reason.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards/resolve
    [[nodiscard]] auto cancel_failed_rewards(
        ProgressCancelFailedRewardsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelResolveFailedGrantsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelResolveFailedGrantsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/users/{userId}/rewards/resolve");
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
                return nlohmann::json::parse(resp.body).get<models::ModelResolveFailedGrantsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::challenge

#endif // !ACCELBYTE_CHALLENGE_PROGRESS_RESOURCE_H_