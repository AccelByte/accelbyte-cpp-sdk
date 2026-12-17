// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_PLAYSTATION_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_PLAYSTATION_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

// IapPlaystationSyncStoreEntitlementsRequest — Syncs a user's PSN Store entitlements
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/psn/sync
struct IapPlaystationSyncStoreEntitlementsRequest {
    // Required fields
    std::string user_id;
    models::PlayStationReconcileRequest body;

    explicit IapPlaystationSyncStoreEntitlementsRequest(std::string const& user_id, models::PlayStationReconcileRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapPlaystationSyncStoreEntitlementsMultiRequest — Syncs PSN Store entitlements across multiple service labels
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/psn/sync/multiServiceLabels
struct IapPlaystationSyncStoreEntitlementsMultiRequest {
    // Required fields
    std::string user_id;
    models::PlayStationMultiServiceLabelsReconcileRequest body;

    explicit IapPlaystationSyncStoreEntitlementsMultiRequest(std::string const& user_id, models::PlayStationMultiServiceLabelsReconcileRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapPlaystationResource handles public-scoped iap-playstation operations.
class IapPlaystationResource {
public:
    explicit IapPlaystationResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapPlaystationResource(IapPlaystationResource const&) = delete;
    IapPlaystationResource(IapPlaystationResource&&) = default;
    auto operator=(IapPlaystationResource const&) -> IapPlaystationResource& = delete;
    auto operator=(IapPlaystationResource&&) -> IapPlaystationResource& = default;
    ~IapPlaystationResource() = default;

    /// sync_store_entitlements — Syncs a user's PSN Store entitlements
    ///
    /// Syncs entitlements from the PlayStation Store and fulfills any unmapped items.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/psn/sync
    [[nodiscard]] auto sync_store_entitlements(
        IapPlaystationSyncStoreEntitlementsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::PlayStationReconcileResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::PlayStationReconcileResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/psn/sync");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::PlayStationReconcileResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_store_entitlements_multi — Syncs PSN Store entitlements across multiple service labels
    ///
    /// Syncs entitlements from the PlayStation Store across multiple service labels and fulfills any unmapped items.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/psn/sync/multiServiceLabels
    [[nodiscard]] auto sync_store_entitlements_multi(
        IapPlaystationSyncStoreEntitlementsMultiRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::PlayStationReconcileResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::PlayStationReconcileResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/psn/sync/multiServiceLabels");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::PlayStationReconcileResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// IapPlaystationGetConfigRequest — Retrieves the PlayStation IAP configuration
// GET /platform/admin/namespaces/{namespace}/iap/config/playstation
struct IapPlaystationGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapPlaystationUpdateConfigRequest — Updates the PlayStation IAP configuration
// PUT /platform/admin/namespaces/{namespace}/iap/config/playstation
struct IapPlaystationUpdateConfigRequest {
    // Required fields
    models::PlaystationIAPConfigRequest body;

    explicit IapPlaystationUpdateConfigRequest(models::PlaystationIAPConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapPlaystationDeleteConfigRequest — Deletes the PlayStation IAP configuration
// DELETE /platform/admin/namespaces/{namespace}/iap/config/playstation
struct IapPlaystationDeleteConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapPlaystationValidateExistingConfigRequest — Validates the existing PlayStation IAP configuration
// GET /platform/admin/namespaces/{namespace}/iap/config/playstation/validate
struct IapPlaystationValidateExistingConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapPlaystationValidateConfigRequest — Validates a PlayStation IAP configuration
// PUT /platform/admin/namespaces/{namespace}/iap/config/playstation/validate
struct IapPlaystationValidateConfigRequest {
    // Required fields
    models::PlaystationIAPConfigRequest body;

    explicit IapPlaystationValidateConfigRequest(models::PlaystationIAPConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapPlaystationResource handles admin-scoped iap-playstation operations.
class IapPlaystationResource {
public:
    explicit IapPlaystationResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapPlaystationResource(IapPlaystationResource const&) = delete;
    IapPlaystationResource(IapPlaystationResource&&) = default;
    auto operator=(IapPlaystationResource const&) -> IapPlaystationResource& = delete;
    auto operator=(IapPlaystationResource&&) -> IapPlaystationResource& = default;
    ~IapPlaystationResource() = default;

    /// get_config — Retrieves the PlayStation IAP configuration
    ///
    /// Get playstation iap config. Other detail info: Returns: playstation iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/playstation
    [[nodiscard]] auto get_config(
        IapPlaystationGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlayStationIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlayStationIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/playstation");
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
                return nlohmann::json::parse(resp.body).get<models::PlayStationIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the PlayStation IAP configuration
    ///
    /// Update playstation iap config. Other detail info: Returns: updated playstation iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/playstation
    [[nodiscard]] auto update_config(
        IapPlaystationUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlayStationIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlayStationIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/playstation");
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
                return nlohmann::json::parse(resp.body).get<models::PlayStationIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_config — Deletes the PlayStation IAP configuration
    ///
    /// Delete playstation iap config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/playstation
    [[nodiscard]] auto delete_config(
        IapPlaystationDeleteConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/playstation");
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

    /// validate_existing_config — Validates the existing PlayStation IAP configuration
    ///
    /// Validates the currently saved PlayStation IAP configuration and returns test results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/playstation/validate
    [[nodiscard]] auto validate_existing_config(
        IapPlaystationValidateExistingConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/playstation/validate");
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// validate_config — Validates a PlayStation IAP configuration
    ///
    /// Validates the provided PlayStation IAP configuration and returns test results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/playstation/validate
    [[nodiscard]] auto validate_config(
        IapPlaystationValidateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/playstation/validate");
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_IAP_PLAYSTATION_RESOURCE_H_