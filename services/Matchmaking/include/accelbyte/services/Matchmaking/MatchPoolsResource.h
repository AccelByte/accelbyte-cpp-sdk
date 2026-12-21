// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_MATCH_POOLS_RESOURCE_H_
#define ACCELBYTE_MATCHMAKING_MATCH_POOLS_RESOURCE_H_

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

// MatchPoolsGetMetricRequest — Retrieves metrics for a match pool
// GET /match2/v1/namespaces/{namespace}/match-pools/{pool}/metrics
struct MatchPoolsGetMetricRequest {
    // Required fields
    std::string pool;

    explicit MatchPoolsGetMetricRequest(std::string const& pool)
        : pool(pool) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchPoolsGetUserMetricRequest — Retrieves player metrics for a match pool
// GET /match2/v1/public/namespaces/{namespace}/match-pools/{pool}/metrics/player
struct MatchPoolsGetUserMetricRequest {
    // Required fields
    std::string pool;

    explicit MatchPoolsGetUserMetricRequest(std::string const& pool)
        : pool(pool) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchPoolsResource handles public-scoped match-pools operations.
class MatchPoolsResource {
public:
    explicit MatchPoolsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    MatchPoolsResource(MatchPoolsResource const&) = delete;
    MatchPoolsResource(MatchPoolsResource&&) = default;
    auto operator=(MatchPoolsResource const&) -> MatchPoolsResource& = delete;
    auto operator=(MatchPoolsResource&&) -> MatchPoolsResource& = default;
    ~MatchPoolsResource() = default;

    /// get_metric — Retrieves metrics for a match pool
    ///
    /// Returns metrics for the specified match pool. The result includes queueTime in seconds.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:POOL:METRICS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `pool`: Name of the match pool
    ///
    /// GET /match2/v1/namespaces/{namespace}/match-pools/{pool}/metrics
    [[nodiscard]] auto get_metric(
        MatchPoolsGetMetricRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiTicketMetricResultRecord, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiTicketMetricResultRecord, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-pools/{pool}/metrics");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("pool", req.pool);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiTicketMetricResultRecord>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_user_metric — Retrieves player metrics for a match pool
    ///
    /// Returns player metrics for the specified match pool.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:POOL:METRICS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `pool`: Name of the match pool
    ///
    /// GET /match2/v1/public/namespaces/{namespace}/match-pools/{pool}/metrics/player
    [[nodiscard]] auto get_user_metric(
        MatchPoolsGetUserMetricRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiPlayerMetricRecord, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiPlayerMetricRecord, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/public/namespaces/{namespace}/match-pools/{pool}/metrics/player");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("pool", req.pool);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiPlayerMetricRecord>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// MatchPoolsListRequest — Lists match pools in the namespace
// GET /match2/v1/namespaces/{namespace}/match-pools
struct MatchPoolsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
};

// MatchPoolsCreateRequest — Creates a match pool
// POST /match2/v1/namespaces/{namespace}/match-pools
struct MatchPoolsCreateRequest {
    // Required fields
    models::ApiMatchPool body;

    explicit MatchPoolsCreateRequest(models::ApiMatchPool const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchPoolsGetRequest — Retrieves details for a match pool
// GET /match2/v1/namespaces/{namespace}/match-pools/{pool}
struct MatchPoolsGetRequest {
    // Required fields
    std::string pool;

    explicit MatchPoolsGetRequest(std::string const& pool)
        : pool(pool) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchPoolsUpdateRequest — Updates a match pool
// PUT /match2/v1/namespaces/{namespace}/match-pools/{pool}
struct MatchPoolsUpdateRequest {
    // Required fields
    std::string pool;
    models::ApiMatchPoolConfig body;

    explicit MatchPoolsUpdateRequest(std::string const& pool, models::ApiMatchPoolConfig const& body)
        : pool(pool), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchPoolsDeleteRequest — Deletes a match pool
// DELETE /match2/v1/namespaces/{namespace}/match-pools/{pool}
struct MatchPoolsDeleteRequest {
    // Required fields
    std::string pool;

    explicit MatchPoolsDeleteRequest(std::string const& pool)
        : pool(pool) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchPoolsCreateErrorMetricRequest — Records an external flow failure metric for a match pool
// POST /match2/v1/namespaces/{namespace}/match-pools/{pool}/metrics/external-failure
struct MatchPoolsCreateErrorMetricRequest {
    // Required fields
    std::string pool;
    models::ApiExternalFailureMetricRecord body;

    explicit MatchPoolsCreateErrorMetricRequest(std::string const& pool, models::ApiExternalFailureMetricRecord const& body)
        : pool(pool), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchPoolsGetUserMetricRequest — Retrieves player metrics for a match pool
// GET /match2/v1/namespaces/{namespace}/match-pools/{pool}/metrics/player
struct MatchPoolsGetUserMetricRequest {
    // Required fields
    std::string pool;

    explicit MatchPoolsGetUserMetricRequest(std::string const& pool)
        : pool(pool) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchPoolsListTicketsRequest — Retrieves tickets in the queue for a match pool
// GET /match2/v1/namespaces/{namespace}/match-pools/{pool}/tickets
struct MatchPoolsListTicketsRequest {
    // Required fields
    std::string pool;

    explicit MatchPoolsListTicketsRequest(std::string const& pool)
        : pool(pool) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// MatchPoolsResource handles admin-scoped match-pools operations.
class MatchPoolsResource {
public:
    explicit MatchPoolsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    MatchPoolsResource(MatchPoolsResource const&) = delete;
    MatchPoolsResource(MatchPoolsResource&&) = default;
    auto operator=(MatchPoolsResource const&) -> MatchPoolsResource& = delete;
    auto operator=(MatchPoolsResource&&) -> MatchPoolsResource& = default;
    ~MatchPoolsResource() = default;

    /// list — Lists match pools in the namespace
    ///
    /// Lists matchmaking pools in the namespace. Pagination is offset-based using the limit and offset query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:POOL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Match Pool name
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /match2/v1/namespaces/{namespace}/match-pools
    [[nodiscard]] auto list(
        MatchPoolsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiListMatchPoolsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiListMatchPoolsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-pools");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApiListMatchPoolsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a match pool
    ///
    /// Creates a new matchmaking pool.
    ///
    /// A pool operates independently of other pools — tickets only match with other tickets in the same pool. Each pool has its own matchmaking rules and logic.
    ///
    /// `ticket_expiration_seconds` and `backfill_ticket_expiration_seconds` default to 300 seconds (5 minutes) if not provided.
    ///
    /// Match Function specifies the name of the match logic server that matchmaking refers to. By default, "default" and "basic" are available. Match Function serves as the reference value for Match Function Overrides when not explicitly set.
    ///
    /// To use the matchmaking service default match logic, specify it in match_function_overrides. Example:
    /// {
    /// "match_function": "custom",
    /// "match_function_overrides": {
    /// "validation": ["default","custom"],
    /// "make_matches": "default"
    /// }
    /// }
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:POOL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /match2/v1/namespaces/{namespace}/match-pools
    [[nodiscard]] auto create(
        MatchPoolsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-pools");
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

    /// get — Retrieves details for a match pool
    ///
    /// Returns configuration and details for the specified match pool.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:POOL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `pool`: Name of the match pool
    ///
    /// GET /match2/v1/namespaces/{namespace}/match-pools/{pool}
    [[nodiscard]] auto get(
        MatchPoolsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiMatchPool, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiMatchPool, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-pools/{pool}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("pool", req.pool);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiMatchPool>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a match pool
    ///
    /// Updates an existing matchmaking pool.
    ///
    /// ticket_expiration_seconds and backfill_ticket_expiration_seconds default to 300 seconds (5 minutes) if not provided.
    ///
    /// Match Function specifies the name of the match logic server that matchmaking refers to. By default, "default" and "basic" are available. Match Function serves as the reference value for Match Function Overrides when not explicitly set.
    ///
    /// To use the matchmaking service default match logic, specify it in match_function_overrides. Example:
    /// {
    /// "match_function": "custom",
    /// "match_function_overrides": {
    /// "validation": ["default","custom"],
    /// "make_matches": "default"
    /// }
    /// }
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:POOL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `pool`: Name of the match pool
    ///
    /// PUT /match2/v1/namespaces/{namespace}/match-pools/{pool}
    [[nodiscard]] auto update(
        MatchPoolsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiMatchPool, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiMatchPool, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-pools/{pool}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("pool", req.pool);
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
                return nlohmann::json::parse(resp.body).get<models::ApiMatchPool>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a match pool
    ///
    /// Deletes an existing matchmaking pool.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:POOL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `pool`: Name of the match pool
    ///
    /// DELETE /match2/v1/namespaces/{namespace}/match-pools/{pool}
    [[nodiscard]] auto delete_(
        MatchPoolsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-pools/{pool}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("pool", req.pool);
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

    /// create_error_metric — Records an external flow failure metric for a match pool
    ///
    /// Records metrics for an external flow failure in the specified match pool.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:POOL:METRICS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `pool`: Name of the match pool
    ///
    /// POST /match2/v1/namespaces/{namespace}/match-pools/{pool}/metrics/external-failure
    [[nodiscard]] auto create_error_metric(
        MatchPoolsCreateErrorMetricRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-pools/{pool}/metrics/external-failure");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("pool", req.pool);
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

    /// get_user_metric — Retrieves player metrics for a match pool
    ///
    /// Returns player metrics for the specified match pool.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:POOL:METRICS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `pool`: Name of the match pool
    ///
    /// GET /match2/v1/namespaces/{namespace}/match-pools/{pool}/metrics/player
    [[nodiscard]] auto get_user_metric(
        MatchPoolsGetUserMetricRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiPlayerMetricRecord, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiPlayerMetricRecord, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-pools/{pool}/metrics/player");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("pool", req.pool);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiPlayerMetricRecord>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_tickets — Retrieves tickets in the queue for a match pool
    ///
    /// Retrieves the current tickets in the matchmaking queue for a match pool. Returns the count and details for each queued ticket. Pagination is offset-based using the limit and offset query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:POOL:TICKETS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `pool`: Name of the match pool
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /match2/v1/namespaces/{namespace}/match-pools/{pool}/tickets
    [[nodiscard]] auto list_tickets(
        MatchPoolsListTicketsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiListMatchPoolTicketsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiListMatchPoolTicketsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-pools/{pool}/tickets");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("pool", req.pool);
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
                return nlohmann::json::parse(resp.body).get<models::ApiListMatchPoolTicketsResponse>();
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

#endif // !ACCELBYTE_MATCHMAKING_MATCH_POOLS_RESOURCE_H_