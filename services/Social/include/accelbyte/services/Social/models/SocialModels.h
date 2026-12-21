// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SOCIAL_MODELS_H_
#define ACCELBYTE_SOCIAL_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::social::models {

/// Request body for resetting a stat item to its configured default value.
struct ADTOObjectForResettingUserStatItems {
    /// Metadata to include with the stat item reset event.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
    /// The stat code identifying the stat item to reset.
    std::string stat_code;
};
/// Stat item value for a user, including the profile ID, stat code, and current value.
struct ADTOObjectForUserStatItemValue {
    /// Unique identifier for the user profile.
    std::optional<std::string> profile_id;
    /// The stat code identifying the stat item.
    std::optional<std::string> stat_code;
    /// The current numeric value of the stat item.
    std::optional<double> value;
};
/// Request body for adding stats to a stat cycle in bulk.
struct BulkCycleStatsAdd {
    /// List of stat codes to add to the cycle.
    std::vector<std::string> stat_codes;
};
/// Result of a single stat cycle operation within a bulk request.
struct BulkStatCycleOperationResult {
    /// Unique identifier for the stat cycle.
    std::optional<std::string> cycle_id;
    /// Error or diagnostic details when the operation fails.
    std::optional<std::map<std::string, nlohmann::json>> details;
    /// The stat code associated with this operation.
    std::optional<std::string> stat_code;
    /// Whether the operation completed successfully.
    std::optional<bool> success;
};
/// Request body for retrieving stat cycles in bulk.
struct BulkStatCycleRequest {
    /// List of unique stat cycle IDs to retrieve.
    std::vector<std::string> cycle_ids;
};
/// Request body for creating a stat item.
struct BulkStatItemCreate {
    /// The stat code for the stat item to create.
    std::string stat_code;
};
/// Request body for incrementing a stat item value.
struct BulkStatItemInc {
    /// The amount to increment the stat item value by.
    std::optional<double> inc;
    /// The stat code identifying the stat item to increment.
    std::string stat_code;
};
/// Request body for resetting a stat item to its default value.
struct BulkStatItemReset {
    /// The stat code identifying the stat item to reset.
    std::string stat_code;
};
/// Request body for updating a stat item value using a specified update strategy.
struct BulkStatItemUpdate {
    /// Metadata to include with the stat item update event.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
    /// Unique identifier for this update request, used for idempotency.
    std::optional<std::string> request_id;
    /// The stat code identifying the stat item to update.
    std::string stat_code;
    /// The update strategy to apply. Valid values: `INCREMENT`, `MAX`, `MIN`, `OVERRIDE`.
    std::string update_strategy;
    /// The value to apply using the specified update strategy.
    double value;
};
/// Result of a single stat item operation within a bulk request.
struct BulkStatOperationResult {
    /// Error or diagnostic details when the operation fails.
    std::optional<std::map<std::string, nlohmann::json>> details;
    /// The request ID from the original update request.
    std::optional<std::string> request_id;
    /// The stat code associated with this operation.
    std::optional<std::string> stat_code;
    /// Whether the operation completed successfully.
    std::optional<bool> success;
    /// AccelByte user ID associated with this operation.
    std::optional<std::string> user_id;
};
/// Request body for retrieving stat items for a user by stat code.
struct BulkUserStatItemByStatCodes {
    /// List of stat codes to retrieve stat items for.
    std::optional<std::vector<std::string>> stat_codes;
};
/// Request body for incrementing a stat item value for a specific user.
struct BulkUserStatItemInc {
    /// Amount to increment the stat item value by.
    std::optional<double> inc;
    /// The stat code associated with this operation.
    std::string stat_code;
    /// AccelByte user ID associated with this operation.
    std::string user_id;
};
/// Request body for resetting a stat item value for a specific user.
struct BulkUserStatItemReset {
    /// The stat code associated with this operation.
    std::string stat_code;
    /// AccelByte user ID associated with this operation.
    std::string user_id;
};
/// Request body for updating a stat item value for a specific user.
struct BulkUserStatItemUpdate {
    /// Metadata to include with the update event.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
    /// Secondary key to distinguish stat items sharing the same stat code, for example a character identifier.
    std::optional<std::string> additional_key;
    /// Client-supplied idempotency key for this update request.
    std::optional<std::string> request_id;
    /// The stat code associated with this operation.
    std::string stat_code;
    /// The update strategy to apply. Valid values: `INCREMENT`, `MAX`, `MIN`, `OVERRIDE`.
    std::string update_strategy;
    /// AccelByte user ID associated with this operation.
    std::string user_id;
    /// The new value to apply according to the chosen update strategy.
    double value;
};
/// Stat value override bounds for a specific stat cycle.
struct CycleOverride {
    /// Unique identifier of the stat cycle these bounds apply to.
    std::optional<std::string> cycle_id;
    /// Upper bound for the stat value in this cycle.
    std::optional<double> maximum;
    /// Lower bound for the stat value in this cycle.
    std::optional<double> minimum;
};
/// Request body for overriding stat value bounds on a specific stat cycle.
struct CycleOverrideRequest {
    /// Unique identifier of the stat cycle to apply the override to.
    std::string cycle_id;
    /// Upper bound for the stat value in this cycle.
    std::optional<double> maximum;
    /// Lower bound for the stat value in this cycle.
    std::optional<double> minimum;
};
/// Validation error details for a single request field.
struct FieldValidationError {
    /// Numeric code for the validation failure category.
    std::optional<std::string> error_code;
    /// Name of the request field that failed validation.
    std::optional<std::string> error_field;
    /// Human-readable description of the validation failure.
    std::optional<std::string> error_message;
    /// The value that failed validation.
    std::optional<std::string> error_value;
    /// Key-value pairs used to populate placeholders in the error message template.
    std::optional<std::map<std::string, std::string>> message_variables;
};
/// Aggregated stat item value across all users in a namespace.
struct GlobalStatItemInfo {
    /// Timestamp when the system created the global stat item. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// How individual user values combine into the global total.
    std::optional<std::string> global_aggregation_method;
    /// Namespace the global stat item belongs to.
    std::string namespace_;
    /// The stat code this global item aggregates.
    std::string stat_code;
    /// Human-readable name of the stat.
    std::string stat_name;
    /// Tags associated with this stat for filtering or categorization.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the global stat item was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// The aggregated stat value across all users.
    double value;
};
/// Cursor-based pagination links for navigating result sets.
struct Paging {
    /// Cursor for the next page of results.
    std::optional<std::string> next;
    /// Cursor for the previous page of results.
    std::optional<std::string> previous;
};
/// IAM permission granting access to a resource with a specific action bitmask.
struct Permission {
    /// Bitmask encoding the allowed actions (1=Create, 2=Read, 4=Update, 8=Delete).
    std::optional<int32_t> action;
    /// Resource string identifying the protected resource.
    std::optional<std::string> resource;
};
/// Request body for creating a new stat cycle with reset schedule configuration.
struct StatCycleCreate {
    /// Frequency at which the cycle resets. Valid values: `DAILY`, `WEEKLY`, `MONTHLY`, `ANNUALLY`, `SEASONAL`.
    std::string cycle_type;
    /// Human-readable description of the stat cycle.
    std::optional<std::string> description;
    /// End date time
    std::optional<std::string> end;
    /// Cycle id
    std::optional<std::string> id;
    /// Display name of the stat cycle.
    std::string name;
    /// Day of the month on which the cycle resets (1–31). Applicable for monthly and annual cycles.
    std::optional<int32_t> reset_date;
    /// Reset day of week
    std::optional<int32_t> reset_day;
    /// Month of the year on which the cycle resets (1–12). Applicable for annual cycles.
    std::optional<int32_t> reset_month;
    /// Time of day at which the cycle resets. Format: ISO 8601 (RFC 3339).
    std::string reset_time;
    /// Duration of the season in days. Applicable for seasonal cycles.
    std::optional<int32_t> season_period;
    /// Start date time
    std::string start;
};
/// Stat cycle definition including schedule configuration and current status.
struct StatCycleInfo {
    /// Timestamp when the system created the stat cycle. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Monotonically increasing version number incremented on each reset.
    int32_t current_version;
    /// Frequency at which the cycle resets. Valid values: `DAILY`, `WEEKLY`, `MONTHLY`, `ANNUALLY`, `SEASONAL`.
    std::string cycle_type;
    /// Human-readable description of the stat cycle.
    std::optional<std::string> description;
    /// Timestamp when the cycle ends. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> end;
    /// Unique identifier for the stat cycle.
    std::string id;
    /// Display name of the stat cycle.
    std::string name;
    /// Namespace the stat cycle belongs to.
    std::string namespace_;
    /// Timestamp of the next scheduled reset. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> next_reset;
    /// Day of the month on which the cycle resets (1–31). Applicable for monthly and annual cycles.
    std::optional<int32_t> reset_date;
    /// Day of the week on which the cycle resets (0=Sunday, 6=Saturday). Applicable for weekly cycles.
    std::optional<int32_t> reset_day;
    /// Month of the year on which the cycle resets (1–12). Applicable for annual cycles.
    std::optional<int32_t> reset_month;
    /// Time of day at which the cycle resets. Format: ISO 8601 (RFC 3339).
    std::string reset_time;
    /// Duration of the season in days. Applicable for seasonal cycles.
    std::optional<int32_t> season_period;
    /// Timestamp when the cycle starts. Format: ISO 8601 (RFC 3339).
    std::string start;
    /// Current lifecycle state of the cycle. Valid values: `INIT`, `ACTIVE`, `STOPPED`.
    std::string status;
    /// Timestamp when the stat cycle was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Request body for updating an existing stat cycle's schedule configuration.
struct StatCycleUpdate {
    /// Frequency at which the cycle resets. Valid values: `DAILY`, `WEEKLY`, `MONTHLY`, `ANNUALLY`, `SEASONAL`.
    std::string cycle_type;
    /// Human-readable description of the stat cycle.
    std::optional<std::string> description;
    /// End date time
    std::optional<std::string> end;
    /// Display name of the stat cycle.
    std::string name;
    /// Day of the month on which the cycle resets (1–31). Applicable for monthly and annual cycles.
    std::optional<int32_t> reset_date;
    /// Reset day of week
    std::optional<int32_t> reset_day;
    /// Month of the year on which the cycle resets (1–12). Applicable for annual cycles.
    std::optional<int32_t> reset_month;
    /// Time of day at which the cycle resets. Format: ISO 8601 (RFC 3339).
    std::string reset_time;
    /// Duration of the season in days. Applicable for seasonal cycles.
    std::optional<int32_t> season_period;
    /// Start date time
    std::string start;
};
/// Result of a stat configuration import, categorized by outcome.
struct StatImportInfo {
    /// Stat configurations that failed to import.
    std::vector<std::string> failed_configs;
    /// Stat configurations the import skipped because they already exist.
    std::vector<std::string> ignored_configs;
    /// Stat configurations created as new entries during the import.
    std::vector<std::string> new_configs;
    /// Stat configurations that replaced existing entries.
    std::vector<std::string> replaced_configs;
};
/// Request body for incrementing a single stat item value.
struct StatItemInc {
    /// Amount to increment the stat item value by.
    std::optional<double> inc;
};
/// Result of a stat item increment operation.
struct StatItemIncResult {
    /// The stat item's value after applying the increment.
    double current_value;
};
/// Request body for updating a stat item value using a specified strategy.
struct StatItemUpdate {
    /// Metadata to include with the update event.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
    /// The update strategy to apply. Valid values: `INCREMENT`, `MAX`, `MIN`, `OVERRIDE`.
    std::string update_strategy;
    /// The new value to apply according to the chosen update strategy.
    double value;
};
/// Current snapshot of a user's stat item value.
struct StatItemValue {
    /// Timestamp when the system created the stat item. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Timestamp when the stat item was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
    /// AccelByte user ID who owns this stat item.
    std::optional<std::string> user_id;
    /// The user's current stat item value.
    std::optional<double> value;
};
/// Request body for resetting a stat item, with optional metadata to include in the reset event.
struct StatResetInfo {
    /// Metadata to include with the reset event.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
};
/// A user's stat item value within a specific stat cycle, including cycle metadata.
struct UserStatCycleItemInfo {
    /// Custom metadata attached to this stat item.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
    /// Timestamp when the system created the stat cycle item. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Unique identifier of the stat cycle this item belongs to.
    std::string cycle_id;
    /// Display name of the stat cycle.
    std::string cycle_name;
    /// Stat cycle version in effect at item creation.
    int32_t cycle_version;
    /// Namespace the stat cycle item belongs to.
    std::string namespace_;
    /// The stat code this cycle item tracks.
    std::string stat_code;
    /// Human-readable name of the stat.
    std::string stat_name;
    /// Tags associated with this stat for filtering or categorization.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the stat cycle item was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// AccelByte user ID who owns this stat cycle item.
    std::string user_id;
    /// The user's accumulated stat value for this cycle.
    double value;
};
/// A user's stat item, including the current value and associated metadata.
struct UserStatItemInfo {
    /// Custom metadata attached to this stat item.
    std::optional<std::map<std::string, nlohmann::json>> additional_data;
    /// Timestamp when the system created the stat item. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Namespace the stat item belongs to.
    std::string namespace_;
    /// The stat code this item tracks.
    std::string stat_code;
    /// Human-readable name of the stat.
    std::string stat_name;
    /// Tags associated with this stat for filtering or categorization.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the stat item was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// AccelByte user ID who owns this stat item.
    std::string user_id;
    /// The user's current stat item value.
    double value;
};
/// Stat definition including value bounds, visibility, update rules, and cycle associations.
struct StatInfo {
    /// Whether reaching a stat cycle's min/max cap blocks further updates. When true, all updates halt if any cycle hits its cap.
    std::optional<bool> cap_cycle_override;
    /// Timestamp when the system created the stat. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// List of stat cycle IDs this stat participates in.
    std::optional<std::vector<std::string>> cycle_ids;
    /// Per-cycle overrides for the stat's value bounds.
    std::optional<std::vector<models::CycleOverride>> cycle_overrides;
    /// Initial value assigned to a user's stat item when first created.
    double default_value;
    /// Human-readable description of the stat.
    std::optional<std::string> description;
    /// How individual user values combine into the global total. Valid values: `LAST`, `MAX`, `MIN`, `TOTAL`.
    std::optional<std::string> global_aggregation_method;
    /// Whether to discard the extra data when the server rejects a stat update due to the value being out of bounds.
    bool ignore_additional_data_on_value_rejected;
    /// Whether the stat value can only increase, never decrease.
    bool increment_only;
    /// Whether this stat is visible to other users.
    bool is_public;
    /// Upper bound for the stat value.
    std::optional<double> maximum;
    /// Lower bound for the stat value.
    std::optional<double> minimum;
    /// Human-readable display name of the stat.
    std::string name;
    /// Namespace the stat belongs to.
    std::string namespace_;
    /// Whether to maintain an aggregated global stat item across all users.
    bool set_as_global;
    /// Who can update this stat. Valid values: `CLIENT`, `SERVER`.
    std::string set_by;
    /// Unique code identifying this stat definition.
    std::string stat_code;
    /// Current lifecycle state of the stat. Valid values: `INIT`, `TIED`.
    std::string status;
    /// Tags associated with this stat for filtering or categorization.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the stat was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// Controls who can see this stat. Valid values: `SHOWALL`, `SERVERONLY`.
    std::optional<std::string> visibility;
};
/// Request body for creating a new stat definition.
struct StatCreate {
    /// Whether reaching a stat cycle's min/max cap blocks further updates. When true, all updates halt if any cycle hits its cap. Defaults to false.
    std::optional<bool> cap_cycle_override;
    /// List of stat cycle IDs this stat participates in.
    std::optional<std::vector<std::string>> cycle_ids;
    /// Per-cycle overrides for the stat's value bounds.
    std::optional<std::vector<models::CycleOverrideRequest>> cycle_overrides;
    /// Initial value assigned to a user's stat item when first created.
    double default_value;
    /// Human-readable description of the stat.
    std::optional<std::string> description;
    /// The aggregation method for global stat, default TOTAL
    std::optional<std::string> global_aggregation_method;
    /// Whether to discard the extra data when the server rejects a stat update due to the value being out of bounds.
    std::optional<bool> ignore_additional_data_on_value_rejected;
    /// Whether the stat value can only increase, never decrease.
    std::optional<bool> increment_only;
    /// Whether this stat is visible to other users.
    std::optional<bool> is_public;
    /// Default value is 1.7976931348623157e+308
    std::optional<double> maximum;
    /// Default value is 0.0
    std::optional<double> minimum;
    /// Human-readable display name of the stat.
    std::string name;
    /// Whether to maintain an aggregated global stat item across all users.
    std::optional<bool> set_as_global;
    /// Who can update this stat. Valid values: `CLIENT`, `SERVER`.
    std::string set_by;
    /// Unique code identifying this stat definition.
    std::string stat_code;
    /// Tags associated with this stat for filtering or categorization.
    std::optional<std::vector<std::string>> tags;
    /// The visibility for a stat, the default SHOWALL
    std::optional<std::string> visibility;
};
/// Request body for updating an existing stat definition.
struct StatUpdate {
    /// Whether reaching a stat cycle's min/max cap blocks further updates. When true, all updates halt if any cycle hits its cap.
    std::optional<bool> cap_cycle_override;
    /// List of stat cycle IDs this stat participates in.
    std::optional<std::vector<std::string>> cycle_ids;
    /// Per-cycle overrides for the stat's value bounds.
    std::optional<std::vector<models::CycleOverrideRequest>> cycle_overrides;
    /// Initial value assigned to a user's stat item when first created.
    std::optional<double> default_value;
    /// Human-readable description of the stat.
    std::optional<std::string> description;
    /// How individual user values combine into the global total. Valid values: `LAST`, `MAX`, `MIN`, `TOTAL`.
    std::optional<std::string> global_aggregation_method;
    /// Whether to discard the extra data when the server rejects a stat update due to the value being out of bounds.
    std::optional<bool> ignore_additional_data_on_value_rejected;
    /// Whether the stat value can only increase, never decrease.
    std::optional<bool> increment_only;
    /// Whether this stat is visible to other users.
    std::optional<bool> is_public;
    /// Upper bound for the stat value.
    std::optional<double> maximum;
    /// Lower bound for the stat value.
    std::optional<double> minimum;
    /// Human-readable display name of the stat.
    std::optional<std::string> name;
    /// Whether to maintain an aggregated global stat item across all users.
    std::optional<bool> set_as_global;
    /// Who can update this stat. Valid values: `CLIENT`, `SERVER`.
    std::optional<std::string> set_by;
    /// Tags associated with this stat for filtering or categorization.
    std::optional<std::vector<std::string>> tags;
    /// Controls who can see this stat. Valid values: `SHOWALL`, `SERVERONLY`.
    std::optional<std::string> visibility;
};
/// Error returned when request validation fails, listing all field-level errors.
struct ValidationErrorEntity {
    /// Numeric error code
    int32_t error_code;
    /// Human-readable summary of what validation failed.
    std::string error_message;
    /// List of individual field validation errors.
    std::optional<std::vector<models::FieldValidationError>> errors;
};
/// Paginated list of global stat items.
struct GlobalStatItemPagingSlicedResult {
    /// List of global stat items on this page.
    std::vector<models::GlobalStatItemInfo> data;
    std::optional<models::Paging> paging;
};
/// Standard error returned when a request fails.
struct ErrorEntity {
    /// Internal server error stack trace in configured environment
    std::optional<std::string> dev_stack_trace;
    /// Numeric error code
    int32_t error_code;
    /// Human-readable description of what went wrong.
    std::string error_message;
    /// Key-value pairs used to populate placeholders in the error message template.
    std::optional<std::map<std::string, std::string>> message_variables;
    std::optional<models::Permission> required_permission;
};
/// Response containing the list of stat cycles returned by a bulk retrieval.
struct BulkStatCycleResult {
    /// List of stat cycle details returned by the bulk operation.
    std::vector<models::StatCycleInfo> data;
};
/// Paginated list of stat cycles.
struct StatCyclePagingSlicedResult {
    /// List of stat cycles on this page.
    std::vector<models::StatCycleInfo> data;
    std::optional<models::Paging> paging;
};
/// Paginated list of stat item values.
struct StatItemValuePagingSlicedResult {
    /// List of stat item values on this page.
    std::vector<models::StatItemValue> data;
    std::optional<models::Paging> paging;
};
/// Paginated list of user stat cycle items.
struct UserStatCycleItemPagingSlicedResult {
    /// List of user stat cycle items on this page.
    std::vector<models::UserStatCycleItemInfo> data;
    std::optional<models::Paging> paging;
};
/// Paginated list of user stat items.
struct UserStatItemPagingSlicedResult {
    /// List of user stat items on this page.
    std::vector<models::UserStatItemInfo> data;
    std::optional<models::Paging> paging;
};
/// Paginated list of stat definitions.
struct StatPagingSlicedResult {
    /// List of stat definitions on this page.
    std::vector<models::StatInfo> data;
    std::optional<models::Paging> paging;
};

inline void from_json(nlohmann::json const& j, ADTOObjectForResettingUserStatItems& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
}
inline void to_json(nlohmann::json& j, ADTOObjectForResettingUserStatItems const& o)
{
    j = nlohmann::json{
        {"statCode", o.stat_code}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
}
inline void from_json(nlohmann::json const& j, ADTOObjectForUserStatItemValue& o)
{
    if (j.contains("profileId") && !j.at("profileId").is_null())
        o.profile_id = j.at("profileId").get<std::string>();
    if (j.contains("statCode") && !j.at("statCode").is_null())
        o.stat_code = j.at("statCode").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<double>();
}
inline void to_json(nlohmann::json& j, ADTOObjectForUserStatItemValue const& o)
{
    j = nlohmann::json{};
    if (o.profile_id.has_value())
        j["profileId"] = o.profile_id.value();
    if (o.stat_code.has_value())
        j["statCode"] = o.stat_code.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, BulkCycleStatsAdd& o)
{
    if (j.contains("statCodes") && !j.at("statCodes").is_null())
        j.at("statCodes").get_to(o.stat_codes);
}
inline void to_json(nlohmann::json& j, BulkCycleStatsAdd const& o)
{
    j = nlohmann::json{
        {"statCodes", o.stat_codes}};
}
inline void from_json(nlohmann::json const& j, BulkStatCycleOperationResult& o)
{
    if (j.contains("cycleId") && !j.at("cycleId").is_null())
        o.cycle_id = j.at("cycleId").get<std::string>();
    if (j.contains("details") && !j.at("details").is_null())
        o.details = j.at("details").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("statCode") && !j.at("statCode").is_null())
        o.stat_code = j.at("statCode").get<std::string>();
    if (j.contains("success") && !j.at("success").is_null())
        o.success = j.at("success").get<bool>();
}
inline void to_json(nlohmann::json& j, BulkStatCycleOperationResult const& o)
{
    j = nlohmann::json{};
    if (o.cycle_id.has_value())
        j["cycleId"] = o.cycle_id.value();
    if (o.details.has_value())
        j["details"] = o.details.value();
    if (o.stat_code.has_value())
        j["statCode"] = o.stat_code.value();
    if (o.success.has_value())
        j["success"] = o.success.value();
}
inline void from_json(nlohmann::json const& j, BulkStatCycleRequest& o)
{
    if (j.contains("cycleIds") && !j.at("cycleIds").is_null())
        j.at("cycleIds").get_to(o.cycle_ids);
}
inline void to_json(nlohmann::json& j, BulkStatCycleRequest const& o)
{
    j = nlohmann::json{
        {"cycleIds", o.cycle_ids}};
}
inline void from_json(nlohmann::json const& j, BulkStatItemCreate& o)
{
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
}
inline void to_json(nlohmann::json& j, BulkStatItemCreate const& o)
{
    j = nlohmann::json{
        {"statCode", o.stat_code}};
}
inline void from_json(nlohmann::json const& j, BulkStatItemInc& o)
{
    if (j.contains("inc") && !j.at("inc").is_null())
        o.inc = j.at("inc").get<double>();
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
}
inline void to_json(nlohmann::json& j, BulkStatItemInc const& o)
{
    j = nlohmann::json{
        {"statCode", o.stat_code}};
    if (o.inc.has_value())
        j["inc"] = o.inc.value();
}
inline void from_json(nlohmann::json const& j, BulkStatItemReset& o)
{
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
}
inline void to_json(nlohmann::json& j, BulkStatItemReset const& o)
{
    j = nlohmann::json{
        {"statCode", o.stat_code}};
}
inline void from_json(nlohmann::json const& j, BulkStatItemUpdate& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("requestId") && !j.at("requestId").is_null())
        o.request_id = j.at("requestId").get<std::string>();
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("updateStrategy") && !j.at("updateStrategy").is_null())
        j.at("updateStrategy").get_to(o.update_strategy);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, BulkStatItemUpdate const& o)
{
    j = nlohmann::json{
        {"statCode", o.stat_code},
        {"updateStrategy", o.update_strategy},
        {"value", o.value}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.request_id.has_value())
        j["requestId"] = o.request_id.value();
}
inline void from_json(nlohmann::json const& j, BulkStatOperationResult& o)
{
    if (j.contains("details") && !j.at("details").is_null())
        o.details = j.at("details").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("requestId") && !j.at("requestId").is_null())
        o.request_id = j.at("requestId").get<std::string>();
    if (j.contains("statCode") && !j.at("statCode").is_null())
        o.stat_code = j.at("statCode").get<std::string>();
    if (j.contains("success") && !j.at("success").is_null())
        o.success = j.at("success").get<bool>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, BulkStatOperationResult const& o)
{
    j = nlohmann::json{};
    if (o.details.has_value())
        j["details"] = o.details.value();
    if (o.request_id.has_value())
        j["requestId"] = o.request_id.value();
    if (o.stat_code.has_value())
        j["statCode"] = o.stat_code.value();
    if (o.success.has_value())
        j["success"] = o.success.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, BulkUserStatItemByStatCodes& o)
{
    if (j.contains("statCodes") && !j.at("statCodes").is_null())
        o.stat_codes = j.at("statCodes").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, BulkUserStatItemByStatCodes const& o)
{
    j = nlohmann::json{};
    if (o.stat_codes.has_value())
        j["statCodes"] = o.stat_codes.value();
}
inline void from_json(nlohmann::json const& j, BulkUserStatItemInc& o)
{
    if (j.contains("inc") && !j.at("inc").is_null())
        o.inc = j.at("inc").get<double>();
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, BulkUserStatItemInc const& o)
{
    j = nlohmann::json{
        {"statCode", o.stat_code},
        {"userId", o.user_id}};
    if (o.inc.has_value())
        j["inc"] = o.inc.value();
}
inline void from_json(nlohmann::json const& j, BulkUserStatItemReset& o)
{
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, BulkUserStatItemReset const& o)
{
    j = nlohmann::json{
        {"statCode", o.stat_code},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, BulkUserStatItemUpdate& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("additionalKey") && !j.at("additionalKey").is_null())
        o.additional_key = j.at("additionalKey").get<std::string>();
    if (j.contains("requestId") && !j.at("requestId").is_null())
        o.request_id = j.at("requestId").get<std::string>();
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("updateStrategy") && !j.at("updateStrategy").is_null())
        j.at("updateStrategy").get_to(o.update_strategy);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, BulkUserStatItemUpdate const& o)
{
    j = nlohmann::json{
        {"statCode", o.stat_code},
        {"updateStrategy", o.update_strategy},
        {"userId", o.user_id},
        {"value", o.value}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.additional_key.has_value())
        j["additionalKey"] = o.additional_key.value();
    if (o.request_id.has_value())
        j["requestId"] = o.request_id.value();
}
inline void from_json(nlohmann::json const& j, CycleOverride& o)
{
    if (j.contains("cycleId") && !j.at("cycleId").is_null())
        o.cycle_id = j.at("cycleId").get<std::string>();
    if (j.contains("maximum") && !j.at("maximum").is_null())
        o.maximum = j.at("maximum").get<double>();
    if (j.contains("minimum") && !j.at("minimum").is_null())
        o.minimum = j.at("minimum").get<double>();
}
inline void to_json(nlohmann::json& j, CycleOverride const& o)
{
    j = nlohmann::json{};
    if (o.cycle_id.has_value())
        j["cycleId"] = o.cycle_id.value();
    if (o.maximum.has_value())
        j["maximum"] = o.maximum.value();
    if (o.minimum.has_value())
        j["minimum"] = o.minimum.value();
}
inline void from_json(nlohmann::json const& j, CycleOverrideRequest& o)
{
    if (j.contains("cycleId") && !j.at("cycleId").is_null())
        j.at("cycleId").get_to(o.cycle_id);
    if (j.contains("maximum") && !j.at("maximum").is_null())
        o.maximum = j.at("maximum").get<double>();
    if (j.contains("minimum") && !j.at("minimum").is_null())
        o.minimum = j.at("minimum").get<double>();
}
inline void to_json(nlohmann::json& j, CycleOverrideRequest const& o)
{
    j = nlohmann::json{
        {"cycleId", o.cycle_id}};
    if (o.maximum.has_value())
        j["maximum"] = o.maximum.value();
    if (o.minimum.has_value())
        j["minimum"] = o.minimum.value();
}
inline void from_json(nlohmann::json const& j, FieldValidationError& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        o.error_code = j.at("errorCode").get<std::string>();
    if (j.contains("errorField") && !j.at("errorField").is_null())
        o.error_field = j.at("errorField").get<std::string>();
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        o.error_message = j.at("errorMessage").get<std::string>();
    if (j.contains("errorValue") && !j.at("errorValue").is_null())
        o.error_value = j.at("errorValue").get<std::string>();
    if (j.contains("messageVariables") && !j.at("messageVariables").is_null())
        o.message_variables = j.at("messageVariables").get<std::map<std::string, std::string>>();
}
inline void to_json(nlohmann::json& j, FieldValidationError const& o)
{
    j = nlohmann::json{};
    if (o.error_code.has_value())
        j["errorCode"] = o.error_code.value();
    if (o.error_field.has_value())
        j["errorField"] = o.error_field.value();
    if (o.error_message.has_value())
        j["errorMessage"] = o.error_message.value();
    if (o.error_value.has_value())
        j["errorValue"] = o.error_value.value();
    if (o.message_variables.has_value())
        j["messageVariables"] = o.message_variables.value();
}
inline void from_json(nlohmann::json const& j, GlobalStatItemInfo& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("globalAggregationMethod") && !j.at("globalAggregationMethod").is_null())
        o.global_aggregation_method = j.at("globalAggregationMethod").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("statName") && !j.at("statName").is_null())
        j.at("statName").get_to(o.stat_name);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, GlobalStatItemInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"namespace", o.namespace_},
        {"statCode", o.stat_code},
        {"statName", o.stat_name},
        {"updatedAt", o.updated_at},
        {"value", o.value}};
    if (o.global_aggregation_method.has_value())
        j["globalAggregationMethod"] = o.global_aggregation_method.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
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
inline void from_json(nlohmann::json const& j, Permission& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        o.action = j.at("action").get<int32_t>();
    if (j.contains("resource") && !j.at("resource").is_null())
        o.resource = j.at("resource").get<std::string>();
}
inline void to_json(nlohmann::json& j, Permission const& o)
{
    j = nlohmann::json{};
    if (o.action.has_value())
        j["action"] = o.action.value();
    if (o.resource.has_value())
        j["resource"] = o.resource.value();
}
inline void from_json(nlohmann::json const& j, StatCycleCreate& o)
{
    if (j.contains("cycleType") && !j.at("cycleType").is_null())
        j.at("cycleType").get_to(o.cycle_type);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("end") && !j.at("end").is_null())
        o.end = j.at("end").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        o.id = j.at("id").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("resetDate") && !j.at("resetDate").is_null())
        o.reset_date = j.at("resetDate").get<int32_t>();
    if (j.contains("resetDay") && !j.at("resetDay").is_null())
        o.reset_day = j.at("resetDay").get<int32_t>();
    if (j.contains("resetMonth") && !j.at("resetMonth").is_null())
        o.reset_month = j.at("resetMonth").get<int32_t>();
    if (j.contains("resetTime") && !j.at("resetTime").is_null())
        j.at("resetTime").get_to(o.reset_time);
    if (j.contains("seasonPeriod") && !j.at("seasonPeriod").is_null())
        o.season_period = j.at("seasonPeriod").get<int32_t>();
    if (j.contains("start") && !j.at("start").is_null())
        j.at("start").get_to(o.start);
}
inline void to_json(nlohmann::json& j, StatCycleCreate const& o)
{
    j = nlohmann::json{
        {"cycleType", o.cycle_type},
        {"name", o.name},
        {"resetTime", o.reset_time},
        {"start", o.start}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.end.has_value())
        j["end"] = o.end.value();
    if (o.id.has_value())
        j["id"] = o.id.value();
    if (o.reset_date.has_value())
        j["resetDate"] = o.reset_date.value();
    if (o.reset_day.has_value())
        j["resetDay"] = o.reset_day.value();
    if (o.reset_month.has_value())
        j["resetMonth"] = o.reset_month.value();
    if (o.season_period.has_value())
        j["seasonPeriod"] = o.season_period.value();
}
inline void from_json(nlohmann::json const& j, StatCycleInfo& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("currentVersion") && !j.at("currentVersion").is_null())
        j.at("currentVersion").get_to(o.current_version);
    if (j.contains("cycleType") && !j.at("cycleType").is_null())
        j.at("cycleType").get_to(o.cycle_type);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("end") && !j.at("end").is_null())
        o.end = j.at("end").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("nextReset") && !j.at("nextReset").is_null())
        o.next_reset = j.at("nextReset").get<std::string>();
    if (j.contains("resetDate") && !j.at("resetDate").is_null())
        o.reset_date = j.at("resetDate").get<int32_t>();
    if (j.contains("resetDay") && !j.at("resetDay").is_null())
        o.reset_day = j.at("resetDay").get<int32_t>();
    if (j.contains("resetMonth") && !j.at("resetMonth").is_null())
        o.reset_month = j.at("resetMonth").get<int32_t>();
    if (j.contains("resetTime") && !j.at("resetTime").is_null())
        j.at("resetTime").get_to(o.reset_time);
    if (j.contains("seasonPeriod") && !j.at("seasonPeriod").is_null())
        o.season_period = j.at("seasonPeriod").get<int32_t>();
    if (j.contains("start") && !j.at("start").is_null())
        j.at("start").get_to(o.start);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, StatCycleInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"currentVersion", o.current_version},
        {"cycleType", o.cycle_type},
        {"id", o.id},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"resetTime", o.reset_time},
        {"start", o.start},
        {"status", o.status},
        {"updatedAt", o.updated_at}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.end.has_value())
        j["end"] = o.end.value();
    if (o.next_reset.has_value())
        j["nextReset"] = o.next_reset.value();
    if (o.reset_date.has_value())
        j["resetDate"] = o.reset_date.value();
    if (o.reset_day.has_value())
        j["resetDay"] = o.reset_day.value();
    if (o.reset_month.has_value())
        j["resetMonth"] = o.reset_month.value();
    if (o.season_period.has_value())
        j["seasonPeriod"] = o.season_period.value();
}
inline void from_json(nlohmann::json const& j, StatCycleUpdate& o)
{
    if (j.contains("cycleType") && !j.at("cycleType").is_null())
        j.at("cycleType").get_to(o.cycle_type);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("end") && !j.at("end").is_null())
        o.end = j.at("end").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("resetDate") && !j.at("resetDate").is_null())
        o.reset_date = j.at("resetDate").get<int32_t>();
    if (j.contains("resetDay") && !j.at("resetDay").is_null())
        o.reset_day = j.at("resetDay").get<int32_t>();
    if (j.contains("resetMonth") && !j.at("resetMonth").is_null())
        o.reset_month = j.at("resetMonth").get<int32_t>();
    if (j.contains("resetTime") && !j.at("resetTime").is_null())
        j.at("resetTime").get_to(o.reset_time);
    if (j.contains("seasonPeriod") && !j.at("seasonPeriod").is_null())
        o.season_period = j.at("seasonPeriod").get<int32_t>();
    if (j.contains("start") && !j.at("start").is_null())
        j.at("start").get_to(o.start);
}
inline void to_json(nlohmann::json& j, StatCycleUpdate const& o)
{
    j = nlohmann::json{
        {"cycleType", o.cycle_type},
        {"name", o.name},
        {"resetTime", o.reset_time},
        {"start", o.start}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.end.has_value())
        j["end"] = o.end.value();
    if (o.reset_date.has_value())
        j["resetDate"] = o.reset_date.value();
    if (o.reset_day.has_value())
        j["resetDay"] = o.reset_day.value();
    if (o.reset_month.has_value())
        j["resetMonth"] = o.reset_month.value();
    if (o.season_period.has_value())
        j["seasonPeriod"] = o.season_period.value();
}
inline void from_json(nlohmann::json const& j, StatImportInfo& o)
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
inline void to_json(nlohmann::json& j, StatImportInfo const& o)
{
    j = nlohmann::json{
        {"failedConfigs", o.failed_configs},
        {"ignoredConfigs", o.ignored_configs},
        {"newConfigs", o.new_configs},
        {"replacedConfigs", o.replaced_configs}};
}
inline void from_json(nlohmann::json const& j, StatItemInc& o)
{
    if (j.contains("inc") && !j.at("inc").is_null())
        o.inc = j.at("inc").get<double>();
}
inline void to_json(nlohmann::json& j, StatItemInc const& o)
{
    j = nlohmann::json{};
    if (o.inc.has_value())
        j["inc"] = o.inc.value();
}
inline void from_json(nlohmann::json const& j, StatItemIncResult& o)
{
    if (j.contains("currentValue") && !j.at("currentValue").is_null())
        j.at("currentValue").get_to(o.current_value);
}
inline void to_json(nlohmann::json& j, StatItemIncResult const& o)
{
    j = nlohmann::json{
        {"currentValue", o.current_value}};
}
inline void from_json(nlohmann::json const& j, StatItemUpdate& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("updateStrategy") && !j.at("updateStrategy").is_null())
        j.at("updateStrategy").get_to(o.update_strategy);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, StatItemUpdate const& o)
{
    j = nlohmann::json{
        {"updateStrategy", o.update_strategy},
        {"value", o.value}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
}
inline void from_json(nlohmann::json const& j, StatItemValue& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<double>();
}
inline void to_json(nlohmann::json& j, StatItemValue const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, StatResetInfo& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
}
inline void to_json(nlohmann::json& j, StatResetInfo const& o)
{
    j = nlohmann::json{};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
}
inline void from_json(nlohmann::json const& j, UserStatCycleItemInfo& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("cycleId") && !j.at("cycleId").is_null())
        j.at("cycleId").get_to(o.cycle_id);
    if (j.contains("cycleName") && !j.at("cycleName").is_null())
        j.at("cycleName").get_to(o.cycle_name);
    if (j.contains("cycleVersion") && !j.at("cycleVersion").is_null())
        j.at("cycleVersion").get_to(o.cycle_version);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("statName") && !j.at("statName").is_null())
        j.at("statName").get_to(o.stat_name);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, UserStatCycleItemInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"cycleId", o.cycle_id},
        {"cycleName", o.cycle_name},
        {"cycleVersion", o.cycle_version},
        {"namespace", o.namespace_},
        {"statCode", o.stat_code},
        {"statName", o.stat_name},
        {"updatedAt", o.updated_at},
        {"userId", o.user_id},
        {"value", o.value}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, UserStatItemInfo& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("statName") && !j.at("statName").is_null())
        j.at("statName").get_to(o.stat_name);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, UserStatItemInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"namespace", o.namespace_},
        {"statCode", o.stat_code},
        {"statName", o.stat_name},
        {"updatedAt", o.updated_at},
        {"userId", o.user_id},
        {"value", o.value}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, StatInfo& o)
{
    if (j.contains("capCycleOverride") && !j.at("capCycleOverride").is_null())
        o.cap_cycle_override = j.at("capCycleOverride").get<bool>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("cycleIds") && !j.at("cycleIds").is_null())
        o.cycle_ids = j.at("cycleIds").get<std::vector<std::string>>();
    if (j.contains("cycleOverrides") && !j.at("cycleOverrides").is_null())
        o.cycle_overrides = j.at("cycleOverrides").get<std::vector<models::CycleOverride>>();
    if (j.contains("defaultValue") && !j.at("defaultValue").is_null())
        j.at("defaultValue").get_to(o.default_value);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("globalAggregationMethod") && !j.at("globalAggregationMethod").is_null())
        o.global_aggregation_method = j.at("globalAggregationMethod").get<std::string>();
    if (j.contains("ignoreAdditionalDataOnValueRejected") && !j.at("ignoreAdditionalDataOnValueRejected").is_null())
        j.at("ignoreAdditionalDataOnValueRejected").get_to(o.ignore_additional_data_on_value_rejected);
    if (j.contains("incrementOnly") && !j.at("incrementOnly").is_null())
        j.at("incrementOnly").get_to(o.increment_only);
    if (j.contains("isPublic") && !j.at("isPublic").is_null())
        j.at("isPublic").get_to(o.is_public);
    if (j.contains("maximum") && !j.at("maximum").is_null())
        o.maximum = j.at("maximum").get<double>();
    if (j.contains("minimum") && !j.at("minimum").is_null())
        o.minimum = j.at("minimum").get<double>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("setAsGlobal") && !j.at("setAsGlobal").is_null())
        j.at("setAsGlobal").get_to(o.set_as_global);
    if (j.contains("setBy") && !j.at("setBy").is_null())
        j.at("setBy").get_to(o.set_by);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("visibility") && !j.at("visibility").is_null())
        o.visibility = j.at("visibility").get<std::string>();
}
inline void to_json(nlohmann::json& j, StatInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"defaultValue", o.default_value},
        {"ignoreAdditionalDataOnValueRejected", o.ignore_additional_data_on_value_rejected},
        {"incrementOnly", o.increment_only},
        {"isPublic", o.is_public},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"setAsGlobal", o.set_as_global},
        {"setBy", o.set_by},
        {"statCode", o.stat_code},
        {"status", o.status},
        {"updatedAt", o.updated_at}};
    if (o.cap_cycle_override.has_value())
        j["capCycleOverride"] = o.cap_cycle_override.value();
    if (o.cycle_ids.has_value())
        j["cycleIds"] = o.cycle_ids.value();
    if (o.cycle_overrides.has_value())
        j["cycleOverrides"] = o.cycle_overrides.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.global_aggregation_method.has_value())
        j["globalAggregationMethod"] = o.global_aggregation_method.value();
    if (o.maximum.has_value())
        j["maximum"] = o.maximum.value();
    if (o.minimum.has_value())
        j["minimum"] = o.minimum.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.visibility.has_value())
        j["visibility"] = o.visibility.value();
}
inline void from_json(nlohmann::json const& j, StatCreate& o)
{
    if (j.contains("capCycleOverride") && !j.at("capCycleOverride").is_null())
        o.cap_cycle_override = j.at("capCycleOverride").get<bool>();
    if (j.contains("cycleIds") && !j.at("cycleIds").is_null())
        o.cycle_ids = j.at("cycleIds").get<std::vector<std::string>>();
    if (j.contains("cycleOverrides") && !j.at("cycleOverrides").is_null())
        o.cycle_overrides = j.at("cycleOverrides").get<std::vector<models::CycleOverrideRequest>>();
    if (j.contains("defaultValue") && !j.at("defaultValue").is_null())
        j.at("defaultValue").get_to(o.default_value);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("globalAggregationMethod") && !j.at("globalAggregationMethod").is_null())
        o.global_aggregation_method = j.at("globalAggregationMethod").get<std::string>();
    if (j.contains("ignoreAdditionalDataOnValueRejected") && !j.at("ignoreAdditionalDataOnValueRejected").is_null())
        o.ignore_additional_data_on_value_rejected = j.at("ignoreAdditionalDataOnValueRejected").get<bool>();
    if (j.contains("incrementOnly") && !j.at("incrementOnly").is_null())
        o.increment_only = j.at("incrementOnly").get<bool>();
    if (j.contains("isPublic") && !j.at("isPublic").is_null())
        o.is_public = j.at("isPublic").get<bool>();
    if (j.contains("maximum") && !j.at("maximum").is_null())
        o.maximum = j.at("maximum").get<double>();
    if (j.contains("minimum") && !j.at("minimum").is_null())
        o.minimum = j.at("minimum").get<double>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("setAsGlobal") && !j.at("setAsGlobal").is_null())
        o.set_as_global = j.at("setAsGlobal").get<bool>();
    if (j.contains("setBy") && !j.at("setBy").is_null())
        j.at("setBy").get_to(o.set_by);
    if (j.contains("statCode") && !j.at("statCode").is_null())
        j.at("statCode").get_to(o.stat_code);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("visibility") && !j.at("visibility").is_null())
        o.visibility = j.at("visibility").get<std::string>();
}
inline void to_json(nlohmann::json& j, StatCreate const& o)
{
    j = nlohmann::json{
        {"defaultValue", o.default_value},
        {"name", o.name},
        {"setBy", o.set_by},
        {"statCode", o.stat_code}};
    if (o.cap_cycle_override.has_value())
        j["capCycleOverride"] = o.cap_cycle_override.value();
    if (o.cycle_ids.has_value())
        j["cycleIds"] = o.cycle_ids.value();
    if (o.cycle_overrides.has_value())
        j["cycleOverrides"] = o.cycle_overrides.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.global_aggregation_method.has_value())
        j["globalAggregationMethod"] = o.global_aggregation_method.value();
    if (o.ignore_additional_data_on_value_rejected.has_value())
        j["ignoreAdditionalDataOnValueRejected"] = o.ignore_additional_data_on_value_rejected.value();
    if (o.increment_only.has_value())
        j["incrementOnly"] = o.increment_only.value();
    if (o.is_public.has_value())
        j["isPublic"] = o.is_public.value();
    if (o.maximum.has_value())
        j["maximum"] = o.maximum.value();
    if (o.minimum.has_value())
        j["minimum"] = o.minimum.value();
    if (o.set_as_global.has_value())
        j["setAsGlobal"] = o.set_as_global.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.visibility.has_value())
        j["visibility"] = o.visibility.value();
}
inline void from_json(nlohmann::json const& j, StatUpdate& o)
{
    if (j.contains("capCycleOverride") && !j.at("capCycleOverride").is_null())
        o.cap_cycle_override = j.at("capCycleOverride").get<bool>();
    if (j.contains("cycleIds") && !j.at("cycleIds").is_null())
        o.cycle_ids = j.at("cycleIds").get<std::vector<std::string>>();
    if (j.contains("cycleOverrides") && !j.at("cycleOverrides").is_null())
        o.cycle_overrides = j.at("cycleOverrides").get<std::vector<models::CycleOverrideRequest>>();
    if (j.contains("defaultValue") && !j.at("defaultValue").is_null())
        o.default_value = j.at("defaultValue").get<double>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("globalAggregationMethod") && !j.at("globalAggregationMethod").is_null())
        o.global_aggregation_method = j.at("globalAggregationMethod").get<std::string>();
    if (j.contains("ignoreAdditionalDataOnValueRejected") && !j.at("ignoreAdditionalDataOnValueRejected").is_null())
        o.ignore_additional_data_on_value_rejected = j.at("ignoreAdditionalDataOnValueRejected").get<bool>();
    if (j.contains("incrementOnly") && !j.at("incrementOnly").is_null())
        o.increment_only = j.at("incrementOnly").get<bool>();
    if (j.contains("isPublic") && !j.at("isPublic").is_null())
        o.is_public = j.at("isPublic").get<bool>();
    if (j.contains("maximum") && !j.at("maximum").is_null())
        o.maximum = j.at("maximum").get<double>();
    if (j.contains("minimum") && !j.at("minimum").is_null())
        o.minimum = j.at("minimum").get<double>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("setAsGlobal") && !j.at("setAsGlobal").is_null())
        o.set_as_global = j.at("setAsGlobal").get<bool>();
    if (j.contains("setBy") && !j.at("setBy").is_null())
        o.set_by = j.at("setBy").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("visibility") && !j.at("visibility").is_null())
        o.visibility = j.at("visibility").get<std::string>();
}
inline void to_json(nlohmann::json& j, StatUpdate const& o)
{
    j = nlohmann::json{};
    if (o.cap_cycle_override.has_value())
        j["capCycleOverride"] = o.cap_cycle_override.value();
    if (o.cycle_ids.has_value())
        j["cycleIds"] = o.cycle_ids.value();
    if (o.cycle_overrides.has_value())
        j["cycleOverrides"] = o.cycle_overrides.value();
    if (o.default_value.has_value())
        j["defaultValue"] = o.default_value.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.global_aggregation_method.has_value())
        j["globalAggregationMethod"] = o.global_aggregation_method.value();
    if (o.ignore_additional_data_on_value_rejected.has_value())
        j["ignoreAdditionalDataOnValueRejected"] = o.ignore_additional_data_on_value_rejected.value();
    if (o.increment_only.has_value())
        j["incrementOnly"] = o.increment_only.value();
    if (o.is_public.has_value())
        j["isPublic"] = o.is_public.value();
    if (o.maximum.has_value())
        j["maximum"] = o.maximum.value();
    if (o.minimum.has_value())
        j["minimum"] = o.minimum.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.set_as_global.has_value())
        j["setAsGlobal"] = o.set_as_global.value();
    if (o.set_by.has_value())
        j["setBy"] = o.set_by.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.visibility.has_value())
        j["visibility"] = o.visibility.value();
}
inline void from_json(nlohmann::json const& j, ValidationErrorEntity& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("errors") && !j.at("errors").is_null())
        o.errors = j.at("errors").get<std::vector<models::FieldValidationError>>();
}
inline void to_json(nlohmann::json& j, ValidationErrorEntity const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
    if (o.errors.has_value())
        j["errors"] = o.errors.value();
}
inline void from_json(nlohmann::json const& j, GlobalStatItemPagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
}
inline void to_json(nlohmann::json& j, GlobalStatItemPagingSlicedResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, ErrorEntity& o)
{
    if (j.contains("devStackTrace") && !j.at("devStackTrace").is_null())
        o.dev_stack_trace = j.at("devStackTrace").get<std::string>();
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("messageVariables") && !j.at("messageVariables").is_null())
        o.message_variables = j.at("messageVariables").get<std::map<std::string, std::string>>();
    if (j.contains("requiredPermission") && !j.at("requiredPermission").is_null())
        o.required_permission = j.at("requiredPermission").get<models::Permission>();
}
inline void to_json(nlohmann::json& j, ErrorEntity const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
    if (o.dev_stack_trace.has_value())
        j["devStackTrace"] = o.dev_stack_trace.value();
    if (o.message_variables.has_value())
        j["messageVariables"] = o.message_variables.value();
    if (o.required_permission.has_value())
        j["requiredPermission"] = o.required_permission.value();
}
inline void from_json(nlohmann::json const& j, BulkStatCycleResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, BulkStatCycleResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, StatCyclePagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
}
inline void to_json(nlohmann::json& j, StatCyclePagingSlicedResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, StatItemValuePagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
}
inline void to_json(nlohmann::json& j, StatItemValuePagingSlicedResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, UserStatCycleItemPagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
}
inline void to_json(nlohmann::json& j, UserStatCycleItemPagingSlicedResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, UserStatItemPagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
}
inline void to_json(nlohmann::json& j, UserStatItemPagingSlicedResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, StatPagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
}
inline void to_json(nlohmann::json& j, StatPagingSlicedResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}

} // namespace accelbyte::social::models

#endif // !ACCELBYTE_SOCIAL_MODELS_H_