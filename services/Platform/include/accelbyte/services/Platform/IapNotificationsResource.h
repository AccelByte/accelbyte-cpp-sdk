// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_NOTIFICATIONS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_NOTIFICATIONS_RESOURCE_H_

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

// IapNotificationsListRequest — Queries third-party IAP notifications
// GET /platform/admin/namespaces/{namespace}/iap/notifications
struct IapNotificationsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_date;
    std::optional<std::string> external_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> source;
    std::optional<std::string> start_date;
    std::optional<std::string> status;
    std::optional<std::string> type;
};

// IapNotificationsResource handles admin-scoped iap-notifications operations.
class IapNotificationsResource {
public:
    explicit IapNotificationsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapNotificationsResource(IapNotificationsResource const&) = delete;
    IapNotificationsResource(IapNotificationsResource&&) = default;
    auto operator=(IapNotificationsResource const&) -> IapNotificationsResource& = delete;
    auto operator=(IapNotificationsResource&&) -> IapNotificationsResource& = default;
    ~IapNotificationsResource() = default;

    /// list — Queries third-party IAP notifications
    ///
    /// Lists third-party IAP platform notifications for the namespace. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endDate`: Allowed format: \d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z
    /// - `externalId`: External transaction identifier to filter notifications by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `source`: Platform source to filter notifications by.
    /// - `startDate`: Allowed format: \d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z
    /// - `status`: Notification status to filter results by.
    /// - `type`: Notification type to filter results by.
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/notifications
    [[nodiscard]] auto list(
        IapNotificationsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NotificationPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NotificationPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/notifications");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.external_id.has_value())
                builder = builder.with_query_param("externalId", req.external_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.source.has_value())
                builder = builder.with_query_param("source", req.source.value());
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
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
                return nlohmann::json::parse(resp.body).get<models::NotificationPagingSlicedResult>();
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

#endif // !ACCELBYTE_PLATFORM_IAP_NOTIFICATIONS_RESOURCE_H_