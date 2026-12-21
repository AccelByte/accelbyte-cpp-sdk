// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_XRAY_METRICS_RESOURCE_H_
#define ACCELBYTE_SESSION_HISTORY_XRAY_METRICS_RESOURCE_H_

#include "models/SessionHistoryModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::session_history {

namespace admin {

// XrayMetricsGetAcquiringDsRequest — Query total success and failed claim DS
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/acquiring-ds
struct XrayMetricsGetAcquiringDsRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetAcquiringDsRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsGetAcquiringDsWaitTimeAvgRequest — Query acquiring ds wait time average
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/acquiring-ds-wait-time-avg
struct XrayMetricsGetAcquiringDsWaitTimeAvgRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetAcquiringDsWaitTimeAvgRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsGetMatchLengthDurationAvgRequest — Query match length duration avg
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/match-length-duration-avg
struct XrayMetricsGetMatchLengthDurationAvgRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetMatchLengthDurationAvgRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsGetMatchLengthDurationP99Request — Query match length duration p99
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/match-length-duration-p99
struct XrayMetricsGetMatchLengthDurationP99Request {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetMatchLengthDurationP99Request(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsGetTotalActiveSessionsRequest — Query total active session
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-active-session
struct XrayMetricsGetTotalActiveSessionsRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetTotalActiveSessionsRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
    std::optional<std::string> region;
};

// XrayMetricsGetTotalMatchesRequest — Query total match
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-match
struct XrayMetricsGetTotalMatchesRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetTotalMatchesRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsGetTotalPlayersPerSessionAvgRequest — Query total player persession average
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-player-persession-avg
struct XrayMetricsGetTotalPlayersPerSessionAvgRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetTotalPlayersPerSessionAvgRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsGetTotalTicketsCanceledRequest — Query total ticket canceled
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-canceled
struct XrayMetricsGetTotalTicketsCanceledRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetTotalTicketsCanceledRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsGetTotalTicketsCreatedRequest — Query total ticket created
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-created
struct XrayMetricsGetTotalTicketsCreatedRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetTotalTicketsCreatedRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsGetTotalTicketsExpiredRequest — Query total ticket expired
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-expired
struct XrayMetricsGetTotalTicketsExpiredRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetTotalTicketsExpiredRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsGetTotalTicketsMatchedRequest — Query total ticket match
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-match
struct XrayMetricsGetTotalTicketsMatchedRequest {
    // Required fields
    std::string end_date;
    std::string start_date;

    explicit XrayMetricsGetTotalTicketsMatchedRequest(std::string const& end_date, std::string const& start_date)
        : end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> match_pool;
};

// XrayMetricsResource handles admin-scoped xray-metrics operations.
class XrayMetricsResource {
public:
    explicit XrayMetricsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    XrayMetricsResource(XrayMetricsResource const&) = delete;
    XrayMetricsResource(XrayMetricsResource&&) = default;
    auto operator=(XrayMetricsResource const&) -> XrayMetricsResource& = delete;
    auto operator=(XrayMetricsResource&&) -> XrayMetricsResource& = default;
    ~XrayMetricsResource() = default;

    /// get_acquiring_ds — Query total success and failed claim DS
    ///
    /// Query total success and failed claim DS.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/acquiring-ds
    [[nodiscard]] auto get_acquiring_ds(
        XrayMetricsGetAcquiringDsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayAcquiringDsQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayAcquiringDsQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/acquiring-ds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayAcquiringDsQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_acquiring_ds_wait_time_avg — Query acquiring ds wait time average
    ///
    /// Query acquiring ds wait time average. time in seconds
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/acquiring-ds-wait-time-avg
    [[nodiscard]] auto get_acquiring_ds_wait_time_avg(
        XrayMetricsGetAcquiringDsWaitTimeAvgRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayAcquiringDsWaitTimeQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayAcquiringDsWaitTimeQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/acquiring-ds-wait-time-avg");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayAcquiringDsWaitTimeQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_match_length_duration_avg — Query match length duration avg
    ///
    /// Query match length duration avg. time in seconds
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/match-length-duration-avg
    [[nodiscard]] auto get_match_length_duration_avg(
        XrayMetricsGetMatchLengthDurationAvgRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchLengthDurationQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchLengthDurationQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/match-length-duration-avg");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchLengthDurationQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_match_length_duration_p99 — Query match length duration p99
    ///
    /// Query match length duration p99. time in seconds
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/match-length-duration-p99
    [[nodiscard]] auto get_match_length_duration_p99(
        XrayMetricsGetMatchLengthDurationP99Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchLengthDurationQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchLengthDurationQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/match-length-duration-p99");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchLengthDurationQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_total_active_sessions — Query total active session
    ///
    /// Query total active session.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `region`: region name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-active-session
    [[nodiscard]] auto get_total_active_sessions(
        XrayMetricsGetTotalActiveSessionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayTotalActiveSessionQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayTotalActiveSessionQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-active-session");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayTotalActiveSessionQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_total_matches — Query total match
    ///
    /// Query total match.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-match
    [[nodiscard]] auto get_total_matches(
        XrayMetricsGetTotalMatchesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchMatchmakingQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchMatchmakingQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-match");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchMatchmakingQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_total_players_per_session_avg — Query total player persession average
    ///
    /// Query total player persession average.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-player-persession-avg
    [[nodiscard]] auto get_total_players_per_session_avg(
        XrayMetricsGetTotalPlayersPerSessionAvgRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayTotalPlayerPersessionAVGQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayTotalPlayerPersessionAVGQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-player-persession-avg");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayTotalPlayerPersessionAVGQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_total_tickets_canceled — Query total ticket canceled
    ///
    /// Query total ticket canceled.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-canceled
    [[nodiscard]] auto get_total_tickets_canceled(
        XrayMetricsGetTotalTicketsCanceledRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayCanceledMatchmakingTicketQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayCanceledMatchmakingTicketQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-canceled");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayCanceledMatchmakingTicketQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_total_tickets_created — Query total ticket created
    ///
    /// Query total ticket created.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-created
    [[nodiscard]] auto get_total_tickets_created(
        XrayMetricsGetTotalTicketsCreatedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayCreatedMatchmakingTicketQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayCreatedMatchmakingTicketQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-created");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayCreatedMatchmakingTicketQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_total_tickets_expired — Query total ticket expired
    ///
    /// Query total ticket expired.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-expired
    [[nodiscard]] auto get_total_tickets_expired(
        XrayMetricsGetTotalTicketsExpiredRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayExpiredMatchmakingTicketQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayExpiredMatchmakingTicketQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-expired");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayExpiredMatchmakingTicketQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_total_tickets_matched — Query total ticket match
    ///
    /// Query total ticket match.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `matchPool`: match pool name
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-match
    [[nodiscard]] auto get_total_tickets_matched(
        XrayMetricsGetTotalTicketsMatchedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchMatchmakingTicketQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchMatchmakingTicketQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/metrics/total-ticket-match");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.match_pool.has_value()) {
                std::string joined;
                for (auto const& v : req.match_pool.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("matchPool", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchMatchmakingTicketQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::session_history

#endif // !ACCELBYTE_SESSION_HISTORY_XRAY_METRICS_RESOURCE_H_