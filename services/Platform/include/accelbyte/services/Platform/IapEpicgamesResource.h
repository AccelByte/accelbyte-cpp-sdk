// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_EPICGAMES_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_EPICGAMES_RESOURCE_H_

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

// IapEpicgamesSyncInventoryRequest — Syncs Epic Games inventory items for a user
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/epicgames/sync
struct IapEpicgamesSyncInventoryRequest {
    // Required fields
    std::string user_id;
    models::EpicGamesReconcileRequest body;

    explicit IapEpicgamesSyncInventoryRequest(std::string const& user_id, models::EpicGamesReconcileRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapEpicgamesResource handles public-scoped iap-epicgames operations.
class IapEpicgamesResource {
public:
    explicit IapEpicgamesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapEpicgamesResource(IapEpicgamesResource const&) = delete;
    IapEpicgamesResource(IapEpicgamesResource&&) = default;
    auto operator=(IapEpicgamesResource const&) -> IapEpicgamesResource& = delete;
    auto operator=(IapEpicgamesResource&&) -> IapEpicgamesResource& = default;
    ~IapEpicgamesResource() = default;

    /// sync_inventory — Syncs Epic Games inventory items for a user
    ///
    /// Syncs Epic Games inventory items and fulfills any unmapped entitlements.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/epicgames/sync
    [[nodiscard]] auto sync_inventory(
        IapEpicgamesSyncInventoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::EpicGamesReconcileResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::EpicGamesReconcileResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/epicgames/sync");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::EpicGamesReconcileResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// IapEpicgamesGetConfigRequest — Retrieves the Epic Games IAP configuration
// GET /platform/admin/namespaces/{namespace}/iap/config/epicgames
struct IapEpicgamesGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapEpicgamesUpdateConfigRequest — Updates the Epic Games IAP configuration
// PUT /platform/admin/namespaces/{namespace}/iap/config/epicgames
struct IapEpicgamesUpdateConfigRequest {
    // Required fields
    models::EpicGamesIAPConfigRequest body;

    explicit IapEpicgamesUpdateConfigRequest(models::EpicGamesIAPConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapEpicgamesDeleteConfigRequest — Deletes the Epic Games IAP configuration
// DELETE /platform/admin/namespaces/{namespace}/iap/config/epicgames
struct IapEpicgamesDeleteConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapEpicgamesResource handles admin-scoped iap-epicgames operations.
class IapEpicgamesResource {
public:
    explicit IapEpicgamesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapEpicgamesResource(IapEpicgamesResource const&) = delete;
    IapEpicgamesResource(IapEpicgamesResource&&) = default;
    auto operator=(IapEpicgamesResource const&) -> IapEpicgamesResource& = delete;
    auto operator=(IapEpicgamesResource&&) -> IapEpicgamesResource& = default;
    ~IapEpicgamesResource() = default;

    /// get_config — Retrieves the Epic Games IAP configuration
    ///
    /// Get epic games iap config. Other detail info: Returns: epic games iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/epicgames
    [[nodiscard]] auto get_config(
        IapEpicgamesGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EpicGamesIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EpicGamesIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/epicgames");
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
                return nlohmann::json::parse(resp.body).get<models::EpicGamesIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the Epic Games IAP configuration
    ///
    /// Update epic games iap config. Other detail info: Returns: updated epic games iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/epicgames
    [[nodiscard]] auto update_config(
        IapEpicgamesUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EpicGamesIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EpicGamesIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/epicgames");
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
                return nlohmann::json::parse(resp.body).get<models::EpicGamesIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_config — Deletes the Epic Games IAP configuration
    ///
    /// Delete epic games iap config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/epicgames
    [[nodiscard]] auto delete_config(
        IapEpicgamesDeleteConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/epicgames");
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

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_IAP_EPICGAMES_RESOURCE_H_