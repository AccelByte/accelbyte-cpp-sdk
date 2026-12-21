// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GAME_TELEMETRY_MODELS_H_
#define ACCELBYTE_GAME_TELEMETRY_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::game_telemetry::models {

/// Standard error response returned when an operation fails.
struct BaseErrorResponse {
    /// Numeric error code identifying the failure reason.
    int64_t error_code;
    /// Human-readable message describing the failure.
    std::string error_message;
};
/// A single telemetry event recorded under a game namespace.
struct GetNamespaceEventResponse {
    /// Unique identifier for the event.
    std::string event_id;
    /// Name of the telemetry event, such as player_level_up or match_started.
    std::string event_name;
    /// Namespace of the game that produced the event.
    std::string event_namespace;
    /// Timestamp marking when the event occurred. Format: ISO 8601 (RFC 3339).
    std::string event_timestamp;
    /// Identifier for the flight or session that produced this event.
    std::optional<std::string> flight_id;
    /// Arbitrary JSON object containing the event-specific data.
    std::optional<std::map<std::string, nlohmann::json>> payload;
    /// AccelByte user ID of the player who generated the event.
    std::optional<std::string> user_id;
    /// Namespace the user belongs to.
    std::optional<std::string> user_namespace;
};
/// Paginated list response wrapping a collection of string values.
struct ListBaseResponseStr {
    /// List of string items returned in this response.
    std::vector<std::string> data;
};
/// Cursor links for navigating paginated results.
struct Paging {
    /// URL to the next page of results. Empty when there are no further pages.
    std::optional<std::string> next;
    /// URL to the previous page of results. Empty when on the first page.
    std::optional<std::string> previous;
};
/// Total Steam playtime for a player in a specific game.
struct PlayTimeResponse {
    /// Total time the player has spent in the game, in minutes.
    double total_playtime;
};
/// A telemetry event submitted by a game client to the streaming pipeline.
struct TelemetryBody {
    /// Timestamp recorded by the client SDK when the event occurred. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> client_timestamp;
    /// The device the player was using when the event occurred.
    std::optional<std::string> device_type;
    /// Deprecated. The server generates its own `EventID` and stores it in the data lake, ignoring any value supplied here.
    std::optional<std::string> event_id;
    /// Name of the event. Allowed characters: Aa-Zz0-9_.-
    std::string event_name;
    /// Namespace of the relevant game in domain name format. Allowed characters: Aa-Zz0-9_.-
    std::string event_namespace;
    /// Deprecated. The server generates its own `EventTimestamp` and stores it in the data lake, ignoring any value supplied here. To attach a specific timestamp, use `ClientTimestamp` or add a timestamp subfield to `Payload` instead.
    std::optional<std::string> event_timestamp;
    /// Arbitrary JSON object containing event-specific data. Size limit: 1 MB.
    std::map<std::string, nlohmann::json> payload;
};
/// A single field-level validation error describing what failed and where.
struct ValidationError {
    /// Path to the field that failed validation, represented as an ordered list of path segments.
    std::vector<std::string> loc;
    /// Human-readable message describing the validation failure.
    std::string msg;
    /// Machine-readable error type identifier for the validation failure.
    std::string type;
};
/// Paginated response containing a page of telemetry events and cursor links.
struct PagedResponseGetNamespaceEventResponse {
    /// Telemetry events on the current page.
    std::vector<models::GetNamespaceEventResponse> data;
    models::Paging paging;
};
/// Error response returned when request validation fails.
struct HTTPValidationError {
    /// List of individual validation errors describing which fields failed and why.
    std::optional<std::vector<models::ValidationError>> detail;
};

inline void from_json(nlohmann::json const& j, BaseErrorResponse& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, BaseErrorResponse const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, GetNamespaceEventResponse& o)
{
    if (j.contains("EventId") && !j.at("EventId").is_null())
        j.at("EventId").get_to(o.event_id);
    if (j.contains("EventName") && !j.at("EventName").is_null())
        j.at("EventName").get_to(o.event_name);
    if (j.contains("EventNamespace") && !j.at("EventNamespace").is_null())
        j.at("EventNamespace").get_to(o.event_namespace);
    if (j.contains("EventTimestamp") && !j.at("EventTimestamp").is_null())
        j.at("EventTimestamp").get_to(o.event_timestamp);
    if (j.contains("FlightId") && !j.at("FlightId").is_null())
        o.flight_id = j.at("FlightId").get<std::string>();
    if (j.contains("Payload") && !j.at("Payload").is_null())
        o.payload = j.at("Payload").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("UserId") && !j.at("UserId").is_null())
        o.user_id = j.at("UserId").get<std::string>();
    if (j.contains("UserNamespace") && !j.at("UserNamespace").is_null())
        o.user_namespace = j.at("UserNamespace").get<std::string>();
}
inline void to_json(nlohmann::json& j, GetNamespaceEventResponse const& o)
{
    j = nlohmann::json{
        {"EventId", o.event_id},
        {"EventName", o.event_name},
        {"EventNamespace", o.event_namespace},
        {"EventTimestamp", o.event_timestamp}};
    if (o.flight_id.has_value())
        j["FlightId"] = o.flight_id.value();
    if (o.payload.has_value())
        j["Payload"] = o.payload.value();
    if (o.user_id.has_value())
        j["UserId"] = o.user_id.value();
    if (o.user_namespace.has_value())
        j["UserNamespace"] = o.user_namespace.value();
}
inline void from_json(nlohmann::json const& j, ListBaseResponseStr& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ListBaseResponseStr const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, Paging& o)
{
    if (j.contains("next") && !j.at("next").is_null())
        o.next = j.at("next").get<std::string>();
    if (j.contains("previous") && !j.at("previous").is_null())
        o.previous = j.at("previous").get<std::string>();
}
inline void to_json(nlohmann::json& j, Paging const& o)
{
    j = nlohmann::json{};
    if (o.next.has_value())
        j["next"] = o.next.value();
    if (o.previous.has_value())
        j["previous"] = o.previous.value();
}
inline void from_json(nlohmann::json const& j, PlayTimeResponse& o)
{
    if (j.contains("total_playtime") && !j.at("total_playtime").is_null())
        j.at("total_playtime").get_to(o.total_playtime);
}
inline void to_json(nlohmann::json& j, PlayTimeResponse const& o)
{
    j = nlohmann::json{
        {"total_playtime", o.total_playtime}};
}
inline void from_json(nlohmann::json const& j, TelemetryBody& o)
{
    if (j.contains("ClientTimestamp") && !j.at("ClientTimestamp").is_null())
        o.client_timestamp = j.at("ClientTimestamp").get<std::string>();
    if (j.contains("DeviceType") && !j.at("DeviceType").is_null())
        o.device_type = j.at("DeviceType").get<std::string>();
    if (j.contains("EventId") && !j.at("EventId").is_null())
        o.event_id = j.at("EventId").get<std::string>();
    if (j.contains("EventName") && !j.at("EventName").is_null())
        j.at("EventName").get_to(o.event_name);
    if (j.contains("EventNamespace") && !j.at("EventNamespace").is_null())
        j.at("EventNamespace").get_to(o.event_namespace);
    if (j.contains("EventTimestamp") && !j.at("EventTimestamp").is_null())
        o.event_timestamp = j.at("EventTimestamp").get<std::string>();
    if (j.contains("Payload") && !j.at("Payload").is_null())
        j.at("Payload").get_to(o.payload);
}
inline void to_json(nlohmann::json& j, TelemetryBody const& o)
{
    j = nlohmann::json{
        {"EventName", o.event_name},
        {"EventNamespace", o.event_namespace},
        {"Payload", o.payload}};
    if (o.client_timestamp.has_value())
        j["ClientTimestamp"] = o.client_timestamp.value();
    if (o.device_type.has_value())
        j["DeviceType"] = o.device_type.value();
    if (o.event_id.has_value())
        j["EventId"] = o.event_id.value();
    if (o.event_timestamp.has_value())
        j["EventTimestamp"] = o.event_timestamp.value();
}
inline void from_json(nlohmann::json const& j, ValidationError& o)
{
    if (j.contains("loc") && !j.at("loc").is_null())
        j.at("loc").get_to(o.loc);
    if (j.contains("msg") && !j.at("msg").is_null())
        j.at("msg").get_to(o.msg);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ValidationError const& o)
{
    j = nlohmann::json{
        {"loc", o.loc},
        {"msg", o.msg},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, PagedResponseGetNamespaceEventResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, PagedResponseGetNamespaceEventResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, HTTPValidationError& o)
{
    if (j.contains("detail") && !j.at("detail").is_null())
        o.detail = j.at("detail").get<std::vector<models::ValidationError>>();
}
inline void to_json(nlohmann::json& j, HTTPValidationError const& o)
{
    j = nlohmann::json{};
    if (o.detail.has_value())
        j["detail"] = o.detail.value();
}

} // namespace accelbyte::game_telemetry::models

#endif // !ACCELBYTE_GAME_TELEMETRY_MODELS_H_