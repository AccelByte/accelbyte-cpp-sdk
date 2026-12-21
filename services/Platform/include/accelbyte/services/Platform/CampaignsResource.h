// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_CAMPAIGNS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_CAMPAIGNS_RESOURCE_H_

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

// CampaignsListRequest — Queries campaigns
// GET /platform/admin/namespaces/{namespace}/campaigns
struct CampaignsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<std::string> name;
    std::optional<int32_t> offset;
    std::optional<std::string> tag;
};

// CampaignsCreateRequest — Creates a campaign
// POST /platform/admin/namespaces/{namespace}/campaigns
struct CampaignsCreateRequest {
    // Required fields
    models::CampaignCreate body;

    explicit CampaignsCreateRequest(models::CampaignCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CampaignsGetRequest — Retrieves a campaign by ID
// GET /platform/admin/namespaces/{namespace}/campaigns/{campaignId}
struct CampaignsGetRequest {
    // Required fields
    std::string campaign_id;

    explicit CampaignsGetRequest(std::string const& campaign_id)
        : campaign_id(campaign_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CampaignsUpdateRequest — Updates a campaign
// PUT /platform/admin/namespaces/{namespace}/campaigns/{campaignId}
struct CampaignsUpdateRequest {
    // Required fields
    std::string campaign_id;
    models::CampaignUpdate body;

    explicit CampaignsUpdateRequest(std::string const& campaign_id, models::CampaignUpdate const& body)
        : campaign_id(campaign_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CampaignsRenameBatchRequest — Updates the batch name for a campaign
// PUT /platform/admin/namespaces/{namespace}/campaigns/{campaignId}/batchName
struct CampaignsRenameBatchRequest {
    // Required fields
    std::string campaign_id;
    models::CampaignBatchNameChange body;

    explicit CampaignsRenameBatchRequest(std::string const& campaign_id, models::CampaignBatchNameChange const& body)
        : campaign_id(campaign_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CampaignsListBatchNamesRequest — Queries campaign batch names
// GET /platform/admin/namespaces/{namespace}/campaigns/{campaignId}/batchNames
struct CampaignsListBatchNamesRequest {
    // Required fields
    std::string campaign_id;

    explicit CampaignsListBatchNamesRequest(std::string const& campaign_id)
        : campaign_id(campaign_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> batch_name;
    std::optional<int32_t> limit;
};

// CampaignsGetStatisticsRequest — Retrieves dynamic campaign statistics
// GET /platform/admin/namespaces/{namespace}/campaigns/{campaignId}/dynamic
struct CampaignsGetStatisticsRequest {
    // Required fields
    std::string campaign_id;

    explicit CampaignsGetStatisticsRequest(std::string const& campaign_id)
        : campaign_id(campaign_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CampaignsResource handles admin-scoped campaigns operations.
class CampaignsResource {
public:
    explicit CampaignsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CampaignsResource(CampaignsResource const&) = delete;
    CampaignsResource(CampaignsResource&&) = default;
    auto operator=(CampaignsResource const&) -> CampaignsResource& = delete;
    auto operator=(CampaignsResource&&) -> CampaignsResource& = default;
    ~CampaignsResource() = default;

    /// list — Queries campaigns
    ///
    /// Queries campaigns with optional name (fuzzy match) and tag filters. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Campaign name filter. Supports fuzzy match.
    /// - `offset`: Number of results to skip for pagination
    /// - `tag`: Campaign tag filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/campaigns
    [[nodiscard]] auto list(
        CampaignsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CampaignPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CampaignPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/campaigns");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.tag.has_value())
                builder = builder.with_query_param("tag", req.tag.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::CampaignPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a campaign
    ///
    /// Create campaign. Other detail info: Returns: created campaign
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/campaigns
    [[nodiscard]] auto create(
        CampaignsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CampaignInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CampaignInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/campaigns");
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
                return nlohmann::json::parse(resp.body).get<models::CampaignInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a campaign by ID
    ///
    /// Get campaign info. Other detail info: Returns: campaign info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [READ]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/campaigns/{campaignId}
    [[nodiscard]] auto get(
        CampaignsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CampaignInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CampaignInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/campaigns/{campaignId}");
            builder = builder.with_path_param("campaignId", req.campaign_id);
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
                return nlohmann::json::parse(resp.body).get<models::CampaignInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a campaign
    ///
    /// Update campaign. Other detail info: Returns: updated campaign
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/campaigns/{campaignId}
    [[nodiscard]] auto update(
        CampaignsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CampaignInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CampaignInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/campaigns/{campaignId}");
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
                return nlohmann::json::parse(resp.body).get<models::CampaignInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// rename_batch — Updates the batch name for a campaign
    ///
    /// Change campaign batch name. Other detail info:
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/campaigns/{campaignId}/batchName
    [[nodiscard]] auto rename_batch(
        CampaignsRenameBatchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/campaigns/{campaignId}/batchName");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list_batch_names — Queries campaign batch names
    ///
    /// Query campaign batch name by fuzzy match. Other detail info: Returns: list of campaign batch names
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [READ]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    /// - `batchName`: Batch name filter. Supports fuzzy match.
    /// - `limit`: Number of results to return
    ///
    /// GET /platform/admin/namespaces/{namespace}/campaigns/{campaignId}/batchNames
    [[nodiscard]] auto list_batch_names(
        CampaignsListBatchNamesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::CampaignBatchNameInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::CampaignBatchNameInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/campaigns/{campaignId}/batchNames");
            builder = builder.with_path_param("campaignId", req.campaign_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.batch_name.has_value())
                builder = builder.with_query_param("batchName", req.batch_name.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::CampaignBatchNameInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_statistics — Retrieves dynamic campaign statistics
    ///
    /// Get campaign dynamic. Other detail info: Returns: campaign dynamic
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CAMPAIGN [READ]
    ///
    /// Request fields:
    ///
    /// - `campaignId`: Campaign ID.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/campaigns/{campaignId}/dynamic
    [[nodiscard]] auto get_statistics(
        CampaignsGetStatisticsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CampaignDynamicInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CampaignDynamicInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/campaigns/{campaignId}/dynamic");
            builder = builder.with_path_param("campaignId", req.campaign_id);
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
                return nlohmann::json::parse(resp.body).get<models::CampaignDynamicInfo>();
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

#endif // !ACCELBYTE_PLATFORM_CAMPAIGNS_RESOURCE_H_