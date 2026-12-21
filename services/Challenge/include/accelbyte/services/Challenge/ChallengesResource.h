// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHALLENGE_CHALLENGES_RESOURCE_H_
#define ACCELBYTE_CHALLENGE_CHALLENGES_RESOURCE_H_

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

// ChallengesListRequest — Lists challenges in the namespace
// GET /challenge/v1/public/namespaces/{namespace}/challenges
struct ChallengesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> keyword;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
    std::optional<std::vector<std::string>> tags;
};

// ChallengesResource handles public-scoped challenges operations.
class ChallengesResource {
public:
    explicit ChallengesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ChallengesResource(ChallengesResource const&) = delete;
    ChallengesResource(ChallengesResource&&) = default;
    auto operator=(ChallengesResource const&) -> ChallengesResource& = delete;
    auto operator=(ChallengesResource&&) -> ChallengesResource& = default;
    ~ChallengesResource() = default;

    /// list — Lists challenges in the namespace
    ///
    /// Lists challenges available in the namespace. Supports filtering by code keyword, status, and tags. Supports offset/limit pagination.
    ///
    /// Required permission: NAMESPACE:{namespace}:CHALLENGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `keyword`: Filter challenges by code with likes behavior
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort list by attributes. 			default value: updatedAt:desc.
    /// - `status`: Challenge status
    /// - `tags`: Filter challenges by tags, comma separated value
    ///
    /// GET /challenge/v1/public/namespaces/{namespace}/challenges
    [[nodiscard]] auto list(
        ChallengesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListChallengeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListChallengeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/challenges");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.keyword.has_value())
                builder = builder.with_query_param("keyword", req.keyword.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelListChallengeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ChallengesListRequest — Lists challenges in the namespace
// GET /challenge/v1/admin/namespaces/{namespace}/challenges
struct ChallengesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> keyword;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
    std::optional<std::vector<std::string>> tags;
};

// ChallengesCreateRequest — Creates a new challenge
// POST /challenge/v1/admin/namespaces/{namespace}/challenges
struct ChallengesCreateRequest {
    // Required fields
    models::ModelCreateChallengeRequest body;

    explicit ChallengesCreateRequest(models::ModelCreateChallengeRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChallengesListActiveRequest — Lists a user's active challenges
// GET /challenge/v1/admin/namespaces/{namespace}/challenges/users/{userId}
struct ChallengesListActiveRequest {
    // Required fields
    std::string user_id;

    explicit ChallengesListActiveRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ChallengesGetRequest — Retrieves a challenge by code
// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}
struct ChallengesGetRequest {
    // Required fields
    std::string challenge_code;

    explicit ChallengesGetRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChallengesUpdateRequest — Updates a challenge
// PUT /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}
struct ChallengesUpdateRequest {
    // Required fields
    std::string challenge_code;
    models::ModelUpdateChallengeRequest body;

    explicit ChallengesUpdateRequest(std::string const& challenge_code, models::ModelUpdateChallengeRequest const& body)
        : challenge_code(challenge_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChallengesDeleteRequest — Deletes a challenge
// DELETE /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}
struct ChallengesDeleteRequest {
    // Required fields
    std::string challenge_code;

    explicit ChallengesDeleteRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChallengesListPeriodsRequest — Lists rotation periods of a challenge
// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/periods
struct ChallengesListPeriodsRequest {
    // Required fields
    std::string challenge_code;

    explicit ChallengesListPeriodsRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ChallengesRandomizeRequest — Triggers goal randomization for a challenge
// POST /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/randomize
struct ChallengesRandomizeRequest {
    // Required fields
    std::string challenge_code;

    explicit ChallengesRandomizeRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChallengesGetSlotsRequest — Get Challenge Slots
// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/slots
struct ChallengesGetSlotsRequest {
    // Required fields
    std::string challenge_code;

    explicit ChallengesGetSlotsRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChallengesDeleteTiedRequest — Deletes a tied challenge and all related data
// DELETE /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/tied
struct ChallengesDeleteTiedRequest {
    // Required fields
    std::string challenge_code;

    explicit ChallengesDeleteTiedRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> safe_delete;
};

// ChallengesUpdateTiedScheduleRequest — Updates the schedule of a tied challenge
// PUT /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/tied/schedule
struct ChallengesUpdateTiedScheduleRequest {
    // Required fields
    std::string challenge_code;
    models::ModelUpdateChallengeScheduleRequest body;

    explicit ChallengesUpdateTiedScheduleRequest(std::string const& challenge_code, models::ModelUpdateChallengeScheduleRequest const& body)
        : challenge_code(challenge_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ChallengesResource handles admin-scoped challenges operations.
class ChallengesResource {
public:
    explicit ChallengesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ChallengesResource(ChallengesResource const&) = delete;
    ChallengesResource(ChallengesResource&&) = default;
    auto operator=(ChallengesResource const&) -> ChallengesResource& = delete;
    auto operator=(ChallengesResource&&) -> ChallengesResource& = default;
    ~ChallengesResource() = default;

    /// list — Lists challenges in the namespace
    ///
    /// Lists available challenges in the namespace, optionally filtered by code keyword, status, or tags. Supports cursor-based pagination via the `paging` field.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `keyword`: Filter challenges by code with likes behavior
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort list by attributes. 			default value: updatedAt:desc.
    /// - `status`: Challenge status
    /// - `tags`: Filter challenges by tags, comma separated value
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges
    [[nodiscard]] auto list(
        ChallengesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListChallengeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListChallengeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.keyword.has_value())
                builder = builder.with_query_param("keyword", req.keyword.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelListChallengeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new challenge
    ///
    /// Creates a new challenge in the namespace. A challenge is a collection of goals that players can complete on a configurable schedule.
    ///
    /// The code must use only lowercase letters, numbers, and hyphens, starting and ending with a letter. Rotation (DAILY, WEEKLY, MONTHLY, NONE) controls how often the active goal set changes. Assignment rule (FIXED, RANDOMIZED, UNSCHEDULED, CUSTOM) controls how the challenge distributes goals to users. To configure a challenge that never ends, omit both `endDate` and `endAfter`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/challenges
    [[nodiscard]] auto create(
        ChallengesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelChallengeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelChallengeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges");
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
                return nlohmann::json::parse(resp.body).get<models::ModelChallengeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_active — Lists a user's active challenges
    ///
    /// Lists the active challenges in which the specified user is currently participating. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges/users/{userId}
    [[nodiscard]] auto list_active(
        ChallengesListActiveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListChallengeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListChallengeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/users/{userId}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListChallengeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a challenge by code
    ///
    /// Retrieves the details of the specified challenge by its code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [READ]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: The code of the challenge data to get
    /// - `namespace`: Game namespace
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}
    [[nodiscard]] auto get(
        ChallengesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelChallengeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelChallengeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelChallengeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a challenge
    ///
    /// Updates the configuration of an existing challenge. Modifiable fields include name, description, schedule dates, rotation, assignment rule, goal visibility, reset configuration, and tags. The challenge code is immutable.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: The code of the challenge data to update
    /// - `namespace`: Game namespace
    ///
    /// PUT /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}
    [[nodiscard]] auto update(
        ChallengesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelChallengeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelChallengeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelChallengeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a challenge
    ///
    /// Deletes the specified challenge and all its associated goals and schedules.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}
    [[nodiscard]] auto delete_(
        ChallengesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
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

    /// list_periods — Lists rotation periods of a challenge
    ///
    /// Lists the rotation periods for the specified challenge. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [READ]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/periods
    [[nodiscard]] auto list_periods(
        ChallengesListPeriodsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListPeriodsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListPeriodsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/periods");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelListPeriodsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// randomize — Triggers goal randomization for a challenge
    ///
    /// Executes a randomized goal schedule assignment for a challenge that uses the RANDOMIZED assignment rule with `randomizedPerRotation` set to true.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge to randomize.
    /// - `namespace`: Game namespace
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/randomize
    [[nodiscard]] auto randomize(
        ChallengesRandomizeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelSchedule>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelSchedule>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/randomize");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelSchedule>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_slots — Get Challenge Slots
    ///
    /// - Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [READ]
    /// Returns the slot configuration for a FIXED or RANDOMIZED (non-per-rotation) assignment challenge.
    /// For repeating challenges (repeatAfter set), the response contains two separate fields:
    ///   - templateSlots: the authoritative future configuration from TemplateSlots (goals only, no timing).
    ///   - currentRound: the actual running state of the current (or nearest) round (goals + startTime/endTime from schedule documents).
    /// These two may differ when a slot move was deferred because the target slot was active.
    /// For non-repeating challenges, only currentRound is returned (templateSlots is absent).
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: challenge code
    /// - `namespace`: Game namespace
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/slots
    [[nodiscard]] auto get_slots(
        ChallengesGetSlotsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetSlotsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetSlotsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/slots");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetSlotsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_tied — Deletes a tied challenge and all related data
    ///
    /// Deletes a TIED challenge along with all related data, including goals, schedules, and player progressions.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the tied challenge to delete.
    /// - `namespace`: Game namespace
    /// - `safeDelete`: Since the early goal progress data does not include the namespace, it may lead to accidental deletion. If you want to safely delete this data, please set it to true, and it will check whether have conflict data.
    ///
    /// DELETE /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/tied
    [[nodiscard]] auto delete_tied(
        ChallengesDeleteTiedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/tied");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.safe_delete.has_value())
                builder = builder.with_query_param("safeDelete", req.safe_delete.value() ? "true" : "false");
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

    /// update_tied_schedule — Updates the schedule of a tied challenge
    ///
    /// Updates the schedule for a TIED challenge. Supported actions are STOP (retires the challenge) and `ACCELERATE` (advances the end time; not applicable to challenges with `endAfter` set).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the tied challenge to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/tied/schedule
    [[nodiscard]] auto update_tied_schedule(
        ChallengesUpdateTiedScheduleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelChallengeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelChallengeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/tied/schedule");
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
                return nlohmann::json::parse(resp.body).get<models::ModelChallengeResponse>();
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

#endif // !ACCELBYTE_CHALLENGE_CHALLENGES_RESOURCE_H_