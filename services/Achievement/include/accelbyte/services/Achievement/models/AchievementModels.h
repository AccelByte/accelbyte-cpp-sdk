// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_ACHIEVEMENT_MODELS_H_
#define ACCELBYTE_ACHIEVEMENT_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::achievement::models {

/// Request body for updating an achievement's display order.
struct ModelsAchievementOrderUpdateRequest {
    /// New list order for the achievement.
    int32_t target_order;
};
/// Summary counts for achievements in a collection.
struct ModelsAdditionalInfo {
    /// Total number of achievements.
    int64_t number_of_achievements;
    /// Number of achievements hidden from view.
    int64_t number_of_hidden_achievements;
    /// Number of achievements that are visible.
    int64_t number_of_visible_achievements;
};
struct ModelsBatchQueryUserAchievementRequest {
    std::vector<std::string> codes;
    int32_t status;
};
/// Request body for bulk achievement unlock.
struct ModelsBulkUnlockAchievementRequest {
    /// Achievement codes to unlock.
    std::vector<std::string> achievement_codes;
};
/// Contribution details for a user's progress toward a global achievement.
struct ModelsContributorResponse {
    /// Unique code for the contributed global achievement.
    std::string achievement_code;
    /// Amount of progress the user has contributed to the global achievement.
    double contributed_value;
    /// Timestamp marking contribution record creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Unique identifier for the contribution record.
    std::string id;
    /// Namespace the contribution belongs to.
    std::string namespace_;
    /// Timestamp when the contribution record was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
    /// Unique identifier for the contributing user.
    std::string user_id;
};
/// Detailed error information returned for a failed operation.
struct ModelsErrorDetails {
    /// Numeric error code for the failure.
    int32_t error_code;
    /// Human-readable explanation of the failure.
    std::string error_message;
    /// Reference identifier returned by the third-party platform.
    std::optional<std::string> third_party_reference_id;
};
/// Global achievement data returned for a user or namespace query.
struct ModelsGlobalAchievementResponse {
    /// Timestamp marking when a user completed the global achievement, if available.
    std::optional<std::string> achieved_at;
    /// Unique code that identifies the global achievement.
    std::string achievement_code;
    /// Timestamp marking global achievement record creation.
    std::string created_at;
    /// Unique identifier for the global achievement record.
    std::string id;
    /// Most recent contribution value recorded toward the global achievement.
    double latest_value;
    /// Localized display names for the global achievement keyed by language code.
    std::map<std::string, std::string> name;
    /// Namespace that owns the global achievement.
    std::string namespace_;
    /// Current status of the global achievement.
    int32_t status;
    /// Timestamp when the global achievement record was last updated, if available.
    std::optional<std::string> updated_at;
};
/// Icon metadata used to render achievement imagery.
struct ModelsIcon {
    /// Identifier for the icon asset.
    std::string slug;
    /// Absolute URL where clients can retrieve the icon asset.
    std::string url;
};
/// Payload details attached to a PlayStation Network event.
struct ModelsPSNEventData {
    /// Name of the event emitted by the platform.
    std::string event_name;
    /// Event-specific attributes included with the event data.
    std::map<std::string, nlohmann::json> properties;
};
/// Pagination cursors for navigating through a result set.
struct ModelsPagination {
    /// Cursor or token for retrieving the next page of results.
    std::string next;
    /// Cursor or token for retrieving the previous page of results.
    std::string previous;
};
/// Tag metadata returned by tag listing endpoints.
struct ModelsTagResponse {
    /// Timestamp marking tag creation.
    std::string created_at;
    /// Tag name.
    std::string name;
    /// Namespace that owns the tag.
    std::string namespace_;
};
/// Achievement progress data for a specific user.
struct ModelsUserAchievementResponse {
    /// Timestamp when the user achieved the achievement.
    std::string achieved_at;
    /// Unique code that identifies the achievement.
    std::string achievement_code;
    /// Unique identifier for the user achievement record.
    std::string id;
    /// Most recent progress value recorded for the user.
    double latest_value;
    /// Localized display names for the achievement keyed by language code.
    std::map<std::string, std::string> name;
    /// Current status of the user's achievement progress.
    int32_t status;
};
/// Contribution data for a user's progress toward a global achievement.
struct ModelsUserContributionResponse {
    /// Unique code that identifies the global achievement.
    std::string achievement_code;
    /// Whether the user can claim the reward for the global achievement.
    bool can_claim_reward;
    /// Amount the user has contributed toward the global achievement.
    double contributed_value;
    /// Unique identifier for the user contribution record.
    std::string id;
    /// Name is achievement name
    std::map<std::string, std::string> name;
    /// Namespace that owns the global achievement.
    std::string namespace_;
    /// Unique identifier of the user who made the contribution.
    std::string user_id;
};
/// Standard error response returned by the service.
struct ResponseError {
    /// Numeric error code for the failure.
    int32_t error_code;
    /// Human-readable explanation of the failure.
    std::string error_message;
};
/// Summary of the results from importing achievement configuration data.
struct ServiceImportConfigResponse {
    /// Configuration entries that failed to import.
    std::vector<std::string> failed_configs;
    /// Configuration entries the import process skipped.
    std::vector<std::string> ignored_configs;
    /// Configuration entries created during import.
    std::vector<std::string> new_configs;
    /// Configuration entries replaced during import.
    std::vector<std::string> replaced_configs;
};
/// Result for an individual achievement in a bulk unlock request.
struct ModelsBulkUnlockAchievementResponse {
    /// Unique code for the achievement.
    std::string achievement_code;
    std::optional<models::ModelsErrorDetails> error_detail;
    /// Whether the achievement unlock succeeded.
    bool success;
};
/// Result returned for an individual PlayStation Network event submission.
struct ModelsPSNEventResult {
    std::optional<models::ModelsErrorDetails> error_detail;
    /// Whether the service processed the event successfully.
    bool is_success;
    /// Third-party platform identifier for the user associated with the event.
    std::string third_party_user_id;
};
/// Request body for creating an achievement, including localized text, progression settings, icons, and tags.
struct ModelsAchievementRequest {
    /// Unique code for the achievement.
    std::string achievement_code;
    /// Custom key-value attributes for the achievement.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Default language used for localized achievement text.
    std::string default_language;
    /// Localized achievement descriptions keyed by language code.
    std::map<std::string, std::string> description;
    /// Whether the achievement applies globally across users.
    std::optional<bool> global;
    /// Progress value required to unlock the achievement.
    double goal_value;
    /// Whether the achievement stays hidden until someone reveals it.
    bool hidden;
    /// Whether the service tracks progress toward the achievement incrementally.
    bool incremental;
    /// Icons shown while the achievement is still locked.
    std::vector<models::ModelsIcon> locked_icons;
    /// Localized achievement names keyed by language code.
    std::map<std::string, std::string> name;
    /// Statistic code used to track incremental progress.
    std::string stat_code;
    /// Tags associated with the achievement.
    std::vector<std::string> tags;
    /// Icons shown after someone unlocks the achievement.
    std::vector<models::ModelsIcon> unlocked_icons;
};
/// Achievement details, including localized text, progression settings, and icon metadata.
struct ModelsAchievementResponse {
    /// Unique code for the achievement.
    std::string achievement_code;
    /// Timestamp marking achievement creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Custom key-value attributes for the achievement.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Default language used for localized achievement text.
    std::string default_language;
    /// Localized achievement descriptions keyed by language code.
    std::map<std::string, std::string> description;
    /// Whether the achievement applies globally across users.
    bool global;
    /// Progress value required to unlock the achievement.
    std::optional<double> goal_value;
    /// Whether the achievement stays hidden until someone reveals it.
    bool hidden;
    /// Whether the service tracks progress toward the achievement incrementally.
    bool incremental;
    /// Display order of the achievement in achievement lists.
    int32_t list_order;
    /// Icons shown while the achievement is still locked.
    std::vector<models::ModelsIcon> locked_icons;
    /// Localized achievement names keyed by language code.
    std::map<std::string, std::string> name;
    /// Namespace the achievement belongs to.
    std::string namespace_;
    /// Statistic code used to track incremental progress.
    std::optional<std::string> stat_code;
    /// Achievement progression status.
    std::optional<std::string> status;
    /// Tags associated with the achievement.
    std::vector<std::string> tags;
    /// Icons shown after someone unlocks the achievement.
    std::vector<models::ModelsIcon> unlocked_icons;
    /// Timestamp when the achievement was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Request body for updating an achievement's localized text, progression settings, icons, and tags.
struct ModelsAchievementUpdateRequest {
    /// Custom key-value attributes for the achievement.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Default language used for localized achievement text.
    std::string default_language;
    /// Localized achievement descriptions keyed by language code.
    std::map<std::string, std::string> description;
    /// Whether the achievement applies globally across users.
    std::optional<bool> global;
    /// Progress value required to unlock the achievement.
    double goal_value;
    /// Whether the achievement stays hidden until someone reveals it.
    bool hidden;
    /// Whether the service tracks progress toward the achievement incrementally.
    bool incremental;
    /// Icons shown while the achievement is still locked.
    std::vector<models::ModelsIcon> locked_icons;
    /// Localized achievement names keyed by language code.
    std::map<std::string, std::string> name;
    /// Statistic code used to track incremental progress.
    std::string stat_code;
    /// Tags associated with the achievement.
    std::vector<std::string> tags;
    /// Icons shown after someone unlocks the achievement.
    std::vector<models::ModelsIcon> unlocked_icons;
};
/// Public achievement data returned by achievement query endpoints.
struct ModelsPublicAchievementResponse {
    /// Unique code that identifies the achievement.
    std::string achievement_code;
    /// Timestamp marking achievement creation.
    std::string created_at;
    /// Custom metadata attached to the achievement.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Display description of the achievement.
    std::string description;
    /// Whether the achievement applies globally across users.
    bool global;
    /// Target value required to complete the achievement when incremental progress applies.
    std::optional<double> goal_value;
    /// Whether the achievement stays hidden until someone unlocks or reveals it.
    bool hidden;
    /// Whether the service accumulates progress toward the achievement over time.
    bool incremental;
    /// Sort order used when listing achievements.
    int32_t list_order;
    /// Icon variants shown while the achievement is still locked.
    std::vector<models::ModelsIcon> locked_icons;
    /// Display name of the achievement.
    std::string name;
    /// Namespace that owns the achievement.
    std::string namespace_;
    /// Statistic code used to track progress for the achievement.
    std::optional<std::string> stat_code;
    /// Achievement progression status.
    std::optional<std::string> status;
    /// Tags associated with the achievement.
    std::vector<std::string> tags;
    /// Icon variants shown after someone unlocks the achievement.
    std::vector<models::ModelsIcon> unlocked_icons;
    /// Timestamp when the achievement was last updated.
    std::string updated_at;
};
/// PlayStation Network event submitted for bulk processing.
struct ModelsPSNEvent {
    /// Timestamp when the event occurred.
    std::string date_time;
    models::ModelsPSNEventData event_data;
    /// Unique identifier for the event.
    std::string event_id;
    /// Version of the event data schema.
    std::string version;
};
/// Paginated list of contributor records.
struct ModelsPaginatedContributorResponse {
    /// Contributor records returned for the current page.
    std::vector<models::ModelsContributorResponse> data;
    models::ModelsPagination paging;
};
/// Paginated list of global achievement records.
struct ModelsPaginatedGlobalAchievementResponse {
    /// Global achievement records returned for the current page.
    std::vector<models::ModelsGlobalAchievementResponse> data;
    models::ModelsPagination paging;
};
/// Paginated list of tag records.
struct ModelsPaginatedTagResponse {
    /// Tag records returned for the current page.
    std::vector<models::ModelsTagResponse> data;
    models::ModelsPagination paging;
};
/// Paginated list of user achievement records.
struct ModelsPaginatedUserAchievementResponse {
    models::ModelsAdditionalInfo count_info;
    /// User achievement records returned for the current page.
    std::vector<models::ModelsUserAchievementResponse> data;
    models::ModelsPagination paging;
};
/// Paginated list of user contribution records.
struct ModelsPaginatedUserContributionResponse {
    /// User contribution records returned for the current page.
    std::vector<models::ModelsUserContributionResponse> data;
    models::ModelsPagination paging;
};
/// Result returned for a bulk PSN event creation request.
struct ModelsBulkCreatePSNEventResponse {
    /// Results for each PSN event in the bulk request.
    std::vector<models::ModelsPSNEventResult> data;
};
/// Paginated list of achievement records.
struct ModelsPaginatedAchievementResponse {
    /// Achievement records returned for the current page.
    std::vector<models::ModelsAchievementResponse> data;
    models::ModelsPagination paging;
};
/// Paginated public achievement response.
struct ModelsPublicAchievementsResponse {
    /// Public achievement records returned for the current page.
    std::vector<models::ModelsPublicAchievementResponse> data;
    models::ModelsPagination paging;
};
/// PSN event data linked to a game user and third-party user account.
struct ModelsCreatePSNEvent {
    /// PSN events to submit for the user.
    std::vector<models::ModelsPSNEvent> events;
    /// Third-party user identifier associated with the PSN account.
    std::string third_party_user_id;
    /// Unique identifier for the game user.
    std::string user_id;
};
/// Request body for bulk PSN event creation.
struct ModelsBulkCreatePSNEvents {
    /// PSN events to create in the bulk request.
    std::vector<models::ModelsCreatePSNEvent> data;
};

inline void from_json(nlohmann::json const& j, ModelsAchievementOrderUpdateRequest& o)
{
    if (j.contains("targetOrder") && !j.at("targetOrder").is_null())
        j.at("targetOrder").get_to(o.target_order);
}
inline void to_json(nlohmann::json& j, ModelsAchievementOrderUpdateRequest const& o)
{
    j = nlohmann::json{
        {"targetOrder", o.target_order}};
}
inline void from_json(nlohmann::json const& j, ModelsAdditionalInfo& o)
{
    if (j.contains("numberOfAchievements") && !j.at("numberOfAchievements").is_null())
        j.at("numberOfAchievements").get_to(o.number_of_achievements);
    if (j.contains("numberOfHiddenAchievements") && !j.at("numberOfHiddenAchievements").is_null())
        j.at("numberOfHiddenAchievements").get_to(o.number_of_hidden_achievements);
    if (j.contains("numberOfVisibleAchievements") && !j.at("numberOfVisibleAchievements").is_null())
        j.at("numberOfVisibleAchievements").get_to(o.number_of_visible_achievements);
}
inline void to_json(nlohmann::json& j, ModelsAdditionalInfo const& o)
{
    j = nlohmann::json{
        {"numberOfAchievements", o.number_of_achievements},
        {"numberOfHiddenAchievements", o.number_of_hidden_achievements},
        {"numberOfVisibleAchievements", o.number_of_visible_achievements}};
}
inline void from_json(nlohmann::json const& j, ModelsBatchQueryUserAchievementRequest& o)
{
    if (j.contains("codes") && !j.at("codes").is_null())
        j.at("codes").get_to(o.codes);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelsBatchQueryUserAchievementRequest const& o)
{
    j = nlohmann::json{
        {"codes", o.codes},
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUnlockAchievementRequest& o)
{
    if (j.contains("achievementCodes") && !j.at("achievementCodes").is_null())
        j.at("achievementCodes").get_to(o.achievement_codes);
}
inline void to_json(nlohmann::json& j, ModelsBulkUnlockAchievementRequest const& o)
{
    j = nlohmann::json{
        {"achievementCodes", o.achievement_codes}};
}
inline void from_json(nlohmann::json const& j, ModelsContributorResponse& o)
{
    if (j.contains("achievementCode") && !j.at("achievementCode").is_null())
        j.at("achievementCode").get_to(o.achievement_code);
    if (j.contains("contributedValue") && !j.at("contributedValue").is_null())
        j.at("contributedValue").get_to(o.contributed_value);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsContributorResponse const& o)
{
    j = nlohmann::json{
        {"achievementCode", o.achievement_code},
        {"contributedValue", o.contributed_value},
        {"createdAt", o.created_at},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, ModelsErrorDetails& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("thirdPartyReferenceId") && !j.at("thirdPartyReferenceId").is_null())
        o.third_party_reference_id = j.at("thirdPartyReferenceId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsErrorDetails const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
    if (o.third_party_reference_id.has_value())
        j["thirdPartyReferenceId"] = o.third_party_reference_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsGlobalAchievementResponse& o)
{
    if (j.contains("achievedAt") && !j.at("achievedAt").is_null())
        o.achieved_at = j.at("achievedAt").get<std::string>();
    if (j.contains("achievementCode") && !j.at("achievementCode").is_null())
        j.at("achievementCode").get_to(o.achievement_code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("latestValue") && !j.at("latestValue").is_null())
        j.at("latestValue").get_to(o.latest_value);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsGlobalAchievementResponse const& o)
{
    j = nlohmann::json{
        {"achievementCode", o.achievement_code},
        {"createdAt", o.created_at},
        {"id", o.id},
        {"latestValue", o.latest_value},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"status", o.status}};
    if (o.achieved_at.has_value())
        j["achievedAt"] = o.achieved_at.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, ModelsIcon& o)
{
    if (j.contains("slug") && !j.at("slug").is_null())
        j.at("slug").get_to(o.slug);
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ModelsIcon const& o)
{
    j = nlohmann::json{
        {"slug", o.slug},
        {"url", o.url}};
}
inline void from_json(nlohmann::json const& j, ModelsPSNEventData& o)
{
    if (j.contains("eventName") && !j.at("eventName").is_null())
        j.at("eventName").get_to(o.event_name);
    if (j.contains("properties") && !j.at("properties").is_null())
        j.at("properties").get_to(o.properties);
}
inline void to_json(nlohmann::json& j, ModelsPSNEventData const& o)
{
    j = nlohmann::json{
        {"eventName", o.event_name},
        {"properties", o.properties}};
}
inline void from_json(nlohmann::json const& j, ModelsPagination& o)
{
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
}
inline void to_json(nlohmann::json& j, ModelsPagination const& o)
{
    j = nlohmann::json{
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsTagResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, ModelsTagResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"name", o.name},
        {"namespace", o.namespace_}};
}
inline void from_json(nlohmann::json const& j, ModelsUserAchievementResponse& o)
{
    if (j.contains("achievedAt") && !j.at("achievedAt").is_null())
        j.at("achievedAt").get_to(o.achieved_at);
    if (j.contains("achievementCode") && !j.at("achievementCode").is_null())
        j.at("achievementCode").get_to(o.achievement_code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("latestValue") && !j.at("latestValue").is_null())
        j.at("latestValue").get_to(o.latest_value);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelsUserAchievementResponse const& o)
{
    j = nlohmann::json{
        {"achievedAt", o.achieved_at},
        {"achievementCode", o.achievement_code},
        {"id", o.id},
        {"latestValue", o.latest_value},
        {"name", o.name},
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ModelsUserContributionResponse& o)
{
    if (j.contains("achievementCode") && !j.at("achievementCode").is_null())
        j.at("achievementCode").get_to(o.achievement_code);
    if (j.contains("canClaimReward") && !j.at("canClaimReward").is_null())
        j.at("canClaimReward").get_to(o.can_claim_reward);
    if (j.contains("contributedValue") && !j.at("contributedValue").is_null())
        j.at("contributedValue").get_to(o.contributed_value);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUserContributionResponse const& o)
{
    j = nlohmann::json{
        {"achievementCode", o.achievement_code},
        {"canClaimReward", o.can_claim_reward},
        {"contributedValue", o.contributed_value},
        {"id", o.id},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ResponseError& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, ResponseError const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, ServiceImportConfigResponse& o)
{
    if (j.contains("failedConfigs") && !j.at("failedConfigs").is_null())
        j.at("failedConfigs").get_to(o.failed_configs);
    if (j.contains("ignoredConfigs") && !j.at("ignoredConfigs").is_null())
        j.at("ignoredConfigs").get_to(o.ignored_configs);
    if (j.contains("newConfigs") && !j.at("newConfigs").is_null())
        j.at("newConfigs").get_to(o.new_configs);
    if (j.contains("replacedConfigs") && !j.at("replacedConfigs").is_null())
        j.at("replacedConfigs").get_to(o.replaced_configs);
}
inline void to_json(nlohmann::json& j, ServiceImportConfigResponse const& o)
{
    j = nlohmann::json{
        {"failedConfigs", o.failed_configs},
        {"ignoredConfigs", o.ignored_configs},
        {"newConfigs", o.new_configs},
        {"replacedConfigs", o.replaced_configs}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUnlockAchievementResponse& o)
{
    if (j.contains("achievementCode") && !j.at("achievementCode").is_null())
        j.at("achievementCode").get_to(o.achievement_code);
    if (j.contains("errorDetail") && !j.at("errorDetail").is_null())
        o.error_detail = j.at("errorDetail").get<models::ModelsErrorDetails>();
    if (j.contains("success") && !j.at("success").is_null())
        j.at("success").get_to(o.success);
}
inline void to_json(nlohmann::json& j, ModelsBulkUnlockAchievementResponse const& o)
{
    j = nlohmann::json{
        {"achievementCode", o.achievement_code},
        {"success", o.success}};
    if (o.error_detail.has_value())
        j["errorDetail"] = o.error_detail.value();
}
inline void from_json(nlohmann::json const& j, ModelsPSNEventResult& o)
{
    if (j.contains("errorDetail") && !j.at("errorDetail").is_null())
        o.error_detail = j.at("errorDetail").get<models::ModelsErrorDetails>();
    if (j.contains("isSuccess") && !j.at("isSuccess").is_null())
        j.at("isSuccess").get_to(o.is_success);
    if (j.contains("thirdPartyUserId") && !j.at("thirdPartyUserId").is_null())
        j.at("thirdPartyUserId").get_to(o.third_party_user_id);
}
inline void to_json(nlohmann::json& j, ModelsPSNEventResult const& o)
{
    j = nlohmann::json{
        {"isSuccess", o.is_success},
        {"thirdPartyUserId", o.third_party_user_id}};
    if (o.error_detail.has_value())
        j["errorDetail"] = o.error_detail.value();
}
inline void from_json(nlohmann::json const& j, ModelsAchievementRequest& o)
{
    if (j.contains("achievementCode") && !j.at("achievementCode").is_null())
        j.at("achievementCode").get_to(o.achievement_code);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("defaultLanguage") && !j.at("defaultLanguage").is_null())
        j.at("defaultLanguage").get_to(o.default_language);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("global") && !j.at("global").is_null())
        o.global = j.at("global").get<bool>();
    if (j.contains("goalValue") && !j.at("goalValue").is_null())
        j.at("goalValue").get_to(o.goal_value);
    if (j.contains("hidden") && !j.at("hidden").is_null())
        j.at("hidden").get_to(o.hidden);
    if (j.contains("incremental") && !j.at("incremental").is_null())
        j.at("incremental").get_to(o.incremental);
    if (j.contains("lockedIcons") && !j.at("lockedIcons").is_null())
        j.at("lockedIcons").get_to(o.locked_icons);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("unlockedIcons") && !j.at("unlockedIcons").is_null())
        j.at("unlockedIcons").get_to(o.unlocked_icons);
}
inline void to_json(nlohmann::json& j, ModelsAchievementRequest const& o)
{
    j = nlohmann::json{
        {"achievementCode", o.achievement_code},
        {"defaultLanguage", o.default_language},
        {"description", o.description},
        {"goalValue", o.goal_value},
        {"hidden", o.hidden},
        {"incremental", o.incremental},
        {"lockedIcons", o.locked_icons},
        {"name", o.name},
        {"statCode", o.stat_code},
        {"tags", o.tags},
        {"unlockedIcons", o.unlocked_icons}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.global.has_value())
        j["global"] = o.global.value();
}
inline void from_json(nlohmann::json const& j, ModelsAchievementResponse& o)
{
    if (j.contains("achievementCode") && !j.at("achievementCode").is_null())
        j.at("achievementCode").get_to(o.achievement_code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("defaultLanguage") && !j.at("defaultLanguage").is_null())
        j.at("defaultLanguage").get_to(o.default_language);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("global") && !j.at("global").is_null())
        j.at("global").get_to(o.global);
    if (j.contains("goalValue") && !j.at("goalValue").is_null())
        o.goal_value = j.at("goalValue").get<double>();
    if (j.contains("hidden") && !j.at("hidden").is_null())
        j.at("hidden").get_to(o.hidden);
    if (j.contains("incremental") && !j.at("incremental").is_null())
        j.at("incremental").get_to(o.incremental);
    if (j.contains("listOrder") && !j.at("listOrder").is_null())
        j.at("listOrder").get_to(o.list_order);
    if (j.contains("lockedIcons") && !j.at("lockedIcons").is_null())
        j.at("lockedIcons").get_to(o.locked_icons);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        o.stat_code = j.at("statCode").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("unlockedIcons") && !j.at("unlockedIcons").is_null())
        j.at("unlockedIcons").get_to(o.unlocked_icons);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsAchievementResponse const& o)
{
    j = nlohmann::json{
        {"achievementCode", o.achievement_code},
        {"createdAt", o.created_at},
        {"defaultLanguage", o.default_language},
        {"description", o.description},
        {"global", o.global},
        {"hidden", o.hidden},
        {"incremental", o.incremental},
        {"listOrder", o.list_order},
        {"lockedIcons", o.locked_icons},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"tags", o.tags},
        {"unlockedIcons", o.unlocked_icons},
        {"updatedAt", o.updated_at}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.goal_value.has_value())
        j["goalValue"] = o.goal_value.value();
    if (o.stat_code.has_value())
        j["statCode"] = o.stat_code.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
}
inline void from_json(nlohmann::json const& j, ModelsAchievementUpdateRequest& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("defaultLanguage") && !j.at("defaultLanguage").is_null())
        j.at("defaultLanguage").get_to(o.default_language);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("global") && !j.at("global").is_null())
        o.global = j.at("global").get<bool>();
    if (j.contains("goalValue") && !j.at("goalValue").is_null())
        j.at("goalValue").get_to(o.goal_value);
    if (j.contains("hidden") && !j.at("hidden").is_null())
        j.at("hidden").get_to(o.hidden);
    if (j.contains("incremental") && !j.at("incremental").is_null())
        j.at("incremental").get_to(o.incremental);
    if (j.contains("lockedIcons") && !j.at("lockedIcons").is_null())
        j.at("lockedIcons").get_to(o.locked_icons);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("unlockedIcons") && !j.at("unlockedIcons").is_null())
        j.at("unlockedIcons").get_to(o.unlocked_icons);
}
inline void to_json(nlohmann::json& j, ModelsAchievementUpdateRequest const& o)
{
    j = nlohmann::json{
        {"defaultLanguage", o.default_language},
        {"description", o.description},
        {"goalValue", o.goal_value},
        {"hidden", o.hidden},
        {"incremental", o.incremental},
        {"lockedIcons", o.locked_icons},
        {"name", o.name},
        {"statCode", o.stat_code},
        {"tags", o.tags},
        {"unlockedIcons", o.unlocked_icons}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.global.has_value())
        j["global"] = o.global.value();
}
inline void from_json(nlohmann::json const& j, ModelsPublicAchievementResponse& o)
{
    if (j.contains("achievementCode") && !j.at("achievementCode").is_null())
        j.at("achievementCode").get_to(o.achievement_code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("global") && !j.at("global").is_null())
        j.at("global").get_to(o.global);
    if (j.contains("goalValue") && !j.at("goalValue").is_null())
        o.goal_value = j.at("goalValue").get<double>();
    if (j.contains("hidden") && !j.at("hidden").is_null())
        j.at("hidden").get_to(o.hidden);
    if (j.contains("incremental") && !j.at("incremental").is_null())
        j.at("incremental").get_to(o.incremental);
    if (j.contains("listOrder") && !j.at("listOrder").is_null())
        j.at("listOrder").get_to(o.list_order);
    if (j.contains("lockedIcons") && !j.at("lockedIcons").is_null())
        j.at("lockedIcons").get_to(o.locked_icons);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        o.stat_code = j.at("statCode").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("unlockedIcons") && !j.at("unlockedIcons").is_null())
        j.at("unlockedIcons").get_to(o.unlocked_icons);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsPublicAchievementResponse const& o)
{
    j = nlohmann::json{
        {"achievementCode", o.achievement_code},
        {"createdAt", o.created_at},
        {"description", o.description},
        {"global", o.global},
        {"hidden", o.hidden},
        {"incremental", o.incremental},
        {"listOrder", o.list_order},
        {"lockedIcons", o.locked_icons},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"tags", o.tags},
        {"unlockedIcons", o.unlocked_icons},
        {"updatedAt", o.updated_at}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.goal_value.has_value())
        j["goalValue"] = o.goal_value.value();
    if (o.stat_code.has_value())
        j["statCode"] = o.stat_code.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
}
inline void from_json(nlohmann::json const& j, ModelsPSNEvent& o)
{
    if (j.contains("dateTime") && !j.at("dateTime").is_null())
        j.at("dateTime").get_to(o.date_time);
    if (j.contains("eventData") && !j.at("eventData").is_null())
        j.at("eventData").get_to(o.event_data);
    if (j.contains("eventId") && !j.at("eventId").is_null())
        j.at("eventId").get_to(o.event_id);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ModelsPSNEvent const& o)
{
    j = nlohmann::json{
        {"dateTime", o.date_time},
        {"eventData", o.event_data},
        {"eventId", o.event_id},
        {"version", o.version}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedContributorResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedContributorResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedGlobalAchievementResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedGlobalAchievementResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedTagResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedTagResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedUserAchievementResponse& o)
{
    if (j.contains("countInfo") && !j.at("countInfo").is_null())
        j.at("countInfo").get_to(o.count_info);
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedUserAchievementResponse const& o)
{
    j = nlohmann::json{
        {"countInfo", o.count_info},
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedUserContributionResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedUserContributionResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkCreatePSNEventResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkCreatePSNEventResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedAchievementResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedAchievementResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPublicAchievementsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPublicAchievementsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsCreatePSNEvent& o)
{
    if (j.contains("events") && !j.at("events").is_null())
        j.at("events").get_to(o.events);
    if (j.contains("thirdPartyUserId") && !j.at("thirdPartyUserId").is_null())
        j.at("thirdPartyUserId").get_to(o.third_party_user_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsCreatePSNEvent const& o)
{
    j = nlohmann::json{
        {"events", o.events},
        {"thirdPartyUserId", o.third_party_user_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkCreatePSNEvents& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkCreatePSNEvents const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}

} // namespace accelbyte::achievement::models

#endif // !ACCELBYTE_ACHIEVEMENT_MODELS_H_