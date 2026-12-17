// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_XRAY_TICKETS_RESOURCE_H_
#define ACCELBYTE_SESSION_HISTORY_XRAY_TICKETS_RESOURCE_H_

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

// XrayTicketsCreateRequest — Creates a ticket observability record
// POST /sessionhistory/v2/admin/namespaces/{namespace}/xray/tickets
struct XrayTicketsCreateRequest {
    // Required fields
    models::ApimodelsXRayTicketObservabilityRequest body;

    explicit XrayTicketsCreateRequest(models::ApimodelsXRayTicketObservabilityRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// XrayTicketsBulkCreateRequest — Creates ticket observability records in bulk
// POST /sessionhistory/v2/admin/namespaces/{namespace}/xray/tickets/bulk
struct XrayTicketsBulkCreateRequest {
    // Required fields
    models::ApimodelsXRayBulkTicketObservabilityRequest body;

    explicit XrayTicketsBulkCreateRequest(models::ApimodelsXRayBulkTicketObservabilityRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// XrayTicketsGetRequest — Query xray timeline
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/tickets/{ticketId}
struct XrayTicketsGetRequest {
    // Required fields
    std::string ticket_id;
    std::string end_date;
    std::string start_date;

    explicit XrayTicketsGetRequest(std::string const& ticket_id, std::string const& end_date, std::string const& start_date)
        : ticket_id(ticket_id), end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// XrayTicketsListByUserIdRequest — Query xray timeline
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/users/{userId}/tickets
struct XrayTicketsListByUserIdRequest {
    // Required fields
    std::string user_id;
    std::string end_date;
    std::string start_date;

    explicit XrayTicketsListByUserIdRequest(std::string const& user_id, std::string const& end_date, std::string const& start_date)
        : user_id(user_id), end_date(end_date), start_date(start_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> order_by;
};

// XrayTicketsResource handles admin-scoped xray-tickets operations.
class XrayTicketsResource {
public:
    explicit XrayTicketsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    XrayTicketsResource(XrayTicketsResource const&) = delete;
    XrayTicketsResource(XrayTicketsResource&&) = default;
    auto operator=(XrayTicketsResource const&) -> XrayTicketsResource& = delete;
    auto operator=(XrayTicketsResource&&) -> XrayTicketsResource& = default;
    ~XrayTicketsResource() = default;

    /// create — Creates a ticket observability record
    ///
    /// Submits a matchmaking observability record for a single ticket in the given namespace.
    ///
    /// All body attributes are optional:
    /// - timestamp: submission time for this record.
    /// - action: matchmaking result. Valid values: `matchFound`, `matchNotFound`, `flexed`.
    /// - ticketID: ticket ID.
    /// - matchID: match ID; populated only when matchmaking finds a match.
    /// - namespace: current namespace of the ticket.
    /// - gameMode: current match pool of the ticket.
    /// - activeAllianceRule: current active alliance rule set.
    /// - activeMatchingRule: current active matching rule set.
    /// - function: name of the caller function.
    /// - iteration: total iterations before matchmaking finds a match.
    /// - timeToMatchSec: time to match in seconds; populated only when matchmaking finds a match.
    /// - unmatchReason: reason why matchmaking failed to find a match.
    /// - remainingTickets: remaining tickets when matchmaking fails to find a match.
    /// - remainingPlayersPerTicket: remaining players per ticket when matchmaking fails to find a match.
    /// - unbackfillReason: reason why backfill could not complete.
    /// - isBackfillMatch: true when this is a backfill match rather than a new match.
    /// - isRuleSetFlexed: true when matchmaking flexes the rule set.
    /// - tickID: tick ID for the matchmaking tick.
    /// - sessionTickID: session tick ID to distinguish sessions when matching.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /sessionhistory/v2/admin/namespaces/{namespace}/xray/tickets
    [[nodiscard]] auto create(
        XrayTicketsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayTicketObservabilityResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayTicketObservabilityResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/tickets");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayTicketObservabilityResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_create — Creates ticket observability records in bulk
    ///
    /// Submits matchmaking observability records for a batch of tickets in a single call.
    ///
    /// Each entry in `ticketObservabilities` may include the following attributes (all optional):
    /// - timestamp: submission time for this record.
    /// - action: matchmaking result. Valid values: `matchFound`, `matchNotFound`, `flexed`.
    /// - ticketID: ticket ID.
    /// - matchID: match ID; populated only when matchmaking finds a match.
    /// - namespace: current namespace of the ticket.
    /// - gameMode: current match pool of the ticket.
    /// - activeAllianceRule: current active alliance rule set.
    /// - activeMatchingRule: current active matching rule set.
    /// - function: name of the caller function.
    /// - iteration: total iterations before matchmaking finds a match.
    /// - timeToMatchSec: time to match in seconds; populated only when matchmaking finds a match.
    /// - unmatchReason: reason why matchmaking failed to find a match.
    /// - remainingTickets: remaining tickets when matchmaking fails to find a match.
    /// - remainingPlayersPerTicket: remaining players per ticket when matchmaking fails to find a match.
    /// - unbackfillReason: reason why backfill could not complete.
    /// - isBackfillMatch: true when this is a backfill match rather than a new match.
    /// - isRuleSetFlexed: true when matchmaking flexes the rule set.
    /// - tickID: tick ID for the matchmaking tick.
    /// - sessionTickID: session tick ID to distinguish sessions when matching.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /sessionhistory/v2/admin/namespaces/{namespace}/xray/tickets/bulk
    [[nodiscard]] auto bulk_create(
        XrayTicketsBulkCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayBulkTicketObservabilityResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayBulkTicketObservabilityResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/tickets/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayBulkTicketObservabilityResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Query xray timeline
    ///
    /// Query xray timeline by ticketID
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ticketId`: ticket ID
    /// - `limit`: Pagination limit
    /// - `offset`: Pagination offset
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/tickets/{ticketId}
    [[nodiscard]] auto get(
        XrayTicketsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayTicketQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayTicketQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/tickets/{ticketId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ticketId", req.ticket_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayTicketQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_by_user_id — Query xray timeline
    ///
    /// Query xray timeline by userID or ticketID
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: user ID
    /// - `limit`: Pagination limit
    /// - `offset`: Pagination offset
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `orderBy`: Order result by specific attribute. only Supported: created_at (timestamp) default
    /// - `endDate`: End date time: 2026-10-15T19:11:42Z
    /// - `startDate`: Start date time. Format: 2026-10-15T19:11:42Z
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/users/{userId}/tickets
    [[nodiscard]] auto list_by_user_id(
        XrayTicketsListByUserIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayTicketQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayTicketQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/users/{userId}/tickets");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endDate", req.end_date);
            builder = builder.with_query_param("startDate", req.start_date);
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.order_by.has_value())
                builder = builder.with_query_param("orderBy", req.order_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayTicketQueryResponse>();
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

#endif // !ACCELBYTE_SESSION_HISTORY_XRAY_TICKETS_RESOURCE_H_