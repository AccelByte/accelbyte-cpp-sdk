// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_MATCHMAKING_HISTORIES_RESOURCE_H_
#define ACCELBYTE_SESSION_HISTORY_MATCHMAKING_HISTORIES_RESOURCE_H_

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

// MatchmakingHistoriesListRequest — Get all matchmaking history.
// GET /sessionhistory/v1/admin/namespaces/{namespace}/matchmaking
struct MatchmakingHistoriesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> game_session_id;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> order_by;
    std::optional<std::string> ticket_id;
    std::optional<std::string> user_id;
};

// MatchmakingHistoriesGetBySessionIdRequest — Get detail matchmaking history by session ID.
// GET /sessionhistory/v1/admin/namespaces/{namespace}/matchmaking/session/{sessionId}
struct MatchmakingHistoriesGetBySessionIdRequest {
    // Required fields
    std::string session_id;

    explicit MatchmakingHistoriesGetBySessionIdRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchmakingHistoriesGetByTicketIdRequest — Get detail matchmaking history by ticket ID.
// GET /sessionhistory/v1/admin/namespaces/{namespace}/matchmaking/ticket/{ticketId}
struct MatchmakingHistoriesGetByTicketIdRequest {
    // Required fields
    std::string ticket_id;

    explicit MatchmakingHistoriesGetByTicketIdRequest(std::string const& ticket_id)
        : ticket_id(ticket_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchmakingHistoriesResource handles admin-scoped matchmaking-histories operations.
class MatchmakingHistoriesResource {
public:
    explicit MatchmakingHistoriesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    MatchmakingHistoriesResource(MatchmakingHistoriesResource const&) = delete;
    MatchmakingHistoriesResource(MatchmakingHistoriesResource&&) = default;
    auto operator=(MatchmakingHistoriesResource const&) -> MatchmakingHistoriesResource& = delete;
    auto operator=(MatchmakingHistoriesResource&&) -> MatchmakingHistoriesResource& = default;
    ~MatchmakingHistoriesResource() = default;

    /// list — Get all matchmaking history.
    ///
    /// Get all matchmaking.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `gameSessionID`: gamesession ID
    /// - `limit`: Pagination limit
    /// - `offset`: Pagination offset
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `orderBy`: Order result by specific attribute. Supported: expiredAt (default)
    /// - `ticketID`: ticket ID
    /// - `userID`: user ID
    ///
    /// GET /sessionhistory/v1/admin/namespaces/{namespace}/matchmaking
    [[nodiscard]] auto list(
        MatchmakingHistoriesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsMatchmakingDetailQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsMatchmakingDetailQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/namespaces/{namespace}/matchmaking");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.game_session_id.has_value())
                builder = builder.with_query_param("gameSessionID", req.game_session_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.order_by.has_value())
                builder = builder.with_query_param("orderBy", req.order_by.value());
            if (req.ticket_id.has_value())
                builder = builder.with_query_param("ticketID", req.ticket_id.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userID", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsMatchmakingDetailQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_session_id — Get detail matchmaking history by session ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: session ID
    ///
    /// GET /sessionhistory/v1/admin/namespaces/{namespace}/matchmaking/session/{sessionId}
    [[nodiscard]] auto get_by_session_id(
        MatchmakingHistoriesGetBySessionIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsMatchmakingDetail, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsMatchmakingDetail, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/namespaces/{namespace}/matchmaking/session/{sessionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsMatchmakingDetail>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_ticket_id — Get detail matchmaking history by ticket ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ticketId`: ticket ID
    ///
    /// GET /sessionhistory/v1/admin/namespaces/{namespace}/matchmaking/ticket/{ticketId}
    [[nodiscard]] auto get_by_ticket_id(
        MatchmakingHistoriesGetByTicketIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsMatchmakingDetail, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsMatchmakingDetail, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/namespaces/{namespace}/matchmaking/ticket/{ticketId}");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsMatchmakingDetail>();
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

#endif // !ACCELBYTE_SESSION_HISTORY_MATCHMAKING_HISTORIES_RESOURCE_H_