// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHALLENGE_SCHEDULES_RESOURCE_H_
#define ACCELBYTE_CHALLENGE_SCHEDULES_RESOURCE_H_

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

// SchedulesListByGoalRequest — Lists schedules for a goal
// GET /challenge/v1/public/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}/schedules
struct SchedulesListByGoalRequest {
    // Required fields
    std::string challenge_code;
    std::string code;

    explicit SchedulesListByGoalRequest(std::string const& challenge_code, std::string const& code)
        : challenge_code(challenge_code), code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// SchedulesListRequest — Lists schedules for a challenge
// GET /challenge/v1/public/namespaces/{namespace}/challenges/{challengeCode}/schedules
struct SchedulesListRequest {
    // Required fields
    std::string challenge_code;

    explicit SchedulesListRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> date_time;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// SchedulesResource handles public-scoped schedules operations.
class SchedulesResource {
public:
    explicit SchedulesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SchedulesResource(SchedulesResource const&) = delete;
    SchedulesResource(SchedulesResource&&) = default;
    auto operator=(SchedulesResource const&) -> SchedulesResource& = delete;
    auto operator=(SchedulesResource&&) -> SchedulesResource& = default;
    ~SchedulesResource() = default;

    /// list_by_goal — Lists schedules for a goal
    ///
    /// Lists the schedules for a specific goal within a challenge for the current user. Supports offset/limit pagination.
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `code`: Goal code
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /challenge/v1/public/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}/schedules
    [[nodiscard]] auto list_by_goal(
        SchedulesListByGoalRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListScheduleByGoalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListScheduleByGoalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}/schedules");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("code", req.code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelListScheduleByGoalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists schedules for a challenge
    ///
    /// Lists the schedules for a challenge for the current user. Use the `dateTime` parameter to retrieve schedules before a given time. Supports offset/limit pagination.
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    /// - `dateTime`: Use RFC3339 format(2006-01-02T15:04:05Z).
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /challenge/v1/public/namespaces/{namespace}/challenges/{challengeCode}/schedules
    [[nodiscard]] auto list(
        SchedulesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListSchedulesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListSchedulesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/public/namespaces/{namespace}/challenges/{challengeCode}/schedules");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.date_time.has_value())
                builder = builder.with_query_param("dateTime", req.date_time.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelListSchedulesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// SchedulesListByGoalRequest — Lists schedules for a goal
// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}/schedules
struct SchedulesListByGoalRequest {
    // Required fields
    std::string challenge_code;
    std::string code;

    explicit SchedulesListByGoalRequest(std::string const& challenge_code, std::string const& code)
        : challenge_code(challenge_code), code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> user_id;
};

// SchedulesListRequest — Lists schedules for a challenge
// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/schedules
struct SchedulesListRequest {
    // Required fields
    std::string challenge_code;

    explicit SchedulesListRequest(std::string const& challenge_code)
        : challenge_code(challenge_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> date_time;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> user_id;
};

// SchedulesResource handles admin-scoped schedules operations.
class SchedulesResource {
public:
    explicit SchedulesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SchedulesResource(SchedulesResource const&) = delete;
    SchedulesResource(SchedulesResource&&) = default;
    auto operator=(SchedulesResource const&) -> SchedulesResource& = delete;
    auto operator=(SchedulesResource&&) -> SchedulesResource& = default;
    ~SchedulesResource() = default;

    /// list_by_goal — Lists schedules for a goal
    ///
    /// Lists the schedules for a specific goal within a challenge, optionally filtered by user. Supports offset/limit pagination.
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `code`: Goal code
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `userId`: AccelByte user ID
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}/schedules
    [[nodiscard]] auto list_by_goal(
        SchedulesListByGoalRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListScheduleByGoalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListScheduleByGoalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/goals/{code}/schedules");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("code", req.code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::ModelListScheduleByGoalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists schedules for a challenge
    ///
    /// Lists the schedules for a challenge, optionally filtered by user and by a date cutoff. Use the `dateTime` parameter to retrieve schedules before a given time. Supports offset/limit pagination.
    ///
    /// Request fields:
    ///
    /// - `challengeCode`: Unique code identifying the challenge.
    /// - `namespace`: Game namespace
    /// - `dateTime`: Use RFC3339 format(2006-01-02T15:04:05Z).
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `userId`: AccelByte user ID
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/schedules
    [[nodiscard]] auto list(
        SchedulesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListSchedulesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListSchedulesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/{challengeCode}/schedules");
            builder = builder.with_path_param("challengeCode", req.challenge_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.date_time.has_value())
                builder = builder.with_query_param("dateTime", req.date_time.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelListSchedulesResponse>();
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

#endif // !ACCELBYTE_CHALLENGE_SCHEDULES_RESOURCE_H_