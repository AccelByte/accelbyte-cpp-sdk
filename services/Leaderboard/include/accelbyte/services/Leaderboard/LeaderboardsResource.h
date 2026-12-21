// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEADERBOARD_LEADERBOARDS_RESOURCE_H_
#define ACCELBYTE_LEADERBOARD_LEADERBOARDS_RESOURCE_H_

#include "models/LeaderboardModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::leaderboard {

// LeaderboardsGetV1Request — Lists all leaderboard configurations in a namespace
// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards
struct LeaderboardsGetV1Request {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_archived;
    std::optional<bool> is_deleted;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// LeaderboardsCreateRequest — Creates a new leaderboard configuration
// POST /leaderboard/v1/public/namespaces/{namespace}/leaderboards
struct LeaderboardsCreateRequest {
    // Required fields
    models::ModelsLeaderboardConfigReqV1 body;

    explicit LeaderboardsCreateRequest(models::ModelsLeaderboardConfigReqV1 const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsGetV2Request — Lists all leaderboard configurations in a namespace
// GET /leaderboard/v2/public/namespaces/{namespace}/leaderboards
struct LeaderboardsGetV2Request {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// LeaderboardsListRequest — Lists all leaderboard configurations in a namespace
// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards
struct LeaderboardsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_deleted;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// LeaderboardsGetRequest — Retrieves a leaderboard configuration by its code
// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}
struct LeaderboardsGetRequest {
    // Required fields
    std::string leaderboard_code;

    explicit LeaderboardsGetRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsResource handles public-scoped leaderboards operations.
class LeaderboardsResource {
public:
    explicit LeaderboardsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LeaderboardsResource(LeaderboardsResource const&) = delete;
    LeaderboardsResource(LeaderboardsResource&&) = default;
    auto operator=(LeaderboardsResource const&) -> LeaderboardsResource& = delete;
    auto operator=(LeaderboardsResource&&) -> LeaderboardsResource& = default;
    ~LeaderboardsResource() = default;

    /// get_v1 — Lists all leaderboard configurations in a namespace
    ///
    /// Lists all leaderboard configurations in the specified namespace. Use the `limit` and `offset` parameters to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `isArchived`: Filter for archived leaderboard
    /// - `isDeleted`: Filter for deleted leaderboard config
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards
    [[nodiscard]] [[deprecated("Deprecated: use get() instead. This is API v1, an older version kept for compatibility.")]] auto get_v1(
        LeaderboardsGetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllLeaderboardConfigsPublicRespV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllLeaderboardConfigsPublicRespV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.is_archived.has_value())
                builder = builder.with_query_param("isArchived", req.is_archived.value() ? "true" : "false");
            if (req.is_deleted.has_value())
                builder = builder.with_query_param("isDeleted", req.is_deleted.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllLeaderboardConfigsPublicRespV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new leaderboard configuration
    ///
    /// Creates a new leaderboard configuration in the specified namespace. The leaderboard code must be lowercase, up to 48 characters, and the name must not exceed 128 characters. Start time must follow RFC 3339 format (for example, `2020-10-02T15:00:00.05Z`). The stat code must reference a valid statistic in the Statistics service. To enable seasonal tracking, set a season period greater than 31 days and configure the reset date (1–31), reset day (0 = Sunday through 6 = Saturday), and reset time in 24-hour HH:MM format (for example, `00:00`).
    ///
    /// Required permission: NAMESPACE:{namespace}:LEADERBOARD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /leaderboard/v1/public/namespaces/{namespace}/leaderboards
    [[nodiscard]] auto create(
        LeaderboardsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsLeaderboardConfigReqV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsLeaderboardConfigReqV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsLeaderboardConfigReqV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_v2 — Lists all leaderboard configurations in a namespace
    ///
    /// Lists all leaderboard configurations in the specified namespace. Use the `limit` and `offset` parameters to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v2/public/namespaces/{namespace}/leaderboards
    [[nodiscard]] [[deprecated("Deprecated: use get() instead. This is API v2, an older version kept for compatibility.")]] auto get_v2(
        LeaderboardsGetV2Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::V2GetAllLeaderboardConfigsPublicResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::V2GetAllLeaderboardConfigsPublicResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v2/public/namespaces/{namespace}/leaderboards");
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
                return nlohmann::json::parse(resp.body).get<models::V2GetAllLeaderboardConfigsPublicResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists all leaderboard configurations in a namespace
    ///
    /// Lists all leaderboard configurations in the specified namespace. Use the `limit` and `offset` parameters to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `isDeleted`: Filter for deleted leaderboard config
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards
    [[nodiscard]] auto list(
        LeaderboardsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllLeaderboardConfigsPublicResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllLeaderboardConfigsPublicResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/public/namespaces/{namespace}/leaderboards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.is_deleted.has_value())
                builder = builder.with_query_param("isDeleted", req.is_deleted.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllLeaderboardConfigsPublicResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a leaderboard configuration by its code
    ///
    /// Retrieves the leaderboard configuration identified by the specified code.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}
    [[nodiscard]] auto get(
        LeaderboardsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardConfigPublicResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardConfigPublicResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardConfigPublicResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// LeaderboardsListV1Request — Lists all leaderboard configurations in a namespace
// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards
struct LeaderboardsListV1Request {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_archived;
    std::optional<bool> is_deleted;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// LeaderboardsCreateV1Request — Creates a new leaderboard configuration
// POST /leaderboard/v1/admin/namespaces/{namespace}/leaderboards
struct LeaderboardsCreateV1Request {
    // Required fields
    models::ModelsLeaderboardConfigReqV1 body;

    explicit LeaderboardsCreateV1Request(models::ModelsLeaderboardConfigReqV1 const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsBulkDeleteV1Request — Deletes leaderboard configurations in bulk
// POST /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/delete
struct LeaderboardsBulkDeleteV1Request {
    // Required fields
    models::ModelsDeleteBulkLeaderboardsReq body;

    explicit LeaderboardsBulkDeleteV1Request(models::ModelsDeleteBulkLeaderboardsReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsGetV1Request — Retrieves a leaderboard configuration by its code
// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
struct LeaderboardsGetV1Request {
    // Required fields
    std::string leaderboard_code;

    explicit LeaderboardsGetV1Request(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsUpdateV1Request — Updates a leaderboard configuration by its code
// PUT /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
struct LeaderboardsUpdateV1Request {
    // Required fields
    std::string leaderboard_code;
    models::ModelsUpdateLeaderboardConfigReqV1 body;

    explicit LeaderboardsUpdateV1Request(std::string const& leaderboard_code, models::ModelsUpdateLeaderboardConfigReqV1 const& body)
        : leaderboard_code(leaderboard_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsDeleteV1Request — Deletes a leaderboard configuration by its code
// DELETE /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
struct LeaderboardsDeleteV1Request {
    // Required fields
    std::string leaderboard_code;

    explicit LeaderboardsDeleteV1Request(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsDeletePermanentV1Request — Deletes a leaderboard configuration and all its data permanently
// DELETE /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/hard
struct LeaderboardsDeletePermanentV1Request {
    // Required fields
    std::string leaderboard_code;

    explicit LeaderboardsDeletePermanentV1Request(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsListRequest — Lists all leaderboard configurations in a namespace
// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards
struct LeaderboardsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_deleted;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// LeaderboardsCreateRequest — Creates a new leaderboard configuration
// POST /leaderboard/v3/admin/namespaces/{namespace}/leaderboards
struct LeaderboardsCreateRequest {
    // Required fields
    models::ModelsLeaderboardConfigReq body;

    explicit LeaderboardsCreateRequest(models::ModelsLeaderboardConfigReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsBulkDeleteRequest — Deletes leaderboard configurations in bulk
// POST /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/delete
struct LeaderboardsBulkDeleteRequest {
    // Required fields
    models::ModelsDeleteBulkLeaderboardsReq body;

    explicit LeaderboardsBulkDeleteRequest(models::ModelsDeleteBulkLeaderboardsReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsGetRequest — Retrieves a leaderboard configuration by its code
// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
struct LeaderboardsGetRequest {
    // Required fields
    std::string leaderboard_code;

    explicit LeaderboardsGetRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsUpdateRequest — Updates a leaderboard configuration by its code
// PUT /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
struct LeaderboardsUpdateRequest {
    // Required fields
    std::string leaderboard_code;
    models::ModelsUpdateLeaderboardConfigReq body;

    explicit LeaderboardsUpdateRequest(std::string const& leaderboard_code, models::ModelsUpdateLeaderboardConfigReq const& body)
        : leaderboard_code(leaderboard_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsDeleteRequest — Deletes a leaderboard configuration by its code
// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
struct LeaderboardsDeleteRequest {
    // Required fields
    std::string leaderboard_code;

    explicit LeaderboardsDeleteRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsDeletePermanentRequest — Deletes a leaderboard configuration and all its data permanently
// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/hard
struct LeaderboardsDeletePermanentRequest {
    // Required fields
    std::string leaderboard_code;

    explicit LeaderboardsDeletePermanentRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LeaderboardsResource handles admin-scoped leaderboards operations.
class LeaderboardsResource {
public:
    explicit LeaderboardsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LeaderboardsResource(LeaderboardsResource const&) = delete;
    LeaderboardsResource(LeaderboardsResource&&) = default;
    auto operator=(LeaderboardsResource const&) -> LeaderboardsResource& = delete;
    auto operator=(LeaderboardsResource&&) -> LeaderboardsResource& = default;
    ~LeaderboardsResource() = default;

    /// list_v1 — Lists all leaderboard configurations in a namespace
    ///
    /// Lists all leaderboard configurations in the specified namespace. Use the `limit` and `offset` parameters to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `isArchived`: Filter for archived leaderboard
    /// - `isDeleted`: Filter for deleted leaderboard config
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v1, an older version kept for compatibility.")]] auto list_v1(
        LeaderboardsListV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllLeaderboardConfigsRespV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllLeaderboardConfigsRespV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.is_archived.has_value())
                builder = builder.with_query_param("isArchived", req.is_archived.value() ? "true" : "false");
            if (req.is_deleted.has_value())
                builder = builder.with_query_param("isDeleted", req.is_deleted.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllLeaderboardConfigsRespV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_v1 — Creates a new leaderboard configuration
    ///
    /// Creates a new leaderboard configuration in the specified namespace. The leaderboard code must be lowercase, up to 48 characters, and the name must not exceed 128 characters. Start time must follow RFC 3339 format (for example, `2020-10-02T15:00:00.05Z`). The stat code must reference a valid statistic in the Statistics service. To enable seasonal tracking, set a season period greater than 31 days and configure the reset date (1–31), reset day (0 = Sunday through 6 = Saturday), and reset time in 24-hour HH:MM format (for example, `00:00`).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /leaderboard/v1/admin/namespaces/{namespace}/leaderboards
    [[nodiscard]] [[deprecated("Deprecated: use create() instead. This is API v1, an older version kept for compatibility.")]] auto create_v1(
        LeaderboardsCreateV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsLeaderboardConfigReqV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsLeaderboardConfigReqV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsLeaderboardConfigReqV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_delete_v1 — Deletes leaderboard configurations in bulk
    ///
    /// Deletes leaderboard configurations in a single request. The response lists any configurations that failed to delete along with the reason for each failure.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/delete
    [[nodiscard]] [[deprecated("Deprecated: use bulk_delete() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_delete_v1(
        LeaderboardsBulkDeleteV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDeleteBulkLeaderboardsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDeleteBulkLeaderboardsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/delete");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsDeleteBulkLeaderboardsResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_v1 — Retrieves a leaderboard configuration by its code
    ///
    /// Retrieves the leaderboard configuration identified by the specified code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
    [[nodiscard]] [[deprecated("Deprecated: use get() instead. This is API v1, an older version kept for compatibility.")]] auto get_v1(
        LeaderboardsGetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardConfigRespV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardConfigRespV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardConfigRespV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_v1 — Updates a leaderboard configuration by its code
    ///
    /// Updates the leaderboard configuration identified by the specified code. The name must not exceed 128 characters. Start time must follow RFC 3339 format (for example, `2020-10-02T15:00:00.05Z`). To enable seasonal tracking, set a season period greater than 31 days and configure the reset date (1–31), reset day (0 = Sunday through 6 = Saturday), and reset time in 24-hour HH:MM format (for example, `00:00`).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// PUT /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
    [[nodiscard]] [[deprecated("Deprecated: use update() instead. This is API v1, an older version kept for compatibility.")]] auto update_v1(
        LeaderboardsUpdateV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardConfigRespV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardConfigRespV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardConfigRespV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_v1 — Deletes a leaderboard configuration by its code
    ///
    /// Deletes the leaderboard configuration identified by the specified code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
    [[nodiscard]] [[deprecated("Deprecated: use delete_() instead. This is API v1, an older version kept for compatibility.")]] auto delete_v1(
        LeaderboardsDeleteV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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

    /// delete_permanent_v1 — Deletes a leaderboard configuration and all its data permanently
    ///
    /// [Test Facility Only] Permanently deletes the leaderboard configuration and all associated data. Only available in development environments; use the archive operation instead for production use.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD:HARDDELETE [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/hard
    [[nodiscard]] [[deprecated("Deprecated: use delete_permanent() instead. This is API v1, an older version kept for compatibility.")]] auto delete_permanent_v1(
        LeaderboardsDeletePermanentV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/hard");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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

    /// list — Lists all leaderboard configurations in a namespace
    ///
    /// Lists all leaderboard configurations in the specified namespace. Use the `limit` and `offset` parameters to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `isDeleted`: Filter for deleted leaderboard config
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards
    [[nodiscard]] auto list(
        LeaderboardsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllLeaderboardConfigsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllLeaderboardConfigsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.is_deleted.has_value())
                builder = builder.with_query_param("isDeleted", req.is_deleted.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllLeaderboardConfigsResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new leaderboard configuration
    ///
    /// Creates a new leaderboard configuration in the specified namespace. The leaderboard code must be lowercase, up to 48 characters. Requires a name (up to 128 characters); description is optional (up to 2048 characters). Set `allTime` to true to enable all-time rankings, and `descending` to control sort order. The `statCode` must reference a valid statistic in the Statistics service, and `cycleIds` specifies the statistic cycle IDs to track.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /leaderboard/v3/admin/namespaces/{namespace}/leaderboards
    [[nodiscard]] auto create(
        LeaderboardsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardConfigResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardConfigResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardConfigResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_delete — Deletes leaderboard configurations in bulk
    ///
    /// Deletes leaderboard configurations in a single request. The response lists any configurations that failed to delete along with the reason for each failure.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/delete
    [[nodiscard]] auto bulk_delete(
        LeaderboardsBulkDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDeleteBulkLeaderboardsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDeleteBulkLeaderboardsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/delete");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsDeleteBulkLeaderboardsResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a leaderboard configuration by its code
    ///
    /// Retrieves the leaderboard configuration identified by the specified code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
    [[nodiscard]] auto get(
        LeaderboardsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardConfigResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardConfigResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardConfigResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a leaderboard configuration by its code
    ///
    /// Updates the leaderboard configuration identified by the specified code. Requires a name (up to 128 characters); description is optional (up to 2048 characters). Set `allTime` to true to enable all-time rankings, and `descending` to control sort order. The `statCode` must reference a valid statistic in the Statistics service, and `cycleIds` specifies the statistic cycle IDs to track.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// PUT /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
    [[nodiscard]] auto update(
        LeaderboardsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLeaderboardConfigResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLeaderboardConfigResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLeaderboardConfigResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a leaderboard configuration by its code
    ///
    /// Deletes the leaderboard configuration identified by the specified code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}
    [[nodiscard]] auto delete_(
        LeaderboardsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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

    /// delete_permanent — Deletes a leaderboard configuration and all its data permanently
    ///
    /// [Test Facility Only] Permanently deletes the leaderboard configuration and all associated data. Only available in development environments; use the archive operation instead for production use.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/hard
    [[nodiscard]] auto delete_permanent(
        LeaderboardsDeletePermanentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/hard");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::leaderboard

#endif // !ACCELBYTE_LEADERBOARD_LEADERBOARDS_RESOURCE_H_