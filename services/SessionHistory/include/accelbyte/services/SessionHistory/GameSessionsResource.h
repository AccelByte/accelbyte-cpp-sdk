// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_GAME_SESSIONS_RESOURCE_H_
#define ACCELBYTE_SESSION_HISTORY_GAME_SESSIONS_RESOURCE_H_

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

// GameSessionsListMyRequest — Get all game sessions history for current user.
// GET /sessionhistory/v1/public/namespaces/{namespace}/users/me/gamesessions
struct GameSessionsListMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
};

// GameSessionsResource handles public-scoped game-sessions operations.
class GameSessionsResource {
public:
    explicit GameSessionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameSessionsResource(GameSessionsResource const&) = delete;
    GameSessionsResource(GameSessionsResource&&) = default;
    auto operator=(GameSessionsResource const&) -> GameSessionsResource& = delete;
    auto operator=(GameSessionsResource&&) -> GameSessionsResource& = default;
    ~GameSessionsResource() = default;

    /// list_my — Get all game sessions history for current user.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Pagination limit
    /// - `offset`: Pagination offset
    /// - `order`: Order of the result. Supported: desc (default), asc
    ///
    /// GET /sessionhistory/v1/public/namespaces/{namespace}/users/me/gamesessions
    [[nodiscard]] auto list_my(
        GameSessionsListMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionDetailQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionDetailQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/public/namespaces/{namespace}/users/me/gamesessions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionDetailQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// GameSessionsListRequest — Get all game sessions history.
// GET /sessionhistory/v1/admin/namespaces/{namespace}/gamesessions
struct GameSessionsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> completed_only;
    std::optional<std::string> configuration_name;
    std::optional<std::string> ds_pod_name;
    std::optional<std::string> end_date;
    std::optional<std::string> game_session_id;
    std::optional<std::string> is_persistent;
    std::optional<std::string> joinability;
    std::optional<int64_t> limit;
    std::optional<std::string> match_pool;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> order_by;
    std::optional<std::string> start_date;
    std::optional<std::string> status_v2;
    std::optional<std::string> user_id;
};

// GameSessionsGetRequest — Get game session detail.
// GET /sessionhistory/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}
struct GameSessionsGetRequest {
    // Required fields
    std::string session_id;

    explicit GameSessionsGetRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsResource handles admin-scoped game-sessions operations.
class GameSessionsResource {
public:
    explicit GameSessionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameSessionsResource(GameSessionsResource const&) = delete;
    GameSessionsResource(GameSessionsResource&&) = default;
    auto operator=(GameSessionsResource const&) -> GameSessionsResource& = delete;
    auto operator=(GameSessionsResource&&) -> GameSessionsResource& = default;
    ~GameSessionsResource() = default;

    /// list — Get all game sessions history.
    ///
    /// Get all game sessions.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `completedOnly`: only query for session that already ended. supported: TRUE, FALSE
    /// - `configurationName`: configuration template name
    /// - `dsPodName`: pod name of a dedicated server
    /// - `endDate`: End date time in RFC 3339 format: 2026-10-15T19:11:42Z
    /// - `gameSessionID`: gamesession ID
    /// - `isPersistent`: game session is Persistent. supported: TRUE, FALSE
    /// - `joinability`: game session joinability to filter. joinability types: OPEN,CLOSED,INVITE_ONLY
    /// - `limit`: Pagination limit
    /// - `matchPool`: matchmaking pool
    /// - `offset`: Pagination offset
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `orderBy`: Order result by specific attribute. Supported: created_at (default), updated_at
    /// - `startDate`: Start date time in RFC 3339 format: 2026-10-15T19:11:42Z
    /// - `statusV2`: game session status to filter. supported status: NEED_TO_REQUEST,REQUESTED,AVAILABLE,FAILED_TO_REQUEST,UNKNOWN,ENDED,DS_ERROR,PREPARING
    /// - `userID`: user ID
    ///
    /// GET /sessionhistory/v1/admin/namespaces/{namespace}/gamesessions
    [[nodiscard]] auto list(
        GameSessionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionDetailQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionDetailQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/namespaces/{namespace}/gamesessions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.completed_only.has_value())
                builder = builder.with_query_param("completedOnly", req.completed_only.value());
            if (req.configuration_name.has_value())
                builder = builder.with_query_param("configurationName", req.configuration_name.value());
            if (req.ds_pod_name.has_value())
                builder = builder.with_query_param("dsPodName", req.ds_pod_name.value());
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.game_session_id.has_value())
                builder = builder.with_query_param("gameSessionID", req.game_session_id.value());
            if (req.is_persistent.has_value())
                builder = builder.with_query_param("isPersistent", req.is_persistent.value());
            if (req.joinability.has_value())
                builder = builder.with_query_param("joinability", req.joinability.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.match_pool.has_value())
                builder = builder.with_query_param("matchPool", req.match_pool.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.order_by.has_value())
                builder = builder.with_query_param("orderBy", req.order_by.value());
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
            if (req.status_v2.has_value())
                builder = builder.with_query_param("statusV2", req.status_v2.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionDetailQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Get game session detail.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:HISTORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: session ID
    ///
    /// GET /sessionhistory/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}
    [[nodiscard]] auto get(
        GameSessionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionDetail, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionDetail, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionDetail>();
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

#endif // !ACCELBYTE_SESSION_HISTORY_GAME_SESSIONS_RESOURCE_H_