// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GDPR_CONFIG_RESOURCE_H_
#define ACCELBYTE_GDPR_CONFIG_RESOURCE_H_

#include "models/GdprModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::gdpr {

namespace admin {

// ConfigGetAdminEmailRequest — Retrieves admin email address configurations for the namespace
// GET /gdpr/admin/namespaces/{namespace}/emails/configurations
struct ConfigGetAdminEmailRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateAdminEmailRequest — Updates admin email addresses in the personal data notification list
// PUT /gdpr/admin/namespaces/{namespace}/emails/configurations
struct ConfigUpdateAdminEmailRequest {
    // Required fields
    std::vector<std::string> body;

    explicit ConfigUpdateAdminEmailRequest(std::vector<std::string> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigAddAdminEmailRequest — Adds admin email addresses to the personal data notification list
// POST /gdpr/admin/namespaces/{namespace}/emails/configurations
struct ConfigAddAdminEmailRequest {
    // Required fields
    std::vector<std::string> body;

    explicit ConfigAddAdminEmailRequest(std::vector<std::string> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigRemoveAdminEmailRequest — Deletes admin email addresses from the personal data notification list
// DELETE /gdpr/admin/namespaces/{namespace}/emails/configurations
struct ConfigRemoveAdminEmailRequest {
    // Required fields
    std::vector<std::string> emails;

    explicit ConfigRemoveAdminEmailRequest(std::vector<std::string> const& emails)
        : emails(emails) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigListServicesRequest — Retrieves registered service configurations for the namespace
// GET /gdpr/admin/namespaces/{namespace}/services/configurations
struct ConfigListServicesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateServicesRequest — Updates registered service configurations for the namespace
// PUT /gdpr/admin/namespaces/{namespace}/services/configurations
struct ConfigUpdateServicesRequest {
    // Required fields
    models::DtoServiceConfigurationUpdateRequest body;

    explicit ConfigUpdateServicesRequest(models::DtoServiceConfigurationUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigResetServicesRequest — Resets registered service configurations to defaults
// DELETE /gdpr/admin/namespaces/{namespace}/services/configurations/reset
struct ConfigResetServicesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigResource handles admin-scoped config operations.
class ConfigResource {
public:
    explicit ConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ConfigResource(ConfigResource const&) = delete;
    ConfigResource(ConfigResource&&) = default;
    auto operator=(ConfigResource const&) -> ConfigResource& = delete;
    auto operator=(ConfigResource&&) -> ConfigResource& = default;
    ~ConfigResource() = default;

    /// get_admin_email — Retrieves admin email address configurations for the namespace
    ///
    /// Get list of admin email address configuration.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EMAIL:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/emails/configurations
    [[nodiscard]] auto get_admin_email(
        ConfigGetAdminEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<std::string>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<std::string>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/emails/configurations");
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
                return nlohmann::json::parse(resp.body).get<std::vector<std::string>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_admin_email — Updates admin email addresses in the personal data notification list
    ///
    /// Update admin email address for receiving personal data request notification.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EMAIL:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /gdpr/admin/namespaces/{namespace}/emails/configurations
    [[nodiscard]] auto update_admin_email(
        ConfigUpdateAdminEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/emails/configurations");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// add_admin_email — Adds admin email addresses to the personal data notification list
    ///
    /// Add admin email address for receiving personal data request notification.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EMAIL:CONFIGURATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /gdpr/admin/namespaces/{namespace}/emails/configurations
    [[nodiscard]] auto add_admin_email(
        ConfigAddAdminEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/emails/configurations");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// remove_admin_email — Deletes admin email addresses from the personal data notification list
    ///
    /// Delete a list of admin email addresses to stop receiving personal data request notification.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EMAIL:CONFIGURATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `emails`: List of admin email to delete
    ///
    /// DELETE /gdpr/admin/namespaces/{namespace}/emails/configurations
    [[nodiscard]] auto remove_admin_email(
        ConfigRemoveAdminEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/emails/configurations");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            {
                std::string joined;
                for (auto const& v : req.emails) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("emails", joined);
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

    /// list_services — Retrieves registered service configurations for the namespace
    ///
    /// Get Registered Services Configuration.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/services/configurations
    [[nodiscard]] auto list_services(
        ConfigListServicesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoServicesConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoServicesConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/services/configurations");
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
                return nlohmann::json::parse(resp.body).get<models::DtoServicesConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_services — Updates registered service configurations for the namespace
    ///
    /// Update Registered Services Configuration.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /gdpr/admin/namespaces/{namespace}/services/configurations
    [[nodiscard]] auto update_services(
        ConfigUpdateServicesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoServiceConfigurationUpdateRequest, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoServiceConfigurationUpdateRequest, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/services/configurations");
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
                return nlohmann::json::parse(resp.body).get<models::DtoServiceConfigurationUpdateRequest>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset_services — Resets registered service configurations to defaults
    ///
    /// **[TEST FACILITY ONLY]**
    /// Reset Registered Services Configuration to use the default configuration.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /gdpr/admin/namespaces/{namespace}/services/configurations/reset
    [[nodiscard]] auto reset_services(
        ConfigResetServicesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/services/configurations/reset");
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

} // namespace accelbyte::gdpr

#endif // !ACCELBYTE_GDPR_CONFIG_RESOURCE_H_