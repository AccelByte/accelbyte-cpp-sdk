// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_XRAY_MATCHES_RESOURCE_H_
#define ACCELBYTE_SESSION_HISTORY_XRAY_MATCHES_RESOURCE_H_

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

// XrayMatchesListHistoriesRequest — Query xray match histories
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/matches/{matchId}/histories
struct XrayMatchesListHistoriesRequest {
    // Required fields
    std::string match_id;

    explicit XrayMatchesListHistoriesRequest(std::string const& match_id)
        : match_id(match_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// XrayMatchesListTicketHistoriesRequest — Query xray match ticket histories
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/matches/{matchId}/ticket-histories
struct XrayMatchesListTicketHistoriesRequest {
    // Required fields
    std::string match_id;

    explicit XrayMatchesListTicketHistoriesRequest(std::string const& match_id)
        : match_id(match_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// XrayMatchesListTicketsRequest — Query xray timeline by matchID
// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/matches/{matchId}/tickets
struct XrayMatchesListTicketsRequest {
    // Required fields
    std::string match_id;

    explicit XrayMatchesListTicketsRequest(std::string const& match_id)
        : match_id(match_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// XrayMatchesResource handles admin-scoped xray-matches operations.
class XrayMatchesResource {
public:
    explicit XrayMatchesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    XrayMatchesResource(XrayMatchesResource const&) = delete;
    XrayMatchesResource(XrayMatchesResource&&) = default;
    auto operator=(XrayMatchesResource const&) -> XrayMatchesResource& = delete;
    auto operator=(XrayMatchesResource&&) -> XrayMatchesResource& = default;
    ~XrayMatchesResource() = default;

    /// list_histories — Query xray match histories
    ///
    /// Query xray match histories.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `matchId`: match id
    /// - `namespace`: Game namespace
    /// - `limit`: Pagination limit
    /// - `offset`: Pagination offset
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/matches/{matchId}/histories
    [[nodiscard]] auto list_histories(
        XrayMatchesListHistoriesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchHistorQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchHistorQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/matches/{matchId}/histories");
            builder = builder.with_path_param("matchId", req.match_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchHistorQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_ticket_histories — Query xray match ticket histories
    ///
    /// Query xray match ticket histories.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `matchId`: match id
    /// - `namespace`: Game namespace
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/matches/{matchId}/ticket-histories
    [[nodiscard]] auto list_ticket_histories(
        XrayMatchesListTicketHistoriesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchTicketHistoryQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchTicketHistoryQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/matches/{matchId}/ticket-histories");
            builder = builder.with_path_param("matchId", req.match_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchTicketHistoryQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_tickets — Query xray timeline by matchID
    ///
    /// Query xray timeline by matchID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `matchId`: match ID
    /// - `namespace`: Game namespace
    ///
    /// GET /sessionhistory/v2/admin/namespaces/{namespace}/xray/matches/{matchId}/tickets
    [[nodiscard]] auto list_tickets(
        XrayMatchesListTicketsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsXRayMatchesQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsXRayMatchesQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v2/admin/namespaces/{namespace}/xray/matches/{matchId}/tickets");
            builder = builder.with_path_param("matchId", req.match_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsXRayMatchesQueryResponse>();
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

#endif // !ACCELBYTE_SESSION_HISTORY_XRAY_MATCHES_RESOURCE_H_