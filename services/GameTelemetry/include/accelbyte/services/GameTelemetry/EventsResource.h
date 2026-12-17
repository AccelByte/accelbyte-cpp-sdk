// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GAME_TELEMETRY_EVENTS_RESOURCE_H_
#define ACCELBYTE_GAME_TELEMETRY_EVENTS_RESOURCE_H_

#include "models/GameTelemetryModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::game_telemetry {

// EventsSaveRequest — Saves telemetry events to the streaming pipeline
// POST /game-telemetry/v1/protected/events
struct EventsSaveRequest {
    // Required fields
    std::vector<models::TelemetryBody> body;

    explicit EventsSaveRequest(std::vector<models::TelemetryBody> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EventsResource handles public-scoped events operations.
class EventsResource {
public:
    explicit EventsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    EventsResource(EventsResource const&) = delete;
    EventsResource(EventsResource&&) = default;
    auto operator=(EventsResource const&) -> EventsResource& = delete;
    auto operator=(EventsResource&&) -> EventsResource& = default;
    ~EventsResource() = default;

    /// save — Saves telemetry events to the streaming pipeline
    ///
    /// Sends one or more telemetry events to the streaming pipeline. Each request may include a single event or a batch.
    ///
    /// Format of each event:
    ///
    /// - **EventNamespace (required)**: Namespace of the relevant game in domain name format. Allowed characters: Aa-Zz0-9_.-
    ///
    /// - **EventName (required)**: Name of the event. Allowed characters: Aa-Zz0-9_.-
    ///
    /// - **Payload (required)**: Arbitrary JSON object attached to the event. Maximum size: 1 MB.
    ///
    /// - **ClientTimestamp (optional)**: Timestamp recorded by the client SDK.
    ///
    /// - **DeviceType (optional)**: Device type of the submitting user..
    ///
    /// POST /game-telemetry/v1/protected/events
    [[nodiscard]] auto save(
        EventsSaveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/game-telemetry/v1/protected/events");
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// EventsSearchRequest — Retrieves telemetry events for a namespace
// GET /game-telemetry/v1/admin/namespaces/{namespace}/events
struct EventsSearchRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> device_type;
    std::optional<std::string> end_time;
    std::optional<std::string> event_id;
    std::optional<std::string> event_name;
    std::optional<std::string> event_payload;
    std::optional<std::string> flight_id;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> start_time;
    std::optional<std::string> user_id;
};

// EventsResource handles admin-scoped events operations.
class EventsResource {
public:
    explicit EventsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    EventsResource(EventsResource const&) = delete;
    EventsResource(EventsResource&&) = default;
    auto operator=(EventsResource const&) -> EventsResource& = delete;
    auto operator=(EventsResource&&) -> EventsResource& = default;
    ~EventsResource() = default;

    /// search — Retrieves telemetry events for a namespace
    ///
    /// Retrieves the paginated list of telemetry events recorded under the specified namespace. Results sort by event timestamp and support offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TELEMETRY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `deviceType`: Game telemetry DeviceType.
    /// - `endTime`: End of the time window to query. Defaults to the current UTC time.
    /// - `eventId`: Game telemetry EventId.
    /// - `eventName`: Game telemetry EventName.
    /// - `eventPayload`: Event data field to filter by. Format: [object].[field]:[keyword], for example player.username:tom*.
    /// - `flightId`: Game telemetry FlightId.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `startTime`: Start of the time window to query. Defaults to one day before the current UTC time.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /game-telemetry/v1/admin/namespaces/{namespace}/events
    [[nodiscard]] auto search(
        EventsSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PagedResponseGetNamespaceEventResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PagedResponseGetNamespaceEventResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/game-telemetry/v1/admin/namespaces/{namespace}/events");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.device_type.has_value())
                builder = builder.with_query_param("deviceType", req.device_type.value());
            if (req.end_time.has_value())
                builder = builder.with_query_param("endTime", req.end_time.value());
            if (req.event_id.has_value())
                builder = builder.with_query_param("eventId", req.event_id.value());
            if (req.event_name.has_value())
                builder = builder.with_query_param("eventName", req.event_name.value());
            if (req.event_payload.has_value())
                builder = builder.with_query_param("eventPayload", req.event_payload.value());
            if (req.flight_id.has_value())
                builder = builder.with_query_param("flightId", req.flight_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.start_time.has_value())
                builder = builder.with_query_param("startTime", req.start_time.value());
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
                return nlohmann::json::parse(resp.body).get<models::PagedResponseGetNamespaceEventResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::game_telemetry

#endif // !ACCELBYTE_GAME_TELEMETRY_EVENTS_RESOURCE_H_