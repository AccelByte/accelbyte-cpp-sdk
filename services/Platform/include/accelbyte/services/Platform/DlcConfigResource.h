// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_DLC_CONFIG_RESOURCE_H_
#define ACCELBYTE_PLATFORM_DLC_CONFIG_RESOURCE_H_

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

// DlcConfigGetDurableRewardMapRequest — Retrieves a DLC durable reward mapping
// GET /platform/public/namespaces/{namespace}/dlc/rewards/durable/map
struct DlcConfigGetDurableRewardMapRequest {
    // Required fields
    std::string dlc_type;

    explicit DlcConfigGetDurableRewardMapRequest(std::string const& dlc_type)
        : dlc_type(dlc_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcConfigResource handles public-scoped dlc-config operations.
class DlcConfigResource {
public:
    explicit DlcConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DlcConfigResource(DlcConfigResource const&) = delete;
    DlcConfigResource(DlcConfigResource&&) = default;
    auto operator=(DlcConfigResource const&) -> DlcConfigResource& = delete;
    auto operator=(DlcConfigResource&&) -> DlcConfigResource& = default;
    ~DlcConfigResource() = default;

    /// get_durable_reward_map — Retrieves a DLC durable reward mapping
    ///
    /// Get dlc reward simple map, only return the sku of durable item reward.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `dlcType`: DLC platform type to filter the reward map by.
    ///
    /// GET /platform/public/namespaces/{namespace}/dlc/rewards/durable/map
    [[nodiscard]] auto get_durable_reward_map(
        DlcConfigGetDurableRewardMapRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DLCConfigRewardShortInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DLCConfigRewardShortInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/dlc/rewards/durable/map");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("dlcType", req.dlc_type);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::DLCConfigRewardShortInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// DlcConfigGetItemHistoryRequest — Retrieves the DLC item configuration history
// GET /platform/admin/namespaces/{namespace}/dlc/config/history
struct DlcConfigGetItemHistoryRequest {
    // Required fields
    std::string dlc_id;

    explicit DlcConfigGetItemHistoryRequest(std::string const& dlc_id)
        : dlc_id(dlc_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcConfigRestoreItemRequest — Restores a DLC item configuration from a historical snapshot
// POST /platform/admin/namespaces/{namespace}/dlc/config/history/{id}/restore
struct DlcConfigRestoreItemRequest {
    // Required fields
    std::string id;

    explicit DlcConfigRestoreItemRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcConfigListItemsRequest — Retrieves the DLC item configuration
// GET /platform/admin/namespaces/{namespace}/dlc/config/item
struct DlcConfigListItemsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcConfigUpdateItemRequest — Updates the DLC item configuration
// PUT /platform/admin/namespaces/{namespace}/dlc/config/item
struct DlcConfigUpdateItemRequest {
    // Required fields
    models::DLCItemConfigUpdate body;

    explicit DlcConfigUpdateItemRequest(models::DLCItemConfigUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcConfigDeleteItemRequest — Deletes a DLC item configuration
// DELETE /platform/admin/namespaces/{namespace}/dlc/config/item
struct DlcConfigDeleteItemRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcConfigListRequest — Retrieves the platform DLC configuration
// GET /platform/admin/namespaces/{namespace}/dlc/config/platformMap
struct DlcConfigListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcConfigUpdateRequest — Updates the platform DLC configuration
// PUT /platform/admin/namespaces/{namespace}/dlc/config/platformMap
struct DlcConfigUpdateRequest {
    // Required fields
    models::PlatformDLCConfigUpdate body;

    explicit DlcConfigUpdateRequest(models::PlatformDLCConfigUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcConfigDeleteRequest — Deletes a platform DLC configuration
// DELETE /platform/admin/namespaces/{namespace}/dlc/config/platformMap
struct DlcConfigDeleteRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// DlcConfigResource handles admin-scoped dlc-config operations.
class DlcConfigResource {
public:
    explicit DlcConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DlcConfigResource(DlcConfigResource const&) = delete;
    DlcConfigResource(DlcConfigResource&&) = default;
    auto operator=(DlcConfigResource const&) -> DlcConfigResource& = delete;
    auto operator=(DlcConfigResource&&) -> DlcConfigResource& = default;
    ~DlcConfigResource() = default;

    /// get_item_history — Retrieves the DLC item configuration history
    ///
    /// Get DLC item config history.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DLC:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `dlcId`: DLC item identifier to filter the configuration history.
    ///
    /// GET /platform/admin/namespaces/{namespace}/dlc/config/history
    [[nodiscard]] auto get_item_history(
        DlcConfigGetItemHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DLCItemConfigHistoryResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DLCItemConfigHistoryResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/dlc/config/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("dlcId", req.dlc_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::DLCItemConfigHistoryResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// restore_item — Restores a DLC item configuration from a historical snapshot
    ///
    /// Restore DLC item config history.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DLC:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Identifier of the historical configuration record to restore.
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/dlc/config/history/{id}/restore
    [[nodiscard]] auto restore_item(
        DlcConfigRestoreItemRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/dlc/config/history/{id}/restore");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

    /// list_items — Retrieves the DLC item configuration
    ///
    /// Get DLC item config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DLC:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/dlc/config/item
    [[nodiscard]] auto list_items(
        DlcConfigListItemsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DLCItemConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DLCItemConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/dlc/config/item");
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
                return nlohmann::json::parse(resp.body).get<models::DLCItemConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_item — Updates the DLC item configuration
    ///
    /// Update DLC item config. Other detail info: Returns: updated DLC item config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DLC:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/dlc/config/item
    [[nodiscard]] auto update_item(
        DlcConfigUpdateItemRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DLCItemConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DLCItemConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/dlc/config/item");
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
                return nlohmann::json::parse(resp.body).get<models::DLCItemConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_item — Deletes a DLC item configuration
    ///
    /// Delete a DLC item config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DLC:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/dlc/config/item
    [[nodiscard]] auto delete_item(
        DlcConfigDeleteItemRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/dlc/config/item");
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

    /// list — Retrieves the platform DLC configuration
    ///
    /// Get Platform DLC config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DLC:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/dlc/config/platformMap
    [[nodiscard]] auto list(
        DlcConfigListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformDLCConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformDLCConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/dlc/config/platformMap");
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
                return nlohmann::json::parse(resp.body).get<models::PlatformDLCConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates the platform DLC configuration
    ///
    /// Updates the platform DLC configuration. Key names cannot contain "." (for example, data.2) or start with "$" (for example, $data).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DLC:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/dlc/config/platformMap
    [[nodiscard]] auto update(
        DlcConfigUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformDLCConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformDLCConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/dlc/config/platformMap");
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
                return nlohmann::json::parse(resp.body).get<models::PlatformDLCConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a platform DLC configuration
    ///
    /// Delete a Platform DLC config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DLC:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/dlc/config/platformMap
    [[nodiscard]] auto delete_(
        DlcConfigDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/dlc/config/platformMap");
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

#endif // !ACCELBYTE_PLATFORM_DLC_CONFIG_RESOURCE_H_