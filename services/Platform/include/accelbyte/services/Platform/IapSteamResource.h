// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_STEAM_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_STEAM_RESOURCE_H_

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

// IapSteamSyncInventoryRequest — Syncs Steam inventory items for a user
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/steam/sync
struct IapSteamSyncInventoryRequest {
    // Required fields
    std::string user_id;
    models::SteamSyncRequest body;

    explicit IapSteamSyncInventoryRequest(std::string const& user_id, models::SteamSyncRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamSyncAbnormalTransactionsRequest — Syncs abnormal Steam transactions when sync mode is TRANSACTION
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/steam/syncAbnormalTransaction
struct IapSteamSyncAbnormalTransactionsRequest {
    // Required fields
    std::string user_id;

    explicit IapSteamSyncAbnormalTransactionsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamSyncTransactionRequest — Syncs a Steam in-app purchase by transaction ID
// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/steam/syncByTransaction
struct IapSteamSyncTransactionRequest {
    // Required fields
    std::string user_id;
    models::SteamSyncByTransactionRequest body;

    explicit IapSteamSyncTransactionRequest(std::string const& user_id, models::SteamSyncByTransactionRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamResource handles public-scoped iap-steam operations.
class IapSteamResource {
public:
    explicit IapSteamResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapSteamResource(IapSteamResource const&) = delete;
    IapSteamResource(IapSteamResource&&) = default;
    auto operator=(IapSteamResource const&) -> IapSteamResource& = delete;
    auto operator=(IapSteamResource&&) -> IapSteamResource& = default;
    ~IapSteamResource() = default;

    /// sync_inventory — Syncs Steam inventory items for a user
    ///
    /// Syncs Steam inventory items and fulfills any unmapped entitlements.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/steam/sync
    [[nodiscard]] auto sync_inventory(
        IapSteamSyncInventoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/steam/sync");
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

    /// sync_abnormal_transactions — Syncs abnormal Steam transactions when sync mode is TRANSACTION
    ///
    /// Syncs Steam orders that have abnormal transaction states. This operation only functions when the Steam IAP configuration uses TRANSACTION sync mode.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/steam/syncAbnormalTransaction
    [[nodiscard]] auto sync_abnormal_transactions(
        IapSteamSyncAbnormalTransactionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPOrderShortInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPOrderShortInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/steam/syncAbnormalTransaction");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::IAPOrderShortInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_transaction — Syncs a Steam in-app purchase by transaction ID
    ///
    /// Syncs a Steam in-app purchase by transaction ID and fulfills the corresponding item.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/iap/steam/syncByTransaction
    [[nodiscard]] auto sync_transaction(
        IapSteamSyncTransactionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPOrderShortInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPOrderShortInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/steam/syncByTransaction");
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
                return nlohmann::json::parse(resp.body).get<models::IAPOrderShortInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// IapSteamGetConfigRequest — Retrieves the Steam IAP configuration
// GET /platform/admin/namespaces/{namespace}/iap/config/steam
struct IapSteamGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamUpdateConfigRequest — Updates the Steam IAP configuration
// PUT /platform/admin/namespaces/{namespace}/iap/config/steam
struct IapSteamUpdateConfigRequest {
    // Required fields
    models::SteamIAPConfigRequest body;

    explicit IapSteamUpdateConfigRequest(models::SteamIAPConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamDeleteConfigRequest — Deletes the Steam IAP configuration
// DELETE /platform/admin/namespaces/{namespace}/iap/config/steam
struct IapSteamDeleteConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamListAbnormalTransactionsRequest — Queries Steam IAP transactions flagged as abnormal
// GET /platform/admin/namespaces/{namespace}/iap/steam/abnormal_transactions
struct IapSteamListAbnormalTransactionsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> order_id;
    std::optional<std::string> steam_id;
};

// IapSteamGetJobRequest — Retrieves Steam report job information
// GET /platform/admin/namespaces/{namespace}/iap/steam/job
struct IapSteamGetJobRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamResetJobRequest — Resets the Steam report job to a specified time
// PUT /platform/admin/namespaces/{namespace}/iap/steam/job/reset
struct IapSteamResetJobRequest {
    // Required fields
    models::ResetJobRequest body;

    explicit IapSteamResetJobRequest(models::ResetJobRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamGetHistoryRequest — Retrieves Steam IAP report processing histories
// GET /platform/admin/namespaces/{namespace}/iap/steam/report/histories
struct IapSteamGetHistoryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> order_id;
    std::optional<std::string> process_status;
    std::optional<std::string> steam_id;
};

// IapSteamSyncAbnormalTransactionsRequest — Syncs abnormal Steam transactions by transaction ID
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/steam/syncAbnormalTransaction
struct IapSteamSyncAbnormalTransactionsRequest {
    // Required fields
    std::string user_id;

    explicit IapSteamSyncAbnormalTransactionsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamSyncTransactionRequest — Manually syncs a Steam transaction by ID
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/steam/syncByTransaction
struct IapSteamSyncTransactionRequest {
    // Required fields
    std::string user_id;
    models::SteamSyncByTransactionRequest body;

    explicit IapSteamSyncTransactionRequest(std::string const& user_id, models::SteamSyncByTransactionRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSteamResource handles admin-scoped iap-steam operations.
class IapSteamResource {
public:
    explicit IapSteamResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapSteamResource(IapSteamResource const&) = delete;
    IapSteamResource(IapSteamResource&&) = default;
    auto operator=(IapSteamResource const&) -> IapSteamResource& = delete;
    auto operator=(IapSteamResource&&) -> IapSteamResource& = default;
    ~IapSteamResource() = default;

    /// get_config — Retrieves the Steam IAP configuration
    ///
    /// Get steam iap config. Other detail info: Returns: steam iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/steam
    [[nodiscard]] auto get_config(
        IapSteamGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SteamIAPConfig, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SteamIAPConfig, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/steam");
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
                return nlohmann::json::parse(resp.body).get<models::SteamIAPConfig>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the Steam IAP configuration
    ///
    /// Update steam iap config. Other detail info: Returns: updated steam iap config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/steam
    [[nodiscard]] auto update_config(
        IapSteamUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SteamIAPConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SteamIAPConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/steam");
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
                return nlohmann::json::parse(resp.body).get<models::SteamIAPConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_config — Deletes the Steam IAP configuration
    ///
    /// Delete steam iap config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/steam
    [[nodiscard]] auto delete_config(
        IapSteamDeleteConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/steam");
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

    /// list_abnormal_transactions — Queries Steam IAP transactions flagged as abnormal
    ///
    /// Lists Steam IAP transactions that Steam flagged as abnormal. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `orderId`: Steam order identifier to filter results by.
    /// - `steamId`: Steam user identifier to filter results by.
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/steam/abnormal_transactions
    [[nodiscard]] auto list_abnormal_transactions(
        IapSteamListAbnormalTransactionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SteamAbnormalTransactionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SteamAbnormalTransactionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/steam/abnormal_transactions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order_id.has_value())
                builder = builder.with_query_param("orderId", req.order_id.value());
            if (req.steam_id.has_value())
                builder = builder.with_query_param("steamId", req.steam_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SteamAbnormalTransactionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_job — Retrieves Steam report job information
    ///
    /// Query steam report info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/steam/job
    [[nodiscard]] auto get_job(
        IapSteamGetJobRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::SteamReportJobInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::SteamReportJobInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/steam/job");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::SteamReportJobInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset_job — Resets the Steam report job to a specified time
    ///
    /// Resets the Steam IAP report processing job to start from a specified timestamp.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/steam/job/reset
    [[nodiscard]] auto reset_job(
        IapSteamResetJobRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SteamReportJobInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SteamReportJobInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/steam/job/reset");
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
                return nlohmann::json::parse(resp.body).get<models::SteamReportJobInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history — Retrieves Steam IAP report processing histories
    ///
    /// Lists Steam IAP report processing histories, sorted by creation time. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `orderId`: Steam order identifier to filter results by.
    /// - `processStatus`: Processing status to filter results by.
    /// - `steamId`: Steam user identifier to filter results by.
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/steam/report/histories
    [[nodiscard]] auto get_history(
        IapSteamGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SteamReportInfoPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SteamReportInfoPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/steam/report/histories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order_id.has_value())
                builder = builder.with_query_param("orderId", req.order_id.value());
            if (req.process_status.has_value())
                builder = builder.with_query_param("processStatus", req.process_status.value());
            if (req.steam_id.has_value())
                builder = builder.with_query_param("steamId", req.steam_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SteamReportInfoPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_abnormal_transactions — Syncs abnormal Steam transactions by transaction ID
    ///
    /// Syncs abnormal Steam orders by transaction ID. Only works when Steam sync mode is TRANSACTION.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/steam/syncAbnormalTransaction
    [[nodiscard]] auto sync_abnormal_transactions(
        IapSteamSyncAbnormalTransactionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPOrderShortInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPOrderShortInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/steam/syncAbnormalTransaction");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::IAPOrderShortInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_transaction — Manually syncs a Steam transaction by ID
    ///
    /// Manually syncs a Steam order by transaction ID. Only works when Steam sync mode is TRANSACTION.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/steam/syncByTransaction
    [[nodiscard]] auto sync_transaction(
        IapSteamSyncTransactionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPOrderShortInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPOrderShortInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/steam/syncByTransaction");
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
                return nlohmann::json::parse(resp.body).get<models::IAPOrderShortInfo>();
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

#endif // !ACCELBYTE_PLATFORM_IAP_STEAM_RESOURCE_H_