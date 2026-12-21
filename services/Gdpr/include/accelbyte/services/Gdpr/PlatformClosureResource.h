// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GDPR_PLATFORM_CLOSURE_RESOURCE_H_
#define ACCELBYTE_GDPR_PLATFORM_CLOSURE_RESOURCE_H_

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

// PlatformClosureListClientsRequest — Retrieves platform account closure client configurations
// GET /gdpr/admin/namespaces/{namespace}/platforms/closure/clients
struct PlatformClosureListClientsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureValidateXboxBusinessPartnerCertificateRequest — Validates the Xbox Business Partner certificate file for account closure
// POST /gdpr/admin/namespaces/{namespace}/platforms/xbox/closure/cert/validation
struct PlatformClosureValidateXboxBusinessPartnerCertificateRequest {
    // Required fields
    models::DtoXboxBPCertValidationRequest body;

    explicit PlatformClosureValidateXboxBusinessPartnerCertificateRequest(models::DtoXboxBPCertValidationRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureGetClientRequest — Retrieves the account closure client configuration for the specified platform
// GET /gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/client
struct PlatformClosureGetClientRequest {
    // Required fields
    std::string platform;

    explicit PlatformClosureGetClientRequest(std::string const& platform)
        : platform(platform) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureUpdateClientRequest — Updates the account closure client configuration for the specified platform
// POST /gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/client
struct PlatformClosureUpdateClientRequest {
    // Required fields
    std::string platform;
    models::DtoPlatformAccountClosureClientRequest body;

    explicit PlatformClosureUpdateClientRequest(std::string const& platform, models::DtoPlatformAccountClosureClientRequest const& body)
        : platform(platform), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureDeleteClientRequest — Deletes the account closure client configuration for the specified platform
// DELETE /gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/client
struct PlatformClosureDeleteClientRequest {
    // Required fields
    std::string platform;

    explicit PlatformClosureDeleteClientRequest(std::string const& platform)
        : platform(platform) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureMockClosureEventRequest — Creates a mock account closure event for the specified platform
// POST /gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/mock
struct PlatformClosureMockClosureEventRequest {
    // Required fields
    std::string platform;
    models::DtoPlatformAccountClosureMockRequest body;

    explicit PlatformClosureMockClosureEventRequest(std::string const& platform, models::DtoPlatformAccountClosureMockRequest const& body)
        : platform(platform), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureGetServicesRequest — Retrieves platform account closure service configurations for the namespace
// GET /gdpr/admin/namespaces/{namespace}/services/platforms/closure/config
struct PlatformClosureGetServicesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureUpdateServicesRequest — Updates platform account closure service configurations for the namespace
// PUT /gdpr/admin/namespaces/{namespace}/services/platforms/closure/config
struct PlatformClosureUpdateServicesRequest {
    // Required fields
    models::DtoServiceConfigurationUpdateRequest body;

    explicit PlatformClosureUpdateServicesRequest(models::DtoServiceConfigurationUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureResetServicesRequest — Resets platform account closure service configurations to defaults
// DELETE /gdpr/admin/namespaces/{namespace}/services/platforms/closure/config
struct PlatformClosureResetServicesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureGetHistoryRequest — Retrieves platform account closure histories across users in the namespace
// GET /gdpr/admin/namespaces/{namespace}/users/platforms/closure/histories
struct PlatformClosureGetHistoryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> platform;
    std::optional<std::string> user_id;
};

// PlatformClosureResource handles admin-scoped platform-closure operations.
class PlatformClosureResource {
public:
    explicit PlatformClosureResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PlatformClosureResource(PlatformClosureResource const&) = delete;
    PlatformClosureResource(PlatformClosureResource&&) = default;
    auto operator=(PlatformClosureResource const&) -> PlatformClosureResource& = delete;
    auto operator=(PlatformClosureResource&&) -> PlatformClosureResource& = default;
    ~PlatformClosureResource() = default;

    /// list_clients — Retrieves platform account closure client configurations
    ///
    /// Get platform account closure configs.
    /// ------
    /// Platform:
    /// 	- steamnetwork
    /// 	- xbox
    /// 	- psn
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/platforms/closure/clients
    [[nodiscard]] auto list_clients(
        PlatformClosureListClientsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoPlatformAccountClosureClientsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoPlatformAccountClosureClientsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/platforms/closure/clients");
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
                return nlohmann::json::parse(resp.body).get<models::DtoPlatformAccountClosureClientsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// validate_xbox_business_partner_certificate — Validates the Xbox Business Partner certificate file for account closure
    ///
    /// Checks whether the Xbox Business Partner certificate file has expired and returns its expiry date.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /gdpr/admin/namespaces/{namespace}/platforms/xbox/closure/cert/validation
    [[nodiscard]] auto validate_xbox_business_partner_certificate(
        PlatformClosureValidateXboxBusinessPartnerCertificateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoXboxBPCertValidationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoXboxBPCertValidationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/platforms/xbox/closure/cert/validation");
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
                return nlohmann::json::parse(resp.body).get<models::DtoXboxBPCertValidationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_client — Retrieves the account closure client configuration for the specified platform
    ///
    /// Get platform account closure config.
    /// The namespace should be **publisher or studio namespace**
    /// ---
    /// Platform:
    /// 	- steamnetwork
    /// 	- xbox
    /// 	- psn
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: 3rd party platform
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/client
    [[nodiscard]] auto get_client(
        PlatformClosureGetClientRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoPlatformAccountClosureClientResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoPlatformAccountClosureClientResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/client");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::DtoPlatformAccountClosureClientResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_client — Updates the account closure client configuration for the specified platform
    ///
    /// Update platform account closure client.
    /// The namespace should be the **publisher or studio namespace**.
    /// ---
    /// Platform:
    /// 	- steamnetwork
    /// 	- xbox
    /// 	- psn
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: 3rd party platform
    ///
    /// POST /gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/client
    [[nodiscard]] auto update_client(
        PlatformClosureUpdateClientRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/client");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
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

    /// delete_client — Deletes the account closure client configuration for the specified platform
    ///
    /// Delete platform account closure client.
    /// The namespace should be **publisher or studio namespace**
    /// ---
    /// Platform:
    /// 	- steamnetwork
    /// 	- xbox
    /// 	- psn
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: 3rd party platform
    ///
    /// DELETE /gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/client
    [[nodiscard]] auto delete_client(
        PlatformClosureDeleteClientRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/client");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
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

    /// mock_closure_event — Creates a mock account closure event for the specified platform
    ///
    /// Mock platform account closure data.
    /// -----
    /// **This is only for testing**
    /// Platform:
    /// - steamnetwork
    /// - xbox
    /// - psn
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: 3rd party platform
    ///
    /// POST /gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/mock
    [[nodiscard]] auto mock_closure_event(
        PlatformClosureMockClosureEventRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/platforms/{platform}/closure/mock");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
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

    /// get_services — Retrieves platform account closure service configurations for the namespace
    ///
    /// Get registered platform account closure services configuration.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/services/platforms/closure/config
    [[nodiscard]] auto get_services(
        PlatformClosureGetServicesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoServicesConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoServicesConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/services/platforms/closure/config");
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

    /// update_services — Updates platform account closure service configurations for the namespace
    ///
    /// Update registered platform account closure services configuration.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /gdpr/admin/namespaces/{namespace}/services/platforms/closure/config
    [[nodiscard]] auto update_services(
        PlatformClosureUpdateServicesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoServiceConfigurationUpdateRequest, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoServiceConfigurationUpdateRequest, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/services/platforms/closure/config");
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

    /// reset_services — Resets platform account closure service configurations to defaults
    ///
    /// **[TEST FACILITY ONLY]**
    /// Reset registered platform account closure services configuration to use the default configuration.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GDPR:CONFIGURATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /gdpr/admin/namespaces/{namespace}/services/platforms/closure/config
    [[nodiscard]] auto reset_services(
        PlatformClosureResetServicesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/services/platforms/closure/config");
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

    /// get_history — Retrieves platform account closure histories across users in the namespace
    ///
    /// Lists platform account closure histories across users in the namespace. Supported platforms: psn, steamnetwork, xbox. Supports offset-based pagination using the `limit` and `offset` parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `platform`: 3rd party platform
    /// - `userId`: AccelByte user ID
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/users/platforms/closure/histories
    [[nodiscard]] auto get_history(
        PlatformClosureGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoUserPlatformAccountClosureHistoriesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoUserPlatformAccountClosureHistoriesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/users/platforms/closure/histories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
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
                return nlohmann::json::parse(resp.body).get<models::DtoUserPlatformAccountClosureHistoriesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::gdpr

#endif // !ACCELBYTE_GDPR_PLATFORM_CLOSURE_RESOURCE_H_