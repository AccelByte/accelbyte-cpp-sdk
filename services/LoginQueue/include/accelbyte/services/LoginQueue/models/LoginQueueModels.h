// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOGIN_QUEUE_MODELS_H_
#define ACCELBYTE_LOGIN_QUEUE_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::login_queue::models {

/// Login queue configuration values to create or replace for a namespace.
struct ApimodelsConfigurationRequest {
    /// Whether the namespace enforces the login queue.
    bool enabled;
    /// Upper limit on concurrent logged-in users.
    int32_t max_concurrency;
    /// Upper limit on how many login attempts the queue can admit per second.
    int32_t max_login_rate;
    /// Lower limit on how many seconds the queue stays active once enabled.
    int32_t min_activation_period_in_second;
    /// Interval in seconds that clients should wait before polling the queue again.
    int32_t player_polling_time_in_second;
    /// Grace period in seconds for a player to reconnect before losing queue progress.
    int32_t player_reconnect_grace_period_in_second;
    /// Grace period in seconds before the queue stops accepting a reconnecting ticket.
    int32_t queue_reconnect_grace_period_in_second;
    /// Percentage of capacity reserved as a safety margin when admitting new logins.
    int32_t safety_margin_percentage;
};
/// Login queue configuration currently applied to a namespace.
struct ApimodelsConfigurationResponse {
    /// Whether the namespace enforces the login queue.
    bool enabled;
    /// Upper limit on concurrent logged-in users.
    int32_t max_concurrency;
    /// Upper limit on how many login attempts the queue can admit per second.
    int32_t max_login_rate;
    /// Lower limit on how many seconds the queue stays active once enabled.
    int32_t min_activation_period_in_second;
    /// Namespace the login queue configuration belongs to.
    std::string namespace_;
    /// Interval in seconds that clients should wait before polling the queue again.
    int32_t player_polling_time_in_second;
    /// Grace period in seconds for a player to reconnect before losing queue progress.
    int32_t player_reconnect_grace_period_in_second;
    /// Grace period in seconds before the queue stops accepting a reconnecting ticket.
    int32_t queue_reconnect_grace_period_in_second;
    /// Percentage of capacity reserved as a safety margin when admitting new logins.
    int32_t safety_margin_percentage;
};
/// Hypermedia link for a follow-up login queue action.
struct ApimodelsLink {
    /// Action name that identifies what the linked operation does.
    std::string action;
    /// URI for the linked operation.
    std::string href;
};
/// Current login queue activity and capacity metrics for a namespace.
struct ApimodelsQueueStatusResponse {
    /// Whether the login queue is currently active for the namespace.
    bool is_active;
    /// Number of users who are currently logged in.
    int32_t logged_user_count;
    /// Current login throughput in requests per second.
    int32_t login_rps;
    /// Namespace the queue status belongs to.
    std::string namespace_;
    /// Number of users currently waiting in the login queue.
    int32_t queue_count;
    /// Number of distinct users rejected by the unsubscribed-studio login cap in the last 24 hours.
    int32_t rejected_login_count;
};
/// Standard error details returned by login queue operations.
struct ResponseError {
    /// Error attributes returned for the failure.
    std::optional<std::map<std::string, std::string>> attributes;
    /// Numeric error code that identifies the failure type.
    int32_t error_code;
    /// Human-readable explanation of the error condition.
    std::string error_message;
    /// General message describing the failed request.
    std::string message;
    /// Short name of the error category.
    std::string name;
};
/// Current position and timing details for a refreshed login queue ticket.
struct ApimodelsRefreshTicketResponse {
    models::ApimodelsLink cancel;
    /// Estimated number of seconds remaining before the player can log in.
    int32_t estimated_waiting_time_in_seconds;
    /// Namespace the refreshed ticket belongs to.
    std::string namespace_;
    /// Interval in seconds that the client should wait before polling again.
    int32_t player_polling_time_in_seconds;
    /// Current position of the player in the login queue.
    int32_t position;
    /// Unix timestamp after which the ticket no longer allows reconnection.
    int64_t reconnect_expired_at;
};

inline void from_json(nlohmann::json const& j, ApimodelsConfigurationRequest& o)
{
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("maxConcurrency") && !j.at("maxConcurrency").is_null())
        j.at("maxConcurrency").get_to(o.max_concurrency);
    if (j.contains("maxLoginRate") && !j.at("maxLoginRate").is_null())
        j.at("maxLoginRate").get_to(o.max_login_rate);
    if (j.contains("minActivationPeriodInSecond") && !j.at("minActivationPeriodInSecond").is_null())
        j.at("minActivationPeriodInSecond").get_to(o.min_activation_period_in_second);
    if (j.contains("playerPollingTimeInSecond") && !j.at("playerPollingTimeInSecond").is_null())
        j.at("playerPollingTimeInSecond").get_to(o.player_polling_time_in_second);
    if (j.contains("playerReconnectGracePeriodInSecond") && !j.at("playerReconnectGracePeriodInSecond").is_null())
        j.at("playerReconnectGracePeriodInSecond").get_to(o.player_reconnect_grace_period_in_second);
    if (j.contains("queueReconnectGracePeriodInSecond") && !j.at("queueReconnectGracePeriodInSecond").is_null())
        j.at("queueReconnectGracePeriodInSecond").get_to(o.queue_reconnect_grace_period_in_second);
    if (j.contains("safetyMarginPercentage") && !j.at("safetyMarginPercentage").is_null())
        j.at("safetyMarginPercentage").get_to(o.safety_margin_percentage);
}
inline void to_json(nlohmann::json& j, ApimodelsConfigurationRequest const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled},
        {"maxConcurrency", o.max_concurrency},
        {"maxLoginRate", o.max_login_rate},
        {"minActivationPeriodInSecond", o.min_activation_period_in_second},
        {"playerPollingTimeInSecond", o.player_polling_time_in_second},
        {"playerReconnectGracePeriodInSecond", o.player_reconnect_grace_period_in_second},
        {"queueReconnectGracePeriodInSecond", o.queue_reconnect_grace_period_in_second},
        {"safetyMarginPercentage", o.safety_margin_percentage}};
}
inline void from_json(nlohmann::json const& j, ApimodelsConfigurationResponse& o)
{
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("maxConcurrency") && !j.at("maxConcurrency").is_null())
        j.at("maxConcurrency").get_to(o.max_concurrency);
    if (j.contains("maxLoginRate") && !j.at("maxLoginRate").is_null())
        j.at("maxLoginRate").get_to(o.max_login_rate);
    if (j.contains("minActivationPeriodInSecond") && !j.at("minActivationPeriodInSecond").is_null())
        j.at("minActivationPeriodInSecond").get_to(o.min_activation_period_in_second);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("playerPollingTimeInSecond") && !j.at("playerPollingTimeInSecond").is_null())
        j.at("playerPollingTimeInSecond").get_to(o.player_polling_time_in_second);
    if (j.contains("playerReconnectGracePeriodInSecond") && !j.at("playerReconnectGracePeriodInSecond").is_null())
        j.at("playerReconnectGracePeriodInSecond").get_to(o.player_reconnect_grace_period_in_second);
    if (j.contains("queueReconnectGracePeriodInSecond") && !j.at("queueReconnectGracePeriodInSecond").is_null())
        j.at("queueReconnectGracePeriodInSecond").get_to(o.queue_reconnect_grace_period_in_second);
    if (j.contains("safetyMarginPercentage") && !j.at("safetyMarginPercentage").is_null())
        j.at("safetyMarginPercentage").get_to(o.safety_margin_percentage);
}
inline void to_json(nlohmann::json& j, ApimodelsConfigurationResponse const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled},
        {"maxConcurrency", o.max_concurrency},
        {"maxLoginRate", o.max_login_rate},
        {"minActivationPeriodInSecond", o.min_activation_period_in_second},
        {"namespace", o.namespace_},
        {"playerPollingTimeInSecond", o.player_polling_time_in_second},
        {"playerReconnectGracePeriodInSecond", o.player_reconnect_grace_period_in_second},
        {"queueReconnectGracePeriodInSecond", o.queue_reconnect_grace_period_in_second},
        {"safetyMarginPercentage", o.safety_margin_percentage}};
}
inline void from_json(nlohmann::json const& j, ApimodelsLink& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("href") && !j.at("href").is_null())
        j.at("href").get_to(o.href);
}
inline void to_json(nlohmann::json& j, ApimodelsLink const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"href", o.href}};
}
inline void from_json(nlohmann::json const& j, ApimodelsQueueStatusResponse& o)
{
    if (j.contains("isActive") && !j.at("isActive").is_null())
        j.at("isActive").get_to(o.is_active);
    if (j.contains("loggedUserCount") && !j.at("loggedUserCount").is_null())
        j.at("loggedUserCount").get_to(o.logged_user_count);
    if (j.contains("loginRPS") && !j.at("loginRPS").is_null())
        j.at("loginRPS").get_to(o.login_rps);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("queueCount") && !j.at("queueCount").is_null())
        j.at("queueCount").get_to(o.queue_count);
    if (j.contains("rejectedLoginCount") && !j.at("rejectedLoginCount").is_null())
        j.at("rejectedLoginCount").get_to(o.rejected_login_count);
}
inline void to_json(nlohmann::json& j, ApimodelsQueueStatusResponse const& o)
{
    j = nlohmann::json{
        {"isActive", o.is_active},
        {"loggedUserCount", o.logged_user_count},
        {"loginRPS", o.login_rps},
        {"namespace", o.namespace_},
        {"queueCount", o.queue_count},
        {"rejectedLoginCount", o.rejected_login_count}};
}
inline void from_json(nlohmann::json const& j, ResponseError& o)
{
    if (j.contains("attributes") && !j.at("attributes").is_null())
        o.attributes = j.at("attributes").get<std::map<std::string, std::string>>();
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ResponseError const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message},
        {"message", o.message},
        {"name", o.name}};
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsRefreshTicketResponse& o)
{
    if (j.contains("cancel") && !j.at("cancel").is_null())
        j.at("cancel").get_to(o.cancel);
    if (j.contains("estimatedWaitingTimeInSeconds") && !j.at("estimatedWaitingTimeInSeconds").is_null())
        j.at("estimatedWaitingTimeInSeconds").get_to(o.estimated_waiting_time_in_seconds);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("playerPollingTimeInSeconds") && !j.at("playerPollingTimeInSeconds").is_null())
        j.at("playerPollingTimeInSeconds").get_to(o.player_polling_time_in_seconds);
    if (j.contains("position") && !j.at("position").is_null())
        j.at("position").get_to(o.position);
    if (j.contains("reconnectExpiredAt") && !j.at("reconnectExpiredAt").is_null())
        j.at("reconnectExpiredAt").get_to(o.reconnect_expired_at);
}
inline void to_json(nlohmann::json& j, ApimodelsRefreshTicketResponse const& o)
{
    j = nlohmann::json{
        {"cancel", o.cancel},
        {"estimatedWaitingTimeInSeconds", o.estimated_waiting_time_in_seconds},
        {"namespace", o.namespace_},
        {"playerPollingTimeInSeconds", o.player_polling_time_in_seconds},
        {"position", o.position},
        {"reconnectExpiredAt", o.reconnect_expired_at}};
}

} // namespace accelbyte::login_queue::models

#endif // !ACCELBYTE_LOGIN_QUEUE_MODELS_H_