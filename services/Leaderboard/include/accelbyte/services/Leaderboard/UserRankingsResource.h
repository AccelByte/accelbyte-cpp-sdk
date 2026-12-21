// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEADERBOARD_USER_RANKINGS_RESOURCE_H_
#define ACCELBYTE_LEADERBOARD_USER_RANKINGS_RESOURCE_H_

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

// UserRankingsListV1Request — Retrieves a user's ranking in a leaderboard
// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
struct UserRankingsListV1Request {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;

    explicit UserRankingsListV1Request(std::string const& leaderboard_code, std::string const& user_id)
        : leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> previous_version;
};

// UserRankingsResetRequest — Deletes a user's ranking from a leaderboard
// DELETE /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
struct UserRankingsResetRequest {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;

    explicit UserRankingsResetRequest(std::string const& leaderboard_code, std::string const& user_id)
        : leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRankingsBulkGetRequest — Retrieves rankings for a set of users in a leaderboard
// POST /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/bulk
struct UserRankingsBulkGetRequest {
    // Required fields
    std::string leaderboard_code;
    models::ModelsBulkUserIDsRequest body;

    explicit UserRankingsBulkGetRequest(std::string const& leaderboard_code, models::ModelsBulkUserIDsRequest const& body)
        : leaderboard_code(leaderboard_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> previous_version;
};

// UserRankingsListRequest — Retrieves a user's ranking in a leaderboard
// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
struct UserRankingsListRequest {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;

    explicit UserRankingsListRequest(std::string const& leaderboard_code, std::string const& user_id)
        : leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> previous_version;
};

// UserRankingsResource handles public-scoped user-rankings operations.
class UserRankingsResource {
public:
    explicit UserRankingsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserRankingsResource(UserRankingsResource const&) = delete;
    UserRankingsResource(UserRankingsResource&&) = default;
    auto operator=(UserRankingsResource const&) -> UserRankingsResource& = delete;
    auto operator=(UserRankingsResource&&) -> UserRankingsResource& = default;
    ~UserRankingsResource() = default;

    /// list_v1 — Retrieves a user's ranking in a leaderboard
    ///
    /// Returns the user's current rank, score, and position within the specified leaderboard.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v1, an older version kept for compatibility.")]] auto list_v1(
        UserRankingsListV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserRankingResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserRankingResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUserRankingResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset — Deletes a user's ranking from a leaderboard
    ///
    /// Removes a user's ranking entry from the specified leaderboard. Returns 204 regardless of whether the user had an existing entry.
    ///
    /// Required permission: NAMESPACE:{namespace}:LEADERBOARD:USER:{userId} [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
    [[nodiscard]] auto reset(
        UserRankingsResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v1/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

    /// bulk_get — Retrieves rankings for a set of users in a leaderboard
    ///
    /// Bulk get users ranking in leaderboard, max allowed 20 userIDs at a time.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// POST /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/bulk
    [[nodiscard]] auto bulk_get(
        UserRankingsBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkUserRankingResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkUserRankingResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/bulk");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkUserRankingResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Retrieves a user's ranking in a leaderboard
    ///
    /// Returns the user's current rank, score, and position within the specified leaderboard.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
    [[nodiscard]] auto list(
        UserRankingsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserRankingResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserRankingResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/public/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUserRankingResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// UserRankingsListV1Request — Retrieves a user's ranking in a leaderboard
// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
struct UserRankingsListV1Request {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;

    explicit UserRankingsListV1Request(std::string const& leaderboard_code, std::string const& user_id)
        : leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> previous_version;
};

// UserRankingsUpdatePointsRequest — Updates a user's point total in a leaderboard
// PUT /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
struct UserRankingsUpdatePointsRequest {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;
    models::ModelsUpdateUserPointAdminV1Request body;

    explicit UserRankingsUpdatePointsRequest(std::string const& leaderboard_code, std::string const& user_id, models::ModelsUpdateUserPointAdminV1Request const& body)
        : leaderboard_code(leaderboard_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRankingsResetV1Request — Deletes a user's ranking from a leaderboard
// DELETE /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
struct UserRankingsResetV1Request {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;

    explicit UserRankingsResetV1Request(std::string const& leaderboard_code, std::string const& user_id)
        : leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRankingsResetAllV1Request — Deletes a user's rankings across all leaderboards
// DELETE /leaderboard/v1/admin/namespaces/{namespace}/users/{userId}
struct UserRankingsResetAllV1Request {
    // Required fields
    std::string user_id;
    std::vector<std::string> leaderboard_code;

    explicit UserRankingsResetAllV1Request(std::string const& user_id, std::vector<std::string> const& leaderboard_code)
        : user_id(user_id), leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRankingsListAllV1Request — Retrieves a user's rankings across leaderboards
// GET /leaderboard/v1/admin/namespaces/{namespace}/users/{userId}/leaderboards
struct UserRankingsListAllV1Request {
    // Required fields
    std::string user_id;

    explicit UserRankingsListAllV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// UserRankingsResetCycleRequest — Deletes a user's ranking for a leaderboard cycle
// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}/users/{userId}
struct UserRankingsResetCycleRequest {
    // Required fields
    std::string cycle_id;
    std::string leaderboard_code;
    std::string user_id;

    explicit UserRankingsResetCycleRequest(std::string const& cycle_id, std::string const& leaderboard_code, std::string const& user_id)
        : cycle_id(cycle_id), leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRankingsListRequest — Retrieves a user's ranking in a leaderboard
// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
struct UserRankingsListRequest {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;

    explicit UserRankingsListRequest(std::string const& leaderboard_code, std::string const& user_id)
        : leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> previous_version;
};

// UserRankingsResetRequest — Deletes a user's ranking from a leaderboard
// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
struct UserRankingsResetRequest {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;

    explicit UserRankingsResetRequest(std::string const& leaderboard_code, std::string const& user_id)
        : leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRankingsResetAllRequest — Deletes a user's rankings across all leaderboards
// DELETE /leaderboard/v3/admin/namespaces/{namespace}/users/{userId}
struct UserRankingsResetAllRequest {
    // Required fields
    std::string user_id;
    std::vector<std::string> leaderboard_code;

    explicit UserRankingsResetAllRequest(std::string const& user_id, std::vector<std::string> const& leaderboard_code)
        : user_id(user_id), leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRankingsListAllRequest — Retrieves a user's rankings across leaderboards
// GET /leaderboard/v3/admin/namespaces/{namespace}/users/{userId}/leaderboards
struct UserRankingsListAllRequest {
    // Required fields
    std::string user_id;

    explicit UserRankingsListAllRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> previous_version;
};

// UserRankingsResource handles admin-scoped user-rankings operations.
class UserRankingsResource {
public:
    explicit UserRankingsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserRankingsResource(UserRankingsResource const&) = delete;
    UserRankingsResource(UserRankingsResource&&) = default;
    auto operator=(UserRankingsResource const&) -> UserRankingsResource& = delete;
    auto operator=(UserRankingsResource&&) -> UserRankingsResource& = default;
    ~UserRankingsResource() = default;

    /// list_v1 — Retrieves a user's ranking in a leaderboard
    ///
    /// Returns the user's current rank, score, and position within the specified leaderboard.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v1, an older version kept for compatibility.")]] auto list_v1(
        UserRankingsListV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserRankingResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserRankingResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUserRankingResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_points — Updates a user's point total in a leaderboard
    ///
    /// Updates a user's point total in a leaderboard. Intended for test utility use only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
    [[nodiscard]] auto update_points(
        UserRankingsUpdatePointsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateUserPointAdminV1Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateUserPointAdminV1Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateUserPointAdminV1Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset_v1 — Deletes a user's ranking from a leaderboard
    ///
    /// Removes a user's ranking entry from the specified leaderboard. Returns 204 regardless of whether the user had an existing entry.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD:USER [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
    [[nodiscard]] [[deprecated("Deprecated: use reset() instead. This is API v1, an older version kept for compatibility.")]] auto reset_v1(
        UserRankingsResetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

    /// reset_all_v1 — Deletes a user's rankings across all leaderboards
    ///
    /// Removes the specified user's ranking entries from all leaderboards in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD:USER [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    ///
    /// DELETE /leaderboard/v1/admin/namespaces/{namespace}/users/{userId}
    [[nodiscard]] [[deprecated("Deprecated: use reset_all() instead. This is API v1, an older version kept for compatibility.")]] auto reset_all_v1(
        UserRankingsResetAllV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/users/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            {
                std::string joined;
                for (auto const& v : req.leaderboard_code) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("leaderboardCode", joined);
            }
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

    /// list_all_v1 — Retrieves a user's rankings across leaderboards
    ///
    /// Retrieves a user's rankings across all leaderboards in the namespace. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back. Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v1/admin/namespaces/{namespace}/users/{userId}/leaderboards
    [[nodiscard]] [[deprecated("Deprecated: use list_all() instead. This is API v1, an older version kept for compatibility.")]] auto list_all_v1(
        UserRankingsListAllV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllUserLeaderboardsRespV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllUserLeaderboardsRespV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v1/admin/namespaces/{namespace}/users/{userId}/leaderboards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllUserLeaderboardsRespV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset_cycle — Deletes a user's ranking for a leaderboard cycle
    ///
    /// Removes a user's ranking entry from the specified leaderboard cycle. Returns 204 regardless of whether the user had an existing entry.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD:USER [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `cycleId`: human readable unique code to identify cycles.
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}/users/{userId}
    [[nodiscard]] auto reset_cycle(
        UserRankingsResetCycleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/cycles/{cycleId}/users/{userId}");
            builder = builder.with_path_param("cycleId", req.cycle_id);
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

    /// list — Retrieves a user's ranking in a leaderboard
    ///
    /// Returns the user's current rank, score, and position within the specified leaderboard.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
    [[nodiscard]] auto list(
        UserRankingsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserRankingResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserRankingResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUserRankingResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset — Deletes a user's ranking from a leaderboard
    ///
    /// Removes a user's ranking entry from the specified leaderboard. Returns 204 regardless of whether the user had an existing entry.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD:USER [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}
    [[nodiscard]] auto reset(
        UserRankingsResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

    /// reset_all — Deletes a user's rankings across all leaderboards
    ///
    /// Removes the specified user's ranking entries from all leaderboards in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEADERBOARD:USER [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    ///
    /// DELETE /leaderboard/v3/admin/namespaces/{namespace}/users/{userId}
    [[nodiscard]] auto reset_all(
        UserRankingsResetAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/users/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            {
                std::string joined;
                for (auto const& v : req.leaderboard_code) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("leaderboardCode", joined);
            }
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

    /// list_all — Retrieves a user's rankings across leaderboards
    ///
    /// Retrieves a user's rankings across all leaderboards in the namespace. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `previousVersion`: Version of leaderboard data to retrieve. When greater than 0, returns historical data that many versions back (for example, `1` returns the previous version). Currently supports up to 1 previous version. Defaults to `0` for the active leaderboard.
    ///
    /// GET /leaderboard/v3/admin/namespaces/{namespace}/users/{userId}/leaderboards
    [[nodiscard]] auto list_all(
        UserRankingsListAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllUserLeaderboardsResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllUserLeaderboardsResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/users/{userId}/leaderboards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.previous_version.has_value())
                builder = builder.with_query_param("previousVersion", std::to_string(req.previous_version.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllUserLeaderboardsResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::leaderboard

#endif // !ACCELBYTE_LEADERBOARD_USER_RANKINGS_RESOURCE_H_