// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHALLENGE_GOALS_RESOURCE_H_
#define ACCELBYTE_CHALLENGE_GOALS_RESOURCE_H_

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

// GoalsListRequest — Lists goals of a challenge
// GET /challenge/v1/public/namespaces/{namespace}/challenges/{challengeCode}/goals
struct GoalsListRequest {
    // Required fields
    std::string challenge_code;

    explicit GoalsListRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> tags;
};

// GoalsResource handles public-scoped goals operations.
class GoalsResource {
public:
    explicit GoalsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GoalsResource(GoalsResource const&) = delete;
    GoalsResource(GoalsResource&&) = default;
    auto operator=(GoalsResource const&) -> GoalsResource& = delete;
    auto operator=(GoalsResource&&) -> GoalsResource& = default;
    ~GoalsResource() = default;

    /// list — Lists goals of a challenge
    ///
    /// Lists the goals defined within the specified challenge. Supports offset/limit pagination.
    ///
    /// Required permission: NAMESPACE:{namespace}:CHALLENGE [READ]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort list by attributes. 				default value: updatedAt:desc.
    /// - `tags`: Filter list by tags
    ///
    /// GET /challenge/v1/public/namespaces/{namespace}/challenges/{challengeCode}/goals
    [[nodiscard]] auto list(
        GoalsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetGoalsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetGoalsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/challenges/{challengeCode}/goals");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetGoalsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// GoalsListRequest — Lists goals of a challenge
// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals
struct GoalsListRequest {
    // Required fields
    std::string challenge_code;

    explicit GoalsListRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> tags;
};

// GoalsCreateRequest — Creates a new goal
// POST /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals
struct GoalsCreateRequest {
    // Required fields
    std::string challenge_code;
    models::ModelCreateGoalRequest body;

    explicit GoalsCreateRequest(std::string const& challenge_code, models::ModelCreateGoalRequest const& body)
        : challenge_code(challenge_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GoalsGetRequest — Retrieves a goal
// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}
struct GoalsGetRequest {
    // Required fields
    std::string challenge_code;
    std::string code;

    explicit GoalsGetRequest(std::string const& challenge_code, std::string const& code)
        : challenge_code(challenge_code), code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GoalsUpdateRequest — Updates a goal
// PUT /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}
struct GoalsUpdateRequest {
    // Required fields
    std::string challenge_code;
    std::string code;
    models::ModelUpdateGoalRequest body;

    explicit GoalsUpdateRequest(std::string const& challenge_code, std::string const& code, models::ModelUpdateGoalRequest const& body)
        : challenge_code(challenge_code), code(code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GoalsDeleteRequest — Deletes a goal
// DELETE /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}
struct GoalsDeleteRequest {
    // Required fields
    std::string challenge_code;
    std::string code;

    explicit GoalsDeleteRequest(std::string const& challenge_code, std::string const& code)
        : challenge_code(challenge_code), code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GoalsMoveToSlotRequest — Move Goal to Another Slot
// PUT /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}/slots
struct GoalsMoveToSlotRequest {
    // Required fields
    std::string challenge_code;
    std::string code;
    models::ModelMoveGoalToSlotRequest body;

    explicit GoalsMoveToSlotRequest(std::string const& challenge_code, std::string const& code, models::ModelMoveGoalToSlotRequest const& body)
        : challenge_code(challenge_code), code(code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GoalsResource handles admin-scoped goals operations.
class GoalsResource {
public:
    explicit GoalsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GoalsResource(GoalsResource const&) = delete;
    GoalsResource(GoalsResource&&) = default;
    auto operator=(GoalsResource const&) -> GoalsResource& = delete;
    auto operator=(GoalsResource&&) -> GoalsResource& = default;
    ~GoalsResource() = default;

    /// list — Lists goals of a challenge
    ///
    /// Lists the goals defined within the specified challenge. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [READ]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort list by attributes. 			default value: updatedAt:desc.
    /// - `tags`: Filter list by tags
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals
    [[nodiscard]] auto list(
        GoalsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetGoalsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetGoalsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetGoalsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new goal
    ///
    /// Creates a new goal within the specified challenge. Goals define a set of completion criteria players must meet to earn rewards. Each group contains predicates that track player progression by statistic, achievement, account event, or entitlement; groups within a goal use OR logic. A challenge supports up to 100 goals. Adding a goal to a TIED challenge may affect existing user progress.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge to add the goal to.
    /// - `namespace`: Game namespace
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals
    [[nodiscard]] auto create(
        GoalsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGoalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGoalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals");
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
                return nlohmann::json::parse(resp.body).get<models::ModelGoalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a goal
    ///
    /// Retrieves the details of a specific goal within a challenge.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [READ]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `code`: Goal code
    /// - `namespace`: Game namespace
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}
    [[nodiscard]] auto get(
        GoalsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGoalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGoalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("code", req.code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelGoalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a goal
    ///
    /// Updates the configuration of an existing goal within a challenge. Modifiable fields include name, description, schedule, criteria groups, rewards, tags, and active status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `code`: Goal code
    /// - `namespace`: Game namespace
    ///
    /// PUT /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}
    [[nodiscard]] auto update(
        GoalsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGoalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGoalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("code", req.code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelGoalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a goal
    ///
    /// Deletes the specified goal from the challenge. Deleting a goal from a TIED challenge may affect or delete existing user progress data, which takes effect at the next evaluation cycle.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `code`: Goal code
    /// - `namespace`: Game namespace
    ///
    /// DELETE /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}
    [[nodiscard]] auto delete_(
        GoalsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("code", req.code);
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

    /// move_to_slot — Move Goal to Another Slot
    ///
    /// - Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [UPDATE]
    /// Moves a goal to a target slot in a FIXED or non-per-rotation RANDOMIZED challenge with repeatAfter set.
    /// slotIndex is 0-based and must be in [0, repeatAfter-1].
    /// Pass slotIndex = -1 to remove the goal from all slots; it will no longer appear in future rounds.
    /// TemplateSlots and all non-finished schedule documents are updated immediately.
    /// The currently active schedule document for the affected slot is skipped to avoid
    /// disrupting in-progress user progressions; the change takes effect from the next round.
    /// Finished (past) schedule documents are never modified.
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: challenge code
    /// - `code`: goal code
    /// - `namespace`: Game namespace
    ///
    /// PUT /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}/slots
    [[nodiscard]] auto move_to_slot(
        GoalsMoveToSlotRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}/slots");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("code", req.code);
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::challenge

#endif // !ACCELBYTE_CHALLENGE_GOALS_RESOURCE_H_