// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_ALERTS_RESOURCE_H_
#define ACCELBYTE_SESSION_ALERTS_RESOURCE_H_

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

namespace admin {

// AlertsGetRequest — Retrieves the alerts configuration for the namespace
// GET /session/v1/admin/namespaces/{namespace}/alerts-configuration
struct AlertsGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AlertsUpdateRequest — Updates the alerts configuration for the namespace
// PUT /session/v1/admin/namespaces/{namespace}/alerts-configuration
struct AlertsUpdateRequest {
    // Required fields
    models::ApimodelsConfigAlertRequestCreate body;

    explicit AlertsUpdateRequest(models::ApimodelsConfigAlertRequestCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AlertsCreateRequest — Creates an alerts configuration for the namespace
// POST /session/v1/admin/namespaces/{namespace}/alerts-configuration
struct AlertsCreateRequest {
    // Required fields
    models::ApimodelsConfigAlertRequestCreate body;

    explicit AlertsCreateRequest(models::ApimodelsConfigAlertRequestCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AlertsDeleteRequest — Deletes the alerts configuration for the namespace
// DELETE /session/v1/admin/namespaces/{namespace}/alerts-configuration
struct AlertsDeleteRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AlertsResource handles admin-scoped alerts operations.
class AlertsResource {
public:
    explicit AlertsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AlertsResource(AlertsResource const&) = delete;
    AlertsResource(AlertsResource&&) = default;
    auto operator=(AlertsResource const&) -> AlertsResource& = delete;
    auto operator=(AlertsResource&&) -> AlertsResource& = default;
    ~AlertsResource() = default;

    /// get — Retrieves the alerts configuration for the namespace
    ///
    /// Returns the current alerts configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/alerts-configuration
    [[nodiscard]] auto get(
        AlertsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsConfigAlertResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsConfigAlertResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/alerts-configuration");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsConfigAlertResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates the alerts configuration for the namespace
    ///
    /// Updates the alerts configuration for the namespace. Required fields: namespace and durationDays (must be greater than 0).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /session/v1/admin/namespaces/{namespace}/alerts-configuration
    [[nodiscard]] auto update(
        AlertsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsConfigAlertResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsConfigAlertResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/alerts-configuration");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsConfigAlertResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an alerts configuration for the namespace
    ///
    /// Creates an alerts configuration for the namespace. Required fields: namespace and durationDays (must be greater than 0).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/admin/namespaces/{namespace}/alerts-configuration
    [[nodiscard]] auto create(
        AlertsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsConfigAlertResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsConfigAlertResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/alerts-configuration");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsConfigAlertResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes the alerts configuration for the namespace
    ///
    /// Permanently removes the alerts configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /session/v1/admin/namespaces/{namespace}/alerts-configuration
    [[nodiscard]] auto delete_(
        AlertsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/alerts-configuration");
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

} // namespace accelbyte::session

#endif // !ACCELBYTE_SESSION_ALERTS_RESOURCE_H_