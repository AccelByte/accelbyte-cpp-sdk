// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHALLENGE_MODELS_H_
#define ACCELBYTE_CHALLENGE_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::challenge::models {

/// IAM permission definition specifying a resource and the permitted action.
struct IamPermission {
    /// Bitmask value representing the permitted action on the resource.
    int32_t action;
    /// Resource identifier the permission applies to.
    std::string resource;
};
/// Reference linking an ecommerce item to a specific challenge goal.
struct ModelChallengeReference {
    /// Unique code identifying the challenge.
    std::string challenge_code;
    /// Unique code identifying the goal within the challenge.
    std::string goal_code;
};
struct ModelChallengeSlotResponse {
    std::vector<std::string> goals;
};
/// Request to claim a user's rewards for a specific goal code within a challenge.
struct ModelClaimUserRewardsByGoalCodeRequest {
    /// Unique code identifying the goal whose rewards to claim.
    std::string goal_code;
};
/// Request to claim specific rewards by their IDs for the current user.
struct ModelClaimUserRewardsReq {
    /// Max 100 items
    std::vector<std::string> reward_i_ds;
};
/// Request to claim rewards for a specific user.
struct ModelClaimUsersRewardsRequest {
    /// List of reward IDs to claim for the user.
    std::vector<std::string> reward_ids;
    /// Unique identifier for the user whose rewards to claim.
    std::string user_id;
};
/// A reward that is available for a user to claim upon completing a goal.
struct ModelClaimableUserReward {
    /// Unique identifier for the goal progression record associated with this reward.
    std::string goal_progression_id;
    /// Unique identifier for the claimable reward.
    std::string id;
    /// Identifier of the ecommerce item granted as the reward.
    std::string item_id;
    /// Display name of the reward item.
    std::string item_name;
    /// Quantity of the reward item granted.
    float qty;
    /// Current claim status of the reward. Valid values: CLAIMED, UNCLAIMED.
    std::string status;
    /// Reward item type. Valid values: STATISTIC, EXTENSION, ENTITLEMENT.
    std::string type;
};
struct ModelCycleCost {
    /// Cost in minor units, 0 is free.
    int64_t cost;
    /// Cycle number in the loop, starting at 1.
    int32_t cycle;
};
struct ModelCycleStateResponse {
    /// Cost of recovering a MISSED cycle, in minor units of the recovery currency (0 is free).
    std::optional<int64_t> cost;
    /// Cycle number in the loop, starting at 1.
    int32_t cycle;
    /// Start of the cycle. Format: ISO 8601 (RFC 3339). It is the cycleStart of a recovery request.
    std::string cycle_start;
    /// State of the cycle. Valid values: UPCOMING, IN_PROGRESS, READY_TO_CLAIM, CLAIMED, MISSED, RECOVERING, EXPIRED.
    std::string state;
};
/// Request to trigger progression evaluation for a set of users.
struct ModelEvaluatePlayerProgressionRequest {
    /// List of user IDs whose progressions to assess, limited to 10 users per request.
    std::optional<std::vector<std::string>> user_ids;
};
struct ModelFailedClaimReward {
    /// Unique identifier for the reward that was not granted.
    std::string id;
    /// Stable reason code. Valid values: ITEM_NOT_FOUND, INVALID_ITEM, PLATFORM_ERROR, STATISTIC_ERROR, GRANT_IN_PROGRESS (another grant of this reward is running; retry later).
    std::string reason;
};
struct ModelFailedGrant {
    /// True for a statistic grant that was sent and whose outcome is unknown: a regrant needs confirmAmbiguous.
    bool ambiguous;
    /// Number of grant attempts.
    int32_t attempts;
    /// Challenge of the reward.
    std::string challenge_code;
    /// Stable reason code of the last failure: ITEM_NOT_FOUND, INVALID_ITEM, PLATFORM_ERROR, STATISTIC_ERROR.
    std::optional<std::string> failure_reason;
    /// Goal of the reward.
    std::string goal_code;
    /// Unique identifier of the reward.
    std::string id;
    /// Item SKU (entitlement) or stat code (statistic).
    std::string item_id;
    /// Last error text with URLs and credentials removed, size capped. Admin view only.
    std::optional<std::string> last_error;
    /// Next automatic retry (RFC 3339). Null for a permanent failure.
    std::string next_retry_at;
    /// Quantity of the reward item.
    float qty;
    /// Always GRANT_FAILED in this list.
    std::string status;
    /// Reward item type. Valid values: STATISTIC, ENTITLEMENT.
    std::string type;
    /// User the reward belongs to.
    std::string user_id;
};
struct ModelFixStreakReq {
    /// First step to complete with grantRewards (default: the step above the current one). With step equal to the current step it re-runs the grant of an earlier fix (for example one that failed partway) without changing the streak.
    std::optional<int32_t> grant_from_step;
    /// Complete the goals of the steps above the current step up to the new step and grant their rewards. A step paid before is never paid again. Default false: only the counter changes.
    bool grant_rewards;
    /// Start of the cycle of the latest step after the fix. Format: ISO 8601 (RFC 3339), in UTC. Optional: defaults to the previous cycle (the current cycle when the player already has a step in it). It cannot be in the future, before the player's start, or before the current lastStepCycle.
    std::optional<std::string> last_step_cycle;
    /// Why the streak is fixed, for the audit log. Required, at most 500 characters, no control characters.
    std::string reason;
    /// Steps of the current run after the fix (the streak), 1 to the number of goals; it must differ from the current step.
    int32_t step;
};
/// Time range defining when a goal is available within a challenge rotation.
struct ModelGoalSchedule {
    /// End of the goal's availability window. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> end_time;
    /// Display order position of the goal within the schedule.
    int32_t order;
    /// Start of the goal's availability window. Format: ISO 8601 (RFC 3339).
    std::string start_time;
};
/// Schedule time range for a goal within a challenge rotation.
struct ModelGoalScheduleRequest {
    /// End of the goal's availability window. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> end_time;
    /// Display order position of the goal within the schedule.
    int32_t order;
    /// Start of the goal's availability window. Format: ISO 8601 (RFC 3339).
    std::string start_time;
};
struct ModelMoveGoalToSlotRequest {
    int32_t slot_index;
};
/// Cursor-based pagination links for navigating through paged result sets.
struct ModelPagination {
    /// URL to the first page of results.
    std::string first;
    /// URL to the last page of results.
    std::string last;
    /// URL to the next page of results.
    std::string next;
    /// URL to the previous page of results.
    std::string previous;
};
/// Configuration for an AccelByte-hosted assignment plugin app.
struct ModelPluginAsignmentAppConfig {
    /// Name of the hosted app implementing the assignment plugin.
    std::string app_name;
};
/// Configuration for a custom gRPC-based assignment plugin.
struct ModelPluginAssignmentCustomConfig {
    /// gRPC server address for the custom assignment plugin.
    std::string grpc_server_address;
};
/// Request to create or update the assignment plugin configuration for a namespace.
struct ModelPluginAssignmentRequest {
    /// Name of the AccelByte-hosted app implementing the assignment plugin. Required when extendType is APP.
    std::optional<std::string> app_name;
    /// Plugin hosting type. Valid values: APP (AccelByte-hosted), CUSTOM (gRPC server).
    std::string extend_type;
    /// gRPC server address for the custom assignment plugin. Required when extendType is CUSTOM.
    std::optional<std::string> grpc_server_address;
};
/// A single measurable criterion within a goal group, tracking a specific player attribute.
struct ModelPredicate {
    /// Unique identifier for the predicate. Required when updating an existing predicate; ignored on creation.
    std::optional<std::string> id;
    /// Comparison operator used to compare the predicate against the target value. Valid values: EQUAL, LESS_THAN, GREATER_THAN, LESS_THAN_EQUAL, GREATER_THAN_EQUAL.
    std::string matcher;
    /// The specific parameter to track, such as a stat code, achievement code, platform ID, or item SKU depending on the parameterType.
    std::string parameter_name;
    /// Player attribute to track. Valid values: STATISTIC, STATISTIC_CYCLE, ACHIEVEMENT, USERACCOUNT, ENTITLEMENT.
    std::string parameter_type;
    /// Statistic cycle ID to track. Required when parameterType is STATISTIC_CYCLE.
    std::optional<std::string> stat_cycle_id;
    /// Target value the tracked parameter must reach to pass this predicate.
    double target_value;
};
struct ModelRecoverableCycleResponse {
    /// Cost of recovering it, in minor units of the recovery currency (0 is free).
    int64_t cost;
    /// Start of the missed cycle; the cycleStart of a recover request. Format: ISO 8601 (RFC 3339).
    std::string cycle_start;
    /// Valid values: MISSED, RECOVERING.
    std::string state;
};
struct ModelRecoveryStatusResponse {
    /// Currency of the costs.
    std::optional<std::string> currency_code;
    /// Whether recovery is on for the challenge.
    bool enabled;
    /// Free recoveries left this UTC month.
    std::optional<int32_t> free_remaining;
    /// Paid recoveries left this UTC month.
    std::optional<int32_t> paid_remaining;
    /// Recoveries left today (UTC).
    std::optional<int32_t> per_day_remaining;
};
struct ModelRegrantRewardsReq {
    /// Must be true to send a statistic grant of unknown outcome again; the update may then be applied twice.
    bool confirm_ambiguous;
    /// Rewards to grant again. Max 100 items.
    std::vector<std::string> reward_ids;
};
/// A user's current progress toward passing a single predicate within a goal.
struct ModelRequirementProgressionResponse {
    /// Predicate completion timestamp. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> completed_at;
    /// Current value of the tracked parameter for this user.
    double current_value;
    /// Unique identifier for this progression record.
    std::string id;
    /// Comparison operator used to compare progress against the target value.
    std::string matcher;
    /// The specific parameter this predicate tracks.
    std::string parameter_name;
    /// Player attribute this predicate tracks.
    std::string parameter_type;
    /// Statistic cycle ID this predicate tracks. Applies when the parameter type is STATISTIC_CYCLE.
    std::optional<std::string> stat_cycle_id;
    /// Target value the user must reach to pass this predicate.
    double target_value;
};
/// Configuration controlling when a challenge rotation resets.
struct ModelResetConfig {
    /// Valid value are 1 to 31, default to 1 for MONTHLY rotation
    std::optional<int32_t> reset_date;
    /// Valid value are 1 (Monday) to 7 (Sunday), default to 1 for WEEKLY rotation
    std::optional<int32_t> reset_day;
    /// Format hh:mm, must be in UTC timezone, default '00:00' for all rotation
    std::optional<std::string> reset_time;
};
struct ModelResolveFailedGrantsReq {
    /// Why the rewards are not granted, for the audit log and the row. Required, at most 500 characters, no control characters.
    std::string reason;
    /// GRANT_FAILED rewards of the user to resolve without a grant. Max 100 items.
    std::vector<std::string> reward_ids;
};
struct ModelResolveSkippedReward {
    /// Unique identifier for the reward.
    std::string id;
    /// Stable reason code: NOT_FOUND, NOT_GRANT_FAILED, ALREADY_VOIDED, GRANT_IN_PROGRESS.
    std::string reason;
};
struct ModelRetentionSettingsResponse {
    /// Effective cleanup mode. Valid values: off, report, delete.
    std::string cleanup_mode;
    /// When the cleanup job first deleted rows in the namespace. Absent until then.
    std::optional<std::string> first_delete_at;
    /// Game namespace.
    std::string namespace_;
    /// Whether rows past their retention date are hidden from reads.
    bool read_filter;
    /// default when the namespace has no stored settings (the service default applies), stored when settings were saved.
    std::string source;
    /// When the stored settings were last changed. Absent for default settings.
    std::optional<std::string> updated_at;
    /// User ID that last changed the stored settings. Absent for default settings.
    std::optional<std::string> updated_by;
    /// Set when the request was applied with a caveat, for example readFilter kept on because rows were already deleted.
    std::optional<std::string> warning;
};
/// A reward granted to a player upon goal completion.
struct ModelReward {
    /// Identifier of the ecommerce item granted as the reward.
    std::string item_id;
    /// Display name of the reward item.
    std::string item_name;
    /// Quantity of the reward item granted.
    float qty;
    /// Reward item type. Valid values: STATISTIC, EXTENSION, ENTITLEMENT.
    std::string type;
};
/// Time window for a goal's scheduled availability within a challenge rotation.
struct ModelScheduleByGoalResponse {
    /// End of the goal's availability window. Format: ISO 8601 (RFC 3339).
    std::string end_time;
    /// Start of the goal's availability window. Format: ISO 8601 (RFC 3339).
    std::string start_time;
};
struct ModelStreakRestartResponse {
    /// Start of the cycle of the latest step. Format: ISO 8601 (RFC 3339), in UTC.
    std::string last_step_cycle;
    /// Run of the player after the restart.
    int32_t run;
    /// Steps done in the run (1: the held cycle is Day 1 of the new run).
    int32_t step;
};
struct ModelStreakState {
    /// Start of the cycle of the latest step, empty before the first. Format: RFC 3339, UTC.
    std::string last_step_cycle;
    /// Run of the player.
    int32_t run;
    /// Steps done in the run (the streak).
    int32_t step;
};
struct ModelTrackStateRange {
    /// First step of the range.
    int32_t from;
    /// Valid values: CLAIMED, READY_TO_CLAIM, IN_PROGRESS, UPCOMING.
    std::string state;
    /// Last step of the range.
    int32_t to;
};
/// Request to update the schedule of a TIED challenge.
struct ModelUpdateChallengeScheduleRequest {
    /// Scheduled action to apply. Valid values: STOP (retires the challenge), `ACCELERATE` (advances the end time).
    std::string action;
    /// New end timestamp for the challenge. Required when the action is `ACCELERATE`. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> end_date;
};
struct ModelUpdateRetentionSettingsRequest {
    /// What the retention cleanup job does in the namespace. Valid values: off (skip), report (count only), delete (delete expired rows).
    std::string cleanup_mode;
};
/// Time window metadata for a user progression rotation period.
struct ModelUserProgressionPeriodResponseMeta {
    /// End of the rotation period. Format: ISO 8601 (RFC 3339).
    std::string end_time;
    /// Start of the rotation period. Format: ISO 8601 (RFC 3339).
    std::string start_time;
};
/// A reward record for a user from completing a challenge goal.
struct ModelUserReward {
    /// Unique code identifying the challenge the reward came from.
    std::string challenge_code;
    /// Reward record creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Unique code identifying the goal that granted this reward.
    std::string goal_code;
    /// Unique identifier for the goal progression record that generated this reward.
    std::string goal_progression_id;
    /// Unique identifier for the reward record.
    std::string id;
    /// Identifier of the ecommerce item granted as the reward.
    std::string item_id;
    /// Display name of the reward item.
    std::string item_name;
    /// Quantity of the reward item granted.
    float qty;
    /// Current claim status of the reward. Valid values: CLAIMED, UNCLAIMED.
    std::string status;
    /// Reward item type. Valid values: STATISTIC, EXTENSION, ENTITLEMENT.
    std::string type;
    /// Timestamp when the reward record was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// Unique identifier for the user who earned the reward.
    std::string user_id;
};
/// A rotation period slot within a challenge schedule.
struct ModelsPeriod {
    /// End of the rotation period. Format: ISO 8601 (RFC 3339).
    std::string end_time;
    /// Slot index of this period within the challenge's rotation sequence.
    int32_t slot;
    /// Start of the rotation period. Format: ISO 8601 (RFC 3339).
    std::string start_time;
};
/// Generic error response returned by challenge service operations.
struct ResponseError {
    /// Key-value attributes providing context about the error.
    std::map<std::string, std::string> attributes;
    /// Numeric error code identifying the error.
    int32_t error_code;
    /// Human-readable message describing the error.
    std::string error_message;
    /// Detailed error message providing further context.
    std::string message;
    /// Short name or code for the error type.
    std::string name;
};
/// Error response returned by IAM authentication and authorization operations.
struct IamErrorResponse {
    /// Numeric error code identifying the error.
    int32_t error_code;
    /// Human-readable message describing the error.
    std::string error_message;
    std::optional<models::IamPermission> required_permission;
};
/// Ecommerce item and its associated challenge goal references.
struct ModelItemReference {
    /// The module or service that owns the item reference.
    std::string module;
    /// Challenge goal references that use this item as a reward.
    std::vector<models::ModelChallengeReference> references;
};
struct ModelRecoveryConfig {
    /// Currency of the costs. Required when a cost is above 0.
    std::optional<std::string> currency_code;
    /// Cost overrides of single cycles of the loop.
    std::optional<std::vector<models::ModelCycleCost>> cycle_costs;
    /// Cost of every cycle without an override, in minor units (0 is free). Without it and without an override a cycle cannot be recovered.
    std::optional<int64_t> default_cost;
    /// Turn on recovery of missed cycles.
    bool enabled;
    /// Free recoveries a player can make per UTC month. Omit for unlimited.
    std::optional<int32_t> free_per_month;
    /// How many cycles back a player can recover: 1 is the last cycle only, N the last N cycles. Omit for the whole current loop.
    std::optional<int32_t> look_back;
    /// Recoveries a player can make per UTC day. Omit for unlimited.
    std::optional<int32_t> max_per_day;
    /// Paid recoveries a player can make per UTC month. Omit for unlimited.
    std::optional<int32_t> paid_per_month;
};
struct ModelListFailedGrantsResponse {
    /// Failed grants on the current page.
    std::vector<models::ModelFailedGrant> data;
    models::ModelPagination paging;
};
/// Assignment plugin configuration for a namespace.
struct ModelPluginAssignmentResponse {
    std::optional<models::ModelPluginAsignmentAppConfig> app_config;
    std::optional<models::ModelPluginAssignmentCustomConfig> custom_config;
    /// Plugin hosting type. Valid values: APP (AccelByte-hosted), CUSTOM (gRPC server).
    std::string extend_type;
};
/// A group of predicates within a goal. The group's operator determines how predicates combine.
struct ModelRequirement {
    /// Logical operator applied to the predicates. Valid values: AND, OR.
    std::string operator_;
    /// List of measurable requirements tracked for this group.
    std::vector<models::ModelPredicate> predicates;
};
struct ModelPendingBreakResponse {
    /// When the hold ends. Format: ISO 8601 (RFC 3339), in UTC.
    std::string hold_until;
    /// Missed cycles still to recover, oldest first.
    std::vector<models::ModelRecoverableCycleResponse> recoverable_cycles;
};
struct ModelResolveFailedGrantsResponse {
    /// Rewards left as they are, each with a stable reason: NOT_FOUND, NOT_GRANT_FAILED, ALREADY_VOIDED, GRANT_IN_PROGRESS (a grant holds the row; try again later).
    std::vector<models::ModelResolveSkippedReward> not_resolved;
    /// Rewards set to VOIDED by this call.
    std::vector<std::string> resolved;
};
/// Paginated list of schedules for a specific goal.
struct ModelListScheduleByGoalResponse {
    /// Schedule entries on the current page.
    std::vector<models::ModelScheduleByGoalResponse> data;
    models::ModelPagination paging;
};
struct ModelFixStreakResponse {
    /// The player's state after the fix.
    models::ModelStreakState after;
    /// The player's state before the fix.
    models::ModelStreakState before;
    /// Rewards granted by the fix (grantRewards).
    std::vector<std::string> granted_reward_ids;
    /// Rewards of the granted steps that are still owed (their grant failed, or another grant of them was still running; the grant worker, a claim or the admin regrant finishes them).
    std::vector<std::string> not_granted_reward_ids;
};
struct ModelPreviousRunResponse {
    /// The previous run.
    int32_t run;
    /// State of the steps of the run, as ranges.
    std::vector<models::ModelTrackStateRange> states;
};
/// Challenge and user metadata included in a progression response.
struct ModelUserProgressionResponseMeta {
    /// Challenge code
    std::string code;
    /// Optional text description of the challenge.
    std::string description;
    /// Timestamp when the challenge ends. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> end_date;
    /// Display name of the challenge.
    std::string name;
    models::ModelUserProgressionPeriodResponseMeta period;
    /// Timestamp when the challenge starts. Format: ISO 8601 (RFC 3339).
    std::string start_date;
    /// Unique identifier for the user.
    std::string user_id;
};
struct ApiPartialClaimErrorBody {
    /// Key-value attributes providing context about the error.
    std::map<std::string, std::string> attributes;
    /// Numeric error code identifying the error.
    int32_t error_code;
    /// Human-readable message describing the error.
    std::string error_message;
    /// Rewards not granted, each with a stable reason code.
    std::vector<models::ModelFailedClaimReward> failed;
    /// Rewards granted by this call.
    std::vector<models::ModelUserReward> granted;
    /// Detailed error message providing further context.
    std::string message;
    /// Short name or code for the error type.
    std::string name;
};
/// Paginated list of a user's rewards.
struct ModelListUserRewardsResponse {
    /// Rewards on the current page.
    std::vector<models::ModelUserReward> data;
    models::ModelPagination paging;
};
struct ModelRecoverCycleResponse {
    /// Rewards of the recovered cycle that were granted at once.
    std::vector<models::ModelUserReward> rewards;
};
struct ModelRegrantRewardsResponse {
    /// Always empty on 200.
    std::vector<models::ModelFailedClaimReward> failed;
    /// Rewards granted by this call.
    std::vector<models::ModelUserReward> granted;
};
/// Paginated list of challenge rotation periods.
struct ModelListPeriodsResponse {
    /// Rotation periods on the current page.
    std::vector<models::ModelsPeriod> data;
    models::ModelPagination paging;
};
/// Result of a reward claim operation for a specific user.
struct ModelClaimUsersRewardsResponse {
    std::optional<models::ResponseError> error_detail;
    /// Rewards not granted, each with a stable reason code. Present only when some rewards were not granted.
    std::optional<std::vector<models::ModelFailedClaimReward>> failed;
    /// Whether the reward claim succeeded for this user.
    bool is_success;
    /// Rewards claimed by this operation.
    std::vector<models::ModelUserReward> rewards;
    /// Unique identifier for the user.
    std::string user_id;
};
/// Response containing the list of challenge goal references for an ecommerce item.
struct ModelItemReferenceResponse {
    /// Challenge goal references that use the queried item.
    std::vector<models::ModelItemReference> references;
};
/// Challenge configuration and metadata returned from challenge operations.
struct ModelChallengeResponse {
    /// Number of goals active per rotation period. Used when the challenge uses the RANDOMIZED assignment rule.
    int32_t active_goals_per_rotation;
    /// Rule controlling goal distribution among users. Valid values: FIXED, RANDOMIZED, UNSCHEDULED, CUSTOM.
    std::string assignment_rule;
    /// Whether the rewards of a completed goal are granted without a claim call.
    bool auto_claim;
    /// When autoClaim was last turned on. Format: ISO 8601 (RFC 3339). Absent when never on.
    std::optional<std::string> auto_claim_enabled_at;
    /// Unique code identifying the challenge. Uses only lowercase letters, numbers, and hyphens, starting and ending with a letter.
    std::string code;
    /// Challenge creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Optional text description of the challenge.
    std::string description;
    /// Number of rotation periods after which the challenge retires. Omit to use endDate or create a challenge that never ends.
    std::optional<int32_t> end_after;
    /// Timestamp when the challenge ends. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> end_date;
    /// Controls which goals are visible to users. SHOWALL shows all goals; PERIODONLY shows only active goals in the current rotation.
    std::string goals_visibility;
    /// How long a recoverable streak break is held. Valid values: endOfDay, endOfCycle. Present only for the streak model.
    std::optional<std::string> hold_window;
    /// How progress through the cycles is counted. Valid values: fixedCalendar, cumulative, streak.
    std::string model;
    /// Display name of the challenge.
    std::string name;
    /// What happens after the last step of a track. Valid values: stop, restart.
    std::string on_track_end;
    /// Whether goals randomize to a new period each rotation. When false, each goal stays in the same period.
    bool randomized_per_rotation;
    /// Missed-cycle recovery config in force. Absent when the challenge has none.
    std::optional<models::ModelRecoveryConfig> recovery;
    /// Number of periods after which the challenge goals repeat.
    std::optional<int32_t> repeat_after;
    models::ModelResetConfig reset_config;
    /// Duration of each goal rotation period. Valid values: DAILY, WEEKLY, MONTHLY, NONE.
    std::string rotation;
    /// Timestamp when the challenge starts. Format: ISO 8601 (RFC 3339).
    std::string start_date;
    /// How a player's days are counted. Valid values: calendar, player.
    std::string start_mode;
    /// Current status of the challenge. Valid values: INIT, TIED, RETIRED.
    std::string status;
    /// Labels attached to the challenge for filtering and categorisation.
    std::optional<std::vector<std::string>> tags;
    std::optional<std::vector<models::ModelChallengeSlotResponse>> template_slots;
    /// Timestamp when the challenge was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Configuration for creating a new challenge.
struct ModelCreateChallengeRequest {
    /// Number of goals to activate per rotation. Used when the challenge uses the RANDOMIZED assignment rule.
    std::optional<int32_t> active_goals_per_rotation;
    /// Rule controlling goal distribution among users. Valid values: FIXED, RANDOMIZED, UNSCHEDULED, CUSTOM.
    std::string assignment_rule;
    /// Grant the rewards of a completed goal without a claim call. Default false.
    bool auto_claim;
    /// Challenge code using only lowercase letters, numbers, and hyphens, starting and ending with a letter.
    std::string code;
    /// Optional text description of the challenge.
    std::optional<std::string> description;
    /// Number of rotation periods after which the challenge retires. Omit to use endDate or create a challenge that never ends.
    std::optional<int32_t> end_after;
    /// Timestamp when the challenge ends. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> end_date;
    /// Controls which goals are visible to users. SHOWALL shows all goals; PERIODONLY shows only active goals in the current rotation.
    std::string goals_visibility;
    /// How long a recoverable streak break is held before it becomes a new run (streak with recovery only): endOfDay (default, the end of the UTC day of the return activity) or endOfCycle (the end of the return cycle). Cannot change once the challenge is live.
    std::optional<std::string> hold_window;
    /// How progress through the cycles is counted. fixedCalendar (default); cumulative (the Nth reward for the Nth active cycle) or streak (one step per cycle in a row; a missed cycle starts a new run). cumulative and streak always start on the player's first cycle. Cannot change once the challenge is live.
    std::optional<std::string> model;
    /// Display name of the challenge.
    std::string name;
    /// What happens after the last step of a cumulative or streak track. stop (default) or restart. Cannot change once the challenge is live.
    std::optional<std::string> on_track_end;
    /// Whether goals randomize to a new period each rotation. When false, each goal stays in the same period.
    std::optional<bool> randomized_per_rotation;
    /// Missed-cycle recovery config (startMode player only). A change of a live challenge applies from the next reset.
    std::optional<models::ModelRecoveryConfig> recovery;
    /// Number of periods after which the challenge goals repeat.
    std::optional<int32_t> repeat_after;
    std::optional<models::ModelResetConfig> reset_config;
    /// Duration of each goal rotation period. Valid values: DAILY, WEEKLY, MONTHLY, NONE.
    std::string rotation;
    /// Timestamp when the challenge starts. Format: ISO 8601 (RFC 3339).
    std::string start_date;
    /// How a player's days are counted. calendar (default): every player follows the challenge calendar. player: each player's Day 1 is their own first day (DAILY, FIXED assignment with repeatAfter only; cannot change once the challenge is live).
    std::optional<std::string> start_mode;
    /// Labels attached to the challenge for filtering and categorisation.
    std::optional<std::vector<std::string>> tags;
};
/// Configuration fields for updating an existing challenge.
struct ModelUpdateChallengeRequest {
    /// Number of goals to activate per rotation. Used when the challenge uses the RANDOMIZED assignment rule.
    std::optional<int32_t> active_goals_per_rotation;
    /// Rule controlling goal distribution among users. Valid values: FIXED, RANDOMIZED, UNSCHEDULED, CUSTOM.
    std::optional<std::string> assignment_rule;
    /// Grant the rewards of a completed goal without a claim call. Omitted keeps the current value. Turning it on records autoClaimEnabledAt; only goals completed from then on are auto-claimed.
    std::optional<bool> auto_claim;
    /// Optional text description of the challenge.
    std::optional<std::string> description;
    /// Number of rotation periods after which the challenge retires.
    std::optional<int32_t> end_after;
    /// Timestamp when the challenge ends. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> end_date;
    /// Controls which goals are visible to users. SHOWALL shows all goals; PERIODONLY shows only active goals in the current rotation.
    std::optional<std::string> goals_visibility;
    /// How long a recoverable streak break is held before it becomes a new run (streak with recovery only): endOfDay (default, the end of the UTC day of the return activity) or endOfCycle (the end of the return cycle). Cannot change once the challenge is live.
    std::optional<std::string> hold_window;
    /// How progress through the cycles is counted. fixedCalendar (default); cumulative (the Nth reward for the Nth active cycle) or streak (one step per cycle in a row; a missed cycle starts a new run). cumulative and streak always start on the player's first cycle. Cannot change once the challenge is live.
    std::optional<std::string> model;
    /// Display name of the challenge.
    std::optional<std::string> name;
    /// What happens after the last step of a cumulative or streak track. stop (default) or restart. Cannot change once the challenge is live.
    std::optional<std::string> on_track_end;
    /// Whether each goal is randomly assigned to a new period each rotation.
    std::optional<bool> randomized_per_rotation;
    /// Missed-cycle recovery config (startMode player only). A change of a live challenge applies from the next reset.
    std::optional<models::ModelRecoveryConfig> recovery;
    /// Number of periods after which the challenge goals repeat.
    std::optional<int32_t> repeat_after;
    std::optional<models::ModelResetConfig> reset_config;
    /// Duration of each goal rotation period. Valid values: DAILY, WEEKLY, MONTHLY, NONE.
    std::optional<std::string> rotation;
    /// Timestamp when the challenge starts. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> start_date;
    /// How a player's days are counted. calendar (default) or player. Cannot change once the challenge is live.
    std::optional<std::string> start_mode;
    /// Labels attached to the challenge for filtering and categorisation.
    std::optional<std::vector<std::string>> tags;
};
/// Configuration for creating a new goal within a challenge.
struct ModelCreateGoalRequest {
    /// Unique code identifying the goal within the challenge.
    std::string code;
    /// Optional text description of the goal.
    std::optional<std::string> description;
    /// Whether the goal is active for player progression when assigned to a schedule period.
    bool is_active;
    /// Display name of the goal.
    std::string name;
    /// Groups of requirements players must meet to complete this goal. Groups combine using OR logic.
    std::optional<std::vector<models::ModelRequirement>> requirement_groups;
    /// Rewards granted to players upon goal completion.
    std::optional<std::vector<models::ModelReward>> rewards;
    std::optional<models::ModelGoalScheduleRequest> schedule;
    /// Labels attached to the goal for filtering and categorisation.
    std::optional<std::vector<std::string>> tags;
};
/// Goal details as included in a schedule response.
struct ModelGoalInSchedulesResponse {
    /// Unique code identifying the challenge this goal belongs to.
    std::string challenge_code;
    /// Unique code identifying the goal.
    std::string code;
    /// Goal creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Optional text description of the goal.
    std::string description;
    /// Whether the goal is currently active for player progression.
    bool is_active;
    /// Display name of the goal.
    std::string name;
    /// Namespace the goal belongs to.
    std::string namespace_;
    /// Groups of requirements players must meet to complete this goal.
    std::vector<models::ModelRequirement> requirement_groups;
    /// Rewards granted upon goal completion.
    std::vector<models::ModelReward> rewards;
    /// Labels attached to the goal.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the goal was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Metadata summary of a goal, including its code, name, and requirements.
struct ModelGoalMeta {
    /// Unique code identifying the goal.
    std::string code;
    /// Optional text description of the goal.
    std::string description;
    /// Display name of the goal.
    std::string name;
    /// Groups of requirements players must meet to complete this goal.
    std::vector<models::ModelRequirement> requirement_groups;
    /// Rewards granted upon goal completion.
    std::vector<models::ModelReward> rewards;
    /// Labels attached to the goal.
    std::optional<std::vector<std::string>> tags;
};
/// Full goal configuration and metadata returned from goal operations.
struct ModelGoalResponse {
    /// Unique code identifying the challenge this goal belongs to.
    std::string challenge_code;
    /// Unique code identifying the goal.
    std::string code;
    /// Goal creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Optional text description of the goal.
    std::string description;
    /// Whether the goal is currently active for player progression.
    bool is_active;
    /// Display name of the goal.
    std::string name;
    /// Namespace the goal belongs to.
    std::string namespace_;
    /// Groups of requirements players must meet to complete this goal.
    std::vector<models::ModelRequirement> requirement_groups;
    /// Rewards granted upon goal completion.
    std::vector<models::ModelReward> rewards;
    /// Time range during which this goal is available to players. Used with the FIXED assignment rule.
    std::optional<models::ModelGoalSchedule> schedule;
    /// Labels attached to the goal.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the goal was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Configuration fields for updating an existing goal.
struct ModelUpdateGoalRequest {
    /// Optional text description of the goal.
    std::optional<std::string> description;
    /// Whether the goal is active for player progression when assigned to a schedule period.
    std::optional<bool> is_active;
    /// Display name of the goal.
    std::string name;
    /// Updated groups of requirements players must meet to complete this goal.
    std::optional<std::vector<models::ModelRequirement>> requirement_groups;
    /// Updated rewards granted upon goal completion.
    std::optional<std::vector<models::ModelReward>> rewards;
    std::optional<models::ModelGoalScheduleRequest> schedule;
    /// Labels attached to the goal for filtering and categorisation.
    std::optional<std::vector<std::string>> tags;
};
struct ModelTrackResponse {
    /// Whether the player already took a step in the current cycle.
    bool advanced_this_cycle;
    /// Challenge model. Valid values: cumulative, streak.
    std::string model;
    /// The step the next active cycle gives, 0 when the run is complete.
    int32_t next_step;
    /// A streak break held until the missed cycles are recovered, the player restarts, or holdUntil passes.
    std::optional<models::ModelPendingBreakResponse> pending_break;
    /// The run before the current one, while one of its steps still has a reward to claim.
    std::optional<models::ModelPreviousRunResponse> previous_run;
    /// Run of the player, starting at 1. A new run starts after the last step when onTrackEnd is restart.
    int32_t run;
    /// Whether the run has no step left.
    bool run_complete;
    /// State of the steps of the run, as ranges.
    std::vector<models::ModelTrackStateRange> states;
    /// Steps done in the run.
    int32_t step;
    /// Consecutive cycles counted in the current streak; 0 once a cycle was missed (the next activity starts a new run).
    std::optional<int32_t> streak;
    /// Whether the streak resets if the current cycle ends without a step: the previous cycle counted and this one not yet.
    std::optional<bool> streak_at_risk;
    /// Steps of the track.
    int32_t total_steps;
};
/// Paginated list of challenges.
struct ModelListChallengeResponse {
    /// Challenges on the current page.
    std::vector<models::ModelChallengeResponse> data;
    models::ModelPagination paging;
};
struct ModelCurrentRoundSlotResponse {
    std::optional<std::string> end_time;
    std::vector<models::ModelGoalInSchedulesResponse> goals;
    int32_t index;
    std::string start_time;
};
/// A challenge rotation period with its time window and active goals.
struct ModelScheduleResponse {
    /// End of the rotation period. Format: ISO 8601 (RFC 3339).
    std::string end_time;
    /// Goals active during this rotation period.
    std::vector<models::ModelGoalInSchedulesResponse> goals;
    /// Start of the rotation period. Format: ISO 8601 (RFC 3339).
    std::string start_time;
};
struct ModelTemplateSlotResponse {
    std::vector<models::ModelGoalInSchedulesResponse> goals;
    int32_t index;
};
/// A user's progression record for a specific goal within a challenge.
struct ModelGoalProgressionResponse {
    /// Unique code identifying the challenge this progression belongs to.
    std::string challenge_code;
    /// Timestamp when the user completed the goal. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> completed_at;
    models::ModelGoalMeta goal;
    /// Unique code identifying the goal.
    std::string goal_code;
    /// Unique identifier for the goal progression record.
    std::string goal_progression_id;
    /// Current progress values for each predicate in the goal.
    std::vector<models::ModelRequirementProgressionResponse> requirement_progressions;
    /// Completion status of the goal for this user. Valid values: COMPLETED, IN_PROGRESS.
    std::string status;
    /// Rewards available for the user to claim after completing this goal.
    std::optional<std::vector<models::ModelClaimableUserReward>> to_claim_rewards;
};
/// Paginated list of goals for a challenge.
struct ModelGetGoalsResponse {
    /// Goals on the current page.
    std::vector<models::ModelGoalResponse> data;
    models::ModelChallengeResponse meta;
    models::ModelPagination paging;
};
/// Pairing of a goal with its display order within a schedule.
struct ModelGoalOrder {
    models::ModelGoalResponse goal;
    /// Display order position of the goal within the schedule.
    int32_t order;
};
/// Paginated list of challenge schedules.
struct ModelListSchedulesResponse {
    /// Schedule entries on the current page.
    std::vector<models::ModelScheduleResponse> data;
    models::ModelPagination paging;
};
struct ModelGetSlotsResponse {
    std::vector<models::ModelCurrentRoundSlotResponse> current_round;
    std::optional<std::vector<models::ModelTemplateSlotResponse>> template_slots;
};
/// Paginated list of a user's goal progressions for a challenge.
struct ModelUserProgressionResponse {
    /// State of every cycle of the player's current loop (at most 366 entries).
    std::optional<std::vector<models::ModelCycleStateResponse>> cycles;
    /// Goal progressions on the current page.
    std::vector<models::ModelGoalProgressionResponse> data;
    models::ModelUserProgressionResponseMeta meta;
    models::ModelPagination paging;
    /// What the player can recover now.
    std::optional<models::ModelRecoveryStatusResponse> recovery;
    /// The player's place on the track of a cumulative or streak challenge.
    std::optional<models::ModelTrackResponse> track;
};
/// A rotation schedule period for a challenge, including the active goals and time window.
struct ModelSchedule {
    /// Unique code identifying the challenge this schedule belongs to.
    std::string challenge_code;
    /// Schedule creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// End of the schedule period. Format: ISO 8601 (RFC 3339).
    std::string end_time;
    /// Goals that are active during this schedule period.
    std::vector<models::ModelGoalOrder> goals;
    /// Namespace the schedule belongs to.
    std::string namespace_;
    /// Start of the schedule period. Format: ISO 8601 (RFC 3339).
    std::string start_time;
    /// Timestamp when the schedule was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};

inline void from_json(nlohmann::json const& j, IamPermission& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
}
inline void to_json(nlohmann::json& j, IamPermission const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resource", o.resource}};
}
inline void from_json(nlohmann::json const& j, ModelChallengeReference& o)
{
    if (j.contains("challengeCode") && !j.at("challengeCode").is_null())
        j.at("challengeCode").get_to(o.challenge_code);
    if (j.contains("goalCode") && !j.at("goalCode").is_null())
        j.at("goalCode").get_to(o.goal_code);
}
inline void to_json(nlohmann::json& j, ModelChallengeReference const& o)
{
    j = nlohmann::json{
        {"challengeCode", o.challenge_code},
        {"goalCode", o.goal_code}};
}
inline void from_json(nlohmann::json const& j, ModelChallengeSlotResponse& o)
{
    if (j.contains("goals") && !j.at("goals").is_null())
        j.at("goals").get_to(o.goals);
}
inline void to_json(nlohmann::json& j, ModelChallengeSlotResponse const& o)
{
    j = nlohmann::json{
        {"goals", o.goals}};
}
inline void from_json(nlohmann::json const& j, ModelClaimUserRewardsByGoalCodeRequest& o)
{
    if (j.contains("goalCode") && !j.at("goalCode").is_null())
        j.at("goalCode").get_to(o.goal_code);
}
inline void to_json(nlohmann::json& j, ModelClaimUserRewardsByGoalCodeRequest const& o)
{
    j = nlohmann::json{
        {"goalCode", o.goal_code}};
}
inline void from_json(nlohmann::json const& j, ModelClaimUserRewardsReq& o)
{
    if (j.contains("rewardIDs") && !j.at("rewardIDs").is_null())
        j.at("rewardIDs").get_to(o.reward_i_ds);
}
inline void to_json(nlohmann::json& j, ModelClaimUserRewardsReq const& o)
{
    j = nlohmann::json{
        {"rewardIDs", o.reward_i_ds}};
}
inline void from_json(nlohmann::json const& j, ModelClaimUsersRewardsRequest& o)
{
    if (j.contains("rewardIds") && !j.at("rewardIds").is_null())
        j.at("rewardIds").get_to(o.reward_ids);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelClaimUsersRewardsRequest const& o)
{
    j = nlohmann::json{
        {"rewardIds", o.reward_ids},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelClaimableUserReward& o)
{
    if (j.contains("goalProgressionId") && !j.at("goalProgressionId").is_null())
        j.at("goalProgressionId").get_to(o.goal_progression_id);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("itemId") && !j.at("itemId").is_null())
        j.at("itemId").get_to(o.item_id);
    if (j.contains("itemName") && !j.at("itemName").is_null())
        j.at("itemName").get_to(o.item_name);
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelClaimableUserReward const& o)
{
    j = nlohmann::json{
        {"goalProgressionId", o.goal_progression_id},
        {"id", o.id},
        {"itemId", o.item_id},
        {"itemName", o.item_name},
        {"qty", o.qty},
        {"status", o.status},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ModelCycleCost& o)
{
    if (j.contains("cost") && !j.at("cost").is_null())
        j.at("cost").get_to(o.cost);
    if (j.contains("cycle") && !j.at("cycle").is_null())
        j.at("cycle").get_to(o.cycle);
}
inline void to_json(nlohmann::json& j, ModelCycleCost const& o)
{
    j = nlohmann::json{
        {"cost", o.cost},
        {"cycle", o.cycle}};
}
inline void from_json(nlohmann::json const& j, ModelCycleStateResponse& o)
{
    if (j.contains("cost") && !j.at("cost").is_null())
        o.cost = j.at("cost").get<int64_t>();
    if (j.contains("cycle") && !j.at("cycle").is_null())
        j.at("cycle").get_to(o.cycle);
    if (j.contains("cycleStart") && !j.at("cycleStart").is_null())
        j.at("cycleStart").get_to(o.cycle_start);
    if (j.contains("state") && !j.at("state").is_null())
        j.at("state").get_to(o.state);
}
inline void to_json(nlohmann::json& j, ModelCycleStateResponse const& o)
{
    j = nlohmann::json{
        {"cycle", o.cycle},
        {"cycleStart", o.cycle_start},
        {"state", o.state}};
    if (o.cost.has_value())
        j["cost"] = o.cost.value();
}
inline void from_json(nlohmann::json const& j, ModelEvaluatePlayerProgressionRequest& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        o.user_ids = j.at("userIds").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelEvaluatePlayerProgressionRequest const& o)
{
    j = nlohmann::json{};
    if (o.user_ids.has_value())
        j["userIds"] = o.user_ids.value();
}
inline void from_json(nlohmann::json const& j, ModelFailedClaimReward& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
}
inline void to_json(nlohmann::json& j, ModelFailedClaimReward const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"reason", o.reason}};
}
inline void from_json(nlohmann::json const& j, ModelFailedGrant& o)
{
    if (j.contains("ambiguous") && !j.at("ambiguous").is_null())
        j.at("ambiguous").get_to(o.ambiguous);
    if (j.contains("attempts") && !j.at("attempts").is_null())
        j.at("attempts").get_to(o.attempts);
    if (j.contains("challengeCode") && !j.at("challengeCode").is_null())
        j.at("challengeCode").get_to(o.challenge_code);
    if (j.contains("failureReason") && !j.at("failureReason").is_null())
        o.failure_reason = j.at("failureReason").get<std::string>();
    if (j.contains("goalCode") && !j.at("goalCode").is_null())
        j.at("goalCode").get_to(o.goal_code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("itemId") && !j.at("itemId").is_null())
        j.at("itemId").get_to(o.item_id);
    if (j.contains("lastError") && !j.at("lastError").is_null())
        o.last_error = j.at("lastError").get<std::string>();
    if (j.contains("nextRetryAt") && !j.at("nextRetryAt").is_null())
        j.at("nextRetryAt").get_to(o.next_retry_at);
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelFailedGrant const& o)
{
    j = nlohmann::json{
        {"ambiguous", o.ambiguous},
        {"attempts", o.attempts},
        {"challengeCode", o.challenge_code},
        {"goalCode", o.goal_code},
        {"id", o.id},
        {"itemId", o.item_id},
        {"nextRetryAt", o.next_retry_at},
        {"qty", o.qty},
        {"status", o.status},
        {"type", o.type},
        {"userId", o.user_id}};
    if (o.failure_reason.has_value())
        j["failureReason"] = o.failure_reason.value();
    if (o.last_error.has_value())
        j["lastError"] = o.last_error.value();
}
inline void from_json(nlohmann::json const& j, ModelFixStreakReq& o)
{
    if (j.contains("grantFromStep") && !j.at("grantFromStep").is_null())
        o.grant_from_step = j.at("grantFromStep").get<int32_t>();
    if (j.contains("grantRewards") && !j.at("grantRewards").is_null())
        j.at("grantRewards").get_to(o.grant_rewards);
    if (j.contains("lastStepCycle") && !j.at("lastStepCycle").is_null())
        o.last_step_cycle = j.at("lastStepCycle").get<std::string>();
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("step") && !j.at("step").is_null())
        j.at("step").get_to(o.step);
}
inline void to_json(nlohmann::json& j, ModelFixStreakReq const& o)
{
    j = nlohmann::json{
        {"grantRewards", o.grant_rewards},
        {"reason", o.reason},
        {"step", o.step}};
    if (o.grant_from_step.has_value())
        j["grantFromStep"] = o.grant_from_step.value();
    if (o.last_step_cycle.has_value())
        j["lastStepCycle"] = o.last_step_cycle.value();
}
inline void from_json(nlohmann::json const& j, ModelGoalSchedule& o)
{
    if (j.contains("endTime") && !j.at("endTime").is_null())
        o.end_time = j.at("endTime").get<std::string>();
    if (j.contains("order") && !j.at("order").is_null())
        j.at("order").get_to(o.order);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
}
inline void to_json(nlohmann::json& j, ModelGoalSchedule const& o)
{
    j = nlohmann::json{
        {"order", o.order},
        {"startTime", o.start_time}};
    if (o.end_time.has_value())
        j["endTime"] = o.end_time.value();
}
inline void from_json(nlohmann::json const& j, ModelGoalScheduleRequest& o)
{
    if (j.contains("endTime") && !j.at("endTime").is_null())
        o.end_time = j.at("endTime").get<std::string>();
    if (j.contains("order") && !j.at("order").is_null())
        j.at("order").get_to(o.order);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
}
inline void to_json(nlohmann::json& j, ModelGoalScheduleRequest const& o)
{
    j = nlohmann::json{
        {"order", o.order},
        {"startTime", o.start_time}};
    if (o.end_time.has_value())
        j["endTime"] = o.end_time.value();
}
inline void from_json(nlohmann::json const& j, ModelMoveGoalToSlotRequest& o)
{
    if (j.contains("slotIndex") && !j.at("slotIndex").is_null())
        j.at("slotIndex").get_to(o.slot_index);
}
inline void to_json(nlohmann::json& j, ModelMoveGoalToSlotRequest const& o)
{
    j = nlohmann::json{
        {"slotIndex", o.slot_index}};
}
inline void from_json(nlohmann::json const& j, ModelPagination& o)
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
inline void to_json(nlohmann::json& j, ModelPagination const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelPluginAsignmentAppConfig& o)
{
    if (j.contains("appName") && !j.at("appName").is_null())
        j.at("appName").get_to(o.app_name);
}
inline void to_json(nlohmann::json& j, ModelPluginAsignmentAppConfig const& o)
{
    j = nlohmann::json{
        {"appName", o.app_name}};
}
inline void from_json(nlohmann::json const& j, ModelPluginAssignmentCustomConfig& o)
{
    if (j.contains("grpcServerAddress") && !j.at("grpcServerAddress").is_null())
        j.at("grpcServerAddress").get_to(o.grpc_server_address);
}
inline void to_json(nlohmann::json& j, ModelPluginAssignmentCustomConfig const& o)
{
    j = nlohmann::json{
        {"grpcServerAddress", o.grpc_server_address}};
}
inline void from_json(nlohmann::json const& j, ModelPluginAssignmentRequest& o)
{
    if (j.contains("appName") && !j.at("appName").is_null())
        o.app_name = j.at("appName").get<std::string>();
    if (j.contains("extendType") && !j.at("extendType").is_null())
        j.at("extendType").get_to(o.extend_type);
    if (j.contains("grpcServerAddress") && !j.at("grpcServerAddress").is_null())
        o.grpc_server_address = j.at("grpcServerAddress").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelPluginAssignmentRequest const& o)
{
    j = nlohmann::json{
        {"extendType", o.extend_type}};
    if (o.app_name.has_value())
        j["appName"] = o.app_name.value();
    if (o.grpc_server_address.has_value())
        j["grpcServerAddress"] = o.grpc_server_address.value();
}
inline void from_json(nlohmann::json const& j, ModelPredicate& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        o.id = j.at("id").get<std::string>();
    if (j.contains("matcher") && !j.at("matcher").is_null())
        j.at("matcher").get_to(o.matcher);
    if (j.contains("parameterName") && !j.at("parameterName").is_null())
        j.at("parameterName").get_to(o.parameter_name);
    if (j.contains("parameterType") && !j.at("parameterType").is_null())
        j.at("parameterType").get_to(o.parameter_type);
    if (j.contains("statCycleId") && !j.at("statCycleId").is_null())
        o.stat_cycle_id = j.at("statCycleId").get<std::string>();
    if (j.contains("targetValue") && !j.at("targetValue").is_null())
        j.at("targetValue").get_to(o.target_value);
}
inline void to_json(nlohmann::json& j, ModelPredicate const& o)
{
    j = nlohmann::json{
        {"matcher", o.matcher},
        {"parameterName", o.parameter_name},
        {"parameterType", o.parameter_type},
        {"targetValue", o.target_value}};
    if (o.id.has_value())
        j["id"] = o.id.value();
    if (o.stat_cycle_id.has_value())
        j["statCycleId"] = o.stat_cycle_id.value();
}
inline void from_json(nlohmann::json const& j, ModelRecoverableCycleResponse& o)
{
    if (j.contains("cost") && !j.at("cost").is_null())
        j.at("cost").get_to(o.cost);
    if (j.contains("cycleStart") && !j.at("cycleStart").is_null())
        j.at("cycleStart").get_to(o.cycle_start);
    if (j.contains("state") && !j.at("state").is_null())
        j.at("state").get_to(o.state);
}
inline void to_json(nlohmann::json& j, ModelRecoverableCycleResponse const& o)
{
    j = nlohmann::json{
        {"cost", o.cost},
        {"cycleStart", o.cycle_start},
        {"state", o.state}};
}
inline void from_json(nlohmann::json const& j, ModelRecoveryStatusResponse& o)
{
    if (j.contains("currencyCode") && !j.at("currencyCode").is_null())
        o.currency_code = j.at("currencyCode").get<std::string>();
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("freeRemaining") && !j.at("freeRemaining").is_null())
        o.free_remaining = j.at("freeRemaining").get<int32_t>();
    if (j.contains("paidRemaining") && !j.at("paidRemaining").is_null())
        o.paid_remaining = j.at("paidRemaining").get<int32_t>();
    if (j.contains("perDayRemaining") && !j.at("perDayRemaining").is_null())
        o.per_day_remaining = j.at("perDayRemaining").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ModelRecoveryStatusResponse const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled}};
    if (o.currency_code.has_value())
        j["currencyCode"] = o.currency_code.value();
    if (o.free_remaining.has_value())
        j["freeRemaining"] = o.free_remaining.value();
    if (o.paid_remaining.has_value())
        j["paidRemaining"] = o.paid_remaining.value();
    if (o.per_day_remaining.has_value())
        j["perDayRemaining"] = o.per_day_remaining.value();
}
inline void from_json(nlohmann::json const& j, ModelRegrantRewardsReq& o)
{
    if (j.contains("confirmAmbiguous") && !j.at("confirmAmbiguous").is_null())
        j.at("confirmAmbiguous").get_to(o.confirm_ambiguous);
    if (j.contains("rewardIds") && !j.at("rewardIds").is_null())
        j.at("rewardIds").get_to(o.reward_ids);
}
inline void to_json(nlohmann::json& j, ModelRegrantRewardsReq const& o)
{
    j = nlohmann::json{
        {"confirmAmbiguous", o.confirm_ambiguous},
        {"rewardIds", o.reward_ids}};
}
inline void from_json(nlohmann::json const& j, ModelRequirementProgressionResponse& o)
{
    if (j.contains("completedAt") && !j.at("completedAt").is_null())
        o.completed_at = j.at("completedAt").get<std::string>();
    if (j.contains("currentValue") && !j.at("currentValue").is_null())
        j.at("currentValue").get_to(o.current_value);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("matcher") && !j.at("matcher").is_null())
        j.at("matcher").get_to(o.matcher);
    if (j.contains("parameterName") && !j.at("parameterName").is_null())
        j.at("parameterName").get_to(o.parameter_name);
    if (j.contains("parameterType") && !j.at("parameterType").is_null())
        j.at("parameterType").get_to(o.parameter_type);
    if (j.contains("statCycleId") && !j.at("statCycleId").is_null())
        o.stat_cycle_id = j.at("statCycleId").get<std::string>();
    if (j.contains("targetValue") && !j.at("targetValue").is_null())
        j.at("targetValue").get_to(o.target_value);
}
inline void to_json(nlohmann::json& j, ModelRequirementProgressionResponse const& o)
{
    j = nlohmann::json{
        {"currentValue", o.current_value},
        {"id", o.id},
        {"matcher", o.matcher},
        {"parameterName", o.parameter_name},
        {"parameterType", o.parameter_type},
        {"targetValue", o.target_value}};
    if (o.completed_at.has_value())
        j["completedAt"] = o.completed_at.value();
    if (o.stat_cycle_id.has_value())
        j["statCycleId"] = o.stat_cycle_id.value();
}
inline void from_json(nlohmann::json const& j, ModelResetConfig& o)
{
    if (j.contains("resetDate") && !j.at("resetDate").is_null())
        o.reset_date = j.at("resetDate").get<int32_t>();
    if (j.contains("resetDay") && !j.at("resetDay").is_null())
        o.reset_day = j.at("resetDay").get<int32_t>();
    if (j.contains("resetTime") && !j.at("resetTime").is_null())
        o.reset_time = j.at("resetTime").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelResetConfig const& o)
{
    j = nlohmann::json{};
    if (o.reset_date.has_value())
        j["resetDate"] = o.reset_date.value();
    if (o.reset_day.has_value())
        j["resetDay"] = o.reset_day.value();
    if (o.reset_time.has_value())
        j["resetTime"] = o.reset_time.value();
}
inline void from_json(nlohmann::json const& j, ModelResolveFailedGrantsReq& o)
{
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("rewardIds") && !j.at("rewardIds").is_null())
        j.at("rewardIds").get_to(o.reward_ids);
}
inline void to_json(nlohmann::json& j, ModelResolveFailedGrantsReq const& o)
{
    j = nlohmann::json{
        {"reason", o.reason},
        {"rewardIds", o.reward_ids}};
}
inline void from_json(nlohmann::json const& j, ModelResolveSkippedReward& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
}
inline void to_json(nlohmann::json& j, ModelResolveSkippedReward const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"reason", o.reason}};
}
inline void from_json(nlohmann::json const& j, ModelRetentionSettingsResponse& o)
{
    if (j.contains("cleanupMode") && !j.at("cleanupMode").is_null())
        j.at("cleanupMode").get_to(o.cleanup_mode);
    if (j.contains("firstDeleteAt") && !j.at("firstDeleteAt").is_null())
        o.first_delete_at = j.at("firstDeleteAt").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("readFilter") && !j.at("readFilter").is_null())
        j.at("readFilter").get_to(o.read_filter);
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
    if (j.contains("updatedBy") && !j.at("updatedBy").is_null())
        o.updated_by = j.at("updatedBy").get<std::string>();
    if (j.contains("warning") && !j.at("warning").is_null())
        o.warning = j.at("warning").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelRetentionSettingsResponse const& o)
{
    j = nlohmann::json{
        {"cleanupMode", o.cleanup_mode},
        {"namespace", o.namespace_},
        {"readFilter", o.read_filter},
        {"source", o.source}};
    if (o.first_delete_at.has_value())
        j["firstDeleteAt"] = o.first_delete_at.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
    if (o.updated_by.has_value())
        j["updatedBy"] = o.updated_by.value();
    if (o.warning.has_value())
        j["warning"] = o.warning.value();
}
inline void from_json(nlohmann::json const& j, ModelReward& o)
{
    if (j.contains("itemId") && !j.at("itemId").is_null())
        j.at("itemId").get_to(o.item_id);
    if (j.contains("itemName") && !j.at("itemName").is_null())
        j.at("itemName").get_to(o.item_name);
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelReward const& o)
{
    j = nlohmann::json{
        {"itemId", o.item_id},
        {"itemName", o.item_name},
        {"qty", o.qty},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ModelScheduleByGoalResponse& o)
{
    if (j.contains("endTime") && !j.at("endTime").is_null())
        j.at("endTime").get_to(o.end_time);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
}
inline void to_json(nlohmann::json& j, ModelScheduleByGoalResponse const& o)
{
    j = nlohmann::json{
        {"endTime", o.end_time},
        {"startTime", o.start_time}};
}
inline void from_json(nlohmann::json const& j, ModelStreakRestartResponse& o)
{
    if (j.contains("lastStepCycle") && !j.at("lastStepCycle").is_null())
        j.at("lastStepCycle").get_to(o.last_step_cycle);
    if (j.contains("run") && !j.at("run").is_null())
        j.at("run").get_to(o.run);
    if (j.contains("step") && !j.at("step").is_null())
        j.at("step").get_to(o.step);
}
inline void to_json(nlohmann::json& j, ModelStreakRestartResponse const& o)
{
    j = nlohmann::json{
        {"lastStepCycle", o.last_step_cycle},
        {"run", o.run},
        {"step", o.step}};
}
inline void from_json(nlohmann::json const& j, ModelStreakState& o)
{
    if (j.contains("lastStepCycle") && !j.at("lastStepCycle").is_null())
        j.at("lastStepCycle").get_to(o.last_step_cycle);
    if (j.contains("run") && !j.at("run").is_null())
        j.at("run").get_to(o.run);
    if (j.contains("step") && !j.at("step").is_null())
        j.at("step").get_to(o.step);
}
inline void to_json(nlohmann::json& j, ModelStreakState const& o)
{
    j = nlohmann::json{
        {"lastStepCycle", o.last_step_cycle},
        {"run", o.run},
        {"step", o.step}};
}
inline void from_json(nlohmann::json const& j, ModelTrackStateRange& o)
{
    if (j.contains("from") && !j.at("from").is_null())
        j.at("from").get_to(o.from);
    if (j.contains("state") && !j.at("state").is_null())
        j.at("state").get_to(o.state);
    if (j.contains("to") && !j.at("to").is_null())
        j.at("to").get_to(o.to);
}
inline void to_json(nlohmann::json& j, ModelTrackStateRange const& o)
{
    j = nlohmann::json{
        {"from", o.from},
        {"state", o.state},
        {"to", o.to}};
}
inline void from_json(nlohmann::json const& j, ModelUpdateChallengeScheduleRequest& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        o.end_date = j.at("endDate").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUpdateChallengeScheduleRequest const& o)
{
    j = nlohmann::json{
        {"action", o.action}};
    if (o.end_date.has_value())
        j["endDate"] = o.end_date.value();
}
inline void from_json(nlohmann::json const& j, ModelUpdateRetentionSettingsRequest& o)
{
    if (j.contains("cleanupMode") && !j.at("cleanupMode").is_null())
        j.at("cleanupMode").get_to(o.cleanup_mode);
}
inline void to_json(nlohmann::json& j, ModelUpdateRetentionSettingsRequest const& o)
{
    j = nlohmann::json{
        {"cleanupMode", o.cleanup_mode}};
}
inline void from_json(nlohmann::json const& j, ModelUserProgressionPeriodResponseMeta& o)
{
    if (j.contains("endTime") && !j.at("endTime").is_null())
        j.at("endTime").get_to(o.end_time);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
}
inline void to_json(nlohmann::json& j, ModelUserProgressionPeriodResponseMeta const& o)
{
    j = nlohmann::json{
        {"endTime", o.end_time},
        {"startTime", o.start_time}};
}
inline void from_json(nlohmann::json const& j, ModelUserReward& o)
{
    if (j.contains("challengeCode") && !j.at("challengeCode").is_null())
        j.at("challengeCode").get_to(o.challenge_code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("goalCode") && !j.at("goalCode").is_null())
        j.at("goalCode").get_to(o.goal_code);
    if (j.contains("goalProgressionId") && !j.at("goalProgressionId").is_null())
        j.at("goalProgressionId").get_to(o.goal_progression_id);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("itemId") && !j.at("itemId").is_null())
        j.at("itemId").get_to(o.item_id);
    if (j.contains("itemName") && !j.at("itemName").is_null())
        j.at("itemName").get_to(o.item_name);
    if (j.contains("qty") && !j.at("qty").is_null())
        j.at("qty").get_to(o.qty);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserReward const& o)
{
    j = nlohmann::json{
        {"challengeCode", o.challenge_code},
        {"createdAt", o.created_at},
        {"goalCode", o.goal_code},
        {"goalProgressionId", o.goal_progression_id},
        {"id", o.id},
        {"itemId", o.item_id},
        {"itemName", o.item_name},
        {"qty", o.qty},
        {"status", o.status},
        {"type", o.type},
        {"updatedAt", o.updated_at},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsPeriod& o)
{
    if (j.contains("endTime") && !j.at("endTime").is_null())
        j.at("endTime").get_to(o.end_time);
    if (j.contains("slot") && !j.at("slot").is_null())
        j.at("slot").get_to(o.slot);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
}
inline void to_json(nlohmann::json& j, ModelsPeriod const& o)
{
    j = nlohmann::json{
        {"endTime", o.end_time},
        {"slot", o.slot},
        {"startTime", o.start_time}};
}
inline void from_json(nlohmann::json const& j, ResponseError& o)
{
    if (j.contains("attributes") && !j.at("attributes").is_null())
        j.at("attributes").get_to(o.attributes);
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
        {"attributes", o.attributes},
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message},
        {"message", o.message},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, IamErrorResponse& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("requiredPermission") && !j.at("requiredPermission").is_null())
        o.required_permission = j.at("requiredPermission").get<models::IamPermission>();
}
inline void to_json(nlohmann::json& j, IamErrorResponse const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
    if (o.required_permission.has_value())
        j["requiredPermission"] = o.required_permission.value();
}
inline void from_json(nlohmann::json const& j, ModelItemReference& o)
{
    if (j.contains("module") && !j.at("module").is_null())
        j.at("module").get_to(o.module);
    if (j.contains("references") && !j.at("references").is_null())
        j.at("references").get_to(o.references);
}
inline void to_json(nlohmann::json& j, ModelItemReference const& o)
{
    j = nlohmann::json{
        {"module", o.module},
        {"references", o.references}};
}
inline void from_json(nlohmann::json const& j, ModelRecoveryConfig& o)
{
    if (j.contains("currencyCode") && !j.at("currencyCode").is_null())
        o.currency_code = j.at("currencyCode").get<std::string>();
    if (j.contains("cycleCosts") && !j.at("cycleCosts").is_null())
        o.cycle_costs = j.at("cycleCosts").get<std::vector<models::ModelCycleCost>>();
    if (j.contains("defaultCost") && !j.at("defaultCost").is_null())
        o.default_cost = j.at("defaultCost").get<int64_t>();
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("freePerMonth") && !j.at("freePerMonth").is_null())
        o.free_per_month = j.at("freePerMonth").get<int32_t>();
    if (j.contains("lookBack") && !j.at("lookBack").is_null())
        o.look_back = j.at("lookBack").get<int32_t>();
    if (j.contains("maxPerDay") && !j.at("maxPerDay").is_null())
        o.max_per_day = j.at("maxPerDay").get<int32_t>();
    if (j.contains("paidPerMonth") && !j.at("paidPerMonth").is_null())
        o.paid_per_month = j.at("paidPerMonth").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ModelRecoveryConfig const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled}};
    if (o.currency_code.has_value())
        j["currencyCode"] = o.currency_code.value();
    if (o.cycle_costs.has_value())
        j["cycleCosts"] = o.cycle_costs.value();
    if (o.default_cost.has_value())
        j["defaultCost"] = o.default_cost.value();
    if (o.free_per_month.has_value())
        j["freePerMonth"] = o.free_per_month.value();
    if (o.look_back.has_value())
        j["lookBack"] = o.look_back.value();
    if (o.max_per_day.has_value())
        j["maxPerDay"] = o.max_per_day.value();
    if (o.paid_per_month.has_value())
        j["paidPerMonth"] = o.paid_per_month.value();
}
inline void from_json(nlohmann::json const& j, ModelListFailedGrantsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListFailedGrantsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelPluginAssignmentResponse& o)
{
    if (j.contains("appConfig") && !j.at("appConfig").is_null())
        o.app_config = j.at("appConfig").get<models::ModelPluginAsignmentAppConfig>();
    if (j.contains("customConfig") && !j.at("customConfig").is_null())
        o.custom_config = j.at("customConfig").get<models::ModelPluginAssignmentCustomConfig>();
    if (j.contains("extendType") && !j.at("extendType").is_null())
        j.at("extendType").get_to(o.extend_type);
}
inline void to_json(nlohmann::json& j, ModelPluginAssignmentResponse const& o)
{
    j = nlohmann::json{
        {"extendType", o.extend_type}};
    if (o.app_config.has_value())
        j["appConfig"] = o.app_config.value();
    if (o.custom_config.has_value())
        j["customConfig"] = o.custom_config.value();
}
inline void from_json(nlohmann::json const& j, ModelRequirement& o)
{
    if (j.contains("operator") && !j.at("operator").is_null())
        j.at("operator").get_to(o.operator_);
    if (j.contains("predicates") && !j.at("predicates").is_null())
        j.at("predicates").get_to(o.predicates);
}
inline void to_json(nlohmann::json& j, ModelRequirement const& o)
{
    j = nlohmann::json{
        {"operator", o.operator_},
        {"predicates", o.predicates}};
}
inline void from_json(nlohmann::json const& j, ModelPendingBreakResponse& o)
{
    if (j.contains("holdUntil") && !j.at("holdUntil").is_null())
        j.at("holdUntil").get_to(o.hold_until);
    if (j.contains("recoverableCycles") && !j.at("recoverableCycles").is_null())
        j.at("recoverableCycles").get_to(o.recoverable_cycles);
}
inline void to_json(nlohmann::json& j, ModelPendingBreakResponse const& o)
{
    j = nlohmann::json{
        {"holdUntil", o.hold_until},
        {"recoverableCycles", o.recoverable_cycles}};
}
inline void from_json(nlohmann::json const& j, ModelResolveFailedGrantsResponse& o)
{
    if (j.contains("notResolved") && !j.at("notResolved").is_null())
        j.at("notResolved").get_to(o.not_resolved);
    if (j.contains("resolved") && !j.at("resolved").is_null())
        j.at("resolved").get_to(o.resolved);
}
inline void to_json(nlohmann::json& j, ModelResolveFailedGrantsResponse const& o)
{
    j = nlohmann::json{
        {"notResolved", o.not_resolved},
        {"resolved", o.resolved}};
}
inline void from_json(nlohmann::json const& j, ModelListScheduleByGoalResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListScheduleByGoalResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelFixStreakResponse& o)
{
    if (j.contains("after") && !j.at("after").is_null())
        j.at("after").get_to(o.after);
    if (j.contains("before") && !j.at("before").is_null())
        j.at("before").get_to(o.before);
    if (j.contains("grantedRewardIds") && !j.at("grantedRewardIds").is_null())
        j.at("grantedRewardIds").get_to(o.granted_reward_ids);
    if (j.contains("notGrantedRewardIds") && !j.at("notGrantedRewardIds").is_null())
        j.at("notGrantedRewardIds").get_to(o.not_granted_reward_ids);
}
inline void to_json(nlohmann::json& j, ModelFixStreakResponse const& o)
{
    j = nlohmann::json{
        {"after", o.after},
        {"before", o.before},
        {"grantedRewardIds", o.granted_reward_ids},
        {"notGrantedRewardIds", o.not_granted_reward_ids}};
}
inline void from_json(nlohmann::json const& j, ModelPreviousRunResponse& o)
{
    if (j.contains("run") && !j.at("run").is_null())
        j.at("run").get_to(o.run);
    if (j.contains("states") && !j.at("states").is_null())
        j.at("states").get_to(o.states);
}
inline void to_json(nlohmann::json& j, ModelPreviousRunResponse const& o)
{
    j = nlohmann::json{
        {"run", o.run},
        {"states", o.states}};
}
inline void from_json(nlohmann::json const& j, ModelUserProgressionResponseMeta& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        o.end_date = j.at("endDate").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("period") && !j.at("period").is_null())
        j.at("period").get_to(o.period);
    if (j.contains("startDate") && !j.at("startDate").is_null())
        j.at("startDate").get_to(o.start_date);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserProgressionResponseMeta const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"description", o.description},
        {"name", o.name},
        {"period", o.period},
        {"startDate", o.start_date},
        {"userId", o.user_id}};
    if (o.end_date.has_value())
        j["endDate"] = o.end_date.value();
}
inline void from_json(nlohmann::json const& j, ApiPartialClaimErrorBody& o)
{
    if (j.contains("attributes") && !j.at("attributes").is_null())
        j.at("attributes").get_to(o.attributes);
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("failed") && !j.at("failed").is_null())
        j.at("failed").get_to(o.failed);
    if (j.contains("granted") && !j.at("granted").is_null())
        j.at("granted").get_to(o.granted);
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApiPartialClaimErrorBody const& o)
{
    j = nlohmann::json{
        {"attributes", o.attributes},
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message},
        {"failed", o.failed},
        {"granted", o.granted},
        {"message", o.message},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelListUserRewardsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListUserRewardsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelRecoverCycleResponse& o)
{
    if (j.contains("rewards") && !j.at("rewards").is_null())
        j.at("rewards").get_to(o.rewards);
}
inline void to_json(nlohmann::json& j, ModelRecoverCycleResponse const& o)
{
    j = nlohmann::json{
        {"rewards", o.rewards}};
}
inline void from_json(nlohmann::json const& j, ModelRegrantRewardsResponse& o)
{
    if (j.contains("failed") && !j.at("failed").is_null())
        j.at("failed").get_to(o.failed);
    if (j.contains("granted") && !j.at("granted").is_null())
        j.at("granted").get_to(o.granted);
}
inline void to_json(nlohmann::json& j, ModelRegrantRewardsResponse const& o)
{
    j = nlohmann::json{
        {"failed", o.failed},
        {"granted", o.granted}};
}
inline void from_json(nlohmann::json const& j, ModelListPeriodsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListPeriodsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelClaimUsersRewardsResponse& o)
{
    if (j.contains("errorDetail") && !j.at("errorDetail").is_null())
        o.error_detail = j.at("errorDetail").get<models::ResponseError>();
    if (j.contains("failed") && !j.at("failed").is_null())
        o.failed = j.at("failed").get<std::vector<models::ModelFailedClaimReward>>();
    if (j.contains("isSuccess") && !j.at("isSuccess").is_null())
        j.at("isSuccess").get_to(o.is_success);
    if (j.contains("rewards") && !j.at("rewards").is_null())
        j.at("rewards").get_to(o.rewards);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelClaimUsersRewardsResponse const& o)
{
    j = nlohmann::json{
        {"isSuccess", o.is_success},
        {"rewards", o.rewards},
        {"userId", o.user_id}};
    if (o.error_detail.has_value())
        j["errorDetail"] = o.error_detail.value();
    if (o.failed.has_value())
        j["failed"] = o.failed.value();
}
inline void from_json(nlohmann::json const& j, ModelItemReferenceResponse& o)
{
    if (j.contains("references") && !j.at("references").is_null())
        j.at("references").get_to(o.references);
}
inline void to_json(nlohmann::json& j, ModelItemReferenceResponse const& o)
{
    j = nlohmann::json{
        {"references", o.references}};
}
inline void from_json(nlohmann::json const& j, ModelChallengeResponse& o)
{
    if (j.contains("activeGoalsPerRotation") && !j.at("activeGoalsPerRotation").is_null())
        j.at("activeGoalsPerRotation").get_to(o.active_goals_per_rotation);
    if (j.contains("assignmentRule") && !j.at("assignmentRule").is_null())
        j.at("assignmentRule").get_to(o.assignment_rule);
    if (j.contains("autoClaim") && !j.at("autoClaim").is_null())
        j.at("autoClaim").get_to(o.auto_claim);
    if (j.contains("autoClaimEnabledAt") && !j.at("autoClaimEnabledAt").is_null())
        o.auto_claim_enabled_at = j.at("autoClaimEnabledAt").get<std::string>();
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("endAfter") && !j.at("endAfter").is_null())
        o.end_after = j.at("endAfter").get<int32_t>();
    if (j.contains("endDate") && !j.at("endDate").is_null())
        o.end_date = j.at("endDate").get<std::string>();
    if (j.contains("goalsVisibility") && !j.at("goalsVisibility").is_null())
        j.at("goalsVisibility").get_to(o.goals_visibility);
    if (j.contains("holdWindow") && !j.at("holdWindow").is_null())
        o.hold_window = j.at("holdWindow").get<std::string>();
    if (j.contains("model") && !j.at("model").is_null())
        j.at("model").get_to(o.model);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("onTrackEnd") && !j.at("onTrackEnd").is_null())
        j.at("onTrackEnd").get_to(o.on_track_end);
    if (j.contains("randomizedPerRotation") && !j.at("randomizedPerRotation").is_null())
        j.at("randomizedPerRotation").get_to(o.randomized_per_rotation);
    if (j.contains("recovery") && !j.at("recovery").is_null())
        o.recovery = j.at("recovery").get<models::ModelRecoveryConfig>();
    if (j.contains("repeatAfter") && !j.at("repeatAfter").is_null())
        o.repeat_after = j.at("repeatAfter").get<int32_t>();
    if (j.contains("resetConfig") && !j.at("resetConfig").is_null())
        j.at("resetConfig").get_to(o.reset_config);
    if (j.contains("rotation") && !j.at("rotation").is_null())
        j.at("rotation").get_to(o.rotation);
    if (j.contains("startDate") && !j.at("startDate").is_null())
        j.at("startDate").get_to(o.start_date);
    if (j.contains("startMode") && !j.at("startMode").is_null())
        j.at("startMode").get_to(o.start_mode);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("templateSlots") && !j.at("templateSlots").is_null())
        o.template_slots = j.at("templateSlots").get<std::vector<models::ModelChallengeSlotResponse>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelChallengeResponse const& o)
{
    j = nlohmann::json{
        {"activeGoalsPerRotation", o.active_goals_per_rotation},
        {"assignmentRule", o.assignment_rule},
        {"autoClaim", o.auto_claim},
        {"code", o.code},
        {"createdAt", o.created_at},
        {"description", o.description},
        {"goalsVisibility", o.goals_visibility},
        {"model", o.model},
        {"name", o.name},
        {"onTrackEnd", o.on_track_end},
        {"randomizedPerRotation", o.randomized_per_rotation},
        {"resetConfig", o.reset_config},
        {"rotation", o.rotation},
        {"startDate", o.start_date},
        {"startMode", o.start_mode},
        {"status", o.status},
        {"updatedAt", o.updated_at}};
    if (o.auto_claim_enabled_at.has_value())
        j["autoClaimEnabledAt"] = o.auto_claim_enabled_at.value();
    if (o.end_after.has_value())
        j["endAfter"] = o.end_after.value();
    if (o.end_date.has_value())
        j["endDate"] = o.end_date.value();
    if (o.hold_window.has_value())
        j["holdWindow"] = o.hold_window.value();
    if (o.recovery.has_value())
        j["recovery"] = o.recovery.value();
    if (o.repeat_after.has_value())
        j["repeatAfter"] = o.repeat_after.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.template_slots.has_value())
        j["templateSlots"] = o.template_slots.value();
}
inline void from_json(nlohmann::json const& j, ModelCreateChallengeRequest& o)
{
    if (j.contains("activeGoalsPerRotation") && !j.at("activeGoalsPerRotation").is_null())
        o.active_goals_per_rotation = j.at("activeGoalsPerRotation").get<int32_t>();
    if (j.contains("assignmentRule") && !j.at("assignmentRule").is_null())
        j.at("assignmentRule").get_to(o.assignment_rule);
    if (j.contains("autoClaim") && !j.at("autoClaim").is_null())
        j.at("autoClaim").get_to(o.auto_claim);
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("endAfter") && !j.at("endAfter").is_null())
        o.end_after = j.at("endAfter").get<int32_t>();
    if (j.contains("endDate") && !j.at("endDate").is_null())
        o.end_date = j.at("endDate").get<std::string>();
    if (j.contains("goalsVisibility") && !j.at("goalsVisibility").is_null())
        j.at("goalsVisibility").get_to(o.goals_visibility);
    if (j.contains("holdWindow") && !j.at("holdWindow").is_null())
        o.hold_window = j.at("holdWindow").get<std::string>();
    if (j.contains("model") && !j.at("model").is_null())
        o.model = j.at("model").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("onTrackEnd") && !j.at("onTrackEnd").is_null())
        o.on_track_end = j.at("onTrackEnd").get<std::string>();
    if (j.contains("randomizedPerRotation") && !j.at("randomizedPerRotation").is_null())
        o.randomized_per_rotation = j.at("randomizedPerRotation").get<bool>();
    if (j.contains("recovery") && !j.at("recovery").is_null())
        o.recovery = j.at("recovery").get<models::ModelRecoveryConfig>();
    if (j.contains("repeatAfter") && !j.at("repeatAfter").is_null())
        o.repeat_after = j.at("repeatAfter").get<int32_t>();
    if (j.contains("resetConfig") && !j.at("resetConfig").is_null())
        o.reset_config = j.at("resetConfig").get<models::ModelResetConfig>();
    if (j.contains("rotation") && !j.at("rotation").is_null())
        j.at("rotation").get_to(o.rotation);
    if (j.contains("startDate") && !j.at("startDate").is_null())
        j.at("startDate").get_to(o.start_date);
    if (j.contains("startMode") && !j.at("startMode").is_null())
        o.start_mode = j.at("startMode").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelCreateChallengeRequest const& o)
{
    j = nlohmann::json{
        {"assignmentRule", o.assignment_rule},
        {"autoClaim", o.auto_claim},
        {"code", o.code},
        {"goalsVisibility", o.goals_visibility},
        {"name", o.name},
        {"rotation", o.rotation},
        {"startDate", o.start_date}};
    if (o.active_goals_per_rotation.has_value())
        j["activeGoalsPerRotation"] = o.active_goals_per_rotation.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.end_after.has_value())
        j["endAfter"] = o.end_after.value();
    if (o.end_date.has_value())
        j["endDate"] = o.end_date.value();
    if (o.hold_window.has_value())
        j["holdWindow"] = o.hold_window.value();
    if (o.model.has_value())
        j["model"] = o.model.value();
    if (o.on_track_end.has_value())
        j["onTrackEnd"] = o.on_track_end.value();
    if (o.randomized_per_rotation.has_value())
        j["randomizedPerRotation"] = o.randomized_per_rotation.value();
    if (o.recovery.has_value())
        j["recovery"] = o.recovery.value();
    if (o.repeat_after.has_value())
        j["repeatAfter"] = o.repeat_after.value();
    if (o.reset_config.has_value())
        j["resetConfig"] = o.reset_config.value();
    if (o.start_mode.has_value())
        j["startMode"] = o.start_mode.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelUpdateChallengeRequest& o)
{
    if (j.contains("activeGoalsPerRotation") && !j.at("activeGoalsPerRotation").is_null())
        o.active_goals_per_rotation = j.at("activeGoalsPerRotation").get<int32_t>();
    if (j.contains("assignmentRule") && !j.at("assignmentRule").is_null())
        o.assignment_rule = j.at("assignmentRule").get<std::string>();
    if (j.contains("autoClaim") && !j.at("autoClaim").is_null())
        o.auto_claim = j.at("autoClaim").get<bool>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("endAfter") && !j.at("endAfter").is_null())
        o.end_after = j.at("endAfter").get<int32_t>();
    if (j.contains("endDate") && !j.at("endDate").is_null())
        o.end_date = j.at("endDate").get<std::string>();
    if (j.contains("goalsVisibility") && !j.at("goalsVisibility").is_null())
        o.goals_visibility = j.at("goalsVisibility").get<std::string>();
    if (j.contains("holdWindow") && !j.at("holdWindow").is_null())
        o.hold_window = j.at("holdWindow").get<std::string>();
    if (j.contains("model") && !j.at("model").is_null())
        o.model = j.at("model").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("onTrackEnd") && !j.at("onTrackEnd").is_null())
        o.on_track_end = j.at("onTrackEnd").get<std::string>();
    if (j.contains("randomizedPerRotation") && !j.at("randomizedPerRotation").is_null())
        o.randomized_per_rotation = j.at("randomizedPerRotation").get<bool>();
    if (j.contains("recovery") && !j.at("recovery").is_null())
        o.recovery = j.at("recovery").get<models::ModelRecoveryConfig>();
    if (j.contains("repeatAfter") && !j.at("repeatAfter").is_null())
        o.repeat_after = j.at("repeatAfter").get<int32_t>();
    if (j.contains("resetConfig") && !j.at("resetConfig").is_null())
        o.reset_config = j.at("resetConfig").get<models::ModelResetConfig>();
    if (j.contains("rotation") && !j.at("rotation").is_null())
        o.rotation = j.at("rotation").get<std::string>();
    if (j.contains("startDate") && !j.at("startDate").is_null())
        o.start_date = j.at("startDate").get<std::string>();
    if (j.contains("startMode") && !j.at("startMode").is_null())
        o.start_mode = j.at("startMode").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelUpdateChallengeRequest const& o)
{
    j = nlohmann::json{};
    if (o.active_goals_per_rotation.has_value())
        j["activeGoalsPerRotation"] = o.active_goals_per_rotation.value();
    if (o.assignment_rule.has_value())
        j["assignmentRule"] = o.assignment_rule.value();
    if (o.auto_claim.has_value())
        j["autoClaim"] = o.auto_claim.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.end_after.has_value())
        j["endAfter"] = o.end_after.value();
    if (o.end_date.has_value())
        j["endDate"] = o.end_date.value();
    if (o.goals_visibility.has_value())
        j["goalsVisibility"] = o.goals_visibility.value();
    if (o.hold_window.has_value())
        j["holdWindow"] = o.hold_window.value();
    if (o.model.has_value())
        j["model"] = o.model.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.on_track_end.has_value())
        j["onTrackEnd"] = o.on_track_end.value();
    if (o.randomized_per_rotation.has_value())
        j["randomizedPerRotation"] = o.randomized_per_rotation.value();
    if (o.recovery.has_value())
        j["recovery"] = o.recovery.value();
    if (o.repeat_after.has_value())
        j["repeatAfter"] = o.repeat_after.value();
    if (o.reset_config.has_value())
        j["resetConfig"] = o.reset_config.value();
    if (o.rotation.has_value())
        j["rotation"] = o.rotation.value();
    if (o.start_date.has_value())
        j["startDate"] = o.start_date.value();
    if (o.start_mode.has_value())
        j["startMode"] = o.start_mode.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelCreateGoalRequest& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("isActive") && !j.at("isActive").is_null())
        j.at("isActive").get_to(o.is_active);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("requirementGroups") && !j.at("requirementGroups").is_null())
        o.requirement_groups = j.at("requirementGroups").get<std::vector<models::ModelRequirement>>();
    if (j.contains("rewards") && !j.at("rewards").is_null())
        o.rewards = j.at("rewards").get<std::vector<models::ModelReward>>();
    if (j.contains("schedule") && !j.at("schedule").is_null())
        o.schedule = j.at("schedule").get<models::ModelGoalScheduleRequest>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelCreateGoalRequest const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"isActive", o.is_active},
        {"name", o.name}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.requirement_groups.has_value())
        j["requirementGroups"] = o.requirement_groups.value();
    if (o.rewards.has_value())
        j["rewards"] = o.rewards.value();
    if (o.schedule.has_value())
        j["schedule"] = o.schedule.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelGoalInSchedulesResponse& o)
{
    if (j.contains("challengeCode") && !j.at("challengeCode").is_null())
        j.at("challengeCode").get_to(o.challenge_code);
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("isActive") && !j.at("isActive").is_null())
        j.at("isActive").get_to(o.is_active);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("requirementGroups") && !j.at("requirementGroups").is_null())
        j.at("requirementGroups").get_to(o.requirement_groups);
    if (j.contains("rewards") && !j.at("rewards").is_null())
        j.at("rewards").get_to(o.rewards);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelGoalInSchedulesResponse const& o)
{
    j = nlohmann::json{
        {"challengeCode", o.challenge_code},
        {"code", o.code},
        {"createdAt", o.created_at},
        {"description", o.description},
        {"isActive", o.is_active},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"requirementGroups", o.requirement_groups},
        {"rewards", o.rewards},
        {"updatedAt", o.updated_at}};
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelGoalMeta& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("requirementGroups") && !j.at("requirementGroups").is_null())
        j.at("requirementGroups").get_to(o.requirement_groups);
    if (j.contains("rewards") && !j.at("rewards").is_null())
        j.at("rewards").get_to(o.rewards);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelGoalMeta const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"description", o.description},
        {"name", o.name},
        {"requirementGroups", o.requirement_groups},
        {"rewards", o.rewards}};
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelGoalResponse& o)
{
    if (j.contains("challengeCode") && !j.at("challengeCode").is_null())
        j.at("challengeCode").get_to(o.challenge_code);
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("isActive") && !j.at("isActive").is_null())
        j.at("isActive").get_to(o.is_active);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("requirementGroups") && !j.at("requirementGroups").is_null())
        j.at("requirementGroups").get_to(o.requirement_groups);
    if (j.contains("rewards") && !j.at("rewards").is_null())
        j.at("rewards").get_to(o.rewards);
    if (j.contains("schedule") && !j.at("schedule").is_null())
        o.schedule = j.at("schedule").get<models::ModelGoalSchedule>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelGoalResponse const& o)
{
    j = nlohmann::json{
        {"challengeCode", o.challenge_code},
        {"code", o.code},
        {"createdAt", o.created_at},
        {"description", o.description},
        {"isActive", o.is_active},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"requirementGroups", o.requirement_groups},
        {"rewards", o.rewards},
        {"updatedAt", o.updated_at}};
    if (o.schedule.has_value())
        j["schedule"] = o.schedule.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelUpdateGoalRequest& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("isActive") && !j.at("isActive").is_null())
        o.is_active = j.at("isActive").get<bool>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("requirementGroups") && !j.at("requirementGroups").is_null())
        o.requirement_groups = j.at("requirementGroups").get<std::vector<models::ModelRequirement>>();
    if (j.contains("rewards") && !j.at("rewards").is_null())
        o.rewards = j.at("rewards").get<std::vector<models::ModelReward>>();
    if (j.contains("schedule") && !j.at("schedule").is_null())
        o.schedule = j.at("schedule").get<models::ModelGoalScheduleRequest>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelUpdateGoalRequest const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.is_active.has_value())
        j["isActive"] = o.is_active.value();
    if (o.requirement_groups.has_value())
        j["requirementGroups"] = o.requirement_groups.value();
    if (o.rewards.has_value())
        j["rewards"] = o.rewards.value();
    if (o.schedule.has_value())
        j["schedule"] = o.schedule.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelTrackResponse& o)
{
    if (j.contains("advancedThisCycle") && !j.at("advancedThisCycle").is_null())
        j.at("advancedThisCycle").get_to(o.advanced_this_cycle);
    if (j.contains("model") && !j.at("model").is_null())
        j.at("model").get_to(o.model);
    if (j.contains("nextStep") && !j.at("nextStep").is_null())
        j.at("nextStep").get_to(o.next_step);
    if (j.contains("pendingBreak") && !j.at("pendingBreak").is_null())
        o.pending_break = j.at("pendingBreak").get<models::ModelPendingBreakResponse>();
    if (j.contains("previousRun") && !j.at("previousRun").is_null())
        o.previous_run = j.at("previousRun").get<models::ModelPreviousRunResponse>();
    if (j.contains("run") && !j.at("run").is_null())
        j.at("run").get_to(o.run);
    if (j.contains("runComplete") && !j.at("runComplete").is_null())
        j.at("runComplete").get_to(o.run_complete);
    if (j.contains("states") && !j.at("states").is_null())
        j.at("states").get_to(o.states);
    if (j.contains("step") && !j.at("step").is_null())
        j.at("step").get_to(o.step);
    if (j.contains("streak") && !j.at("streak").is_null())
        o.streak = j.at("streak").get<int32_t>();
    if (j.contains("streakAtRisk") && !j.at("streakAtRisk").is_null())
        o.streak_at_risk = j.at("streakAtRisk").get<bool>();
    if (j.contains("totalSteps") && !j.at("totalSteps").is_null())
        j.at("totalSteps").get_to(o.total_steps);
}
inline void to_json(nlohmann::json& j, ModelTrackResponse const& o)
{
    j = nlohmann::json{
        {"advancedThisCycle", o.advanced_this_cycle},
        {"model", o.model},
        {"nextStep", o.next_step},
        {"run", o.run},
        {"runComplete", o.run_complete},
        {"states", o.states},
        {"step", o.step},
        {"totalSteps", o.total_steps}};
    if (o.pending_break.has_value())
        j["pendingBreak"] = o.pending_break.value();
    if (o.previous_run.has_value())
        j["previousRun"] = o.previous_run.value();
    if (o.streak.has_value())
        j["streak"] = o.streak.value();
    if (o.streak_at_risk.has_value())
        j["streakAtRisk"] = o.streak_at_risk.value();
}
inline void from_json(nlohmann::json const& j, ModelListChallengeResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListChallengeResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelCurrentRoundSlotResponse& o)
{
    if (j.contains("endTime") && !j.at("endTime").is_null())
        o.end_time = j.at("endTime").get<std::string>();
    if (j.contains("goals") && !j.at("goals").is_null())
        j.at("goals").get_to(o.goals);
    if (j.contains("index") && !j.at("index").is_null())
        j.at("index").get_to(o.index);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
}
inline void to_json(nlohmann::json& j, ModelCurrentRoundSlotResponse const& o)
{
    j = nlohmann::json{
        {"goals", o.goals},
        {"index", o.index},
        {"startTime", o.start_time}};
    if (o.end_time.has_value())
        j["endTime"] = o.end_time.value();
}
inline void from_json(nlohmann::json const& j, ModelScheduleResponse& o)
{
    if (j.contains("endTime") && !j.at("endTime").is_null())
        j.at("endTime").get_to(o.end_time);
    if (j.contains("goals") && !j.at("goals").is_null())
        j.at("goals").get_to(o.goals);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
}
inline void to_json(nlohmann::json& j, ModelScheduleResponse const& o)
{
    j = nlohmann::json{
        {"endTime", o.end_time},
        {"goals", o.goals},
        {"startTime", o.start_time}};
}
inline void from_json(nlohmann::json const& j, ModelTemplateSlotResponse& o)
{
    if (j.contains("goals") && !j.at("goals").is_null())
        j.at("goals").get_to(o.goals);
    if (j.contains("index") && !j.at("index").is_null())
        j.at("index").get_to(o.index);
}
inline void to_json(nlohmann::json& j, ModelTemplateSlotResponse const& o)
{
    j = nlohmann::json{
        {"goals", o.goals},
        {"index", o.index}};
}
inline void from_json(nlohmann::json const& j, ModelGoalProgressionResponse& o)
{
    if (j.contains("challengeCode") && !j.at("challengeCode").is_null())
        j.at("challengeCode").get_to(o.challenge_code);
    if (j.contains("completedAt") && !j.at("completedAt").is_null())
        o.completed_at = j.at("completedAt").get<std::string>();
    if (j.contains("goal") && !j.at("goal").is_null())
        j.at("goal").get_to(o.goal);
    if (j.contains("goalCode") && !j.at("goalCode").is_null())
        j.at("goalCode").get_to(o.goal_code);
    if (j.contains("goalProgressionId") && !j.at("goalProgressionId").is_null())
        j.at("goalProgressionId").get_to(o.goal_progression_id);
    if (j.contains("requirementProgressions") && !j.at("requirementProgressions").is_null())
        j.at("requirementProgressions").get_to(o.requirement_progressions);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("toClaimRewards") && !j.at("toClaimRewards").is_null())
        o.to_claim_rewards = j.at("toClaimRewards").get<std::vector<models::ModelClaimableUserReward>>();
}
inline void to_json(nlohmann::json& j, ModelGoalProgressionResponse const& o)
{
    j = nlohmann::json{
        {"challengeCode", o.challenge_code},
        {"goal", o.goal},
        {"goalCode", o.goal_code},
        {"goalProgressionId", o.goal_progression_id},
        {"requirementProgressions", o.requirement_progressions},
        {"status", o.status}};
    if (o.completed_at.has_value())
        j["completedAt"] = o.completed_at.value();
    if (o.to_claim_rewards.has_value())
        j["toClaimRewards"] = o.to_claim_rewards.value();
}
inline void from_json(nlohmann::json const& j, ModelGetGoalsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("meta") && !j.at("meta").is_null())
        j.at("meta").get_to(o.meta);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelGetGoalsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"meta", o.meta},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelGoalOrder& o)
{
    if (j.contains("goal") && !j.at("goal").is_null())
        j.at("goal").get_to(o.goal);
    if (j.contains("order") && !j.at("order").is_null())
        j.at("order").get_to(o.order);
}
inline void to_json(nlohmann::json& j, ModelGoalOrder const& o)
{
    j = nlohmann::json{
        {"goal", o.goal},
        {"order", o.order}};
}
inline void from_json(nlohmann::json const& j, ModelListSchedulesResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListSchedulesResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelGetSlotsResponse& o)
{
    if (j.contains("currentRound") && !j.at("currentRound").is_null())
        j.at("currentRound").get_to(o.current_round);
    if (j.contains("templateSlots") && !j.at("templateSlots").is_null())
        o.template_slots = j.at("templateSlots").get<std::vector<models::ModelTemplateSlotResponse>>();
}
inline void to_json(nlohmann::json& j, ModelGetSlotsResponse const& o)
{
    j = nlohmann::json{
        {"currentRound", o.current_round}};
    if (o.template_slots.has_value())
        j["templateSlots"] = o.template_slots.value();
}
inline void from_json(nlohmann::json const& j, ModelUserProgressionResponse& o)
{
    if (j.contains("cycles") && !j.at("cycles").is_null())
        o.cycles = j.at("cycles").get<std::vector<models::ModelCycleStateResponse>>();
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("meta") && !j.at("meta").is_null())
        j.at("meta").get_to(o.meta);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
    if (j.contains("recovery") && !j.at("recovery").is_null())
        o.recovery = j.at("recovery").get<models::ModelRecoveryStatusResponse>();
    if (j.contains("track") && !j.at("track").is_null())
        o.track = j.at("track").get<models::ModelTrackResponse>();
}
inline void to_json(nlohmann::json& j, ModelUserProgressionResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"meta", o.meta},
        {"paging", o.paging}};
    if (o.cycles.has_value())
        j["cycles"] = o.cycles.value();
    if (o.recovery.has_value())
        j["recovery"] = o.recovery.value();
    if (o.track.has_value())
        j["track"] = o.track.value();
}
inline void from_json(nlohmann::json const& j, ModelSchedule& o)
{
    if (j.contains("challengeCode") && !j.at("challengeCode").is_null())
        j.at("challengeCode").get_to(o.challenge_code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("endTime") && !j.at("endTime").is_null())
        j.at("endTime").get_to(o.end_time);
    if (j.contains("goals") && !j.at("goals").is_null())
        j.at("goals").get_to(o.goals);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelSchedule const& o)
{
    j = nlohmann::json{
        {"challengeCode", o.challenge_code},
        {"createdAt", o.created_at},
        {"endTime", o.end_time},
        {"goals", o.goals},
        {"namespace", o.namespace_},
        {"startTime", o.start_time},
        {"updatedAt", o.updated_at}};
}

} // namespace accelbyte::challenge::models

#endif // !ACCELBYTE_CHALLENGE_MODELS_H_