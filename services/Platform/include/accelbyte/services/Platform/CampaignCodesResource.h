// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_CAMPAIGN_CODES_RESOURCE_H_
#define ACCELBYTE_PLATFORM_CAMPAIGN_CODES_RESOURCE_H_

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

namespace admin {

// CampaignCodesListRequest — Queries campaign codes
// GET /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}
struct CampaignCodesListRequest {
    // Required fields
    std::string campaign_id;

    explicit CampaignCodesListRequest(std::string const& campaign_id)
        : campaign_id(campaign_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> batch_name;
    std::optional<std::vector<int32_t>> batch_no;
    std::optional<std::string> code;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<bool> with_batch_name;
};

// CampaignCodesCreateRequest — Creates campaign codes
// POST /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}
struct CampaignCodesCreateRequest {
    // Required fields
    std::string campaign_id;
    models::CodeCreate body;

    explicit CampaignCodesCreateRequest(std::string const& campaign_id, models::CodeCreate const& body)
        : campaign_id(campaign_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CampaignCodesExportRequest — Downloads campaign codes as a CSV file
// GET /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/codes.csv
struct CampaignCodesExportRequest {
    // Required fields
    std::string campaign_id;

    explicit CampaignCodesExportRequest(std::string const& campaign_id)
        : campaign_id(campaign_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> batch_name;
    std::optional<std::vector<int32_t>> batch_no;
    std::optional<bool> with_batch_name;
};

// CampaignCodesBulkDisableRequest — Disables campaign codes in bulk
// PUT /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/disable/bulk
struct CampaignCodesBulkDisableRequest {
    // Required fields
    std::string campaign_id;

    explicit CampaignCodesBulkDisableRequest(std::string const& campaign_id)
        : campaign_id(campaign_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> batch_name;
    std::optional<std::vector<int32_t>> batch_no;
};

// CampaignCodesBulkEnableRequest — Enables campaign codes in bulk
// PUT /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/enable/bulk
struct CampaignCodesBulkEnableRequest {
    // Required fields
    std::string campaign_id;

    explicit CampaignCodesBulkEnableRequest(std::string const& campaign_id)
        : campaign_id(campaign_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> batch_name;
    std::optional<std::vector<int32_t>> batch_no;
};

// CampaignCodesListRedemptionsRequest — Queries campaign code redemption history
// GET /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/history
struct CampaignCodesListRedemptionsRequest {
    // Required fields
    std::string campaign_id;

    explicit CampaignCodesListRedemptionsRequest(std::string const& campaign_id)
        : campaign_id(campaign_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> user_id;
};

// CampaignCodesGetRequest — Retrieves campaign code information
// GET /platform/admin/namespaces/{namespace}/codes/{code}
struct CampaignCodesGetRequest {
    // Required fields
    std::string code;

    explicit CampaignCodesGetRequest(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> redeemable;
    std::optional<bool> with_batch_name;
};

// CampaignCodesDisableRequest — Disables a campaign code
// PUT /platform/admin/namespaces/{namespace}/codes/{code}/disable
struct CampaignCodesDisableRequest {
    // Required fields
    std::string code;

    explicit CampaignCodesDisableRequest(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CampaignCodesEnableRequest — Enables a campaign code
// PUT /platform/admin/namespaces/{namespace}/codes/{code}/enable
struct CampaignCodesEnableRequest {
    // Required fields
    std::string code;

    explicit CampaignCodesEnableRequest(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CampaignCodesRedeemRequest — Redeems a campaign code for a user
// POST /platform/admin/namespaces/{namespace}/users/{userId}/redemption
struct CampaignCodesRedeemRequest {
    // Required fields
    std::string user_id;
    models::RedeemRequest body;

    explicit CampaignCodesRedeemRequest(std::string const& user_id, models::RedeemRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CampaignCodesResource handles admin-scoped campaign-codes operations.
class CampaignCodesResource {
public:
    explicit CampaignCodesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CampaignCodesResource(CampaignCodesResource const&) = delete;
    CampaignCodesResource(CampaignCodesResource&&) = default;
    auto operator=(CampaignCodesResource const&) -> CampaignCodesResource& = delete;
    auto operator=(CampaignCodesResource&&) -> CampaignCodesResource& = default;
    ~CampaignCodesResource() = default;

    /// list — Queries campaign codes
    ///
    /// Queries campaign codes with optional filters. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [READ]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    /// - `activeOnly`: When true, returns only active (non-redeemed, non-disabled) codes.
    /// - `batchName`: Filter by batch name.
    /// - `batchNo`: Batch numbers to filter by.
    /// - `code`: Filter by code value.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `withBatchName`: When true, includes the batch name in each code result.
    ///
    /// GET /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}
    [[nodiscard]] auto list(
        CampaignCodesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CodeInfoPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CodeInfoPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}");
            builder = builder.with_path_param("campaignId", req.campaign_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.batch_name.has_value())
                builder = builder.with_query_param("batchName", req.batch_name.value());
            if (req.batch_no.has_value()) {
                std::string joined;
                for (auto const& v : req.batch_no.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += std::to_string(v);
                }
                builder = builder.with_query_param("batchNo", joined);
            }
            if (req.code.has_value())
                builder = builder.with_query_param("code", req.code.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.with_batch_name.has_value())
                builder = builder.with_query_param("withBatchName", req.with_batch_name.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::CodeInfoPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates campaign codes
    ///
    /// Creates campaign codes in a new batch. The batch number increments automatically based on the last creation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [CREATE]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}
    [[nodiscard]] auto create(
        CampaignCodesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CodeCreateResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CodeCreateResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}");
            builder = builder.with_path_param("campaignId", req.campaign_id);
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
                return nlohmann::json::parse(resp.body).get<models::CodeCreateResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// export — Downloads campaign codes as a CSV file
    ///
    /// Downloads all or a filtered batch of campaign codes as a CSV file.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [READ]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    /// - `batchName`: Filter by batch name.
    /// - `batchNo`: Filter by batch number.
    /// - `withBatchName`: When true, includes batch names in the CSV output.
    ///
    /// GET /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/codes.csv
    [[nodiscard]] auto export_(
        CampaignCodesExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/codes.csv");
            builder = builder.with_path_param("campaignId", req.campaign_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.batch_name.has_value())
                builder = builder.with_query_param("batchName", req.batch_name.value());
            if (req.batch_no.has_value()) {
                std::string joined;
                for (auto const& v : req.batch_no.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += std::to_string(v);
                }
                builder = builder.with_query_param("batchNo", joined);
            }
            if (req.with_batch_name.has_value())
                builder = builder.with_query_param("withBatchName", req.with_batch_name.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<uint8_t>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_disable — Disables campaign codes in bulk
    ///
    /// Disables all campaign codes matching the filter except those already redeemed.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    /// - `batchName`: Filter by batch name. Matches all batches when not specified.
    /// - `batchNo`: If not present will match all except 0
    ///
    /// PUT /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/disable/bulk
    [[nodiscard]] auto bulk_disable(
        CampaignCodesBulkDisableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkOperationResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkOperationResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/disable/bulk");
            builder = builder.with_path_param("campaignId", req.campaign_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.batch_name.has_value())
                builder = builder.with_query_param("batchName", req.batch_name.value());
            if (req.batch_no.has_value()) {
                std::string joined;
                for (auto const& v : req.batch_no.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += std::to_string(v);
                }
                builder = builder.with_query_param("batchNo", joined);
            }
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::BulkOperationResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_enable — Enables campaign codes in bulk
    ///
    /// Bulk enable campaign codes. Other detail info: Returns: the number of code actually enabled
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    /// - `batchName`: Filter by batch name. Matches all batches when not specified.
    /// - `batchNo`: If not present will match all except 0
    ///
    /// PUT /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/enable/bulk
    [[nodiscard]] auto bulk_enable(
        CampaignCodesBulkEnableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkOperationResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkOperationResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/enable/bulk");
            builder = builder.with_path_param("campaignId", req.campaign_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.batch_name.has_value())
                builder = builder.with_query_param("batchName", req.batch_name.value());
            if (req.batch_no.has_value()) {
                std::string joined;
                for (auto const& v : req.batch_no.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += std::to_string(v);
                }
                builder = builder.with_query_param("batchNo", joined);
            }
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::BulkOperationResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_redemptions — Queries campaign code redemption history
    ///
    /// Queries the redemption history for campaign codes with optional filters. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [READ]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    /// - `code`: Filter by code value.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/history
    [[nodiscard]] auto list_redemptions(
        CampaignCodesListRedemptionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RedeemHistoryPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RedeemHistoryPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/codes/campaigns/{campaignId}/history");
            builder = builder.with_path_param("campaignId", req.campaign_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.code.has_value())
                builder = builder.with_query_param("code", req.code.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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
                return nlohmann::json::parse(resp.body).get<models::RedeemHistoryPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves campaign code information
    ///
    /// Get campaign code, it will check code whether available to redeem if redeemable true. Other detail info: Returns: code info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [READ]
    ///
    /// Request fields:
    ///
    /// - `code`: Campaign code value.
    /// - `namespace`: Game namespace
    /// - `redeemable`: When true, checks whether the code is available to redeem.
    /// - `withBatchName`: When true, includes the batch name in the response.
    ///
    /// GET /platform/admin/namespaces/{namespace}/codes/{code}
    [[nodiscard]] auto get(
        CampaignCodesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CodeInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CodeInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/codes/{code}");
            builder = builder.with_path_param("code", req.code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.redeemable.has_value())
                builder = builder.with_query_param("redeemable", req.redeemable.value() ? "true" : "false");
            if (req.with_batch_name.has_value())
                builder = builder.with_query_param("withBatchName", req.with_batch_name.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::CodeInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// disable — Disables a campaign code
    ///
    /// Disables an active code. The service rejects the request if a user already redeemed it.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `code`: Campaign code value.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/codes/{code}/disable
    [[nodiscard]] auto disable(
        CampaignCodesDisableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CodeInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CodeInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/codes/{code}/disable");
            builder = builder.with_path_param("code", req.code);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::CodeInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// enable — Enables a campaign code
    ///
    /// Enable code. Other detail info: Returns: enabled code
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `code`: Campaign code value.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/codes/{code}/enable
    [[nodiscard]] auto enable(
        CampaignCodesEnableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CodeInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CodeInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/codes/{code}/enable");
            builder = builder.with_path_param("code", req.code);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::CodeInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// redeem — Redeems a campaign code for a user
    ///
    /// [SERVICE COMMUNICATION ONLY] Redeems a campaign code for a user. A code with ACTIVE status is not redeemable if the campaign itself is inactive.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:REDEMPTION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/redemption
    [[nodiscard]] auto redeem(
        CampaignCodesRedeemRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RedeemResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RedeemResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/redemption");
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
                return nlohmann::json::parse(resp.body).get<models::RedeemResult>();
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

#endif // !ACCELBYTE_PLATFORM_CAMPAIGN_CODES_RESOURCE_H_