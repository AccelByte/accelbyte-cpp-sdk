// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_PROFILE_UPDATE_STRATEGIES_RESOURCE_H_
#define ACCELBYTE_IAM_PROFILE_UPDATE_STRATEGIES_RESOURCE_H_

#include "models/IamModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::iam {

// ProfileUpdateStrategiesListRequest — Retrieves profile update strategies for a namespace
// GET /iam/v3/public/namespaces/{namespace}/profileUpdateStrategies
struct ProfileUpdateStrategiesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> field;
};

// ProfileUpdateStrategiesResource handles public-scoped profile-update-strategies operations.
class ProfileUpdateStrategiesResource {
public:
    explicit ProfileUpdateStrategiesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ProfileUpdateStrategiesResource(ProfileUpdateStrategiesResource const&) = delete;
    ProfileUpdateStrategiesResource(ProfileUpdateStrategiesResource&&) = default;
    auto operator=(ProfileUpdateStrategiesResource const&) -> ProfileUpdateStrategiesResource& = delete;
    auto operator=(ProfileUpdateStrategiesResource&&) -> ProfileUpdateStrategiesResource& = default;
    ~ProfileUpdateStrategiesResource() = default;

    /// list — Retrieves profile update strategies for a namespace
    ///
    /// Is for public user to get profile update strategy by namespace and field.
    /// Note: If the config is not found, this API will return a config with unlimited.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `field`: Target field
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/profileUpdateStrategies
    [[nodiscard]] auto list(
        ProfileUpdateStrategiesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetProfileUpdateStrategyConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetProfileUpdateStrategyConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/profileUpdateStrategies");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.field.has_value())
                builder = builder.with_query_param("field", req.field.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetProfileUpdateStrategyConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ProfileUpdateStrategiesListRequest — Retrieves profile update strategies for a namespace
// GET /iam/v3/admin/namespaces/{namespace}/profileUpdateStrategies
struct ProfileUpdateStrategiesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> field;
};

// ProfileUpdateStrategiesUpdateRequest — Updates profile update strategies for a namespace
// PUT /iam/v3/admin/namespaces/{namespace}/profileUpdateStrategies
struct ProfileUpdateStrategiesUpdateRequest {
    // Required fields
    std::string field;
    models::ModelUpdateProfileUpdateStrategyConfigRequest body;

    explicit ProfileUpdateStrategiesUpdateRequest(std::string const& field, models::ModelUpdateProfileUpdateStrategyConfigRequest const& body)
        : field(field), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfileUpdateStrategiesResource handles admin-scoped profile-update-strategies operations.
class ProfileUpdateStrategiesResource {
public:
    explicit ProfileUpdateStrategiesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ProfileUpdateStrategiesResource(ProfileUpdateStrategiesResource const&) = delete;
    ProfileUpdateStrategiesResource(ProfileUpdateStrategiesResource&&) = default;
    auto operator=(ProfileUpdateStrategiesResource const&) -> ProfileUpdateStrategiesResource& = delete;
    auto operator=(ProfileUpdateStrategiesResource&&) -> ProfileUpdateStrategiesResource& = default;
    ~ProfileUpdateStrategiesResource() = default;

    /// list — Retrieves profile update strategies for a namespace
    ///
    /// Is for admin to get profile update strategy by namespace and field.
    /// Note: If the config is not found, this API will return a config with unlimited.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PROFILESTRATEGY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `field`: Target field
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/profileUpdateStrategies
    [[nodiscard]] auto list(
        ProfileUpdateStrategiesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetProfileUpdateStrategyConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetProfileUpdateStrategyConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/profileUpdateStrategies");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.field.has_value())
                builder = builder.with_query_param("field", req.field.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetProfileUpdateStrategyConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates profile update strategies for a namespace
    ///
    /// Updates profile update strategies for the namespace with upsert behavior.
    ///
    /// Note: The 'config' field only applies when type is 'limited'.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PROFILESTRATEGY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `field`: Target field
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/profileUpdateStrategies
    [[nodiscard]] auto update(
        ProfileUpdateStrategiesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelSimpleProfileUpdateStrategyConfigs, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelSimpleProfileUpdateStrategyConfigs, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/profileUpdateStrategies");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("field", req.field);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelSimpleProfileUpdateStrategyConfigs>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_PROFILE_UPDATE_STRATEGIES_RESOURCE_H_