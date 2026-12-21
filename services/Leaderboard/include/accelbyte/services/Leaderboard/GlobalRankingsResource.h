// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEADERBOARD_GLOBAL_RANKINGS_RESOURCE_H_
#define ACCELBYTE_LEADERBOARD_GLOBAL_RANKINGS_RESOURCE_H_

#include "models/LeaderboardModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::leaderboard {

// GlobalRankingsListAllTimeV1Request — Retrieves all-time leaderboard ranking data
// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
struct GlobalRankingsListAllTimeV1Request {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListAllTimeV1Request(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GlobalRankingsGetSnapshotUrlRequest — Retrieves signed download URLs for archived all-time leaderboard ranking data
// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/archived
struct GlobalRankingsGetSnapshotUrlRequest {
    // Required fields
    std::string leaderboard_code;
    std::string leaderboard_codes;

    explicit GlobalRankingsGetSnapshotUrlRequest(std::string const& leaderboard_code, std::string const& leaderboard_codes)
        : leaderboard_code(leaderboard_code), leaderboard_codes(leaderboard_codes) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> slug;
};

// GlobalRankingsListMonthRequest — Retrieves current-month leaderboard ranking data
// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/month
struct GlobalRankingsListMonthRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListMonthRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsListSeasonRequest — Retrieves current-season leaderboard ranking data
// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/season
struct GlobalRankingsListSeasonRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListSeasonRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsListTodayRequest — Retrieves today's leaderboard ranking data
// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/today
struct GlobalRankingsListTodayRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListTodayRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsListWeekRequest — Retrieves current-week leaderboard ranking data
// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/week
struct GlobalRankingsListWeekRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListWeekRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsListAllTimeV2Request — Retrieves all-time leaderboard ranking data
// GET /leaderboard/v2/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
struct GlobalRankingsListAllTimeV2Request {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListAllTimeV2Request(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GlobalRankingsListAllTimeRequest — Retrieves all-time leaderboard ranking data
// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
struct GlobalRankingsListAllTimeRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListAllTimeRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GlobalRankingsListCycleRequest — Retrieves ranking data for a leaderboard cycle
// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}
struct GlobalRankingsListCycleRequest {
    // Required fields
    std::string cycle_id;
    std::string leaderboard_code;

    explicit GlobalRankingsListCycleRequest(std::string const& cycle_id, std::string const& leaderboard_code)
        : cycle_id(cycle_id), leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsResource handles public-scoped global-rankings operations.
class GlobalRankingsResource {
public:
    explicit GlobalRankingsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GlobalRankingsResource(GlobalRankingsResource const&) = delete;
    GlobalRankingsResource(GlobalRankingsResource&&) = default;
    auto operator=(GlobalRankingsResource const&) -> GlobalRankingsResource& = delete;
    auto operator=(GlobalRankingsResource&&) -> GlobalRankingsResource& = default;
    ~GlobalRankingsResource() = default;

    /// list_all_time_v1 — Retrieves all-time leaderboard ranking data
    ///
    /// Retrieves rankings from the all-time leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
    [[nodiscard]] [[deprecated("Deprecated: use list_all_time() instead. This is API v1, an older version kept for compatibility.")]] auto list_all_time_v1(
        GlobalRankingsListAllTimeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_snapshot_url — Retrieves signed download URLs for archived all-time leaderboard ranking data
    ///
    /// Retrieves signed download URLs for archived all-time leaderboard ranking data. Accepts leaderboard codes as a comma-separated list.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `slug`: Slug variant of the leaderboard to retrieve archived data for.
    /// - `leaderboardCodes`: List of leaderboard codes split by comma
    ///
    /// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/archived
    [[nodiscard]] auto get_snapshot_url(
        GlobalRankingsGetSnapshotUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsArchiveLeaderboardSignedURLResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsArchiveLeaderboardSignedURLResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/archived");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("leaderboardCodes", req.leaderboard_codes);
            if (req.slug.has_value())
                builder = builder.with_query_param("slug", req.slug.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsArchiveLeaderboardSignedURLResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_month — Retrieves current-month leaderboard ranking data
    ///
    /// Retrieves rankings from the current-month leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/month
    [[nodiscard]] auto list_month(
        GlobalRankingsListMonthRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/month");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_season — Retrieves current-season leaderboard ranking data
    ///
    /// Retrieves rankings from the current-season leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/season
    [[nodiscard]] auto list_season(
        GlobalRankingsListSeasonRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/season");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_today — Retrieves today's leaderboard ranking data
    ///
    /// Retrieves rankings from today's leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/today
    [[nodiscard]] auto list_today(
        GlobalRankingsListTodayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/today");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_week — Retrieves current-week leaderboard ranking data
    ///
    /// Retrieves rankings from the current-week leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/week
    [[nodiscard]] auto list_week(
        GlobalRankingsListWeekRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/week");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_all_time_v2 — Retrieves all-time leaderboard ranking data
    ///
    /// Retrieves rankings from the all-time leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v2/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
    [[nodiscard]] [[deprecated("Deprecated: use list_all_time() instead. This is API v2, an older version kept for compatibility.")]] auto list_all_time_v2(
        GlobalRankingsListAllTimeV2Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::V2GetPublicLeaderboardRankingResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::V2GetPublicLeaderboardRankingResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v2/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::V2GetPublicLeaderboardRankingResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_all_time — Retrieves all-time leaderboard ranking data
    ///
    /// Retrieves rankings from the all-time leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
    [[nodiscard]] auto list_all_time(
        GlobalRankingsListAllTimeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_cycle — Retrieves ranking data for a leaderboard cycle
    ///
    /// Retrieves rankings for the specified leaderboard cycle. Use `limit` and `offset` to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `cycleId`: Unique identifier of the leaderboard cycle.
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}
    [[nodiscard]] auto list_cycle(
        GlobalRankingsListCycleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}");
            builder = builder.with_path_param("cycleId", req.cycle_id);
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// GlobalRankingsGetSnapshotUrlRequest — Retrieves signed download URLs for archived all-time leaderboard ranking data
// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/archived
struct GlobalRankingsGetSnapshotUrlRequest {
    // Required fields
    std::string leaderboard_codes;

    explicit GlobalRankingsGetSnapshotUrlRequest(std::string const& leaderboard_codes)
        : leaderboard_codes(leaderboard_codes) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> slug;
};

// GlobalRankingsSnapshotRequest — Creates ranking data archives for the specified leaderboards
// POST /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/archived
struct GlobalRankingsSnapshotRequest {
    // Required fields
    models::ModelsArchiveLeaderboardReq body;

    explicit GlobalRankingsSnapshotRequest(models::ModelsArchiveLeaderboardReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GlobalRankingsListAllTimeV1Request — Retrieves all-time leaderboard ranking data
// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
struct GlobalRankingsListAllTimeV1Request {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListAllTimeV1Request(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GlobalRankingsListMonthRequest — Retrieves current-month leaderboard ranking data
// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/month
struct GlobalRankingsListMonthRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListMonthRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsResetV1Request — Deletes all user rankings for a leaderboard
// DELETE /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/reset
struct GlobalRankingsResetV1Request {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsResetV1Request(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GlobalRankingsListSeasonRequest — Retrieves current-season leaderboard ranking data
// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/season
struct GlobalRankingsListSeasonRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListSeasonRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsListTodayRequest — Retrieves today's leaderboard ranking data
// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/today
struct GlobalRankingsListTodayRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListTodayRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsListWeekRequest — Retrieves current-week leaderboard ranking data
// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/week
struct GlobalRankingsListWeekRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListWeekRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsListAllTimeRequest — Retrieves all-time leaderboard ranking data
// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
struct GlobalRankingsListAllTimeRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsListAllTimeRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> include_hidden_users;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GlobalRankingsListCycleRequest — Retrieves ranking data for a leaderboard cycle
// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}
struct GlobalRankingsListCycleRequest {
    // Required fields
    std::string cycle_id;
    std::string leaderboard_code;

    explicit GlobalRankingsListCycleRequest(std::string const& cycle_id, std::string const& leaderboard_code)
        : cycle_id(cycle_id), leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> include_hidden_users;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// GlobalRankingsResetCycleRequest — Deletes all user rankings for a leaderboard cycle
// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}/reset
struct GlobalRankingsResetCycleRequest {
    // Required fields
    std::string cycle_id;
    std::string leaderboard_code;

    explicit GlobalRankingsResetCycleRequest(std::string const& cycle_id, std::string const& leaderboard_code)
        : cycle_id(cycle_id), leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GlobalRankingsResetRequest — Deletes all user rankings for a leaderboard
// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/reset
struct GlobalRankingsResetRequest {
    // Required fields
    std::string leaderboard_code;

    explicit GlobalRankingsResetRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GlobalRankingsResource handles admin-scoped global-rankings operations.
class GlobalRankingsResource {
public:
    explicit GlobalRankingsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GlobalRankingsResource(GlobalRankingsResource const&) = delete;
    GlobalRankingsResource(GlobalRankingsResource&&) = default;
    auto operator=(GlobalRankingsResource const&) -> GlobalRankingsResource& = delete;
    auto operator=(GlobalRankingsResource&&) -> GlobalRankingsResource& = default;
    ~GlobalRankingsResource() = default;

    /// get_snapshot_url — Retrieves signed download URLs for archived all-time leaderboard ranking data
    ///
    /// Retrieves signed download URLs for archived all-time leaderboard ranking data. Accepts leaderboard codes as a comma-separated list.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `slug`: Slug variant of the leaderboard to retrieve archived data for.
    /// - `leaderboardCodes`: List of leaderboard codes split by comma
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/archived
    [[nodiscard]] auto get_snapshot_url(
        GlobalRankingsGetSnapshotUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsArchiveLeaderboardSignedURLResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsArchiveLeaderboardSignedURLResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/archived");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("leaderboardCodes", req.leaderboard_codes);
            if (req.slug.has_value())
                builder = builder.with_query_param("slug", req.slug.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsArchiveLeaderboardSignedURLResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// snapshot — Creates ranking data archives for the specified leaderboards
    ///
    /// Archives ranking data for the specified leaderboard codes. This is a bulk operation that removes all leaderboard data for each slug, removes the leaderboard code from stat mapping, and removes the leaderboard from the reset queue.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/archived
    [[nodiscard]] auto snapshot(
        GlobalRankingsSnapshotRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/archived");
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

    /// list_all_time_v1 — Retrieves all-time leaderboard ranking data
    ///
    /// Retrieves rankings from the all-time leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
    [[nodiscard]] [[deprecated("Deprecated: use list_all_time() instead. This is API v1, an older version kept for compatibility.")]] auto list_all_time_v1(
        GlobalRankingsListAllTimeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_month — Retrieves current-month leaderboard ranking data
    ///
    /// Retrieves rankings from the current-month leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/month
    [[nodiscard]] auto list_month(
        GlobalRankingsListMonthRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/month");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset_v1 — Deletes all user rankings for a leaderboard
    ///
    /// Deletes all user rankings for the specified leaderboard code. Warning: This action permanently deletes all ranking data. Make sure to back up anything important before continuing.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/reset
    [[nodiscard]] [[deprecated("Deprecated: use reset() instead. This is API v1, an older version kept for compatibility.")]] auto reset_v1(
        GlobalRankingsResetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/reset");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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

    /// list_season — Retrieves current-season leaderboard ranking data
    ///
    /// Retrieves rankings from the current-season leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/season
    [[nodiscard]] auto list_season(
        GlobalRankingsListSeasonRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/season");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_today — Retrieves today's leaderboard ranking data
    ///
    /// Retrieves rankings from today's leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/today
    [[nodiscard]] auto list_today(
        GlobalRankingsListTodayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/today");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_week — Retrieves current-week leaderboard ranking data
    ///
    /// Retrieves rankings from the current-week leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/week
    [[nodiscard]] auto list_week(
        GlobalRankingsListWeekRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/week");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_all_time — Retrieves all-time leaderboard ranking data
    ///
    /// Retrieves rankings from the all-time leaderboard for the specified code. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `includeHiddenUsers`: Whether to include hidden users in ranking list. Omit to follow leaderboard config enableServerHiddenFilter, true to always include, false to always exclude.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime
    [[nodiscard]] auto list_all_time(
        GlobalRankingsListAllTimeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/alltime");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.include_hidden_users.has_value())
                builder = builder.with_query_param("includeHiddenUsers", req.include_hidden_users.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_cycle — Retrieves ranking data for a leaderboard cycle
    ///
    /// Retrieves rankings for the specified leaderboard cycle. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `cycleId`: Unique identifier of the leaderboard cycle.
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `includeHiddenUsers`: Whether to include hidden users in ranking list. Omit to follow leaderboard config enableServerHiddenFilter, true to always include, false to always exclude.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}
    [[nodiscard]] auto list_cycle(
        GlobalRankingsListCycleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardRankingResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}");
            builder = builder.with_path_param("cycleId", req.cycle_id);
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.include_hidden_users.has_value())
                builder = builder.with_query_param("includeHiddenUsers", req.include_hidden_users.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardRankingResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset_cycle — Deletes all user rankings for a leaderboard cycle
    ///
    /// Deletes all user rankings for the specified leaderboard cycle. Warning: This action permanently deletes all ranking data. Make sure to back up anything important before continuing.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `cycleId`: human readable unique code to identify cycles.
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}/reset
    [[nodiscard]] auto reset_cycle(
        GlobalRankingsResetCycleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}/reset");
            builder = builder.with_path_param("cycleId", req.cycle_id);
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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

    /// reset — Deletes all user rankings for a leaderboard
    ///
    /// Deletes all user rankings for the specified leaderboard code. Warning: This action permanently deletes all ranking data. Make sure to back up anything important before continuing.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/reset
    [[nodiscard]] auto reset(
        GlobalRankingsResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/reset");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::leaderboard

#endif // !ACCELBYTE_LEADERBOARD_GLOBAL_RANKINGS_RESOURCE_H_