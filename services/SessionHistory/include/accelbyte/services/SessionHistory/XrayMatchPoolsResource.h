// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_XRAY_MATCH_POOLS_RESOURCE_H_
#define ACCELBYTE_SESSION_HISTORY_XRAY_MATCH_POOLS_RESOURCE_H_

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

// XrayMatchPoolsGetRequest — Query xray match pool
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}
struct XrayMatchPoolsGetRequest {
    // Required fields
    std::vector<std::string> pool_name;
    std::string end_date;
    std::string start_date;

    explicit XrayMatchPoolsGetRequest(std::vector<std::string> const& pool_name, std::string const& end_date, std::string const& start_date)
        : pool_name(pool_name), end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// XrayMatchPoolsListTicksRequest — Query xray match pool ticks
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}/pods/{podName}/ticks
struct XrayMatchPoolsListTicksRequest {
    // Required fields
    std::string pod_name;
    std::string pool_name;
    std::string end_date;
    std::string start_date;

    explicit XrayMatchPoolsListTicksRequest(std::string const& pod_name, std::string const& pool_name, std::string const& end_date, std::string const& start_date)
        : pod_name(pod_name), pool_name(pool_name), end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> all;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// XrayMatchPoolsListTickMatchesRequest — Query xray match pool tick matches by tick id
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}/pods/{podName}/ticks/{tickId}/matches
struct XrayMatchPoolsListTickMatchesRequest {
    // Required fields
    std::string pod_name;
    std::string pool_name;
    std::string tick_id;

    explicit XrayMatchPoolsListTickMatchesRequest(std::string const& pod_name, std::string const& pool_name, std::string const& tick_id)
        : pod_name(pod_name), pool_name(pool_name), tick_id(tick_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// XrayMatchPoolsListTickTicketsRequest — Query xray match pool tick tickets by tick id
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}/pods/{podName}/ticks/{tickId}/tickets
struct XrayMatchPoolsListTickTicketsRequest {
    // Required fields
    std::string pod_name;
    std::string pool_name;
    std::string tick_id;

    explicit XrayMatchPoolsListTickTicketsRequest(std::string const& pod_name, std::string const& pool_name, std::string const& tick_id)
        : pod_name(pod_name), pool_name(pool_name), tick_id(tick_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// XrayMatchPoolsResource handles admin-scoped xray-match-pools operations.
class XrayMatchPoolsResource {
public:
    explicit XrayMatchPoolsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    XrayMatchPoolsResource(XrayMatchPoolsResource const&) = delete;
    XrayMatchPoolsResource(XrayMatchPoolsResource&&) = default;
    auto operator=(XrayMatchPoolsResource const&) -> XrayMatchPoolsResource& = delete;
    auto operator=(XrayMatchPoolsResource&&) -> XrayMatchPoolsResource& = default;
    ~XrayMatchPoolsResource() = default;

    /// get — Query xray match pool
    ///
    /// Query xray match pool.
    /// query can using matchpool array with separate &#34;,&#34;
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `poolName`: match pool names
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}
    [[nodiscard]] auto get(
        XrayMatchPoolsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchPoolQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchPoolQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            {
                std::string joined;
                for (auto const& v : req.pool_name) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_path_param("poolName", joined);
            }
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchPoolQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_ticks — Query xray match pool ticks
    ///
    /// Query xray match pool ticks.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `podName`: pod name
    /// - `poolName`: match pool name
    /// - `all`: Set value to 'true' to get all record, included with 0 value
    /// - `limit`: Pagination limit
    /// - `offset`: Pagination offset
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}/pods/{podName}/ticks
    [[nodiscard]] auto list_ticks(
        XrayMatchPoolsListTicksRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchPoolPodTickQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchPoolPodTickQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}/pods/{podName}/ticks");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("podName", req.pod_name);
            builder = builder.with_path_param("poolName", req.pool_name);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.all.has_value())
                builder = builder.with_query_param("all", req.all.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchPoolPodTickQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_tick_matches — Query xray match pool tick matches by tick id
    ///
    /// Query xray match pool tick matches by tick id.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `podName`: pod name
    /// - `poolName`: match pool name
    /// - `tickId`: tick id
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}/pods/{podName}/ticks/{tickId}/matches
    [[nodiscard]] auto list_tick_matches(
        XrayMatchPoolsListTickMatchesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchPoolPodTickMatchResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchPoolPodTickMatchResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}/pods/{podName}/ticks/{tickId}/matches");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("podName", req.pod_name);
            builder = builder.with_path_param("poolName", req.pool_name);
            builder = builder.with_path_param("tickId", req.tick_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchPoolPodTickMatchResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_tick_tickets — Query xray match pool tick tickets by tick id
    ///
    /// Query xray match pool tick tickets detail by tick id.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `podName`: pod name
    /// - `poolName`: match pool name
    /// - `tickId`: tick id
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}/pods/{podName}/ticks/{tickId}/tickets
    [[nodiscard]] auto list_tick_tickets(
        XrayMatchPoolsListTickTicketsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchPoolPodTickTicketResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchPoolPodTickTicketResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/match-pools/{poolName}/pods/{podName}/ticks/{tickId}/tickets");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("podName", req.pod_name);
            builder = builder.with_path_param("poolName", req.pool_name);
            builder = builder.with_path_param("tickId", req.tick_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchPoolPodTickTicketResponse>();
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

#endif // !ACCELBYTE_SESSION_HISTORY_XRAY_MATCH_POOLS_RESOURCE_H_