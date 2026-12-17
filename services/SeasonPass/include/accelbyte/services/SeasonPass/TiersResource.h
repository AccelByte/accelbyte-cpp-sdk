// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SEASON_PASS_TIERS_RESOURCE_H_
#define ACCELBYTE_SEASON_PASS_TIERS_RESOURCE_H_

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

// TiersListRequest — Lists all tiers for a season
// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers
struct TiersListRequest {
    // Required fields
    std::string season_id;

    explicit TiersListRequest(std::string const& season_id)
        : season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// TiersCreateRequest — Creates tiers for a season
// POST /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers
struct TiersCreateRequest {
    // Required fields
    std::string season_id;
    models::TierCreate body;

    explicit TiersCreateRequest(std::string const& season_id, models::TierCreate const& body)
        : season_id(season_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TiersUpdateRequest — Updates a tier
// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers/{id}
struct TiersUpdateRequest {
    // Required fields
    std::string id;
    std::string season_id;
    models::TierInput body;

    explicit TiersUpdateRequest(std::string const& id, std::string const& season_id, models::TierInput const& body)
        : id(id), season_id(season_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TiersDeleteRequest — Deletes a tier permanently
// DELETE /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers/{id}
struct TiersDeleteRequest {
    // Required fields
    std::string id;
    std::string season_id;

    explicit TiersDeleteRequest(std::string const& id, std::string const& season_id)
        : id(id), season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TiersReorderRequest — Moves a tier to a new position
// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers/{id}/reorder
struct TiersReorderRequest {
    // Required fields
    std::string id;
    std::string season_id;
    models::TierReorder body;

    explicit TiersReorderRequest(std::string const& id, std::string const& season_id, models::TierReorder const& body)
        : id(id), season_id(season_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TiersGrantRequest — Grants a tier to a user
// POST /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/tiers
struct TiersGrantRequest {
    // Required fields
    std::string user_id;
    models::UserTierGrant body;

    explicit TiersGrantRequest(std::string const& user_id, models::UserTierGrant const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TiersResource handles admin-scoped tiers operations.
class TiersResource {
public:
    explicit TiersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TiersResource(TiersResource const&) = delete;
    TiersResource(TiersResource&&) = default;
    auto operator=(TiersResource const&) -> TiersResource& = delete;
    auto operator=(TiersResource&&) -> TiersResource& = default;
    ~TiersResource() = default;

    /// list — Lists all tiers for a season
    ///
    /// Lists tiers for a season. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers
    [[nodiscard]] auto list(
        TiersListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TierPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TierPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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
                return nlohmann::json::parse(resp.body).get<models::TierPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates tiers for a season
    ///
    /// Creates one or more tiers for a draft season.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers
    [[nodiscard]] auto create(
        TiersCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::Tier>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::Tier>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::Tier>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a tier
    ///
    /// Updates a tier. Requires the season to be in DRAFT status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Unique identifier of the tier to update.
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers/{id}
    [[nodiscard]] auto update(
        TiersUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Tier, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Tier, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers/{id}");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::Tier>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a tier permanently
    ///
    /// Permanently deletes a tier. Requires the season to be in DRAFT status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `id`: Unique identifier of the tier to delete.
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// DELETE /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers/{id}
    [[nodiscard]] auto delete_(
        TiersDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers/{id}");
            builder = builder.with_path_param("id", req.id);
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

    /// reorder — Moves a tier to a new position
    ///
    /// Reorders a tier within a draft season.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Unique identifier of the tier to reorder.
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers/{id}/reorder
    [[nodiscard]] auto reorder(
        TiersReorderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Tier, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Tier, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/tiers/{id}/reorder");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::Tier>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant — Grants a tier to a user
    ///
    /// Grants a tier to a user in the current season. Auto-enrolls the user if no active user season exists but a published season is active.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/tiers
    [[nodiscard]] auto grant(
        TiersGrantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserSeasonSummary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserSeasonSummary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/tiers");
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

#endif // !ACCELBYTE_SEASON_PASS_TIERS_RESOURCE_H_