// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_REPORTING_MODELS_H_
#define ACCELBYTE_REPORTING_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::reporting::models {

/// Ban account action configuration for a moderation rule.
struct RestapiBanAccountActionRequest {
    /// Ban comment
    std::optional<std::string> comment;
    /// Ban duration in minutes, -1 means unlimited duration
    int32_t duration;
    /// Ban reason
    std::string reason;
    /// Skip notification for banned user (e.g. email notification)
    bool skip_notif;
    /// Ban type
    std::string type;
};
/// Ban account action result returned after applying the ban.
struct RestapiBanAccountActionResponse {
    /// Ban comment
    std::optional<std::string> comment;
    /// Ban duration in minutes, -1 means unlimited duration
    int32_t duration;
    /// Ban reason
    std::string reason;
    /// Skip notification for banned user (e.g. email notification)
    bool skip_notif;
    /// Ban type
    std::string type;
};
/// Request to enable or disable a moderation rule.
struct RestapiModerationRuleActiveRequest {
    /// Whether the moderation rule is active.
    bool active;
};
/// Request to register a custom auto-moderation action.
struct RestapiActionApiRequest {
    /// Auto mod action ID
    std::string action_id;
    /// Auto mod action display name
    std::string action_name;
    /// Kafka publish event name
    std::string event_name;
};
/// Custom auto-moderation action registered with the service.
struct RestapiActionApiResponse {
    /// Unique identifier for the action.
    std::string action_id;
    /// Display name of the auto-moderation action.
    std::string action_name;
    /// Event name published when the action triggers.
    std::string event_name;
};
/// Max report count per ticket for a report category.
struct RestapiCategoryLimit {
    /// Extension sub-category this limit applies to, if any.
    std::optional<std::string> extension_category;
    /// Must between 1 to 2147483647
    int32_t max_report_per_ticket;
    /// Report category name this limit applies to.
    std::string name;
};
/// Request to create a new reason group.
struct RestapiCreateReasonGroupRequest {
    /// List of reason IDs to include in the group.
    std::optional<std::vector<std::string>> reason_ids;
    /// Max 256 chars
    std::string title;
};
/// Request to create a new report reason.
struct RestapiCreateReasonRequest {
    /// Max 280 chars
    std::string description;
    /// List of reason group IDs to associate the reason with.
    std::vector<std::string> group_ids;
    /// Max 256 chars
    std::string title;
};
/// Standard error response.
struct RestapiErrorResponse {
    /// Numeric error code identifying the specific error.
    int32_t error_code;
    /// Human-readable error message.
    std::string error_message;
};
/// Request to register an extension category for custom reporting sub-categories.
struct RestapiExtensionCategoryApiRequest {
    /// Report extension category, consist of custom services sub-category (eg. salesItem,challenge,etc)
    std::string extension_category;
    /// Report extension category display name)
    std::string extension_category_name;
    /// Extension category service source (e.g. service source 'marketplace' for extension category 'salesItem').
    std::string service_source;
};
/// Extension category record returned from the service.
struct RestapiExtensionCategoryApiResponse {
    /// Extension sub-category identifier.
    std::string extension_category;
    /// Display name of the extension category.
    std::string extension_category_name;
    /// Service source the extension category belongs to.
    std::string service_source;
};
/// Pagination cursor links for navigating through paginated results.
struct RestapiPagination {
    /// Cursor for the first page.
    std::string first;
    /// Cursor for the last page.
    std::string last;
    /// Cursor for the next page.
    std::string next;
    /// Cursor for the previous page.
    std::string previous;
};
/// Reason group with its ID and title.
struct RestapiPublicReasonGroupResponse {
    /// Unique identifier for the reason group.
    std::string id;
    /// Title of the reason group.
    std::string title;
};
/// Publicly visible reason with its title and description.
struct RestapiPublicReasonResponse {
    /// Free-text description of the reason.
    std::string description;
    /// Title of the reason.
    std::string title;
};
/// Individual report submitted by a user against a content object or another user.
struct RestapiReportResponse {
    /// Structured information about the reported content, in JSON format.
    std::map<std::string, nlohmann::json> additional_info;
    /// Report category. Valid values: CHAT, EXTENSION, UGC, USER.
    std::string category;
    /// Optional comment provided by the reporter.
    std::string comment;
    /// Creation timestamp for the report. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Extension sub-category, if the report category is EXTENSION.
    std::optional<std::string> extension_category;
    /// Unique identifier for the report.
    std::string id;
    /// Namespace the report belongs to.
    std::string namespace_;
    /// Unique identifier for the reported content object.
    std::string object_id;
    /// The reported object's content type.
    std::string object_type;
    /// Reason provided for the report.
    std::string reason;
    /// Unique identifier for the user who submitted the report.
    std::string reporter_id;
    /// Unique identifier for the ticket associated with this report.
    std::string ticket_id;
    /// Timestamp when the report was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// Unique identifier for the reported user.
    std::string user_id;
};
/// Report submission request with category, reason, and targeted user or content.
struct RestapiSubmitReportRequest {
    /// Extra info about the reported user or content, in JSON format.
    std::optional<std::map<std::string, nlohmann::json>> additional_info;
    /// Report category, must select from predefined list.
    std::string category;
    /// Optional comment, max 280 chars.
    std::optional<std::string> comment;
    /// Report extension category, must select from predefined list.
    std::optional<std::string> extension_category;
    /// ID of the reported content, in UUID format. Required for UGC category.
    std::optional<std::string> object_id;
    /// Content category to report, max 64 chars. Required for UGC category.
    std::optional<std::string> object_type;
    /// Reason of report, can select from predefined list, max 128 chars.
    std::string reason;
    /// User ID of the user to report, in UUID4 format.
    std::string user_id;
};
/// Report submission result, including the associated ticket details.
struct RestapiSubmitReportResponse {
    /// Report category. Valid values: CHAT, EXTENSION, UGC, USER.
    std::string category;
    /// Creation timestamp for the report. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Extension sub-category, if the report category is EXTENSION.
    std::optional<std::string> extension_category;
    /// Namespace the report belongs to.
    std::string namespace_;
    /// Unique identifier for the reported content object.
    std::string object_id;
    /// The reported object's content type.
    std::string object_type;
    /// Current status of the ticket. Valid values: AUTO_MODERATED, CLOSED, OPEN, UNKNOWN.
    std::string status;
    /// Unique identifier for the ticket associated with this report.
    std::string ticket_id;
    /// Timestamp when the report was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// Unique identifier for the reported user.
    std::string user_id;
};
/// Moderation ticket grouping reports for a specific content object or user.
struct RestapiTicketResponse {
    /// Report category. Valid values: CHAT, EXTENSION, UGC, USER.
    std::string category;
    /// Creation timestamp for the ticket. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Extension sub-category, if the ticket category is EXTENSION.
    std::optional<std::string> extension_category;
    /// Unique identifier for the ticket.
    std::string id;
    /// Namespace the ticket belongs to.
    std::string namespace_;
    /// Moderation notes added on ticket resolution.
    std::string notes;
    /// Unique identifier for the reported content object.
    std::string object_id;
    /// The reported object's content type.
    std::string object_type;
    /// Number of reports associated with this ticket.
    int32_t reports_count;
    /// Current status of the ticket. Valid values: AUTO_MODERATED, CLOSED, OPEN, UNKNOWN.
    std::string status;
    /// Timestamp when the ticket was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// Unique identifier for the reported user.
    std::string user_id;
};
/// Ticket count statistics for a namespace.
struct RestapiTicketStatisticResponse {
    /// Number of moderated tickets.
    int64_t moderated_count;
    /// Number of tickets currently in OPEN status.
    int64_t open_count;
    /// Total number of tickets.
    int64_t total_count;
};
/// Request to update a reason group's title or associated reasons.
struct RestapiUpdateReasonGroupRequest {
    /// List of reason IDs to associate with the group.
    std::optional<std::vector<std::string>> reason_ids;
    /// Max 256 chars
    std::string title;
};
/// Request to update a ticket's resolution status.
struct RestapiUpdateTicketResolutionsRequest {
    /// Notes about the resolution status, max 280 chars.
    std::string notes;
    /// Ticket status is open, closed, auto moderated
    std::string status;
};
/// Action configurations to apply when a moderation rule reaches its threshold.
struct RestapiModerationRuleActionsRequest {
    /// Enable auto resolve ticket action
    std::optional<bool> auto_resolve;
    /// Ban account action configuration
    std::optional<models::RestapiBanAccountActionRequest> ban_account;
    /// Enable delete chat action
    std::optional<bool> delete_chat;
    /// Custom services moderation actions
    std::optional<std::vector<std::string>> extension_action_ids;
    /// Enable hide content action
    std::optional<bool> hide_content;
};
/// Action configurations returned from a moderation rule.
struct RestapiModerationRuleActionsResponse {
    /// Enable auto resolve ticket action
    std::optional<bool> auto_resolve;
    /// Ban account action configuration
    std::optional<models::RestapiBanAccountActionResponse> ban_account;
    /// Enable delete chat action
    std::optional<bool> delete_chat;
    /// Custom service mod actions
    std::optional<std::vector<std::string>> extension_action_ids;
    /// Enable hide content action
    std::optional<bool> hide_content;
};
/// List of custom auto-moderation actions.
struct RestapiActionListApiResponse {
    /// List of action records.
    std::vector<models::RestapiActionApiResponse> data;
};
/// Rate limiting configuration for reporting, defining time intervals and max reports per user.
struct RestapiReportingLimit {
    /// Per-category report limits within a ticket.
    std::vector<models::RestapiCategoryLimit> category_limits;
    /// The unit is nanoseconds, must between 1 to 6000000 seconds
    int64_t time_interval;
    /// Must between 1 to 2147483647
    int32_t user_max_report_per_time_interval;
};
/// List of extension categories.
struct RestapiExtensionCategoryListApiResponse {
    /// List of extension category records.
    std::vector<models::RestapiExtensionCategoryApiResponse> data;
};
/// Reason record with title, description, and associated groups.
struct RestapiAdminReasonResponse {
    /// Creation timestamp for the reason. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Free-text description of the reason.
    std::string description;
    /// Reason groups this reason belongs to.
    std::optional<std::vector<models::RestapiPublicReasonGroupResponse>> groups;
    /// Unique identifier for the reason.
    std::string id;
    /// Namespace the reason belongs to.
    std::string namespace_;
    /// Title of the reason.
    std::string title;
    /// Timestamp when the reason was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Paginated list of reason groups.
struct RestapiReasonGroupListResponse {
    /// List of reason group records.
    std::vector<models::RestapiPublicReasonGroupResponse> data;
    models::RestapiPagination paging;
};
/// All reasons for a namespace, returned without pagination.
struct RestapiAdminAllReasonsResponse {
    /// List of reasons.
    std::vector<models::RestapiPublicReasonResponse> data;
};
/// List of reasons not currently assigned to any reason group.
struct RestapiUnusedReasonListResponse {
    /// List of unused reasons.
    std::vector<models::RestapiPublicReasonResponse> reasons;
};
/// Paginated list of publicly visible reasons.
struct RestapiPublicReasonListResponse {
    /// List of reason records.
    std::vector<models::RestapiPublicReasonResponse> data;
    models::RestapiPagination paging;
};
/// Paginated list of reports.
struct RestapiReportListResponse {
    /// List of report records.
    std::vector<models::RestapiReportResponse> data;
    models::RestapiPagination paging;
};
/// Paginated list of tickets.
struct RestapiTicketListResponse {
    /// List of ticket records.
    std::vector<models::RestapiTicketResponse> data;
    models::RestapiPagination paging;
};
/// Request to create or update an auto-moderation rule, specifying the category, reason, threshold, and actions to take.
struct RestapiModerationRuleRequest {
    /// GOING TO DEPRECATE, PLEASE DO NOT USE, for replacement use the "actions" field
    std::optional<std::string> action;
    /// Action configurations for moderation rule
    std::optional<models::RestapiModerationRuleActionsRequest> actions;
    /// Status of this rule
    bool active;
    /// Report category, must select from predefined list.
    std::string category;
    /// Report extension category, consisting of custom services sub-category (e.g. salesItem, challenge, etc.).
    std::optional<std::string> extension_category;
    /// Reason of report, can select from predefined list, max 128 chars.
    std::string reason;
    /// The threshold to trigger auto moderation
    int32_t threshold;
};
/// Moderation rule configuration including category, reason, threshold, and action settings.
struct RestapiModerationRuleResponse {
    /// GOING TO DEPRECATE, PLEASE DO NOT USE, for replacement use the "actions" field
    std::optional<std::string> action;
    /// Action configurations for moderation rule
    models::RestapiModerationRuleActionsResponse actions;
    /// Whether the moderation rule is currently active.
    bool active;
    /// Report category that triggers the rule. Valid values: CHAT, EXTENSION, UGC, USER.
    std::string category;
    /// Creation timestamp for the moderation rule. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Report extension category for custom service sub-categories.
    std::optional<std::string> extension_category;
    /// Unique identifier for the moderation rule.
    std::string id;
    /// Namespace the moderation rule belongs to.
    std::string namespace_;
    /// Report reason that triggers the rule.
    std::string reason;
    /// Number of reports required to trigger the rule.
    int32_t threshold;
    /// Timestamp when the moderation rule was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Reporting service configuration for a namespace.
struct RestapiConfigResponse {
    /// Namespace the configuration belongs to.
    std::string namespace_;
    models::RestapiReportingLimit reporting_limit;
    /// Timestamp when the configuration was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Paginated list of reasons.
struct RestapiAdminReasonListResponse {
    /// List of reason records.
    std::vector<models::RestapiAdminReasonResponse> data;
    models::RestapiPagination paging;
};
/// Reason group with its associated reasons.
struct RestapiReasonGroupResponse {
    /// Unique identifier for the reason group.
    std::string id;
    /// Reasons belonging to this group.
    std::optional<std::vector<models::RestapiAdminReasonResponse>> reasons;
    /// Title of the reason group.
    std::string title;
};
/// Paginated list of moderation rules.
struct RestapiModerationRulesList {
    /// List of moderation rule records.
    std::vector<models::RestapiModerationRuleResponse> data;
    models::RestapiPagination paging;
};

inline void from_json(nlohmann::json const& j, RestapiBanAccountActionRequest& o)
{
    if (j.contains("comment") && !j.at("comment").is_null())
        o.comment = j.at("comment").get<std::string>();
    if (j.contains("duration") && !j.at("duration").is_null())
        j.at("duration").get_to(o.duration);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("skipNotif") && !j.at("skipNotif").is_null())
        j.at("skipNotif").get_to(o.skip_notif);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, RestapiBanAccountActionRequest const& o)
{
    j = nlohmann::json{
        {"duration", o.duration},
        {"reason", o.reason},
        {"skipNotif", o.skip_notif},
        {"type", o.type}};
    if (o.comment.has_value())
        j["comment"] = o.comment.value();
}
inline void from_json(nlohmann::json const& j, RestapiBanAccountActionResponse& o)
{
    if (j.contains("comment") && !j.at("comment").is_null())
        o.comment = j.at("comment").get<std::string>();
    if (j.contains("duration") && !j.at("duration").is_null())
        j.at("duration").get_to(o.duration);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("skipNotif") && !j.at("skipNotif").is_null())
        j.at("skipNotif").get_to(o.skip_notif);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, RestapiBanAccountActionResponse const& o)
{
    j = nlohmann::json{
        {"duration", o.duration},
        {"reason", o.reason},
        {"skipNotif", o.skip_notif},
        {"type", o.type}};
    if (o.comment.has_value())
        j["comment"] = o.comment.value();
}
inline void from_json(nlohmann::json const& j, RestapiModerationRuleActiveRequest& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
}
inline void to_json(nlohmann::json& j, RestapiModerationRuleActiveRequest const& o)
{
    j = nlohmann::json{
        {"active", o.active}};
}
inline void from_json(nlohmann::json const& j, RestapiActionApiRequest& o)
{
    if (j.contains("actionId") && !j.at("actionId").is_null())
        j.at("actionId").get_to(o.action_id);
    if (j.contains("actionName") && !j.at("actionName").is_null())
        j.at("actionName").get_to(o.action_name);
    if (j.contains("eventName") && !j.at("eventName").is_null())
        j.at("eventName").get_to(o.event_name);
}
inline void to_json(nlohmann::json& j, RestapiActionApiRequest const& o)
{
    j = nlohmann::json{
        {"actionId", o.action_id},
        {"actionName", o.action_name},
        {"eventName", o.event_name}};
}
inline void from_json(nlohmann::json const& j, RestapiActionApiResponse& o)
{
    if (j.contains("actionId") && !j.at("actionId").is_null())
        j.at("actionId").get_to(o.action_id);
    if (j.contains("actionName") && !j.at("actionName").is_null())
        j.at("actionName").get_to(o.action_name);
    if (j.contains("eventName") && !j.at("eventName").is_null())
        j.at("eventName").get_to(o.event_name);
}
inline void to_json(nlohmann::json& j, RestapiActionApiResponse const& o)
{
    j = nlohmann::json{
        {"actionId", o.action_id},
        {"actionName", o.action_name},
        {"eventName", o.event_name}};
}
inline void from_json(nlohmann::json const& j, RestapiCategoryLimit& o)
{
    if (j.contains("extensionCategory") && !j.at("extensionCategory").is_null())
        o.extension_category = j.at("extensionCategory").get<std::string>();
    if (j.contains("maxReportPerTicket") && !j.at("maxReportPerTicket").is_null())
        j.at("maxReportPerTicket").get_to(o.max_report_per_ticket);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, RestapiCategoryLimit const& o)
{
    j = nlohmann::json{
        {"maxReportPerTicket", o.max_report_per_ticket},
        {"name", o.name}};
    if (o.extension_category.has_value())
        j["extensionCategory"] = o.extension_category.value();
}
inline void from_json(nlohmann::json const& j, RestapiCreateReasonGroupRequest& o)
{
    if (j.contains("reasonIds") && !j.at("reasonIds").is_null())
        o.reason_ids = j.at("reasonIds").get<std::vector<std::string>>();
    if (j.contains("title") && !j.at("title").is_null())
        j.at("title").get_to(o.title);
}
inline void to_json(nlohmann::json& j, RestapiCreateReasonGroupRequest const& o)
{
    j = nlohmann::json{
        {"title", o.title}};
    if (o.reason_ids.has_value())
        j["reasonIds"] = o.reason_ids.value();
}
inline void from_json(nlohmann::json const& j, RestapiCreateReasonRequest& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("groupIds") && !j.at("groupIds").is_null())
        j.at("groupIds").get_to(o.group_ids);
    if (j.contains("title") && !j.at("title").is_null())
        j.at("title").get_to(o.title);
}
inline void to_json(nlohmann::json& j, RestapiCreateReasonRequest const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"groupIds", o.group_ids},
        {"title", o.title}};
}
inline void from_json(nlohmann::json const& j, RestapiErrorResponse& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, RestapiErrorResponse const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, RestapiExtensionCategoryApiRequest& o)
{
    if (j.contains("extensionCategory") && !j.at("extensionCategory").is_null())
        j.at("extensionCategory").get_to(o.extension_category);
    if (j.contains("extensionCategoryName") && !j.at("extensionCategoryName").is_null())
        j.at("extensionCategoryName").get_to(o.extension_category_name);
    if (j.contains("serviceSource") && !j.at("serviceSource").is_null())
        j.at("serviceSource").get_to(o.service_source);
}
inline void to_json(nlohmann::json& j, RestapiExtensionCategoryApiRequest const& o)
{
    j = nlohmann::json{
        {"extensionCategory", o.extension_category},
        {"extensionCategoryName", o.extension_category_name},
        {"serviceSource", o.service_source}};
}
inline void from_json(nlohmann::json const& j, RestapiExtensionCategoryApiResponse& o)
{
    if (j.contains("extensionCategory") && !j.at("extensionCategory").is_null())
        j.at("extensionCategory").get_to(o.extension_category);
    if (j.contains("extensionCategoryName") && !j.at("extensionCategoryName").is_null())
        j.at("extensionCategoryName").get_to(o.extension_category_name);
    if (j.contains("serviceSource") && !j.at("serviceSource").is_null())
        j.at("serviceSource").get_to(o.service_source);
}
inline void to_json(nlohmann::json& j, RestapiExtensionCategoryApiResponse const& o)
{
    j = nlohmann::json{
        {"extensionCategory", o.extension_category},
        {"extensionCategoryName", o.extension_category_name},
        {"serviceSource", o.service_source}};
}
inline void from_json(nlohmann::json const& j, RestapiPagination& o)
{
    if (j.contains("first") && !j.at("first").is_null())
        j.at("first").get_to(o.first);
    if (j.contains("last") && !j.at("last").is_null())
        j.at("last").get_to(o.last);
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
}
inline void to_json(nlohmann::json& j, RestapiPagination const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, RestapiPublicReasonGroupResponse& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("title") && !j.at("title").is_null())
        j.at("title").get_to(o.title);
}
inline void to_json(nlohmann::json& j, RestapiPublicReasonGroupResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"title", o.title}};
}
inline void from_json(nlohmann::json const& j, RestapiPublicReasonResponse& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("title") && !j.at("title").is_null())
        j.at("title").get_to(o.title);
}
inline void to_json(nlohmann::json& j, RestapiPublicReasonResponse const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"title", o.title}};
}
inline void from_json(nlohmann::json const& j, RestapiReportResponse& o)
{
    if (j.contains("additionalInfo") && !j.at("additionalInfo").is_null())
        j.at("additionalInfo").get_to(o.additional_info);
    if (j.contains("category") && !j.at("category").is_null())
        j.at("category").get_to(o.category);
    if (j.contains("comment") && !j.at("comment").is_null())
        j.at("comment").get_to(o.comment);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("extensionCategory") && !j.at("extensionCategory").is_null())
        o.extension_category = j.at("extensionCategory").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("objectId") && !j.at("objectId").is_null())
        j.at("objectId").get_to(o.object_id);
    if (j.contains("objectType") && !j.at("objectType").is_null())
        j.at("objectType").get_to(o.object_type);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("reporterId") && !j.at("reporterId").is_null())
        j.at("reporterId").get_to(o.reporter_id);
    if (j.contains("ticketId") && !j.at("ticketId").is_null())
        j.at("ticketId").get_to(o.ticket_id);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, RestapiReportResponse const& o)
{
    j = nlohmann::json{
        {"additionalInfo", o.additional_info},
        {"category", o.category},
        {"comment", o.comment},
        {"createdAt", o.created_at},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"objectId", o.object_id},
        {"objectType", o.object_type},
        {"reason", o.reason},
        {"reporterId", o.reporter_id},
        {"ticketId", o.ticket_id},
        {"updatedAt", o.updated_at},
        {"userId", o.user_id}};
    if (o.extension_category.has_value())
        j["extensionCategory"] = o.extension_category.value();
}
inline void from_json(nlohmann::json const& j, RestapiSubmitReportRequest& o)
{
    if (j.contains("additionalInfo") && !j.at("additionalInfo").is_null())
        o.additional_info = j.at("additionalInfo").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("category") && !j.at("category").is_null())
        j.at("category").get_to(o.category);
    if (j.contains("comment") && !j.at("comment").is_null())
        o.comment = j.at("comment").get<std::string>();
    if (j.contains("extensionCategory") && !j.at("extensionCategory").is_null())
        o.extension_category = j.at("extensionCategory").get<std::string>();
    if (j.contains("objectId") && !j.at("objectId").is_null())
        o.object_id = j.at("objectId").get<std::string>();
    if (j.contains("objectType") && !j.at("objectType").is_null())
        o.object_type = j.at("objectType").get<std::string>();
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, RestapiSubmitReportRequest const& o)
{
    j = nlohmann::json{
        {"category", o.category},
        {"reason", o.reason},
        {"userId", o.user_id}};
    if (o.additional_info.has_value())
        j["additionalInfo"] = o.additional_info.value();
    if (o.comment.has_value())
        j["comment"] = o.comment.value();
    if (o.extension_category.has_value())
        j["extensionCategory"] = o.extension_category.value();
    if (o.object_id.has_value())
        j["objectId"] = o.object_id.value();
    if (o.object_type.has_value())
        j["objectType"] = o.object_type.value();
}
inline void from_json(nlohmann::json const& j, RestapiSubmitReportResponse& o)
{
    if (j.contains("category") && !j.at("category").is_null())
        j.at("category").get_to(o.category);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("extensionCategory") && !j.at("extensionCategory").is_null())
        o.extension_category = j.at("extensionCategory").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("objectId") && !j.at("objectId").is_null())
        j.at("objectId").get_to(o.object_id);
    if (j.contains("objectType") && !j.at("objectType").is_null())
        j.at("objectType").get_to(o.object_type);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("ticketId") && !j.at("ticketId").is_null())
        j.at("ticketId").get_to(o.ticket_id);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, RestapiSubmitReportResponse const& o)
{
    j = nlohmann::json{
        {"category", o.category},
        {"createdAt", o.created_at},
        {"namespace", o.namespace_},
        {"objectId", o.object_id},
        {"objectType", o.object_type},
        {"status", o.status},
        {"ticketId", o.ticket_id},
        {"updatedAt", o.updated_at},
        {"userId", o.user_id}};
    if (o.extension_category.has_value())
        j["extensionCategory"] = o.extension_category.value();
}
inline void from_json(nlohmann::json const& j, RestapiTicketResponse& o)
{
    if (j.contains("category") && !j.at("category").is_null())
        j.at("category").get_to(o.category);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("extensionCategory") && !j.at("extensionCategory").is_null())
        o.extension_category = j.at("extensionCategory").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("notes") && !j.at("notes").is_null())
        j.at("notes").get_to(o.notes);
    if (j.contains("objectId") && !j.at("objectId").is_null())
        j.at("objectId").get_to(o.object_id);
    if (j.contains("objectType") && !j.at("objectType").is_null())
        j.at("objectType").get_to(o.object_type);
    if (j.contains("reportsCount") && !j.at("reportsCount").is_null())
        j.at("reportsCount").get_to(o.reports_count);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, RestapiTicketResponse const& o)
{
    j = nlohmann::json{
        {"category", o.category},
        {"createdAt", o.created_at},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"notes", o.notes},
        {"objectId", o.object_id},
        {"objectType", o.object_type},
        {"reportsCount", o.reports_count},
        {"status", o.status},
        {"updatedAt", o.updated_at},
        {"userId", o.user_id}};
    if (o.extension_category.has_value())
        j["extensionCategory"] = o.extension_category.value();
}
inline void from_json(nlohmann::json const& j, RestapiTicketStatisticResponse& o)
{
    if (j.contains("moderatedCount") && !j.at("moderatedCount").is_null())
        j.at("moderatedCount").get_to(o.moderated_count);
    if (j.contains("openCount") && !j.at("openCount").is_null())
        j.at("openCount").get_to(o.open_count);
    if (j.contains("totalCount") && !j.at("totalCount").is_null())
        j.at("totalCount").get_to(o.total_count);
}
inline void to_json(nlohmann::json& j, RestapiTicketStatisticResponse const& o)
{
    j = nlohmann::json{
        {"moderatedCount", o.moderated_count},
        {"openCount", o.open_count},
        {"totalCount", o.total_count}};
}
inline void from_json(nlohmann::json const& j, RestapiUpdateReasonGroupRequest& o)
{
    if (j.contains("reasonIds") && !j.at("reasonIds").is_null())
        o.reason_ids = j.at("reasonIds").get<std::vector<std::string>>();
    if (j.contains("title") && !j.at("title").is_null())
        j.at("title").get_to(o.title);
}
inline void to_json(nlohmann::json& j, RestapiUpdateReasonGroupRequest const& o)
{
    j = nlohmann::json{
        {"title", o.title}};
    if (o.reason_ids.has_value())
        j["reasonIds"] = o.reason_ids.value();
}
inline void from_json(nlohmann::json const& j, RestapiUpdateTicketResolutionsRequest& o)
{
    if (j.contains("notes") && !j.at("notes").is_null())
        j.at("notes").get_to(o.notes);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, RestapiUpdateTicketResolutionsRequest const& o)
{
    j = nlohmann::json{
        {"notes", o.notes},
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, RestapiModerationRuleActionsRequest& o)
{
    if (j.contains("autoResolve") && !j.at("autoResolve").is_null())
        o.auto_resolve = j.at("autoResolve").get<bool>();
    if (j.contains("banAccount") && !j.at("banAccount").is_null())
        o.ban_account = j.at("banAccount").get<models::RestapiBanAccountActionRequest>();
    if (j.contains("deleteChat") && !j.at("deleteChat").is_null())
        o.delete_chat = j.at("deleteChat").get<bool>();
    if (j.contains("extensionActionIds") && !j.at("extensionActionIds").is_null())
        o.extension_action_ids = j.at("extensionActionIds").get<std::vector<std::string>>();
    if (j.contains("hideContent") && !j.at("hideContent").is_null())
        o.hide_content = j.at("hideContent").get<bool>();
}
inline void to_json(nlohmann::json& j, RestapiModerationRuleActionsRequest const& o)
{
    j = nlohmann::json{};
    if (o.auto_resolve.has_value())
        j["autoResolve"] = o.auto_resolve.value();
    if (o.ban_account.has_value())
        j["banAccount"] = o.ban_account.value();
    if (o.delete_chat.has_value())
        j["deleteChat"] = o.delete_chat.value();
    if (o.extension_action_ids.has_value())
        j["extensionActionIds"] = o.extension_action_ids.value();
    if (o.hide_content.has_value())
        j["hideContent"] = o.hide_content.value();
}
inline void from_json(nlohmann::json const& j, RestapiModerationRuleActionsResponse& o)
{
    if (j.contains("autoResolve") && !j.at("autoResolve").is_null())
        o.auto_resolve = j.at("autoResolve").get<bool>();
    if (j.contains("banAccount") && !j.at("banAccount").is_null())
        o.ban_account = j.at("banAccount").get<models::RestapiBanAccountActionResponse>();
    if (j.contains("deleteChat") && !j.at("deleteChat").is_null())
        o.delete_chat = j.at("deleteChat").get<bool>();
    if (j.contains("extensionActionIds") && !j.at("extensionActionIds").is_null())
        o.extension_action_ids = j.at("extensionActionIds").get<std::vector<std::string>>();
    if (j.contains("hideContent") && !j.at("hideContent").is_null())
        o.hide_content = j.at("hideContent").get<bool>();
}
inline void to_json(nlohmann::json& j, RestapiModerationRuleActionsResponse const& o)
{
    j = nlohmann::json{};
    if (o.auto_resolve.has_value())
        j["autoResolve"] = o.auto_resolve.value();
    if (o.ban_account.has_value())
        j["banAccount"] = o.ban_account.value();
    if (o.delete_chat.has_value())
        j["deleteChat"] = o.delete_chat.value();
    if (o.extension_action_ids.has_value())
        j["extensionActionIds"] = o.extension_action_ids.value();
    if (o.hide_content.has_value())
        j["hideContent"] = o.hide_content.value();
}
inline void from_json(nlohmann::json const& j, RestapiActionListApiResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, RestapiActionListApiResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, RestapiReportingLimit& o)
{
    if (j.contains("categoryLimits") && !j.at("categoryLimits").is_null())
        j.at("categoryLimits").get_to(o.category_limits);
    if (j.contains("timeInterval") && !j.at("timeInterval").is_null())
        j.at("timeInterval").get_to(o.time_interval);
    if (j.contains("userMaxReportPerTimeInterval") && !j.at("userMaxReportPerTimeInterval").is_null())
        j.at("userMaxReportPerTimeInterval").get_to(o.user_max_report_per_time_interval);
}
inline void to_json(nlohmann::json& j, RestapiReportingLimit const& o)
{
    j = nlohmann::json{
        {"categoryLimits", o.category_limits},
        {"timeInterval", o.time_interval},
        {"userMaxReportPerTimeInterval", o.user_max_report_per_time_interval}};
}
inline void from_json(nlohmann::json const& j, RestapiExtensionCategoryListApiResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, RestapiExtensionCategoryListApiResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, RestapiAdminReasonResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("groups") && !j.at("groups").is_null())
        o.groups = j.at("groups").get<std::vector<models::RestapiPublicReasonGroupResponse>>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("title") && !j.at("title").is_null())
        j.at("title").get_to(o.title);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, RestapiAdminReasonResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"description", o.description},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"title", o.title},
        {"updatedAt", o.updated_at}};
    if (o.groups.has_value())
        j["groups"] = o.groups.value();
}
inline void from_json(nlohmann::json const& j, RestapiReasonGroupListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, RestapiReasonGroupListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, RestapiAdminAllReasonsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, RestapiAdminAllReasonsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, RestapiUnusedReasonListResponse& o)
{
    if (j.contains("reasons") && !j.at("reasons").is_null())
        j.at("reasons").get_to(o.reasons);
}
inline void to_json(nlohmann::json& j, RestapiUnusedReasonListResponse const& o)
{
    j = nlohmann::json{
        {"reasons", o.reasons}};
}
inline void from_json(nlohmann::json const& j, RestapiPublicReasonListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, RestapiPublicReasonListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, RestapiReportListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, RestapiReportListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, RestapiTicketListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, RestapiTicketListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, RestapiModerationRuleRequest& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        o.action = j.at("action").get<std::string>();
    if (j.contains("actions") && !j.at("actions").is_null())
        o.actions = j.at("actions").get<models::RestapiModerationRuleActionsRequest>();
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("category") && !j.at("category").is_null())
        j.at("category").get_to(o.category);
    if (j.contains("extensionCategory") && !j.at("extensionCategory").is_null())
        o.extension_category = j.at("extensionCategory").get<std::string>();
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("threshold") && !j.at("threshold").is_null())
        j.at("threshold").get_to(o.threshold);
}
inline void to_json(nlohmann::json& j, RestapiModerationRuleRequest const& o)
{
    j = nlohmann::json{
        {"active", o.active},
        {"category", o.category},
        {"reason", o.reason},
        {"threshold", o.threshold}};
    if (o.action.has_value())
        j["action"] = o.action.value();
    if (o.actions.has_value())
        j["actions"] = o.actions.value();
    if (o.extension_category.has_value())
        j["extensionCategory"] = o.extension_category.value();
}
inline void from_json(nlohmann::json const& j, RestapiModerationRuleResponse& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        o.action = j.at("action").get<std::string>();
    if (j.contains("actions") && !j.at("actions").is_null())
        j.at("actions").get_to(o.actions);
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("category") && !j.at("category").is_null())
        j.at("category").get_to(o.category);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("extensionCategory") && !j.at("extensionCategory").is_null())
        o.extension_category = j.at("extensionCategory").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("threshold") && !j.at("threshold").is_null())
        j.at("threshold").get_to(o.threshold);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RestapiModerationRuleResponse const& o)
{
    j = nlohmann::json{
        {"actions", o.actions},
        {"active", o.active},
        {"category", o.category},
        {"createdAt", o.created_at},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"reason", o.reason},
        {"threshold", o.threshold}};
    if (o.action.has_value())
        j["action"] = o.action.value();
    if (o.extension_category.has_value())
        j["extensionCategory"] = o.extension_category.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RestapiConfigResponse& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("reportingLimit") && !j.at("reportingLimit").is_null())
        j.at("reportingLimit").get_to(o.reporting_limit);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, RestapiConfigResponse const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"reportingLimit", o.reporting_limit},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, RestapiAdminReasonListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, RestapiAdminReasonListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, RestapiReasonGroupResponse& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("reasons") && !j.at("reasons").is_null())
        o.reasons = j.at("reasons").get<std::vector<models::RestapiAdminReasonResponse>>();
    if (j.contains("title") && !j.at("title").is_null())
        j.at("title").get_to(o.title);
}
inline void to_json(nlohmann::json& j, RestapiReasonGroupResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"title", o.title}};
    if (o.reasons.has_value())
        j["reasons"] = o.reasons.value();
}
inline void from_json(nlohmann::json const& j, RestapiModerationRulesList& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, RestapiModerationRulesList const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}

} // namespace accelbyte::reporting::models

#endif // !ACCELBYTE_REPORTING_MODELS_H_