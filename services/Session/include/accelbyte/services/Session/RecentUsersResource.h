// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_RECENT_USERS_RESOURCE_H_
#define ACCELBYTE_SESSION_RECENT_USERS_RESOURCE_H_

#include "models/SessionModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::session {

// RecentUsersGetRequest — Retrieves a list of the user's recent players
// GET /session/v1/public/namespaces/{namespace}/recent-player
struct RecentUsersGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
};

// RecentUsersGetTeamRequest — Retrieves a list of the user's recent players from the same team
// GET /session/v1/public/namespaces/{namespace}/recent-team-player
struct RecentUsersGetTeamRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
};

// RecentUsersResource handles public-scoped recent-users operations.
class RecentUsersResource {
public:
    explicit RecentUsersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RecentUsersResource(RecentUsersResource const&) = delete;
    RecentUsersResource(RecentUsersResource&&) = default;
    auto operator=(RecentUsersResource const&) -> RecentUsersResource& = delete;
    auto operator=(RecentUsersResource&&) -> RecentUsersResource& = default;
    ~RecentUsersResource() = default;

    /// get — Retrieves a list of the user's recent players
    ///
    /// Query user's recent player.
    ///
    /// Please set the environment variable "RECENT_PLAYER_ENABLED" to "TRUE" to enable this feature.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PLAYER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    ///
    /// GET /session/v1/public/namespaces/{namespace}/recent-player
    [[nodiscard]] auto get(
        RecentUsersGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsRecentPlayerQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsRecentPlayerQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/recent-player");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsRecentPlayerQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_team — Retrieves a list of the user's recent players from the same team
    ///
    /// Query user's recent player who were on the same team.
    ///
    /// Please set the environment variable "RECENT_TEAM_PLAYER_ENABLED" to "TRUE" to enable this feature.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PLAYER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    ///
    /// GET /session/v1/public/namespaces/{namespace}/recent-team-player
    [[nodiscard]] auto get_team(
        RecentUsersGetTeamRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsRecentPlayerQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsRecentPlayerQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/recent-team-player");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsRecentPlayerQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// RecentUsersGetRequest — Queries recent players for a given user
// GET /session/v1/admin/namespaces/{namespace}/recent-player
struct RecentUsersGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> user_id;
};

// RecentUsersGetTeamRequest — Queries recent team players for a given user
// GET /session/v1/admin/namespaces/{namespace}/recent-team-player
struct RecentUsersGetTeamRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> user_id;
};

// RecentUsersResource handles admin-scoped recent-users operations.
class RecentUsersResource {
public:
    explicit RecentUsersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RecentUsersResource(RecentUsersResource const&) = delete;
    RecentUsersResource(RecentUsersResource&&) = default;
    auto operator=(RecentUsersResource const&) -> RecentUsersResource& = delete;
    auto operator=(RecentUsersResource&&) -> RecentUsersResource& = default;
    ~RecentUsersResource() = default;

    /// get — Queries recent players for a given user
    ///
    /// Query recent player with given user id.
    ///
    /// If user id parameter is empty:
    /// 1. Using User Token : The service reads the user ID from the token
    /// 2. Using client token : the service returns an error
    ///
    /// Please set the environment variable RECENT_PLAYER_ENABLED to TRUE to use this feature.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLAYER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `userId`: AccelByte user ID
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/recent-player
    [[nodiscard]] auto get(
        RecentUsersGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsRecentPlayerQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsRecentPlayerQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/recent-player");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsRecentPlayerQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_team — Queries recent team players for a given user
    ///
    /// Query recent player who were on the same team with given user id.
    ///
    /// If user id parameter is empty:
    /// 1. Using User Token : The service reads the user ID from the token
    /// 2. Using client token : the service returns an error
    ///
    /// Please set the environment variable RECENT_TEAM_PLAYER_ENABLED to TRUE to use this feature.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLAYER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `userId`: AccelByte user ID
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/recent-team-player
    [[nodiscard]] auto get_team(
        RecentUsersGetTeamRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsRecentPlayerQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsRecentPlayerQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/recent-team-player");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsRecentPlayerQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::session

#endif // !ACCELBYTE_SESSION_RECENT_USERS_RESOURCE_H_