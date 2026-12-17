// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SEASON_PASS_PASSES_RESOURCE_H_
#define ACCELBYTE_SEASON_PASS_PASSES_RESOURCE_H_

#include "models/SeasonPassModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::season_pass {

namespace admin {

// PassesListRequest — Lists all passes for a season
// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes
struct PassesListRequest {
    // Required fields
    std::string season_id;

    explicit PassesListRequest(std::string const& season_id)
        : season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PassesCreateRequest — Creates a pass for a season
// POST /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes
struct PassesCreateRequest {
    // Required fields
    std::string season_id;
    models::PassCreate body;

    explicit PassesCreateRequest(std::string const& season_id, models::PassCreate const& body)
        : season_id(season_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PassesGetRequest — Retrieves a pass by code
// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes/{code}
struct PassesGetRequest {
    // Required fields
    std::string code;
    std::string season_id;

    explicit PassesGetRequest(std::string const& code, std::string const& season_id)
        : code(code), season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PassesDeleteRequest — Deletes a pass permanently
// DELETE /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes/{code}
struct PassesDeleteRequest {
    // Required fields
    std::string code;
    std::string season_id;

    explicit PassesDeleteRequest(std::string const& code, std::string const& season_id)
        : code(code), season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PassesUpdateRequest — Updates a pass
// PATCH /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes/{code}
struct PassesUpdateRequest {
    // Required fields
    std::string code;
    std::string season_id;
    models::PassUpdate body;

    explicit PassesUpdateRequest(std::string const& code, std::string const& season_id, models::PassUpdate const& body)
        : code(code), season_id(season_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PassesGrantRequest — Grants a pass to a user
// POST /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/passes
struct PassesGrantRequest {
    // Required fields
    std::string user_id;
    models::UserPassGrant body;

    explicit PassesGrantRequest(std::string const& user_id, models::UserPassGrant const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PassesResource handles admin-scoped passes operations.
class PassesResource {
public:
    explicit PassesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PassesResource(PassesResource const&) = delete;
    PassesResource(PassesResource&&) = default;
    auto operator=(PassesResource const&) -> PassesResource& = delete;
    auto operator=(PassesResource&&) -> PassesResource& = default;
    ~PassesResource() = default;

    /// list — Lists all passes for a season
    ///
    /// Lists all passes for a season. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes
    [[nodiscard]] auto list(
        PassesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::PassInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::PassInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::PassInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a pass for a season
    ///
    /// Creates a pass for a draft season.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes
    [[nodiscard]] auto create(
        PassesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PassInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PassInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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
                return nlohmann::json::parse(resp.body).get<models::PassInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a pass by code
    ///
    /// Retrieves a pass for the specified season.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `code`: Pass code identifying the pass to retrieve.
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes/{code}
    [[nodiscard]] auto get(
        PassesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PassInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PassInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes/{code}");
            builder = builder.with_path_param("code", req.code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PassInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a pass permanently
    ///
    /// Permanently deletes a pass. Requires the season to be in DRAFT status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `code`: Pass code identifying the pass to delete.
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// DELETE /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes/{code}
    [[nodiscard]] auto delete_(
        PassesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes/{code}");
            builder = builder.with_path_param("code", req.code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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

    /// update — Updates a pass
    ///
    /// Updates a pass. Requires the season to be in DRAFT status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `code`: Pass code identifying the pass to update.
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// PATCH /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes/{code}
    [[nodiscard]] auto update(
        PassesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PassInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PassInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/passes/{code}");
            builder = builder.with_path_param("code", req.code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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
                return nlohmann::json::parse(resp.body).get<models::PassInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant — Grants a pass to a user
    ///
    /// Grants a pass to a user in the current season. Auto-enrolls the user if no active user season exists but a published season is active.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/passes
    [[nodiscard]] auto grant(
        PassesGrantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserSeasonSummary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserSeasonSummary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/passes");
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
                return nlohmann::json::parse(resp.body).get<models::UserSeasonSummary>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::season_pass

#endif // !ACCELBYTE_SEASON_PASS_PASSES_RESOURCE_H_