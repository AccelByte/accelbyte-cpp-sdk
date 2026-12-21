// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_BACKFILL_RESOURCE_H_
#define ACCELBYTE_MATCHMAKING_BACKFILL_RESOURCE_H_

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

// BackfillCreateRequest — Creates a backfill ticket
// POST /match2/v1/namespaces/{namespace}/backfill
struct BackfillCreateRequest {
    // Required fields
    models::ApiBackFillCreateRequest body;

    explicit BackfillCreateRequest(models::ApiBackFillCreateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BackfillGetProposalRequest — Retrieves a backfill proposal for the session
// GET /match2/v1/namespaces/{namespace}/backfill/proposal
struct BackfillGetProposalRequest {
    // Required fields
    std::string session_id;

    explicit BackfillGetProposalRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BackfillGetRequest — Retrieves a backfill ticket by ID
// GET /match2/v1/namespaces/{namespace}/backfill/{backfillID}
struct BackfillGetRequest {
    // Required fields
    std::string backfill_id;

    explicit BackfillGetRequest(std::string const& backfill_id)
        : backfill_id(backfill_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BackfillDeleteRequest — Deletes a backfill ticket
// DELETE /match2/v1/namespaces/{namespace}/backfill/{backfillID}
struct BackfillDeleteRequest {
    // Required fields
    std::string backfill_id;

    explicit BackfillDeleteRequest(std::string const& backfill_id)
        : backfill_id(backfill_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BackfillAcceptRequest — Accepts a backfill proposal
// PUT /match2/v1/namespaces/{namespace}/backfill/{backfillID}/proposal/accept
struct BackfillAcceptRequest {
    // Required fields
    std::string backfill_id;
    models::ApiBackFillAcceptRequest body;

    explicit BackfillAcceptRequest(std::string const& backfill_id, models::ApiBackFillAcceptRequest const& body)
        : backfill_id(backfill_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BackfillRejectRequest — Rejects a backfill proposal
// PUT /match2/v1/namespaces/{namespace}/backfill/{backfillID}/proposal/reject
struct BackfillRejectRequest {
    // Required fields
    std::string backfill_id;
    models::ApiBackFillRejectRequest body;

    explicit BackfillRejectRequest(std::string const& backfill_id, models::ApiBackFillRejectRequest const& body)
        : backfill_id(backfill_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BackfillResource handles public-scoped backfill operations.
class BackfillResource {
public:
    explicit BackfillResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    BackfillResource(BackfillResource const&) = delete;
    BackfillResource(BackfillResource&&) = default;
    auto operator=(BackfillResource const&) -> BackfillResource& = delete;
    auto operator=(BackfillResource&&) -> BackfillResource& = default;
    ~BackfillResource() = default;

    /// create — Creates a backfill ticket
    ///
    /// Creates a backfill ticket for the specified namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:BACKFILL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /match2/v1/namespaces/{namespace}/backfill
    [[nodiscard]] auto create(
        BackfillCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiBackfillCreateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiBackfillCreateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/backfill");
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
                return nlohmann::json::parse(resp.body).get<models::ApiBackfillCreateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_proposal — Retrieves a backfill proposal for the session
    ///
    /// Returns the current backfill proposal for the specified namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:BACKFILL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionID`: Unique identifier of the game session to retrieve a backfill proposal for.
    ///
    /// GET /match2/v1/namespaces/{namespace}/backfill/proposal
    [[nodiscard]] auto get_proposal(
        BackfillGetProposalRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiBackfillProposalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiBackfillProposalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/backfill/proposal");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("sessionID", req.session_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiBackfillProposalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a backfill ticket by ID
    ///
    /// Returns a backfill ticket by its ID.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:BACKFILL [READ]
    ///
    /// Request fields:
    ///
    /// - `backfillID`: Unique identifier of the backfill ticket to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /match2/v1/namespaces/{namespace}/backfill/{backfillID}
    [[nodiscard]] auto get(
        BackfillGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiBackfillGetResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiBackfillGetResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/backfill/{backfillID}");
            builder = builder.with_path_param("backfillID", req.backfill_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApiBackfillGetResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a backfill ticket
    ///
    /// Deletes an existing backfill ticket.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:BACKFILL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `backfillID`: Unique identifier of the backfill ticket to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /match2/v1/namespaces/{namespace}/backfill/{backfillID}
    [[nodiscard]] auto delete_(
        BackfillDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/backfill/{backfillID}");
            builder = builder.with_path_param("backfillID", req.backfill_id);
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

    /// accept — Accepts a backfill proposal
    ///
    /// Accepts a backfill proposal for the specified backfill ticket. Use **acceptedTicketIds** to selectively accept specific tickets; the matchmaker rejects and reactivates any unlisted tickets for future proposals. Omit **acceptedTicketIds** or leave it nil to accept all tickets in the proposal.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:BACKFILL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `backfillID`: Unique identifier of the backfill ticket whose proposal to accept.
    /// - `namespace`: Game namespace
    ///
    /// PUT /match2/v1/namespaces/{namespace}/backfill/{backfillID}/proposal/accept
    [[nodiscard]] auto accept(
        BackfillAcceptRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameSession, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameSession, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/backfill/{backfillID}/proposal/accept");
            builder = builder.with_path_param("backfillID", req.backfill_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameSession>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reject — Rejects a backfill proposal
    ///
    /// Rejects the current backfill proposal for the specified namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:BACKFILL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `backfillID`: Unique identifier of the backfill ticket whose proposal to reject.
    /// - `namespace`: Game namespace
    ///
    /// PUT /match2/v1/namespaces/{namespace}/backfill/{backfillID}/proposal/reject
    [[nodiscard]] auto reject(
        BackfillRejectRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/backfill/{backfillID}/proposal/reject");
            builder = builder.with_path_param("backfillID", req.backfill_id);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// BackfillSearchRequest — Queries backfill tickets in the namespace
// GET /match2/v1/namespaces/{namespace}/backfill
struct BackfillSearchRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> from_time;
    std::optional<bool> is_active;
    std::optional<int64_t> limit;
    std::optional<std::string> match_pool;
    std::optional<int64_t> offset;
    std::optional<std::string> player_id;
    std::optional<std::string> region;
    std::optional<std::string> session_id;
    std::optional<std::string> to_time;
};

// BackfillResource handles admin-scoped backfill operations.
class BackfillResource {
public:
    explicit BackfillResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    BackfillResource(BackfillResource const&) = delete;
    BackfillResource(BackfillResource&&) = default;
    auto operator=(BackfillResource const&) -> BackfillResource& = delete;
    auto operator=(BackfillResource&&) -> BackfillResource& = default;
    ~BackfillResource() = default;

    /// search — Queries backfill tickets in the namespace
    ///
    /// Queries backfill tickets in the namespace. Supports filtering by active status, match pool, time range, session ID, player ID, and region. Pagination is offset-based using the limit and offset parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:BACKFILL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `fromTime`: Beginning of backfill ticket creation time range in RFC 3339 format e.g. 2022-10-21T07:20:50Z
    /// - `isActive`: Whether to filter to only active backfill tickets. Omit to return both active and inactive.
    /// - `limit`: Number of results to return
    /// - `matchPool`: Name of the match pool to filter backfill tickets by.
    /// - `offset`: Number of results to skip for pagination
    /// - `playerID`: Player ID of the backfilled session (WARNING: slow)
    /// - `region`: Preferred region of the backfilled session (WARNING: slow)
    /// - `sessionID`: Unique identifier of the backfill session to filter by.
    /// - `toTime`: End of backfill ticket creation time range in RFC 3339 format e.g. 2022-10-21T07:20:50Z
    ///
    /// GET /match2/v1/namespaces/{namespace}/backfill
    [[nodiscard]] auto search(
        BackfillSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiListBackfillQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiListBackfillQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/backfill");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.from_time.has_value())
                builder = builder.with_query_param("fromTime", req.from_time.value());
            if (req.is_active.has_value())
                builder = builder.with_query_param("isActive", req.is_active.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.match_pool.has_value())
                builder = builder.with_query_param("matchPool", req.match_pool.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.player_id.has_value())
                builder = builder.with_query_param("playerID", req.player_id.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.session_id.has_value())
                builder = builder.with_query_param("sessionID", req.session_id.value());
            if (req.to_time.has_value())
                builder = builder.with_query_param("toTime", req.to_time.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiListBackfillQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::matchmaking

#endif // !ACCELBYTE_MATCHMAKING_BACKFILL_RESOURCE_H_