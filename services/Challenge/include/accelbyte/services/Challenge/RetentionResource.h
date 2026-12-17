// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHALLENGE_RETENTION_RESOURCE_H_
#define ACCELBYTE_CHALLENGE_RETENTION_RESOURCE_H_

#include "models/ChallengeModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::challenge {

namespace admin {

// RetentionGetRequest — Gets the retention settings of a namespace
// GET /challenge/v1/admin/namespaces/{namespace}/retention
struct RetentionGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// RetentionUpdateRequest — Sets the retention cleanup mode of a namespace
// PUT /challenge/v1/admin/namespaces/{namespace}/retention
struct RetentionUpdateRequest {
    // Required fields
    models::ModelUpdateRetentionSettingsRequest body;

    explicit RetentionUpdateRequest(models::ModelUpdateRetentionSettingsRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> allow_new;
};

// RetentionResource handles admin-scoped retention operations.
class RetentionResource {
public:
    explicit RetentionResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RetentionResource(RetentionResource const&) = delete;
    RetentionResource(RetentionResource&&) = default;
    auto operator=(RetentionResource const&) -> RetentionResource& = delete;
    auto operator=(RetentionResource&&) -> RetentionResource& = default;
    ~RetentionResource() = default;

    /// get — Gets the retention settings of a namespace
    ///
    /// - Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:RETENTION [READ]
    /// Returns the effective retention settings of the namespace. source is default when the namespace has no stored settings (the service default cleanup mode applies) and stored otherwise.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/retention
    [[nodiscard]] auto get(
        RetentionGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRetentionSettingsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRetentionSettingsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/retention");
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
                return nlohmann::json::parse(resp.body).get<models::ModelRetentionSettingsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Sets the retention cleanup mode of a namespace
    ///
    /// - Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:RETENTION [UPDATE]
    /// Sets cleanupMode (off, report or delete) of the namespace; readFilter follows the mode (off turns it off unless rows were already deleted, then it stays on and a warning is returned). Needs a user token and a valid RETENTION_RELEASE_DATE on the service.
    /// The namespace must have at least one challenge unless allowNew=true. If the settings changed between the read and the write the call fails with 409: read them again and retry.
    /// A change is effective on all pods within about 30 seconds; the cleanup job uses the setting from its next run.
    /// #### Request body:
    /// - cleanupMode: one of off, report, delete. No other field is accepted.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `allowNew`: Allow creating settings for a namespace without any challenge
    ///
    /// PUT /challenge/v1/admin/namespaces/{namespace}/retention
    [[nodiscard]] auto update(
        RetentionUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelRetentionSettingsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelRetentionSettingsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/retention");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.allow_new.has_value())
                builder = builder.with_query_param("allowNew", req.allow_new.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelRetentionSettingsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::challenge

#endif // !ACCELBYTE_CHALLENGE_RETENTION_RESOURCE_H_