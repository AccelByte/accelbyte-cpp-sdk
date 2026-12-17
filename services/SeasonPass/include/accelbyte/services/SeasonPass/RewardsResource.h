// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SEASON_PASS_REWARDS_RESOURCE_H_
#define ACCELBYTE_SEASON_PASS_REWARDS_RESOURCE_H_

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

// RewardsListRequest — Lists all rewards for a season
// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards
struct RewardsListRequest {
    // Required fields
    std::string season_id;

    explicit RewardsListRequest(std::string const& season_id)
        : season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> q;
};

// RewardsCreateRequest — Creates a reward for a season
// POST /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards
struct RewardsCreateRequest {
    // Required fields
    std::string season_id;
    models::RewardCreate body;

    explicit RewardsCreateRequest(std::string const& season_id, models::RewardCreate const& body)
        : season_id(season_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsGetRequest — Retrieves a reward by code
// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards/{code}
struct RewardsGetRequest {
    // Required fields
    std::string code;
    std::string season_id;

    explicit RewardsGetRequest(std::string const& code, std::string const& season_id)
        : code(code), season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsDeleteRequest — Deletes a reward permanently
// DELETE /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards/{code}
struct RewardsDeleteRequest {
    // Required fields
    std::string code;
    std::string season_id;

    explicit RewardsDeleteRequest(std::string const& code, std::string const& season_id)
        : code(code), season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsUpdateRequest — Updates a reward
// PATCH /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards/{code}
struct RewardsUpdateRequest {
    // Required fields
    std::string code;
    std::string season_id;
    models::RewardUpdate body;

    explicit RewardsUpdateRequest(std::string const& code, std::string const& season_id, models::RewardUpdate const& body)
        : code(code), season_id(season_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsResource handles admin-scoped rewards operations.
class RewardsResource {
public:
    explicit RewardsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RewardsResource(RewardsResource const&) = delete;
    RewardsResource(RewardsResource&&) = default;
    auto operator=(RewardsResource const&) -> RewardsResource& = delete;
    auto operator=(RewardsResource&&) -> RewardsResource& = default;
    ~RewardsResource() = default;

    /// list — Lists all rewards for a season
    ///
    /// Lists all rewards for a season. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    /// - `q`: Filters rewards by name. Performs a partial match on the reward name.
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards
    [[nodiscard]] auto list(
        RewardsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RewardInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RewardInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
            builder = builder.with_bearer_token();
            if (req.q.has_value())
                builder = builder.with_query_param("q", req.q.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RewardInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a reward for a season
    ///
    /// Creates a reward for a draft season.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards
    [[nodiscard]] auto create(
        RewardsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards");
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
                return nlohmann::json::parse(resp.body).get<models::RewardInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a reward by code
    ///
    /// Retrieves a reward for the specified season.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `code`: Reward code identifying the reward to retrieve.
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards/{code}
    [[nodiscard]] auto get(
        RewardsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards/{code}");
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
                return nlohmann::json::parse(resp.body).get<models::RewardInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a reward permanently
    ///
    /// Permanently deletes a reward. Requires the season to be in DRAFT status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `code`: Reward code identifying the reward to delete.
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// DELETE /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards/{code}
    [[nodiscard]] auto delete_(
        RewardsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards/{code}");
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

    /// update — Updates a reward
    ///
    /// Updates a reward. Requires the season to be in DRAFT status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `code`: Reward code identifying the reward to update.
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season.
    ///
    /// PATCH /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards/{code}
    [[nodiscard]] auto update(
        RewardsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/rewards/{code}");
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
                return nlohmann::json::parse(resp.body).get<models::RewardInfo>();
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

#endif // !ACCELBYTE_SEASON_PASS_REWARDS_RESOURCE_H_