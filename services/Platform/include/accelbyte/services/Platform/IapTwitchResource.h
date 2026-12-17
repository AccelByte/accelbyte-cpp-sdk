// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_TWITCH_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_TWITCH_RESOURCE_H_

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

// IapTwitchSyncMyDropsRequest — Syncs Twitch drop entitlements for the current user
// PUT /platform/public/namespaces/{namespace}/users/me/iap/twitch/sync
struct IapTwitchSyncMyDropsRequest {
    // Required fields
    models::TwitchSyncRequest body;

    explicit IapTwitchSyncMyDropsRequest(models::TwitchSyncRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapTwitchSyncDropsRequest — Syncs Twitch Drops entitlements for a user
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/twitch/sync
struct IapTwitchSyncDropsRequest {
    // Required fields
    std::string user_id;
    models::TwitchSyncRequest body;

    explicit IapTwitchSyncDropsRequest(std::string const& user_id, models::TwitchSyncRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapTwitchResource handles public-scoped iap-twitch operations.
class IapTwitchResource {
public:
    explicit IapTwitchResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapTwitchResource(IapTwitchResource const&) = delete;
    IapTwitchResource(IapTwitchResource&&) = default;
    auto operator=(IapTwitchResource const&) -> IapTwitchResource& = delete;
    auto operator=(IapTwitchResource&&) -> IapTwitchResource& = default;
    ~IapTwitchResource() = default;

    /// sync_my_drops — Syncs Twitch drop entitlements for the current user
    ///
    /// Sync my game twitch drops entitlements.
    ///
    /// Required permission: NAMESPACE:{namespace}:IAP[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/me/iap/twitch/sync
    [[nodiscard]] auto sync_my_drops(
        IapTwitchSyncMyDropsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::TwitchSyncResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::TwitchSyncResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/me/iap/twitch/sync");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::TwitchSyncResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_drops — Syncs Twitch Drops entitlements for a user
    ///
    /// Syncs Twitch Drops entitlements and fulfills any unmapped items.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/twitch/sync
    [[nodiscard]] auto sync_drops(
        IapTwitchSyncDropsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/twitch/sync");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// IapTwitchGetConfigRequest — Retrieves the Twitch IAP configuration
// GET /platform/admin/namespaces/{namespace}/iap/config/twitch
struct IapTwitchGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapTwitchUpdateConfigRequest — Updates the Twitch IAP configuration
// PUT /platform/admin/namespaces/{namespace}/iap/config/twitch
struct IapTwitchUpdateConfigRequest {
    // Required fields
    models::TwitchIAPConfigRequest body;

    explicit IapTwitchUpdateConfigRequest(models::TwitchIAPConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapTwitchDeleteConfigRequest — Deletes the Twitch IAP configuration
// DELETE /platform/admin/namespaces/{namespace}/iap/config/twitch
struct IapTwitchDeleteConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapTwitchSyncDropsRequest — Sync twitch drops entitlements with App Token.
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/twitch/sync
struct IapTwitchSyncDropsRequest {
    // Required fields
    std::string user_id;
    models::TwitchSyncRequest body;

    explicit IapTwitchSyncDropsRequest(std::string const& user_id, models::TwitchSyncRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapTwitchResource handles admin-scoped iap-twitch operations.
class IapTwitchResource {
public:
    explicit IapTwitchResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapTwitchResource(IapTwitchResource const&) = delete;
    IapTwitchResource(IapTwitchResource&&) = default;
    auto operator=(IapTwitchResource const&) -> IapTwitchResource& = delete;
    auto operator=(IapTwitchResource&&) -> IapTwitchResource& = default;
    ~IapTwitchResource() = default;

    /// get_config — Retrieves the Twitch IAP configuration
    ///
    /// Get twitch iap config. Other detail info: Returns: twitch iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/twitch
    [[nodiscard]] auto get_config(
        IapTwitchGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TwitchIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TwitchIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/twitch");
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
                return nlohmann::json::parse(resp.body).get<models::TwitchIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the Twitch IAP configuration
    ///
    /// Update twitch iap config. Other detail info: Returns: updated twitch iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/twitch
    [[nodiscard]] auto update_config(
        IapTwitchUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TwitchIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TwitchIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/twitch");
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
                return nlohmann::json::parse(resp.body).get<models::TwitchIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_config — Deletes the Twitch IAP configuration
    ///
    /// Delete twitch iap config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/twitch
    [[nodiscard]] auto delete_config(
        IapTwitchDeleteConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/twitch");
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

    /// sync_drops — Sync twitch drops entitlements with App Token.
    ///
    /// Sync twitch drops entitlements. &lt;b&gt;rate limit: 800 req/minutes. &lt;/b&gt;&lt;p&gt;&lt;li&gt;&lt;i&gt;Returns&lt;/i&gt;: &lt;/li&gt;&lt;/ul&gt;
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/twitch/sync
    [[nodiscard]] auto sync_drops(
        IapTwitchSyncDropsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/twitch/sync");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_IAP_TWITCH_RESOURCE_H_