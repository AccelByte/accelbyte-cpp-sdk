// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_PARTIES_RESOURCE_H_
#define ACCELBYTE_SESSION_HISTORY_PARTIES_RESOURCE_H_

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

// PartiesListRequest — Get all parties history.
// GET /sessionhistory/v1/admin/namespaces/{namespace}/parties
struct PartiesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> configuration_name;
    std::optional<std::string> end_date;
    std::optional<std::string> joinability;
    std::optional<std::string> leader_id;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> order_by;
    std::optional<std::string> party_id;
    std::optional<std::string> start_date;
    std::optional<std::string> user_id;
};

// PartiesGetRequest — Get party detail.
// GET /sessionhistory/v1/admin/namespaces/{namespace}/parties/{sessionId}
struct PartiesGetRequest {
    // Required fields
    std::string session_id;

    explicit PartiesGetRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesResource handles admin-scoped parties operations.
class PartiesResource {
public:
    explicit PartiesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PartiesResource(PartiesResource const&) = delete;
    PartiesResource(PartiesResource&&) = default;
    auto operator=(PartiesResource const&) -> PartiesResource& = delete;
    auto operator=(PartiesResource&&) -> PartiesResource& = default;
    ~PartiesResource() = default;

    /// list — Get all parties history.
    ///
    /// Get all parties.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `configurationName`: Configuration Name
    /// - `endDate`: End date time in RFC 3339 format: 2026-10-15T19:11:42Z
    /// - `joinability`: joinability of the party
    /// - `leaderID`: leader ID
    /// - `limit`: Pagination limit
    /// - `offset`: Pagination offset
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `orderBy`: Order result by specific attribute. Supported: created_at (default), updated_at
    /// - `partyID`: party ID
    /// - `startDate`: Start date time in RFC 3339 format: 2026-10-15T19:11:42Z
    /// - `userID`: user ID
    ///
    /// GET /sessionhistory/v1/admin/namespaces/{namespace}/parties
    [[nodiscard]] auto list(
        PartiesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartyDetailQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartyDetailQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/namespaces/{namespace}/parties");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.configuration_name.has_value())
                builder = builder.with_query_param("configurationName", req.configuration_name.value());
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.joinability.has_value())
                builder = builder.with_query_param("joinability", req.joinability.value());
            if (req.leader_id.has_value())
                builder = builder.with_query_param("leaderID", req.leader_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.order_by.has_value())
                builder = builder.with_query_param("orderBy", req.order_by.value());
            if (req.party_id.has_value())
                builder = builder.with_query_param("partyID", req.party_id.value());
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartyDetailQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Get party detail.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: session ID
    ///
    /// GET /sessionhistory/v1/admin/namespaces/{namespace}/parties/{sessionId}
    [[nodiscard]] auto get(
        PartiesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartyDetail, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartyDetail, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/namespaces/{namespace}/parties/{sessionId}");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartyDetail>();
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

#endif // !ACCELBYTE_SESSION_HISTORY_PARTIES_RESOURCE_H_