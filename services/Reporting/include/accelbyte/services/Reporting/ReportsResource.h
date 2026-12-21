// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_REPORTING_REPORTS_RESOURCE_H_
#define ACCELBYTE_REPORTING_REPORTS_RESOURCE_H_

#include "models/ReportingModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::reporting {

// ReportsCreateRequest — Submits a report
// POST /reporting/v1/public/namespaces/{namespace}/reports
struct ReportsCreateRequest {
    // Required fields
    models::RestapiSubmitReportRequest body;

    explicit ReportsCreateRequest(models::RestapiSubmitReportRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReportsResource handles public-scoped reports operations.
class ReportsResource {
public:
    explicit ReportsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ReportsResource(ReportsResource const&) = delete;
    ReportsResource(ReportsResource&&) = default;
    auto operator=(ReportsResource const&) -> ReportsResource& = delete;
    auto operator=(ReportsResource&&) -> ReportsResource& = default;
    ~ReportsResource() = default;

    /// create — Submits a report
    ///
    /// Submit a report and will return ticket for reported object.
    /// The system creates a new ticket if no OPEN ticket exists for the reported object (based by `objectId` and `objectType`) in a namespace.
    ///
    /// User can only submit report once for each different user / object reported in the same OPEN ticket.
    /// Reporting the same user / object in the same OPEN ticket will return HTTP code 409 (conflict).
    ///
    /// Fill the 'reason' field with a 'reason title'
    /// Supported category: - UGC - USER - CHAT - EXTENSION
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /reporting/v1/public/namespaces/{namespace}/reports
    [[nodiscard]] auto create(
        ReportsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiSubmitReportResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiSubmitReportResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/reporting/v1/public/namespaces/{namespace}/reports");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiSubmitReportResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ReportsListRequest — Lists submitted reports for a namespace
// GET /reporting/v1/admin/namespaces/{namespace}/reports
struct ReportsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> category;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> reported_user_id;
    std::optional<std::string> sort_by;
};

// ReportsCreateRequest — Submits a report as an admin
// POST /reporting/v1/admin/namespaces/{namespace}/reports
struct ReportsCreateRequest {
    // Required fields
    models::RestapiSubmitReportRequest body;

    explicit ReportsCreateRequest(models::RestapiSubmitReportRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReportsResource handles admin-scoped reports operations.
class ReportsResource {
public:
    explicit ReportsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ReportsResource(ReportsResource const&) = delete;
    ReportsResource(ReportsResource&&) = default;
    auto operator=(ReportsResource const&) -> ReportsResource& = delete;
    auto operator=(ReportsResource&&) -> ReportsResource& = default;
    ~ReportsResource() = default;

    /// list — Lists submitted reports for a namespace
    ///
    /// Lists submitted reports for a namespace with offset/limit pagination. Supports sorting by createdAt or updatedAt.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `category`: Filter reports by category
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `reportedUserId`: Filter reports by reportedUserId
    /// - `sortBy`: Sort field and direction. Valid values: createdAt:asc, createdAt:desc, updatedAt:asc, updatedAt:desc. Defaults to createdAt:desc.
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/reports
    [[nodiscard]] auto list(
        ReportsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiReportListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiReportListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reports");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.category.has_value())
                builder = builder.with_query_param("category", req.category.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.reported_user_id.has_value())
                builder = builder.with_query_param("reportedUserId", req.reported_user_id.value());
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiReportListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Submits a report as an admin
    ///
    /// Submits a report for the specified user or content object and returns the associated ticket. Creates a new ticket if no open ticket exists for the reported object (matched by object ID and type) in the namespace. An admin can submit only one report per distinct user or object per open ticket; reporting the same target on the same open ticket returns a 409 conflict. Set the reason field to a reason title. Supported categories: UGC, USER, CHAT, EXTENSION.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /reporting/v1/admin/namespaces/{namespace}/reports
    [[nodiscard]] auto create(
        ReportsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiSubmitReportResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiSubmitReportResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reports");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiSubmitReportResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::reporting

#endif // !ACCELBYTE_REPORTING_REPORTS_RESOURCE_H_