// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_TICKETS_RESOURCE_H_
#define ACCELBYTE_SESSION_HISTORY_TICKETS_RESOURCE_H_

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

// TicketsListRequest — Get all matchmaking ticket history.
// GET /sessionhistory/v1/admin/namespaces/{namespace}/tickets
struct TicketsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_date;
    std::optional<std::string> game_mode;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> party_id;
    std::optional<std::string> region;
    std::optional<std::string> start_date;
    std::optional<std::string> user_i_ds;
};

// TicketsGetRequest — Get detail matchmaking ticket history by ticket ID.
// GET /sessionhistory/v1/admin/namespaces/{namespace}/tickets/{ticketId}
struct TicketsGetRequest {
    // Required fields
    std::string ticket_id;

    explicit TicketsGetRequest(std::string const& ticket_id)
        : ticket_id(ticket_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TicketsResource handles admin-scoped tickets operations.
class TicketsResource {
public:
    explicit TicketsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TicketsResource(TicketsResource const&) = delete;
    TicketsResource(TicketsResource&&) = default;
    auto operator=(TicketsResource const&) -> TicketsResource& = delete;
    auto operator=(TicketsResource&&) -> TicketsResource& = default;
    ~TicketsResource() = default;

    /// list — Get all matchmaking ticket history.
    ///
    /// Get all matchmaking ticket.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endDate`: End Date 2026-10-15T19:11:42Z
    /// - `gameMode`: Game Mode
    /// - `limit`: Pagination limit
    /// - `offset`: Pagination offset
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `partyID`: Party ID
    /// - `region`: Region
    /// - `startDate`: Start Date 2026-10-15T19:11:42Z
    /// - `userIDs`: User IDs
    ///
    /// GET /sessionhistory/v1/admin/namespaces/{namespace}/tickets
    [[nodiscard]] auto list(
        TicketsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsTicketDetailQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsTicketDetailQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/namespaces/{namespace}/tickets");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.game_mode.has_value())
                builder = builder.with_query_param("gameMode", req.game_mode.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.party_id.has_value())
                builder = builder.with_query_param("partyID", req.party_id.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
            if (req.user_i_ds.has_value())
                builder = builder.with_query_param("userIDs", req.user_i_ds.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsTicketDetailQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Get detail matchmaking ticket history by ticket ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ticketId`: ticket ID
    ///
    /// GET /sessionhistory/v1/admin/namespaces/{namespace}/tickets/{ticketId}
    [[nodiscard]] auto get(
        TicketsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsTicketObservabilityDetail, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsTicketObservabilityDetail, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/namespaces/{namespace}/tickets/{ticketId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ticketId", req.ticket_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsTicketObservabilityDetail>();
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

#endif // !ACCELBYTE_SESSION_HISTORY_TICKETS_RESOURCE_H_