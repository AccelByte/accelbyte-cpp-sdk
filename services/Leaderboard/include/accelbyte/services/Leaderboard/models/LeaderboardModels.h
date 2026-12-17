// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEADERBOARD_MODELS_H_
#define ACCELBYTE_LEADERBOARD_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::leaderboard::models {

/// Request body for archiving leaderboard ranking data.
struct ModelsArchiveLeaderboardReq {
    /// Leaderboard codes identifying the leaderboards to archive.
    std::vector<std::string> leaderboard_codes;
    /// Number of ranking records to archive per leaderboard.
    int64_t limit;
    /// Slug identifying the archive destination.
    std::string slug;
};
/// Response containing a signed URL for downloading archived leaderboard ranking data.
struct ModelsArchiveLeaderboardSignedURLResponse {
    /// Human-readable unique code identifying the leaderboard.
    std::string leaderboard_code;
    /// Pre-signed URL for downloading the archived ranking data.
    std::string url;
};
/// Request body for bulk retrieval of user rankings by user ID.
struct ModelsBulkUserIDsRequest {
    /// List of AccelByte user IDs to retrieve rankings for.
    std::vector<std::string> user_ids;
};
struct ModelsCycleInfo {
    int32_t version;
};
/// Configuration for the daily leaderboard reset schedule.
struct ModelsDailyConfig {
    /// Time of day when the daily leaderboard resets. Format: ISO 8601.
    std::string reset_time;
};
/// Entry for a leaderboard the bulk delete operation could not remove, with an error reason.
struct ModelsDeleteBulkLeaderboardFailedResp {
    /// Error message explaining why the leaderboard deletion failed.
    std::string error;
    /// Human-readable unique code identifying the leaderboard the delete operation failed on.
    std::string leaderboard_code;
};
/// Details of a leaderboard that was successfully deleted in a bulk delete operation.
struct ModelsDeleteBulkLeaderboardSuccessResp {
    /// Human-readable unique code identifying the leaderboard the delete operation removed.
    std::string leaderboard_code;
};
/// Request body for a bulk leaderboard delete operation.
struct ModelsDeleteBulkLeaderboardsReq {
    /// Leaderboard codes identifying the leaderboards to delete.
    std::vector<std::string> leaderboard_codes;
};
/// Leaderboard configuration fields visible to the public, including the code, name, icon, and stat code.
struct ModelsGetLeaderboardConfigPublicRespV1 {
    /// URL of the leaderboard icon image.
    std::string icon_url;
    /// Human-readable unique code identifying the leaderboard.
    std::string leaderboard_code;
    /// Display name of the leaderboard.
    std::string name;
    /// Stat code used to compute leaderboard rankings.
    std::string stat_code;
};
/// A user's leaderboard visibility setting.
struct ModelsGetUserVisibilityResponse {
    /// Game namespace.
    std::string namespace_;
    /// AccelByte user ID.
    std::string user_id;
    /// Whether the user appears on the leaderboard. When false, the leaderboard hides the user's ranking from public views.
    bool visibility;
};
/// Request body for creating a leaderboard configuration (v3).
struct ModelsLeaderboardConfigReq {
    /// Whether to track all-time rankings for this leaderboard.
    bool all_time;
    /// IDs of ranking cycles to associate with this leaderboard.
    std::optional<std::vector<std::string>> cycle_ids;
    /// Whether to sort rankings in descending order (highest score first).
    bool descending;
    std::optional<std::string> description;
    /// flag to enable server-side filtering for hidden user.
    std::optional<bool> enable_server_hidden_filter;
    /// URL of the leaderboard icon image.
    std::optional<std::string> icon_url;
    /// Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    std::string leaderboard_code;
    /// Display name of the leaderboard.
    std::string name;
    /// Stat code used to compute leaderboard rankings.
    std::string stat_code;
};
/// Configuration for the monthly leaderboard reset schedule.
struct ModelsMonthlyConfig {
    /// Day of the month when the monthly leaderboard resets (1–31).
    int64_t reset_date;
    /// Time of day when the monthly leaderboard resets. Format: ISO 8601.
    std::string reset_time;
};
/// Cursor-based pagination links for navigating result sets.
struct ModelsPagination {
    /// URL of the first page of results.
    std::string first;
    /// URL of the last page of results.
    std::string last;
    /// URL of the next page of results. Empty when on the last page.
    std::string next;
    /// URL of the previous page of results. Empty when on the first page.
    std::string previous;
};
/// Cursor-based pagination links for navigating result sets.
struct ModelsPaginationV1 {
    /// URL of the first page of results.
    std::string first;
    /// URL of the last page of results.
    std::string last;
    /// URL of the next page of results. Empty when on the last page.
    std::string next;
    /// URL of the previous page of results. Empty when on the first page.
    std::string previous;
};
/// Request body for setting a user's leaderboard visibility.
struct ModelsSetUserVisibilityRequest {
    /// Whether the user should be visible on the leaderboard. Set to false to hide the user's ranking from public views.
    bool visibility;
};
/// Request body for updating a leaderboard configuration (v3).
struct ModelsUpdateLeaderboardConfigReq {
    /// Whether to track all-time rankings for this leaderboard.
    bool all_time;
    /// IDs of ranking cycles to associate with this leaderboard.
    std::optional<std::vector<std::string>> cycle_ids;
    /// Whether to sort rankings in descending order (highest score first).
    bool descending;
    std::optional<std::string> description;
    /// flag to enable server-side filtering for hidden user
    std::optional<bool> enable_server_hidden_filter;
    /// URL of the leaderboard icon image.
    std::optional<std::string> icon_url;
    /// Display name of the leaderboard.
    std::string name;
};
/// Request body for updating a user's point total on a leaderboard.
struct ModelsUpdateUserPointAdminV1Request {
    /// Amount to add to the user's current point total. Use a negative value to decrease.
    double inc;
    /// Absolute point value to set as the user's latest score.
    double latest_value;
};
/// Updated point total for a user on a leaderboard.
struct ModelsUpdateUserPointAdminV1Response {
    /// The user's updated point total.
    double point;
    /// AccelByte user ID.
    std::string user_id;
};
/// A user's ranking details for a specific ranking cycle.
struct ModelsUserCycleRankingResponseDetail {
    /// Extra metadata associated with the ranking entry.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
    /// Unique identifier for the ranking cycle.
    std::string cycle_id;
    /// Whether the leaderboard hides the user's ranking from public views.
    std::optional<bool> hidden;
    /// The user's point total for this cycle.
    double point;
    /// The user's position on the leaderboard for this cycle.
    int64_t rank;
};
/// A user's point total and ranking entry on a leaderboard.
struct ModelsUserPoint {
    /// Extra metadata associated with the ranking entry.
    std::map<std::string, nlohmann::json> additional_data;
    /// Whether the leaderboard hides the user's ranking from public views.
    std::optional<bool> hidden;
    /// The user's point total on the leaderboard.
    double point;
    /// AccelByte user ID.
    std::string user_id;
};
/// A user's ranking details for a specific period on a leaderboard (v3).
struct ModelsUserRankingResponseDetail {
    /// Extra metadata associated with the ranking entry.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
    /// Whether the leaderboard hides the user's ranking from public views.
    std::optional<bool> hidden;
    /// The user's point total for this period.
    double point;
    /// The user's position on the leaderboard for this period.
    int64_t rank;
};
/// A user's ranking details for a specific period on a leaderboard.
struct ModelsUserRankingResponseDetailV1 {
    /// Extra metadata associated with the ranking entry.
    std::map<std::string, nlohmann::json> additional_data;
    /// Whether the leaderboard hides the user's ranking from public views.
    std::optional<bool> hidden;
    /// The user's point total for this period.
    double point;
    /// The user's position on the leaderboard for this period.
    int64_t rank;
};
/// Configuration for the weekly leaderboard reset schedule.
struct ModelsWeeklyConfig {
    /// Day of the week when the weekly leaderboard resets (0 = Sunday, 6 = Saturday).
    int64_t reset_day;
    /// Time of day when the weekly leaderboard resets. Format: ISO 8601.
    std::string reset_time;
};
/// Standard error response returned when a request fails.
struct ResponseErrorResponse {
    /// Numeric error code identifying the specific error condition.
    int32_t error_code;
    /// Human-readable message describing the error.
    std::string error_message;
};
/// A leaderboard ranking entry for a user.
struct V2Entry {
    /// Extra metadata associated with the ranking entry.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
    /// Whether the leaderboard hides the user's ranking from public views.
    std::optional<bool> hidden;
    /// The user's point total on the leaderboard.
    double point;
};
/// Public leaderboard configuration details (v2).
struct V2GetLeaderboardConfigPublicResp {
    /// URL of the leaderboard icon image.
    std::string icon_url;
    /// Human-readable unique code identifying the leaderboard.
    std::string leaderboard_code;
    /// Display name of the leaderboard.
    std::string name;
    /// Stat code used to compute leaderboard rankings.
    std::string stat_code;
};
/// Cursor-based pagination links for navigating result sets.
struct V2Pagination {
    /// URL of the first page of results.
    std::string first;
    /// URL of the last page of results.
    std::string last;
    /// URL of the next page of results. Empty when on the last page.
    std::string next;
    /// URL of the previous page of results. Empty when on the first page.
    std::string previous;
};
/// Public leaderboard configuration details (v3).
struct ModelsGetLeaderboardConfigPublicResp {
    /// Whether the leaderboard tracks all-time rankings.
    bool all_time;
    /// IDs of ranking cycles associated with this leaderboard.
    std::vector<std::string> cycle_ids;
    std::optional<std::map<std::string, nlohmann::json>> cycle_metadata;
    /// URL of the leaderboard icon image.
    std::string icon_url;
    /// Human-readable unique code identifying the leaderboard.
    std::string leaderboard_code;
    /// Display name of the leaderboard.
    std::string name;
    /// Stat code used to compute leaderboard rankings.
    std::string stat_code;
};
/// Full leaderboard configuration details including schedule, scoring, and cycle settings (v3).
struct ModelsGetLeaderboardConfigResp {
    /// Whether the leaderboard tracks all-time rankings.
    bool all_time;
    /// Creation timestamp for the leaderboard configuration. Format: ISO 8601.
    std::string created_at;
    /// IDs of ranking cycles associated with this leaderboard.
    std::vector<std::string> cycle_ids;
    std::optional<std::map<std::string, nlohmann::json>> cycle_metadata;
    /// Deletion timestamp for the leaderboard. Null if the leaderboard has not been soft-deleted. Format: ISO 8601.
    std::optional<std::string> deleted_at;
    /// Whether the leaderboard sorts rankings in descending order (highest score first).
    bool descending;
    std::optional<std::string> description;
    /// flag to enable server-side filtering for hidden user
    bool enable_server_hidden_filter;
    /// URL of the leaderboard icon image.
    std::optional<std::string> icon_url;
    /// Whether the leaderboard has been soft-deleted.
    bool is_deleted;
    /// Human-readable unique code identifying the leaderboard.
    std::string leaderboard_code;
    /// Display name of the leaderboard.
    std::string name;
    /// Stat code used to compute leaderboard rankings.
    std::string stat_code;
    /// Timestamp when the leaderboard configuration was last updated. Format: ISO 8601.
    std::string updated_at;
};
/// Response from a bulk leaderboard delete operation, listing both successful and failed deletions.
struct ModelsDeleteBulkLeaderboardsResp {
    /// Entries for leaderboards the delete operation could not remove, each with a failure reason.
    std::vector<models::ModelsDeleteBulkLeaderboardFailedResp> failed;
    /// Leaderboards that were successfully deleted.
    std::vector<models::ModelsDeleteBulkLeaderboardSuccessResp> success;
};
/// Paginated list of public leaderboard configurations.
struct ModelsGetAllLeaderboardConfigsPublicRespV1 {
    /// List of public leaderboard configuration entries.
    std::vector<models::ModelsGetLeaderboardConfigPublicRespV1> data;
    models::ModelsPaginationV1 paging;
};
/// Paginated list of users hidden from leaderboard rankings.
struct ModelsGetHiddenUserResponse {
    /// List of user IDs the leaderboard hides from public rankings.
    std::vector<std::string> data;
    models::ModelsPaginationV1 paging;
};
/// Paginated leaderboard ranking data.
struct ModelsGetLeaderboardRankingResp {
    /// List of user point entries in ranked order.
    std::vector<models::ModelsUserPoint> data;
    models::ModelsPaginationV1 paging;
};
/// A user's ranking across all time periods and cycles for a single leaderboard (v3).
struct ModelsUserLeaderboardRanking {
    std::optional<models::ModelsUserRankingResponseDetail> all_time;
    /// The user's ranking details for each ranking cycle.
    std::vector<models::ModelsUserCycleRankingResponseDetail> cycles;
    /// Human-readable unique code identifying the leaderboard.
    std::string leaderboard_code;
    /// Display name of the leaderboard.
    std::string leaderboard_name;
    /// AccelByte user ID.
    std::string user_id;
};
/// A user's ranking across all time periods and cycles on a leaderboard (v3).
struct ModelsUserRankingResponse {
    std::optional<models::ModelsUserRankingResponseDetail> all_time;
    /// The user's ranking details for each ranking cycle.
    std::vector<models::ModelsUserCycleRankingResponseDetail> cycles;
    /// AccelByte user ID.
    std::string user_id;
};
/// A user's ranking across all time periods for a single leaderboard.
struct ModelsUserLeaderboardRankingV1 {
    models::ModelsUserRankingResponseDetailV1 all_time;
    models::ModelsUserRankingResponseDetailV1 current;
    models::ModelsUserRankingResponseDetailV1 daily;
    /// Human-readable unique code identifying the leaderboard.
    std::string leaderboard_code;
    /// Display name of the leaderboard.
    std::string leaderboard_name;
    models::ModelsUserRankingResponseDetailV1 monthly;
    /// AccelByte user ID.
    std::string user_id;
    models::ModelsUserRankingResponseDetailV1 weekly;
};
/// A user's ranking across all time periods on a leaderboard.
struct ModelsUserRankingResponseV1 {
    models::ModelsUserRankingResponseDetailV1 all_time;
    models::ModelsUserRankingResponseDetailV1 current;
    models::ModelsUserRankingResponseDetailV1 daily;
    models::ModelsUserRankingResponseDetailV1 monthly;
    /// AccelByte user ID.
    std::string user_id;
    models::ModelsUserRankingResponseDetailV1 weekly;
};
/// Full leaderboard configuration details including schedule and scoring settings.
struct ModelsGetLeaderboardConfigRespV1 {
    models::ModelsDailyConfig daily;
    /// Deletion timestamp for the leaderboard. Null if the leaderboard has not been soft-deleted. Format: ISO 8601.
    std::optional<std::string> deleted_at;
    /// Whether the leaderboard sorts rankings in descending order (highest score first).
    bool descending;
    /// URL of the leaderboard icon image.
    std::string icon_url;
    /// Whether the leaderboard is in an archived state.
    bool is_archived;
    /// Whether the leaderboard has been soft-deleted.
    bool is_deleted;
    /// Human-readable unique code identifying the leaderboard.
    std::string leaderboard_code;
    models::ModelsMonthlyConfig monthly;
    /// Display name of the leaderboard.
    std::string name;
    /// Duration of the season period in days.
    int32_t season_period;
    /// Timestamp when the leaderboard became active. Format: ISO 8601.
    std::string start_time;
    /// Stat code used to compute leaderboard rankings.
    std::string stat_code;
    models::ModelsWeeklyConfig weekly;
};
/// Request body for creating a leaderboard configuration.
struct ModelsLeaderboardConfigReqV1 {
    models::ModelsDailyConfig daily;
    /// Whether to sort rankings in descending order (highest score first).
    bool descending;
    /// URL of the leaderboard icon image.
    std::string icon_url;
    /// Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    std::string leaderboard_code;
    models::ModelsMonthlyConfig monthly;
    /// Display name of the leaderboard.
    std::string name;
    /// Duration of the season period in days.
    int32_t season_period;
    /// Timestamp when the leaderboard becomes active. Format: ISO 8601.
    std::string start_time;
    /// Stat code used to compute leaderboard rankings.
    std::string stat_code;
    models::ModelsWeeklyConfig weekly;
};
/// Request body for updating a leaderboard configuration.
struct ModelsUpdateLeaderboardConfigReqV1 {
    models::ModelsDailyConfig daily;
    /// Whether to sort rankings in descending order (highest score first).
    bool descending;
    /// URL of the leaderboard icon image.
    std::string icon_url;
    models::ModelsMonthlyConfig monthly;
    /// Display name of the leaderboard.
    std::string name;
    /// Duration of the season period in days.
    int32_t season_period;
    /// Timestamp when the leaderboard becomes active. Format: ISO 8601.
    std::string start_time;
    /// Stat code used to compute leaderboard rankings.
    std::string stat_code;
    models::ModelsWeeklyConfig weekly;
};
/// Paginated list of public leaderboard configurations (v2).
struct V2GetAllLeaderboardConfigsPublicResp {
    /// List of public leaderboard configuration entries.
    std::vector<models::V2GetLeaderboardConfigPublicResp> data;
    models::V2Pagination paging;
};
/// Paginated leaderboard ranking data (v2).
struct V2GetPublicLeaderboardRankingResponse {
    /// List of ranked entries.
    std::vector<models::V2Entry> data;
    models::V2Pagination paging;
};
/// Paginated list of public leaderboard configurations (v3).
struct ModelsGetAllLeaderboardConfigsPublicResp {
    /// List of public leaderboard configuration entries.
    std::vector<models::ModelsGetLeaderboardConfigPublicResp> data;
    models::ModelsPagination paging;
};
/// Paginated list of leaderboard configurations (v3).
struct ModelsGetAllLeaderboardConfigsResp {
    /// List of leaderboard configuration entries.
    std::vector<models::ModelsGetLeaderboardConfigResp> data;
    models::ModelsPagination paging;
};
/// Paginated list of a user's rankings across all leaderboards (v3).
struct ModelsGetAllUserLeaderboardsResp {
    /// List of the user's ranking entries across leaderboards.
    std::vector<models::ModelsUserLeaderboardRanking> data;
    models::ModelsPagination paging;
};
/// Response containing ranking data for a set of users.
struct ModelsBulkUserRankingResponse {
    /// List of user ranking entries.
    std::vector<models::ModelsUserRankingResponse> data;
};
/// Paginated list of a user's rankings across all leaderboards.
struct ModelsGetAllUserLeaderboardsRespV1 {
    /// List of the user's ranking entries across leaderboards.
    std::vector<models::ModelsUserLeaderboardRankingV1> data;
    models::ModelsPaginationV1 paging;
};
/// Paginated list of leaderboard configurations.
struct ModelsGetAllLeaderboardConfigsRespV1 {
    /// List of leaderboard configuration entries.
    std::vector<models::ModelsGetLeaderboardConfigRespV1> data;
    models::ModelsPaginationV1 paging;
};

inline void from_json(nlohmann::json const& j, ModelsArchiveLeaderboardReq& o)
{
    if (j.contains("leaderboardCodes") && !j.at("leaderboardCodes").is_null())
        j.at("leaderboardCodes").get_to(o.leaderboard_codes);
    if (j.contains("limit") && !j.at("limit").is_null())
        j.at("limit").get_to(o.limit);
    if (j.contains("slug") && !j.at("slug").is_null())
        j.at("slug").get_to(o.slug);
}
inline void to_json(nlohmann::json& j, ModelsArchiveLeaderboardReq const& o)
{
    j = nlohmann::json{
        {"leaderboardCodes", o.leaderboard_codes},
        {"limit", o.limit},
        {"slug", o.slug}};
}
inline void from_json(nlohmann::json const& j, ModelsArchiveLeaderboardSignedURLResponse& o)
{
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ModelsArchiveLeaderboardSignedURLResponse const& o)
{
    j = nlohmann::json{
        {"leaderboardCode", o.leaderboard_code},
        {"url", o.url}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUserIDsRequest& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelsBulkUserIDsRequest const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsCycleInfo& o)
{
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ModelsCycleInfo const& o)
{
    j = nlohmann::json{
        {"version", o.version}};
}
inline void from_json(nlohmann::json const& j, ModelsDailyConfig& o)
{
    if (j.contains("resetTime") && !j.at("resetTime").is_null())
        j.at("resetTime").get_to(o.reset_time);
}
inline void to_json(nlohmann::json& j, ModelsDailyConfig const& o)
{
    j = nlohmann::json{
        {"resetTime", o.reset_time}};
}
inline void from_json(nlohmann::json const& j, ModelsDeleteBulkLeaderboardFailedResp& o)
{
    if (j.contains("error") && !j.at("error").is_null())
        j.at("error").get_to(o.error);
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
}
inline void to_json(nlohmann::json& j, ModelsDeleteBulkLeaderboardFailedResp const& o)
{
    j = nlohmann::json{
        {"error", o.error},
        {"leaderboardCode", o.leaderboard_code}};
}
inline void from_json(nlohmann::json const& j, ModelsDeleteBulkLeaderboardSuccessResp& o)
{
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
}
inline void to_json(nlohmann::json& j, ModelsDeleteBulkLeaderboardSuccessResp const& o)
{
    j = nlohmann::json{
        {"leaderboardCode", o.leaderboard_code}};
}
inline void from_json(nlohmann::json const& j, ModelsDeleteBulkLeaderboardsReq& o)
{
    if (j.contains("leaderboardCodes") && !j.at("leaderboardCodes").is_null())
        j.at("leaderboardCodes").get_to(o.leaderboard_codes);
}
inline void to_json(nlohmann::json& j, ModelsDeleteBulkLeaderboardsReq const& o)
{
    j = nlohmann::json{
        {"leaderboardCodes", o.leaderboard_codes}};
}
inline void from_json(nlohmann::json const& j, ModelsGetLeaderboardConfigPublicRespV1& o)
{
    if (j.contains("iconURL") && !j.at("iconURL").is_null())
        j.at("iconURL").get_to(o.icon_url);
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
}
inline void to_json(nlohmann::json& j, ModelsGetLeaderboardConfigPublicRespV1 const& o)
{
    j = nlohmann::json{
        {"iconURL", o.icon_url},
        {"leaderboardCode", o.leaderboard_code},
        {"name", o.name},
        {"statCode", o.stat_code}};
}
inline void from_json(nlohmann::json const& j, ModelsGetUserVisibilityResponse& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("visibility") && !j.at("visibility").is_null())
        j.at("visibility").get_to(o.visibility);
}
inline void to_json(nlohmann::json& j, ModelsGetUserVisibilityResponse const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"userId", o.user_id},
        {"visibility", o.visibility}};
}
inline void from_json(nlohmann::json const& j, ModelsLeaderboardConfigReq& o)
{
    if (j.contains("allTime") && !j.at("allTime").is_null())
        j.at("allTime").get_to(o.all_time);
    if (j.contains("cycleIds") && !j.at("cycleIds").is_null())
        o.cycle_ids = j.at("cycleIds").get<std::vector<std::string>>();
    if (j.contains("descending") && !j.at("descending").is_null())
        j.at("descending").get_to(o.descending);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("enableServerHiddenFilter") && !j.at("enableServerHiddenFilter").is_null())
        o.enable_server_hidden_filter = j.at("enableServerHiddenFilter").get<bool>();
    if (j.contains("iconURL") && !j.at("iconURL").is_null())
        o.icon_url = j.at("iconURL").get<std::string>();
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
}
inline void to_json(nlohmann::json& j, ModelsLeaderboardConfigReq const& o)
{
    j = nlohmann::json{
        {"allTime", o.all_time},
        {"descending", o.descending},
        {"leaderboardCode", o.leaderboard_code},
        {"name", o.name},
        {"statCode", o.stat_code}};
    if (o.cycle_ids.has_value())
        j["cycleIds"] = o.cycle_ids.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.enable_server_hidden_filter.has_value())
        j["enableServerHiddenFilter"] = o.enable_server_hidden_filter.value();
    if (o.icon_url.has_value())
        j["iconURL"] = o.icon_url.value();
}
inline void from_json(nlohmann::json const& j, ModelsMonthlyConfig& o)
{
    if (j.contains("resetDate") && !j.at("resetDate").is_null())
        j.at("resetDate").get_to(o.reset_date);
    if (j.contains("resetTime") && !j.at("resetTime").is_null())
        j.at("resetTime").get_to(o.reset_time);
}
inline void to_json(nlohmann::json& j, ModelsMonthlyConfig const& o)
{
    j = nlohmann::json{
        {"resetDate", o.reset_date},
        {"resetTime", o.reset_time}};
}
inline void from_json(nlohmann::json const& j, ModelsPagination& o)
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
inline void to_json(nlohmann::json& j, ModelsPagination const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginationV1& o)
{
    if (j.contains("First") && !j.at("First").is_null())
        j.at("First").get_to(o.first);
    if (j.contains("Last") && !j.at("Last").is_null())
        j.at("Last").get_to(o.last);
    if (j.contains("Next") && !j.at("Next").is_null())
        j.at("Next").get_to(o.next);
    if (j.contains("Previous") && !j.at("Previous").is_null())
        j.at("Previous").get_to(o.previous);
}
inline void to_json(nlohmann::json& j, ModelsPaginationV1 const& o)
{
    j = nlohmann::json{
        {"First", o.first},
        {"Last", o.last},
        {"Next", o.next},
        {"Previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsSetUserVisibilityRequest& o)
{
    if (j.contains("visibility") && !j.at("visibility").is_null())
        j.at("visibility").get_to(o.visibility);
}
inline void to_json(nlohmann::json& j, ModelsSetUserVisibilityRequest const& o)
{
    j = nlohmann::json{
        {"visibility", o.visibility}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateLeaderboardConfigReq& o)
{
    if (j.contains("allTime") && !j.at("allTime").is_null())
        j.at("allTime").get_to(o.all_time);
    if (j.contains("cycleIds") && !j.at("cycleIds").is_null())
        o.cycle_ids = j.at("cycleIds").get<std::vector<std::string>>();
    if (j.contains("descending") && !j.at("descending").is_null())
        j.at("descending").get_to(o.descending);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("enableServerHiddenFilter") && !j.at("enableServerHiddenFilter").is_null())
        o.enable_server_hidden_filter = j.at("enableServerHiddenFilter").get<bool>();
    if (j.contains("iconURL") && !j.at("iconURL").is_null())
        o.icon_url = j.at("iconURL").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsUpdateLeaderboardConfigReq const& o)
{
    j = nlohmann::json{
        {"allTime", o.all_time},
        {"descending", o.descending},
        {"name", o.name}};
    if (o.cycle_ids.has_value())
        j["cycleIds"] = o.cycle_ids.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.enable_server_hidden_filter.has_value())
        j["enableServerHiddenFilter"] = o.enable_server_hidden_filter.value();
    if (o.icon_url.has_value())
        j["iconURL"] = o.icon_url.value();
}
inline void from_json(nlohmann::json const& j, ModelsUpdateUserPointAdminV1Request& o)
{
    if (j.contains("inc") && !j.at("inc").is_null())
        j.at("inc").get_to(o.inc);
    if (j.contains("latestValue") && !j.at("latestValue").is_null())
        j.at("latestValue").get_to(o.latest_value);
}
inline void to_json(nlohmann::json& j, ModelsUpdateUserPointAdminV1Request const& o)
{
    j = nlohmann::json{
        {"inc", o.inc},
        {"latestValue", o.latest_value}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateUserPointAdminV1Response& o)
{
    if (j.contains("point") && !j.at("point").is_null())
        j.at("point").get_to(o.point);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUpdateUserPointAdminV1Response const& o)
{
    j = nlohmann::json{
        {"point", o.point},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsUserCycleRankingResponseDetail& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("cycleId") && !j.at("cycleId").is_null())
        j.at("cycleId").get_to(o.cycle_id);
    if (j.contains("hidden") && !j.at("hidden").is_null())
        o.hidden = j.at("hidden").get<bool>();
    if (j.contains("point") && !j.at("point").is_null())
        j.at("point").get_to(o.point);
    if (j.contains("rank") && !j.at("rank").is_null())
        j.at("rank").get_to(o.rank);
}
inline void to_json(nlohmann::json& j, ModelsUserCycleRankingResponseDetail const& o)
{
    j = nlohmann::json{
        {"cycleId", o.cycle_id},
        {"point", o.point},
        {"rank", o.rank}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.hidden.has_value())
        j["hidden"] = o.hidden.value();
}
inline void from_json(nlohmann::json const& j, ModelsUserPoint& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        j.at("additionalData").get_to(o.additional_data);
    if (j.contains("hidden") && !j.at("hidden").is_null())
        o.hidden = j.at("hidden").get<bool>();
    if (j.contains("point") && !j.at("point").is_null())
        j.at("point").get_to(o.point);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUserPoint const& o)
{
    j = nlohmann::json{
        {"additionalData", o.additional_data},
        {"point", o.point},
        {"userId", o.user_id}};
    if (o.hidden.has_value())
        j["hidden"] = o.hidden.value();
}
inline void from_json(nlohmann::json const& j, ModelsUserRankingResponseDetail& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("hidden") && !j.at("hidden").is_null())
        o.hidden = j.at("hidden").get<bool>();
    if (j.contains("point") && !j.at("point").is_null())
        j.at("point").get_to(o.point);
    if (j.contains("rank") && !j.at("rank").is_null())
        j.at("rank").get_to(o.rank);
}
inline void to_json(nlohmann::json& j, ModelsUserRankingResponseDetail const& o)
{
    j = nlohmann::json{
        {"point", o.point},
        {"rank", o.rank}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.hidden.has_value())
        j["hidden"] = o.hidden.value();
}
inline void from_json(nlohmann::json const& j, ModelsUserRankingResponseDetailV1& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        j.at("additionalData").get_to(o.additional_data);
    if (j.contains("hidden") && !j.at("hidden").is_null())
        o.hidden = j.at("hidden").get<bool>();
    if (j.contains("point") && !j.at("point").is_null())
        j.at("point").get_to(o.point);
    if (j.contains("rank") && !j.at("rank").is_null())
        j.at("rank").get_to(o.rank);
}
inline void to_json(nlohmann::json& j, ModelsUserRankingResponseDetailV1 const& o)
{
    j = nlohmann::json{
        {"additionalData", o.additional_data},
        {"point", o.point},
        {"rank", o.rank}};
    if (o.hidden.has_value())
        j["hidden"] = o.hidden.value();
}
inline void from_json(nlohmann::json const& j, ModelsWeeklyConfig& o)
{
    if (j.contains("resetDay") && !j.at("resetDay").is_null())
        j.at("resetDay").get_to(o.reset_day);
    if (j.contains("resetTime") && !j.at("resetTime").is_null())
        j.at("resetTime").get_to(o.reset_time);
}
inline void to_json(nlohmann::json& j, ModelsWeeklyConfig const& o)
{
    j = nlohmann::json{
        {"resetDay", o.reset_day},
        {"resetTime", o.reset_time}};
}
inline void from_json(nlohmann::json const& j, ResponseErrorResponse& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, ResponseErrorResponse const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, V2Entry& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("hidden") && !j.at("hidden").is_null())
        o.hidden = j.at("hidden").get<bool>();
    if (j.contains("point") && !j.at("point").is_null())
        j.at("point").get_to(o.point);
}
inline void to_json(nlohmann::json& j, V2Entry const& o)
{
    j = nlohmann::json{
        {"point", o.point}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.hidden.has_value())
        j["hidden"] = o.hidden.value();
}
inline void from_json(nlohmann::json const& j, V2GetLeaderboardConfigPublicResp& o)
{
    if (j.contains("iconURL") && !j.at("iconURL").is_null())
        j.at("iconURL").get_to(o.icon_url);
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
}
inline void to_json(nlohmann::json& j, V2GetLeaderboardConfigPublicResp const& o)
{
    j = nlohmann::json{
        {"iconURL", o.icon_url},
        {"leaderboardCode", o.leaderboard_code},
        {"name", o.name},
        {"statCode", o.stat_code}};
}
inline void from_json(nlohmann::json const& j, V2Pagination& o)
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
inline void to_json(nlohmann::json& j, V2Pagination const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsGetLeaderboardConfigPublicResp& o)
{
    if (j.contains("allTime") && !j.at("allTime").is_null())
        j.at("allTime").get_to(o.all_time);
    if (j.contains("cycleIds") && !j.at("cycleIds").is_null())
        j.at("cycleIds").get_to(o.cycle_ids);
    if (j.contains("cycleMetadata") && !j.at("cycleMetadata").is_null())
        o.cycle_metadata = j.at("cycleMetadata").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("iconURL") && !j.at("iconURL").is_null())
        j.at("iconURL").get_to(o.icon_url);
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
}
inline void to_json(nlohmann::json& j, ModelsGetLeaderboardConfigPublicResp const& o)
{
    j = nlohmann::json{
        {"allTime", o.all_time},
        {"cycleIds", o.cycle_ids},
        {"iconURL", o.icon_url},
        {"leaderboardCode", o.leaderboard_code},
        {"name", o.name},
        {"statCode", o.stat_code}};
    if (o.cycle_metadata.has_value())
        j["cycleMetadata"] = o.cycle_metadata.value();
}
inline void from_json(nlohmann::json const& j, ModelsGetLeaderboardConfigResp& o)
{
    if (j.contains("allTime") && !j.at("allTime").is_null())
        j.at("allTime").get_to(o.all_time);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("cycleIds") && !j.at("cycleIds").is_null())
        j.at("cycleIds").get_to(o.cycle_ids);
    if (j.contains("cycleMetadata") && !j.at("cycleMetadata").is_null())
        o.cycle_metadata = j.at("cycleMetadata").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("deletedAt") && !j.at("deletedAt").is_null())
        o.deleted_at = j.at("deletedAt").get<std::string>();
    if (j.contains("descending") && !j.at("descending").is_null())
        j.at("descending").get_to(o.descending);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("enableServerHiddenFilter") && !j.at("enableServerHiddenFilter").is_null())
        j.at("enableServerHiddenFilter").get_to(o.enable_server_hidden_filter);
    if (j.contains("iconURL") && !j.at("iconURL").is_null())
        o.icon_url = j.at("iconURL").get<std::string>();
    if (j.contains("isDeleted") && !j.at("isDeleted").is_null())
        j.at("isDeleted").get_to(o.is_deleted);
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsGetLeaderboardConfigResp const& o)
{
    j = nlohmann::json{
        {"allTime", o.all_time},
        {"createdAt", o.created_at},
        {"cycleIds", o.cycle_ids},
        {"descending", o.descending},
        {"enableServerHiddenFilter", o.enable_server_hidden_filter},
        {"isDeleted", o.is_deleted},
        {"leaderboardCode", o.leaderboard_code},
        {"name", o.name},
        {"statCode", o.stat_code},
        {"updatedAt", o.updated_at}};
    if (o.cycle_metadata.has_value())
        j["cycleMetadata"] = o.cycle_metadata.value();
    if (o.deleted_at.has_value())
        j["deletedAt"] = o.deleted_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.icon_url.has_value())
        j["iconURL"] = o.icon_url.value();
}
inline void from_json(nlohmann::json const& j, ModelsDeleteBulkLeaderboardsResp& o)
{
    if (j.contains("failed") && !j.at("failed").is_null())
        j.at("failed").get_to(o.failed);
    if (j.contains("success") && !j.at("success").is_null())
        j.at("success").get_to(o.success);
}
inline void to_json(nlohmann::json& j, ModelsDeleteBulkLeaderboardsResp const& o)
{
    j = nlohmann::json{
        {"failed", o.failed},
        {"success", o.success}};
}
inline void from_json(nlohmann::json const& j, ModelsGetAllLeaderboardConfigsPublicRespV1& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetAllLeaderboardConfigsPublicRespV1 const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsGetHiddenUserResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetHiddenUserResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsGetLeaderboardRankingResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetLeaderboardRankingResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsUserLeaderboardRanking& o)
{
    if (j.contains("allTime") && !j.at("allTime").is_null())
        o.all_time = j.at("allTime").get<models::ModelsUserRankingResponseDetail>();
    if (j.contains("cycles") && !j.at("cycles").is_null())
        j.at("cycles").get_to(o.cycles);
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("leaderboardName") && !j.at("leaderboardName").is_null())
        j.at("leaderboardName").get_to(o.leaderboard_name);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUserLeaderboardRanking const& o)
{
    j = nlohmann::json{
        {"cycles", o.cycles},
        {"leaderboardCode", o.leaderboard_code},
        {"leaderboardName", o.leaderboard_name},
        {"userId", o.user_id}};
    if (o.all_time.has_value())
        j["allTime"] = o.all_time.value();
}
inline void from_json(nlohmann::json const& j, ModelsUserRankingResponse& o)
{
    if (j.contains("allTime") && !j.at("allTime").is_null())
        o.all_time = j.at("allTime").get<models::ModelsUserRankingResponseDetail>();
    if (j.contains("cycles") && !j.at("cycles").is_null())
        j.at("cycles").get_to(o.cycles);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUserRankingResponse const& o)
{
    j = nlohmann::json{
        {"cycles", o.cycles},
        {"userId", o.user_id}};
    if (o.all_time.has_value())
        j["allTime"] = o.all_time.value();
}
inline void from_json(nlohmann::json const& j, ModelsUserLeaderboardRankingV1& o)
{
    if (j.contains("allTime") && !j.at("allTime").is_null())
        j.at("allTime").get_to(o.all_time);
    if (j.contains("current") && !j.at("current").is_null())
        j.at("current").get_to(o.current);
    if (j.contains("daily") && !j.at("daily").is_null())
        j.at("daily").get_to(o.daily);
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("leaderboardName") && !j.at("leaderboardName").is_null())
        j.at("leaderboardName").get_to(o.leaderboard_name);
    if (j.contains("monthly") && !j.at("monthly").is_null())
        j.at("monthly").get_to(o.monthly);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("weekly") && !j.at("weekly").is_null())
        j.at("weekly").get_to(o.weekly);
}
inline void to_json(nlohmann::json& j, ModelsUserLeaderboardRankingV1 const& o)
{
    j = nlohmann::json{
        {"allTime", o.all_time},
        {"current", o.current},
        {"daily", o.daily},
        {"leaderboardCode", o.leaderboard_code},
        {"leaderboardName", o.leaderboard_name},
        {"monthly", o.monthly},
        {"userId", o.user_id},
        {"weekly", o.weekly}};
}
inline void from_json(nlohmann::json const& j, ModelsUserRankingResponseV1& o)
{
    if (j.contains("allTime") && !j.at("allTime").is_null())
        j.at("allTime").get_to(o.all_time);
    if (j.contains("current") && !j.at("current").is_null())
        j.at("current").get_to(o.current);
    if (j.contains("daily") && !j.at("daily").is_null())
        j.at("daily").get_to(o.daily);
    if (j.contains("monthly") && !j.at("monthly").is_null())
        j.at("monthly").get_to(o.monthly);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("weekly") && !j.at("weekly").is_null())
        j.at("weekly").get_to(o.weekly);
}
inline void to_json(nlohmann::json& j, ModelsUserRankingResponseV1 const& o)
{
    j = nlohmann::json{
        {"allTime", o.all_time},
        {"current", o.current},
        {"daily", o.daily},
        {"monthly", o.monthly},
        {"userId", o.user_id},
        {"weekly", o.weekly}};
}
inline void from_json(nlohmann::json const& j, ModelsGetLeaderboardConfigRespV1& o)
{
    if (j.contains("daily") && !j.at("daily").is_null())
        j.at("daily").get_to(o.daily);
    if (j.contains("deletedAt") && !j.at("deletedAt").is_null())
        o.deleted_at = j.at("deletedAt").get<std::string>();
    if (j.contains("descending") && !j.at("descending").is_null())
        j.at("descending").get_to(o.descending);
    if (j.contains("iconURL") && !j.at("iconURL").is_null())
        j.at("iconURL").get_to(o.icon_url);
    if (j.contains("isArchived") && !j.at("isArchived").is_null())
        j.at("isArchived").get_to(o.is_archived);
    if (j.contains("isDeleted") && !j.at("isDeleted").is_null())
        j.at("isDeleted").get_to(o.is_deleted);
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("monthly") && !j.at("monthly").is_null())
        j.at("monthly").get_to(o.monthly);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("seasonPeriod") && !j.at("seasonPeriod").is_null())
        j.at("seasonPeriod").get_to(o.season_period);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("weekly") && !j.at("weekly").is_null())
        j.at("weekly").get_to(o.weekly);
}
inline void to_json(nlohmann::json& j, ModelsGetLeaderboardConfigRespV1 const& o)
{
    j = nlohmann::json{
        {"daily", o.daily},
        {"descending", o.descending},
        {"iconURL", o.icon_url},
        {"isArchived", o.is_archived},
        {"isDeleted", o.is_deleted},
        {"leaderboardCode", o.leaderboard_code},
        {"monthly", o.monthly},
        {"name", o.name},
        {"seasonPeriod", o.season_period},
        {"startTime", o.start_time},
        {"statCode", o.stat_code},
        {"weekly", o.weekly}};
    if (o.deleted_at.has_value())
        j["deletedAt"] = o.deleted_at.value();
}
inline void from_json(nlohmann::json const& j, ModelsLeaderboardConfigReqV1& o)
{
    if (j.contains("daily") && !j.at("daily").is_null())
        j.at("daily").get_to(o.daily);
    if (j.contains("descending") && !j.at("descending").is_null())
        j.at("descending").get_to(o.descending);
    if (j.contains("iconURL") && !j.at("iconURL").is_null())
        j.at("iconURL").get_to(o.icon_url);
    if (j.contains("leaderboardCode") && !j.at("leaderboardCode").is_null())
        j.at("leaderboardCode").get_to(o.leaderboard_code);
    if (j.contains("monthly") && !j.at("monthly").is_null())
        j.at("monthly").get_to(o.monthly);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("seasonPeriod") && !j.at("seasonPeriod").is_null())
        j.at("seasonPeriod").get_to(o.season_period);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("weekly") && !j.at("weekly").is_null())
        j.at("weekly").get_to(o.weekly);
}
inline void to_json(nlohmann::json& j, ModelsLeaderboardConfigReqV1 const& o)
{
    j = nlohmann::json{
        {"daily", o.daily},
        {"descending", o.descending},
        {"iconURL", o.icon_url},
        {"leaderboardCode", o.leaderboard_code},
        {"monthly", o.monthly},
        {"name", o.name},
        {"seasonPeriod", o.season_period},
        {"startTime", o.start_time},
        {"statCode", o.stat_code},
        {"weekly", o.weekly}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateLeaderboardConfigReqV1& o)
{
    if (j.contains("daily") && !j.at("daily").is_null())
        j.at("daily").get_to(o.daily);
    if (j.contains("descending") && !j.at("descending").is_null())
        j.at("descending").get_to(o.descending);
    if (j.contains("iconURL") && !j.at("iconURL").is_null())
        j.at("iconURL").get_to(o.icon_url);
    if (j.contains("monthly") && !j.at("monthly").is_null())
        j.at("monthly").get_to(o.monthly);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("seasonPeriod") && !j.at("seasonPeriod").is_null())
        j.at("seasonPeriod").get_to(o.season_period);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("weekly") && !j.at("weekly").is_null())
        j.at("weekly").get_to(o.weekly);
}
inline void to_json(nlohmann::json& j, ModelsUpdateLeaderboardConfigReqV1 const& o)
{
    j = nlohmann::json{
        {"daily", o.daily},
        {"descending", o.descending},
        {"iconURL", o.icon_url},
        {"monthly", o.monthly},
        {"name", o.name},
        {"seasonPeriod", o.season_period},
        {"startTime", o.start_time},
        {"statCode", o.stat_code},
        {"weekly", o.weekly}};
}
inline void from_json(nlohmann::json const& j, V2GetAllLeaderboardConfigsPublicResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, V2GetAllLeaderboardConfigsPublicResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, V2GetPublicLeaderboardRankingResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, V2GetPublicLeaderboardRankingResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsGetAllLeaderboardConfigsPublicResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetAllLeaderboardConfigsPublicResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsGetAllLeaderboardConfigsResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetAllLeaderboardConfigsResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsGetAllUserLeaderboardsResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetAllUserLeaderboardsResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUserRankingResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkUserRankingResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsGetAllUserLeaderboardsRespV1& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetAllUserLeaderboardsRespV1 const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsGetAllLeaderboardConfigsRespV1& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetAllLeaderboardConfigsRespV1 const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}

} // namespace accelbyte::leaderboard::models

#endif // !ACCELBYTE_LEADERBOARD_MODELS_H_