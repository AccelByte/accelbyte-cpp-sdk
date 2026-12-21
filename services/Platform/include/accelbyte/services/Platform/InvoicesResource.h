// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_INVOICES_RESOURCE_H_
#define ACCELBYTE_PLATFORM_INVOICES_RESOURCE_H_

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

// InvoicesDownloadRequest — Downloads invoice details as a CSV file
// GET /platform/admin/namespaces/{namespace}/invoice/details.csv
struct InvoicesDownloadRequest {
    // Required fields
    std::string end_time;
    std::string feature;
    std::string item_id;
    std::string item_type;
    std::string start_time;

    explicit InvoicesDownloadRequest(std::string const& end_time, std::string const& feature, std::string const& item_id, std::string const& item_type, std::string const& start_time)
        : end_time(end_time), feature(feature), item_id(item_id), item_type(item_type), start_time(start_time) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InvoicesGenerateSummaryRequest — Generates an invoice summary
// GET /platform/admin/namespaces/{namespace}/invoice/summary
struct InvoicesGenerateSummaryRequest {
    // Required fields
    std::string end_time;
    std::string feature;
    std::string item_id;
    std::string item_type;
    std::string start_time;

    explicit InvoicesGenerateSummaryRequest(std::string const& end_time, std::string const& feature, std::string const& item_id, std::string const& item_type, std::string const& start_time)
        : end_time(end_time), feature(feature), item_id(item_id), item_type(item_type), start_time(start_time) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InvoicesResource handles admin-scoped invoices operations.
class InvoicesResource {
public:
    explicit InvoicesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InvoicesResource(InvoicesResource const&) = delete;
    InvoicesResource(InvoicesResource&&) = default;
    auto operator=(InvoicesResource const&) -> InvoicesResource& = delete;
    auto operator=(InvoicesResource&&) -> InvoicesResource& = default;
    ~InvoicesResource() = default;

    /// download — Downloads invoice details as a CSV file
    ///
    /// Download invoice details as a csv file. Other detail info: Returns: invoice details csv file
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endTime`: End time is exclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `feature`: Feature to filter invoice details by.
    /// - `itemId`: Item identifier to filter invoice details by.
    /// - `itemType`: Item type to filter invoice details by.
    /// - `startTime`: Start time is inclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    ///
    /// GET /platform/admin/namespaces/{namespace}/invoice/details.csv
    [[nodiscard]] auto download(
        InvoicesDownloadRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/invoice/details.csv");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endTime", req.end_time);
            builder = builder.with_query_param("feature", req.feature);
            builder = builder.with_query_param("itemId", req.item_id);
            builder = builder.with_query_param("itemType", req.item_type);
            builder = builder.with_query_param("startTime", req.start_time);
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

    /// generate_summary — Generates an invoice summary
    ///
    /// Generate invoice summary. Other detail info: Returns: query orders
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endTime`: End time is exclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `feature`: Feature to include in the summary.
    /// - `itemId`: Item identifier to filter the summary by.
    /// - `itemType`: Item type to filter the summary by.
    /// - `startTime`: Start time is inclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    ///
    /// GET /platform/admin/namespaces/{namespace}/invoice/summary
    [[nodiscard]] auto generate_summary(
        InvoicesGenerateSummaryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::InvoiceSummary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::InvoiceSummary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/invoice/summary");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("endTime", req.end_time);
            builder = builder.with_query_param("feature", req.feature);
            builder = builder.with_query_param("itemId", req.item_id);
            builder = builder.with_query_param("itemType", req.item_type);
            builder = builder.with_query_param("startTime", req.start_time);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::InvoiceSummary>();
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

#endif // !ACCELBYTE_PLATFORM_INVOICES_RESOURCE_H_