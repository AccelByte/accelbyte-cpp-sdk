// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_MATCH_TICKETS_RESOURCE_H_
#define ACCELBYTE_MATCHMAKING_MATCH_TICKETS_RESOURCE_H_

#include "models/MatchmakingModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::matchmaking {

// MatchTicketsCreateRequest — Creates a matchmaking ticket
// POST /match2/v1/namespaces/{namespace}/match-tickets
struct MatchTicketsCreateRequest {
    // Required fields
    models::ApiMatchTicketRequest body;

    explicit MatchTicketsCreateRequest(models::ApiMatchTicketRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchTicketsGetMyRequest — Retrieves match tickets for the current user
// GET /match2/v1/namespaces/{namespace}/match-tickets/me
struct MatchTicketsGetMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> match_pool;
    std::optional<int64_t> offset;
};

// MatchTicketsGetRequest — Retrieves details for a match ticket
// GET /match2/v1/namespaces/{namespace}/match-tickets/{ticketid}
struct MatchTicketsGetRequest {
    // Required fields
    std::string ticketid;

    explicit MatchTicketsGetRequest(std::string const& ticketid)
        : ticketid(ticketid) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchTicketsDeleteRequest — Deletes a matchmaking ticket
// DELETE /match2/v1/namespaces/{namespace}/match-tickets/{ticketid}
struct MatchTicketsDeleteRequest {
    // Required fields
    std::string ticketid;

    explicit MatchTicketsDeleteRequest(std::string const& ticketid)
        : ticketid(ticketid) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchTicketsResource handles public-scoped match-tickets operations.
class MatchTicketsResource {
public:
    explicit MatchTicketsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    MatchTicketsResource(MatchTicketsResource const&) = delete;
    MatchTicketsResource(MatchTicketsResource&&) = default;
    auto operator=(MatchTicketsResource const&) -> MatchTicketsResource& = delete;
    auto operator=(MatchTicketsResource&&) -> MatchTicketsResource& = default;
    ~MatchTicketsResource() = default;

    /// create — Creates a matchmaking ticket
    ///
    /// Creates a new request for matchmaking.
    ///
    /// Cross Platform: Allow player to play game with "all" registered platforms.
    /// 1. You can enable Cross Platform through session service or create match ticket.
    /// a. via ticket: specify several cross_platform on create match ticket attributes. **[DEPRECATED]** client should not send from attribute; the backend populates `cross_platform` automatically.
    /// This value will override player attributes in session service. e.g. cross_platform:[xbox,psn,steam]
    /// b. via session service: set player/party cross_platform attributes.
    /// c. Enable match options ruleset with name cross_platform and type "all".
    /// ```
    /// {
    /// "name": "co-op",
    /// "data": {
    /// "alliance": {
    /// "min_number": 1,
    /// "max_number": 1,
    /// "player_min_number": 1,
    /// "player_max_number": 4
    /// },
    /// "match_options": {
    /// "options": [
    /// {"name": "cross_platform", "type": "all"}
    /// ]
    /// }
    /// }
    /// }
    /// ```
    /// 2. Cross Platform can be disabled from the matchpool configuration `crossplay_disabled=true`
    /// 3. When matchpool `crossplay_disabled=false`
    /// * request attribute cross_platform is empty **[Recommended]**:
    /// * Matchmaking will consider Party leader `crossplayEnabled` preference or Session attribute `crossplayEnabled` preference.
    /// * When `crossplayEnabled=true` matchmaking populates `cross_platforms` attributes from [active login methods](/iam/apidocs/#/Third%20Party%20Credential/RetrieveAllActiveThirdPartyLoginPlatformCredentialPublicV3), otherwise it sets them to the leader's current platform.
    /// * When `crossplayEnabled=false` matchmaking sets `cross_platforms` attributes to the user's currentPlatform.
    /// * request attribute cross_platform is not empty **[Not Recommended]**:
    /// * Cross Platform can be disabled with specify only ONE cross_platform. Current matchmaking use this behavior. e.g. cross_platform:[xbox]
    /// * Multiple cross_platform values is considered to be crossplay enabled
    /// 4. This behavior only works for Default Matchmaker. Custom matchmaker (custom gRPC matchmaker) need to consider this on its own implementation.
    ///
    /// ExcludedSessions: allow player to list out game sessions that they want to avoid matching, for example a match that they've recently left or get kicked out from.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:TICKET [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /match2/v1/namespaces/{namespace}/match-tickets
    [[nodiscard]] auto create(
        MatchTicketsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiMatchTicketResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiMatchTicketResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-tickets");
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
                return nlohmann::json::parse(resp.body).get<models::ApiMatchTicketResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_my — Retrieves match tickets for the current user
    ///
    /// Retrieves matchmaking tickets belonging to the current user. Pagination is offset-based using the limit and offset query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:TICKET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `matchPool`: Name of the match pool to filter tickets by.
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /match2/v1/namespaces/{namespace}/match-tickets/me
    [[nodiscard]] auto get_my(
        MatchTicketsGetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiMatchTicketStatuses, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiMatchTicketStatuses, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-tickets/me");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.match_pool.has_value())
                builder = builder.with_query_param("matchPool", req.match_pool.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApiMatchTicketStatuses>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves details for a match ticket
    ///
    /// Returns the details of the specified matchmaking ticket.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:TICKET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ticketid`: Id of the ticket to get the status of
    ///
    /// GET /match2/v1/namespaces/{namespace}/match-tickets/{ticketid}
    [[nodiscard]] auto get(
        MatchTicketsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiMatchTicketStatus, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiMatchTicketStatus, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-tickets/{ticketid}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ticketid", req.ticketid);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiMatchTicketStatus>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a matchmaking ticket
    ///
    /// Deletes an existing matchmaking ticket.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:TICKET [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ticketid`: ID of the match ticket
    ///
    /// DELETE /match2/v1/namespaces/{namespace}/match-tickets/{ticketid}
    [[nodiscard]] auto delete_(
        MatchTicketsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-tickets/{ticketid}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ticketid", req.ticketid);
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

} // namespace accelbyte::matchmaking

#endif // !ACCELBYTE_MATCHMAKING_MATCH_TICKETS_RESOURCE_H_