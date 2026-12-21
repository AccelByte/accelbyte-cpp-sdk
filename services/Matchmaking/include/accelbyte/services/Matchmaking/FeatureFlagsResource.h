// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_FEATURE_FLAGS_RESOURCE_H_
#define ACCELBYTE_MATCHMAKING_FEATURE_FLAGS_RESOURCE_H_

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

namespace admin {

// FeatureFlagsGetRequest — Retrieves the play feature flag for the namespace
// GET /match2/v1/admin/namespaces/{namespace}/playfeatureflag
struct FeatureFlagsGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// FeatureFlagsUpdateRequest — Creates or updates the play feature flag for the namespace
// POST /match2/v1/admin/namespaces/{namespace}/playfeatureflag
struct FeatureFlagsUpdateRequest {
    // Required fields
    models::ModelsPlayFeatureFlag body;

    explicit FeatureFlagsUpdateRequest(models::ModelsPlayFeatureFlag const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FeatureFlagsDeleteRequest — Deletes the play feature flag for the namespace
// DELETE /match2/v1/admin/namespaces/{namespace}/playfeatureflag
struct FeatureFlagsDeleteRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// FeatureFlagsResource handles admin-scoped feature-flags operations.
class FeatureFlagsResource {
public:
    explicit FeatureFlagsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FeatureFlagsResource(FeatureFlagsResource const&) = delete;
    FeatureFlagsResource(FeatureFlagsResource&&) = default;
    auto operator=(FeatureFlagsResource const&) -> FeatureFlagsResource& = delete;
    auto operator=(FeatureFlagsResource&&) -> FeatureFlagsResource& = default;
    ~FeatureFlagsResource() = default;

    /// get — Retrieves the play feature flag for the namespace
    ///
    /// Returns the matchmaking play feature flag for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:PLAYFEATUREFLAG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /match2/v1/admin/namespaces/{namespace}/playfeatureflag
    [[nodiscard]] auto get(
        FeatureFlagsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayFeatureFlag, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayFeatureFlag, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/admin/namespaces/{namespace}/playfeatureflag");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayFeatureFlag>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Creates or updates the play feature flag for the namespace
    ///
    /// Creates or updates the play feature flag configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:PLAYFEATUREFLAG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /match2/v1/admin/namespaces/{namespace}/playfeatureflag
    [[nodiscard]] auto update(
        FeatureFlagsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayFeatureFlag, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayFeatureFlag, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/match2/v1/admin/namespaces/{namespace}/playfeatureflag");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayFeatureFlag>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes the play feature flag for the namespace
    ///
    /// Delete matchmaking Play Feature Flag.
    /// Deleting the current namespace's custom config only removes it from the database, the system will then use the environment variable defined in the ConfigMap instead.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:PLAYFEATUREFLAG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /match2/v1/admin/namespaces/{namespace}/playfeatureflag
    [[nodiscard]] auto delete_(
        FeatureFlagsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/match2/v1/admin/namespaces/{namespace}/playfeatureflag");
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

} // namespace accelbyte::matchmaking

#endif // !ACCELBYTE_MATCHMAKING_FEATURE_FLAGS_RESOURCE_H_