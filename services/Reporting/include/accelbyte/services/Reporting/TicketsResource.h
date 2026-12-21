// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_REPORTING_TICKETS_RESOURCE_H_
#define ACCELBYTE_REPORTING_TICKETS_RESOURCE_H_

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

namespace admin {

// TicketsListRequest — Lists report tickets for a namespace
// GET /reporting/v1/admin/namespaces/{namespace}/tickets
struct TicketsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> category;
    std::optional<std::string> extension_category;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> reported_user_id;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
};

// TicketsGetStatisticsRequest — Retrieves ticket statistics
// GET /reporting/v1/admin/namespaces/{namespace}/tickets/statistic
struct TicketsGetStatisticsRequest {
    // Required fields
    std::string category;

    explicit TicketsGetStatisticsRequest(std::string const& category)
        : category(category) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> extension_category;
};

// TicketsGetRequest — Retrieves a single report ticket
// GET /reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}
struct TicketsGetRequest {
    // Required fields
    std::string ticket_id;

    explicit TicketsGetRequest(std::string const& ticket_id)
        : ticket_id(ticket_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TicketsDeleteRequest — Deletes a report ticket
// DELETE /reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}
struct TicketsDeleteRequest {
    // Required fields
    std::string ticket_id;

    explicit TicketsDeleteRequest(std::string const& ticket_id)
        : ticket_id(ticket_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TicketsListReportsRequest — Lists reports for a ticket
// GET /reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}/reports
struct TicketsListReportsRequest {
    // Required fields
    std::string ticket_id;

    explicit TicketsListReportsRequest(std::string const& ticket_id)
        : ticket_id(ticket_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// TicketsUpdateResolutionRequest — Updates a ticket's resolution status
// POST /reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}/resolutions
struct TicketsUpdateResolutionRequest {
    // Required fields
    std::string ticket_id;
    models::RestapiUpdateTicketResolutionsRequest body;

    explicit TicketsUpdateResolutionRequest(std::string const& ticket_id, models::RestapiUpdateTicketResolutionsRequest const& body)
        : ticket_id(ticket_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TicketsResource handles admin-scoped tickets operations.
class TicketsResource {
public:
    explicit TicketsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TicketsResource(TicketsResource const&) = delete;
    TicketsResource(TicketsResource&&) = default;
    auto operator=(TicketsResource const&) -> TicketsResource& = delete;
    auto operator=(TicketsResource&&) -> TicketsResource& = default;
    ~TicketsResource() = default;

    /// list — Lists report tickets for a namespace
    ///
    /// Lists report tickets for a namespace with offset/limit pagination. Supports sorting by createdAt, reportsCount, or status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `category`: Filter tickets by category
    /// - `extensionCategory`: Filter tickets by extension category
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `order`: Sort order for results. Valid values: asc or desc. Defaults to desc.
    /// - `reportedUserId`: Filter reports by reportedUserId
    /// - `sortBy`: Sort key for results. Valid values: createdAt, reportsCount, status. Defaults to createdAt.
    /// - `status`: Filter tickets by status. Valid values: OPEN, AUTO_MODERATED, CLOSED.
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/tickets
    [[nodiscard]] auto list(
        TicketsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiTicketListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiTicketListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/tickets");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.category.has_value())
                builder = builder.with_query_param("category", req.category.value());
            if (req.extension_category.has_value())
                builder = builder.with_query_param("extensionCategory", req.extension_category.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.reported_user_id.has_value())
                builder = builder.with_query_param("reportedUserId", req.reported_user_id.value());
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiTicketListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_statistics — Retrieves ticket statistics
    ///
    /// Retrieves ticket statistics for the namespace, filterable by category and extension category.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `extensionCategory`: Filter statistic by extension category
    /// - `category`: Filter statistic by category
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/tickets/statistic
    [[nodiscard]] auto get_statistics(
        TicketsGetStatisticsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiTicketStatisticResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiTicketStatisticResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/tickets/statistic");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("category", req.category);
            if (req.extension_category.has_value())
                builder = builder.with_query_param("extensionCategory", req.extension_category.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiTicketStatisticResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a single report ticket
    ///
    /// Retrieves the ticket details for the specified ticket ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ticketId`: Ticket ID.
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}
    [[nodiscard]] auto get(
        TicketsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiTicketResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiTicketResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ticketId", req.ticket_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiTicketResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a report ticket
    ///
    /// Deletes the ticket and all its associated reports.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ticketId`: Ticket ID.
    ///
    /// DELETE /reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}
    [[nodiscard]] auto delete_(
        TicketsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ticketId", req.ticket_id);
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

    /// list_reports — Lists reports for a ticket
    ///
    /// Lists reports for the specified ticket, ordered by createdAt descending. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ticketId`: Ticket ID.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}/reports
    [[nodiscard]] auto list_reports(
        TicketsListReportsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiReportListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiReportListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}/reports");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ticketId", req.ticket_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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

    /// update_resolution — Updates a ticket's resolution status
    ///
    /// Updates the resolution status of the specified ticket to OPEN or CLOSED. You must include notes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ticketId`: Ticket ID.
    ///
    /// POST /reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}/resolutions
    [[nodiscard]] auto update_resolution(
        TicketsUpdateResolutionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiTicketResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiTicketResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/tickets/{ticketId}/resolutions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ticketId", req.ticket_id);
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
                return nlohmann::json::parse(resp.body).get<models::RestapiTicketResponse>();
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

#endif // !ACCELBYTE_REPORTING_TICKETS_RESOURCE_H_