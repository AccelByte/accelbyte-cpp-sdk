// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_CLAWBACK_RESOURCE_H_
#define ACCELBYTE_PLATFORM_CLAWBACK_RESOURCE_H_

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

// ClawbackGetHistoryRequest — Queries IAP clawback history
// GET /platform/admin/namespaces/{namespace}/iap/clawback/histories
struct ClawbackGetHistoryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_time;
    std::optional<std::string> event_type;
    std::optional<std::string> external_order_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> start_time;
    std::optional<std::string> status;
    std::optional<std::string> user_id;
};

// ClawbackMockPlaystationEventRequest — Simulates a PlayStation clawback event for testing
// POST /platform/admin/namespaces/{namespace}/iap/clawback/playstation/mock
struct ClawbackMockPlaystationEventRequest {
    // Required fields
    models::StreamEvent body;

    explicit ClawbackMockPlaystationEventRequest(models::StreamEvent const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClawbackMockXboxEventRequest — Simulates an Xbox clawback event for testing
// POST /platform/admin/namespaces/{namespace}/iap/clawback/xbl/mock
struct ClawbackMockXboxEventRequest {
    // Required fields
    models::XblClawbackEvent body;

    explicit ClawbackMockXboxEventRequest(models::XblClawbackEvent const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ClawbackResource handles admin-scoped clawback operations.
class ClawbackResource {
public:
    explicit ClawbackResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ClawbackResource(ClawbackResource const&) = delete;
    ClawbackResource(ClawbackResource&&) = default;
    auto operator=(ClawbackResource const&) -> ClawbackResource& = delete;
    auto operator=(ClawbackResource&&) -> ClawbackResource& = default;
    ~ClawbackResource() = default;

    /// get_history — Queries IAP clawback history
    ///
    /// Query clawback history. Other detail info: Returns: paginated clawback history
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CLAWBACK[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endTime`: End time is exclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `eventType`: IAP event type to filter clawback history by.
    /// - `externalOrderId`: Third party order id
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `startTime`: Start time is inclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `status`: Clawback status to filter results by.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/clawback/histories
    [[nodiscard]] auto get_history(
        ClawbackGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPClawbackPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPClawbackPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/clawback/histories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end_time.has_value())
                builder = builder.with_query_param("endTime", req.end_time.value());
            if (req.event_type.has_value())
                builder = builder.with_query_param("eventType", req.event_type.value());
            if (req.external_order_id.has_value())
                builder = builder.with_query_param("externalOrderId", req.external_order_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.start_time.has_value())
                builder = builder.with_query_param("startTime", req.start_time.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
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
                return nlohmann::json::parse(resp.body).get<models::IAPClawbackPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// mock_playstation_event — Simulates a PlayStation clawback event for testing
    ///
    /// Mock Sync PlayStation Clawback event..
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CLAWBACK[CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/iap/clawback/playstation/mock
    [[nodiscard]] auto mock_playstation_event(
        ClawbackMockPlaystationEventRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClawbackInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClawbackInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/clawback/playstation/mock");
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
                return nlohmann::json::parse(resp.body).get<models::ClawbackInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// mock_xbox_event — Simulates an Xbox clawback event for testing
    ///
    /// Mock Sync XBox Clawback event.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CLAWBACK[CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/iap/clawback/xbl/mock
    [[nodiscard]] auto mock_xbox_event(
        ClawbackMockXboxEventRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ClawbackInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ClawbackInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/clawback/xbl/mock");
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
                return nlohmann::json::parse(resp.body).get<models::ClawbackInfo>();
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

#endif // !ACCELBYTE_PLATFORM_CLAWBACK_RESOURCE_H_