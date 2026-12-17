// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_DLC_RECORDS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_DLC_RECORDS_RESOURCE_H_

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

// DlcRecordsSyncEpicgamesRequest — Syncs Epic Games DLC entitlements for a user
// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/epicgames/sync
struct DlcRecordsSyncEpicgamesRequest {
    // Required fields
    std::string user_id;
    models::EpicGamesDLCSyncRequest body;

    explicit DlcRecordsSyncEpicgamesRequest(std::string const& user_id, models::EpicGamesDLCSyncRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcRecordsSyncDlcRequest — Syncs Oculus DLC entitlements for a user
// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/oculus/sync
struct DlcRecordsSyncDlcRequest {
    // Required fields
    std::string user_id;

    explicit DlcRecordsSyncDlcRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcRecordsSyncPlaystationRequest — Syncs PSN Store DLC entitlements for a user
// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/psn/sync
struct DlcRecordsSyncPlaystationRequest {
    // Required fields
    std::string user_id;
    models::PlayStationDLCSyncRequest body;

    explicit DlcRecordsSyncPlaystationRequest(std::string const& user_id, models::PlayStationDLCSyncRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcRecordsSyncPlaystationMultiLabelRequest — Syncs PSN Store DLC entitlements across multiple service labels
// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/psn/sync/multiServiceLabels
struct DlcRecordsSyncPlaystationMultiLabelRequest {
    // Required fields
    std::string user_id;
    models::PlayStationDLCSyncMultiServiceLabelsRequest body;

    explicit DlcRecordsSyncPlaystationMultiLabelRequest(std::string const& user_id, models::PlayStationDLCSyncMultiServiceLabelsRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcRecordsSyncSteamRequest — Syncs Steam DLC entitlements for a user
// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/steam/sync
struct DlcRecordsSyncSteamRequest {
    // Required fields
    std::string user_id;
    models::SteamDLCSyncRequest body;

    explicit DlcRecordsSyncSteamRequest(std::string const& user_id, models::SteamDLCSyncRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcRecordsSyncXboxRequest — Syncs Xbox DLC entitlements for a user
// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/xbl/sync
struct DlcRecordsSyncXboxRequest {
    // Required fields
    std::string user_id;
    models::XblDLCSyncRequest body;

    explicit DlcRecordsSyncXboxRequest(std::string const& user_id, models::XblDLCSyncRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcRecordsListContentRequest — Retrieves DLC reward contents for the current user
// GET /platform/public/users/me/dlc/content
struct DlcRecordsListContentRequest {
    // Required fields
    std::string type;

    explicit DlcRecordsListContentRequest(std::string const& type)
        : type(type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> include_all_namespaces;
};

// DlcRecordsResource handles public-scoped dlc-records operations.
class DlcRecordsResource {
public:
    explicit DlcRecordsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DlcRecordsResource(DlcRecordsResource const&) = delete;
    DlcRecordsResource(DlcRecordsResource&&) = default;
    auto operator=(DlcRecordsResource const&) -> DlcRecordsResource& = delete;
    auto operator=(DlcRecordsResource&&) -> DlcRecordsResource& = default;
    ~DlcRecordsResource() = default;

    /// sync_epicgames — Syncs Epic Games DLC entitlements for a user
    ///
    /// Sync epic games dlc items
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:DLC[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/epicgames/sync
    [[nodiscard]] auto sync_epicgames(
        DlcRecordsSyncEpicgamesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/dlc/epicgames/sync");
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

    /// sync_dlc — Syncs Oculus DLC entitlements for a user
    ///
    /// Sync oculus dlc
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:DLC[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/oculus/sync
    [[nodiscard]] auto sync_dlc(
        DlcRecordsSyncDlcRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/dlc/oculus/sync");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

    /// sync_playstation — Syncs PSN Store DLC entitlements for a user
    ///
    /// Synchronize with dlc entitlements in PSN Store.Other detail info: Returns: result of synchronization
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:DLC[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/psn/sync
    [[nodiscard]] auto sync_playstation(
        DlcRecordsSyncPlaystationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/dlc/psn/sync");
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

    /// sync_playstation_multi_label — Syncs PSN Store DLC entitlements across multiple service labels
    ///
    /// Syncs PSN Store DLC entitlements for a user across multiple service labels.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:DLC[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/psn/sync/multiServiceLabels
    [[nodiscard]] auto sync_playstation_multi_label(
        DlcRecordsSyncPlaystationMultiLabelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/dlc/psn/sync/multiServiceLabels");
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

    /// sync_steam — Syncs Steam DLC entitlements for a user
    ///
    /// Sync steam dlc
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:DLC[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/steam/sync
    [[nodiscard]] auto sync_steam(
        DlcRecordsSyncSteamRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/dlc/steam/sync");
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

    /// sync_xbox — Syncs Xbox DLC entitlements for a user
    ///
    /// Sync Xbox inventory's dlc items
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:DLC[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/dlc/xbl/sync
    [[nodiscard]] auto sync_xbox(
        DlcRecordsSyncXboxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/dlc/xbl/sync");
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

    /// list_content — Retrieves DLC reward contents for the current user
    ///
    /// Get user dlc reward contents. If includeAllNamespaces is false, will only return the dlc synced from the current namespace Other detail info: Returns: user dlc
    ///
    /// Request fields:
    ///
    /// - `includeAllNamespaces`: Whether to include DLC synced from all namespaces.
    /// - `type`: DLC type to filter by.
    ///
    /// GET /platform/public/users/me/dlc/content
    [[nodiscard]] auto list_content(
        DlcRecordsListContentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SimpleUserDLCRewardContentsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SimpleUserDLCRewardContentsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/users/me/dlc/content");
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("type", req.type);
            if (req.include_all_namespaces.has_value())
                builder = builder.with_query_param("includeAllNamespaces", req.include_all_namespaces.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SimpleUserDLCRewardContentsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// DlcRecordsListByPlatformRequest — Retrieves user DLC by platform
// GET /platform/admin/namespaces/{namespace}/users/{userId}/dlc
struct DlcRecordsListByPlatformRequest {
    // Required fields
    std::string user_id;
    std::string type;

    explicit DlcRecordsListByPlatformRequest(std::string const& user_id, std::string const& type)
        : user_id(user_id), type(type) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcRecordsListRequest — Retrieves user DLC records
// GET /platform/admin/namespaces/{namespace}/users/{userId}/dlc/records
struct DlcRecordsListRequest {
    // Required fields
    std::string user_id;

    explicit DlcRecordsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> include_all_namespaces;
    std::optional<std::string> status;
    std::optional<std::string> type;
};

// DlcRecordsResource handles admin-scoped dlc-records operations.
class DlcRecordsResource {
public:
    explicit DlcRecordsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DlcRecordsResource(DlcRecordsResource const&) = delete;
    DlcRecordsResource(DlcRecordsResource&&) = default;
    auto operator=(DlcRecordsResource const&) -> DlcRecordsResource& = delete;
    auto operator=(DlcRecordsResource&&) -> DlcRecordsResource& = default;
    ~DlcRecordsResource() = default;

    /// list_by_platform — Retrieves user DLC by platform
    ///
    /// Get user dlc by platform. Other detail info: Returns: user dlc
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `type`: Platform type to filter DLC by.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/dlc
    [[nodiscard]] auto list_by_platform(
        DlcRecordsListByPlatformRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserDLC, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserDLC, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/dlc");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("type", req.type);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::UserDLC>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Retrieves user DLC records
    ///
    /// Retrieves DLC records for a user. When includeAllNamespaces is true, returns DLC records across all namespaces, which is useful when checking DLC ownership before unlinking a third-party account.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `includeAllNamespaces`: When true, returns DLC records from all namespaces.
    /// - `status`: DLC status filter.
    /// - `type`: Platform type filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/dlc/records
    [[nodiscard]] auto list(
        DlcRecordsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::UserDLCRecord>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::UserDLCRecord>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/dlc/records");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.include_all_namespaces.has_value())
                builder = builder.with_query_param("includeAllNamespaces", req.include_all_namespaces.value() ? "true" : "false");
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::UserDLCRecord>>();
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

#endif // !ACCELBYTE_PLATFORM_DLC_RECORDS_RESOURCE_H_