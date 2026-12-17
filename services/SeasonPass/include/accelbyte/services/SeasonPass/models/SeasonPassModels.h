// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SEASON_PASS_MODELS_H_
#define ACCELBYTE_SEASON_PASS_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::season_pass::models {

/// Request body for bulk-retrieving current season progression.
struct BulkUserProgressionRequest {
    /// List of user IDs to retrieve season progression for.
    std::optional<std::vector<std::string>> user_ids;
};
/// A DTO object for claimable rewards.
struct ClaimableRewards {
    /// Claiming rewards, zero based tier index as key, rewards per pass as value
    std::map<std::string, nlohmann::json> claiming_rewards;
    /// To claim rewards, zero based tier index as key, rewards per pass as value
    std::map<std::string, nlohmann::json> to_claim_rewards;
};
/// Strategy for handling experience points earned beyond the final tier. Defines whether to convert excess EXP to virtual currency or discard it.
struct ExcessStrategy {
    /// Virtual currency for grant, required while method is CURRENCY
    std::optional<std::string> currency;
    /// Method while excess the final tier exp
    std::string method;
    /// Percent per exp, required while method is CURRENCY
    std::optional<int32_t> percent_per_exp;
};
/// A DTO object for exp grant history details.
struct ExpGrantHistoryInfo {
    /// Acquired at
    std::string created_at;
    /// Amount of experience points granted.
    int64_t grant_exp;
    /// Unique identifier for the experience grant record.
    std::string id;
    /// Namespace the experience grant belongs to.
    std::string namespace_;
    /// Unique identifier for the season.
    std::string season_id;
    /// Source that triggered the experience grant.
    std::optional<std::string> source;
    /// Reason tags associated with the experience grant.
    std::optional<std::vector<std::string>> tags;
    /// AccelByte user ID of the recipient.
    std::string user_id;
};
/// Validation error for a specific field, including the field name, submitted value, and error details.
struct FieldValidationError {
    /// Error code identifying the validation failure category.
    std::optional<std::string> error_code;
    /// Name of the field that failed validation.
    std::optional<std::string> error_field;
    /// Human-readable description of the validation error.
    std::optional<std::string> error_message;
    /// The value submitted for the field that failed validation.
    std::optional<std::string> error_value;
    /// Key-value pairs substituted into the error message template.
    std::optional<std::map<std::string, std::string>> message_variables;
};
/// Image asset with dimensions and URLs for standard and small sizes.
struct Image {
    /// Image for
    std::optional<std::string> as;
    /// Image caption
    std::optional<std::string> caption;
    /// Image height in pixels.
    int32_t height;
    /// URL of the full-size image.
    std::string image_url;
    /// URL of the small-size image.
    std::optional<std::string> small_image_url;
    /// Image width in pixels.
    int32_t width;
};
/// A DTO object for item references.
struct ItemReference {
    /// Module or feature area the item belongs to.
    std::optional<std::string> module;
    /// List of item references within the module.
    std::optional<std::vector<nlohmann::json>> references;
};
/// A DTO object for listing season info.
struct ListSeasonInfo {
    /// Season creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Default language, BCP 47 language tag
    std::string default_language;
    /// End date time
    std::string end;
    /// Unique identifier for the season.
    std::string id;
    /// Name, max length is 127
    std::string name;
    /// Namespace the season belongs to.
    std::string namespace_;
    /// List of pass codes available in the season.
    std::optional<std::vector<std::string>> pass_codes;
    /// Season publication timestamp. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_at;
    /// Start date time
    std::string start;
    /// Current status of the season. Valid values: DRAFT, PUBLISHED, RETIRED.
    std::string status;
    /// Identifier of the ecommerce item for tier upgrades.
    std::string tier_item_id;
    /// Display name of the tier-upgrade ecommerce item.
    std::string tier_item_name;
    /// Timestamp when the season was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Localization data containing a title and description for a single locale.
struct Localization {
    /// description info
    std::optional<std::string> description;
    /// Localized display title for the item.
    std::optional<std::string> title;
};
/// Indicates whether a user owns a particular pass.
struct Ownership {
    /// Ownership
    bool owned;
};
/// Cursor-based pagination links for navigating result sets.
struct Paging {
    /// Cursor pointing to the next page of results. Absent when no further pages exist.
    std::optional<std::string> next;
    /// Cursor pointing to the previous page of results. Absent when on the first page.
    std::optional<std::string> previous;
};
/// A permission entry defining access to a resource with a specific action bitmask.
struct Permission {
    /// Action bitmask granted on the resource (e.g. 2 = read, 4 = write).
    std::optional<int32_t> action;
    /// Resource identifier the permission applies to.
    std::optional<std::string> resource;
};
/// A DTO object for reason tags.
struct ReasonTagsResult {
    /// List of reason tags associated with the season pass.
    std::vector<std::string> tags;
};
/// A DTO object for reward currency.
struct RewardCurrency {
    /// Currency code, alphabet uppercase
    std::string currency_code;
    /// Namespace, allowed values: game namespace or publisher namespace
    std::string namespace_;
};
/// A DTO object for clone season API call.
struct SeasonCloneRequest {
    /// End date time
    std::string end;
    /// Name, max length is 127
    std::string name;
    /// Start date time
    std::string start;
};
/// A DTO object for season summary.
struct SeasonSummary {
    /// End date time
    std::string end;
    /// Unique identifier for the season.
    std::string id;
    /// Name, max length is 127
    std::string name;
    /// Namespace the season belongs to.
    std::string namespace_;
    /// Season pass codes
    std::optional<std::vector<std::string>> pass_codes;
    /// Previous season, only present in some situation
    std::unique_ptr<SeasonSummary> previous; // self-referential: unique_ptr avoids incomplete-type error
    /// Season publication timestamp. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_at;
    /// Start date time
    std::string start;
    /// Current status of the season. Valid values: DRAFT, PUBLISHED, RETIRED.
    std::string status;
};
/// A single tier within a season, defining the required EXP threshold and rewards unlocked at that tier.
struct Tier {
    /// Tier id, auto generated.
    std::optional<std::string> id;
    /// Required exp for tier, it will automatically use season defaultRequiredExp if not set
    std::optional<int32_t> required_exp;
    /// Rewards unlocked at this tier, keyed by pass code with a list of reward codes as the value.
    std::optional<std::map<std::string, nlohmann::json>> rewards;
};
/// A DTO object for tier input.
struct TierInput {
    /// Required exp for tier, it will automatically use season defaultRequiredExp if not set
    std::optional<int32_t> required_exp;
    /// Rewards for this tier, keyed by pass code with a list of reward codes as the value.
    std::optional<std::map<std::string, nlohmann::json>> rewards;
};
/// Request body for reordering a tier within the season.
struct TierReorder {
    /// Target position for the tier after reordering. Zero-based. Use -1 to move the tier to the end.
    std::optional<int32_t> new_index;
};
/// A DTO object for granting user exp.
struct UserExpGrant {
    /// Exp to grant
    std::optional<int32_t> exp;
    /// Source of the EXP grant. Valid values: PAID_FOR, SWEAT.
    std::optional<std::string> source;
    /// Optional tags to associate with this EXP grant for tracking purposes.
    std::optional<std::vector<std::string>> tags;
};
/// A DTO object for granting user pass.
struct UserPassGrant {
    /// Pass code, required if passItemId null
    std::optional<std::string> pass_code;
    /// Unique identifier of the ecommerce item for this pass. Required when pass code is not provided; ignored when pass code is present.
    std::optional<std::string> pass_item_id;
};
/// A DTO object for user purchasable.
struct UserPurchasable {
    /// Unique identifier of the ecommerce item linked to this pass.
    std::optional<std::string> pass_item_id;
    /// Tier item count, default 1
    std::optional<int32_t> tier_item_count;
    /// Identifier of the ecommerce item for tier upgrades.
    std::optional<std::string> tier_item_id;
};
/// A DTO object for claiming user reward.
struct UserRewardClaim {
    /// Code of the pass that unlocks this reward.
    std::string pass_code;
    /// Code of the reward to claim.
    std::string reward_code;
    /// Zero-based index of the tier that unlocked this reward.
    int32_t tier_index;
};
/// A DTO object for user season summary.
struct UserSeasonSummary {
    /// Whether cleared all tiers
    std::optional<bool> cleared;
    /// User season enrollment creation timestamp. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Gained exp for current tier
    std::optional<int32_t> current_exp;
    /// Current tier index, zero based
    std::optional<int32_t> current_tier_index;
    /// Enroll date time
    std::optional<std::string> enrolled_at;
    /// Pass codes the user participates in for this season.
    std::optional<std::vector<std::string>> enrolled_passes;
    /// Unique identifier for the user season enrollment record.
    std::optional<std::string> id;
    /// Last tier index, zero based
    std::optional<int32_t> last_tier_index;
    /// Namespace the enrollment belongs to.
    std::string namespace_;
    /// Required exp for current tier
    std::optional<int32_t> required_exp;
    /// Unique identifier of the season where the user participates.
    std::optional<std::string> season_id;
    /// Timestamp when the enrollment record was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
    /// Unique identifier of the user.
    std::string user_id;
};
/// A DTO object for granting user tier.
struct UserTierGrant {
    /// Count to grant
    std::optional<int32_t> count;
    /// Source of the tier grant. Valid values: PAID_FOR, SWEAT.
    std::optional<std::string> source;
    /// Optional tags to associate with this tier grant for tracking purposes.
    std::optional<std::vector<std::string>> tags;
};
/// Error response returned when request validation fails.
struct ValidationErrorEntity {
    /// Numeric error code
    int32_t error_code;
    /// Human-readable description of the validation error.
    std::string error_message;
    /// List of field-level validation errors.
    std::optional<std::vector<models::FieldValidationError>> errors;
};
/// A DTO object for public user retrieving pass info.
struct LocalizedPassInfo {
    /// Whether users are automatically enrolled in this pass.
    bool auto_enroll;
    /// Unique code identifying the pass within the season.
    std::string code;
    /// Pass creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// description info
    std::optional<std::string> description;
    /// Display order of the pass within the season.
    std::string display_order;
    /// Images associated with the pass.
    std::optional<std::vector<models::Image>> images;
    /// Language of the localized content. BCP 47 language tag (e.g. en, zh-Hans).
    std::string language;
    /// Namespace the pass belongs to.
    std::string namespace_;
    /// Identifier of the ecommerce item for this pass.
    std::string pass_item_id;
    /// Unique identifier of the season this pass belongs to.
    std::string season_id;
    /// Localized display title for the pass.
    std::optional<std::string> title;
    /// Timestamp when the pass was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// A DTO object for item references info.
struct ItemReferenceInfo {
    /// List of item references within this group.
    std::optional<std::vector<models::ItemReference>> references;
};
/// A DTO object for creating pass API call.
struct PassCreate {
    /// Whether users are automatically enrolled in this pass. Applies to free passes only. Defaults to false.
    std::optional<bool> auto_enroll;
    /// Code, allowed characters from a-z0-9_:- and start/end in alphanumeric, max length is 255
    std::string code;
    /// DisplayOrder for frontend to arrange the pass
    int32_t display_order;
    /// Images associated with the pass.
    std::optional<std::vector<models::Image>> images;
    /// Localization, {language: localization} map
    std::map<std::string, nlohmann::json> localizations;
    /// Identifier of the ecommerce item for this pass.
    std::string pass_item_id;
};
/// A DTO object for pass info.
struct PassInfo {
    /// Whether users are automatically enrolled in this pass.
    bool auto_enroll;
    /// Unique code identifying the pass within the season.
    std::string code;
    /// Pass creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Display order of the pass within the season.
    std::string display_order;
    /// Images associated with the pass.
    std::optional<std::vector<models::Image>> images;
    /// Localization, {language: localization} map
    std::map<std::string, nlohmann::json> localizations;
    /// Namespace the pass belongs to.
    std::string namespace_;
    /// Identifier of the ecommerce item for this pass.
    std::string pass_item_id;
    /// Display name of the ecommerce item for this pass.
    std::string pass_item_name;
    /// Unique identifier of the season this pass belongs to.
    std::string season_id;
    /// Timestamp when the pass was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// A DTO object for updating pass API call.
struct PassUpdate {
    /// Whether users are automatically enrolled in this pass. Applies to free passes only.
    std::optional<bool> auto_enroll;
    /// DisplayOrder for frontend to arrange the pass
    std::optional<int32_t> display_order;
    /// Images associated with the pass.
    std::optional<std::vector<models::Image>> images;
    /// Localization, {language: localization} map
    std::optional<std::map<std::string, nlohmann::json>> localizations;
    /// Identifier of the ecommerce item for this pass.
    std::optional<std::string> pass_item_id;
};
/// A DTO object for creating season API call.
struct SeasonCreate {
    /// Whether auto claim rewards, default true
    std::optional<bool> auto_claim;
    /// Default language, BCP 47 language tag, default is en
    std::optional<std::string> default_language;
    /// Default exp required for a tier
    int32_t default_required_exp;
    /// Unique identifier of the draft store associated with this season.
    std::string draft_store_id;
    /// End date time
    std::string end;
    /// Strategy applied when the user's EXP exceeds the final tier threshold. Defaults to NONE.
    std::optional<models::ExcessStrategy> excess_strategy;
    /// Images associated with the season.
    std::optional<std::vector<models::Image>> images;
    /// Localization, {language: localization} map
    std::map<std::string, nlohmann::json> localizations;
    /// Name, max length is 127
    std::string name;
    /// Start date time
    std::string start;
    /// Identifier of the ecommerce item for tier upgrades.
    std::string tier_item_id;
};
/// A DTO object for season info.
struct SeasonInfo {
    /// Whether auto claim rewards
    bool auto_claim;
    /// Season creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Default language, BCP 47 language tag
    std::string default_language;
    /// Default required exp for a tier
    int32_t default_required_exp;
    /// Unique identifier of the draft store associated with this season.
    std::string draft_store_id;
    /// End date time
    std::string end;
    /// Strategy applied when the user's EXP exceeds the final tier threshold.
    models::ExcessStrategy excess_strategy;
    /// Unique identifier for the season.
    std::string id;
    /// Images associated with the season.
    std::optional<std::vector<models::Image>> images;
    /// Localization, {language: localization} map
    std::map<std::string, nlohmann::json> localizations;
    /// Name, max length is 127
    std::string name;
    /// Namespace the season belongs to.
    std::string namespace_;
    /// List of pass codes available in the season.
    std::optional<std::vector<std::string>> pass_codes;
    /// Season publication timestamp. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_at;
    /// Start date time
    std::string start;
    /// Current status of the season. Valid values: DRAFT, PUBLISHED, RETIRED.
    std::string status;
    /// Identifier of the ecommerce item for tier upgrades.
    std::string tier_item_id;
    /// Display name of the tier-upgrade ecommerce item.
    std::string tier_item_name;
    /// Timestamp when the season was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// A DTO object for updating season API call.
struct SeasonUpdate {
    /// Whether auto claim rewards
    std::optional<bool> auto_claim;
    /// Default language, BCP 47 language tag
    std::optional<std::string> default_language;
    /// Default exp required for a tier
    std::optional<int32_t> default_required_exp;
    /// Unique identifier of the draft store associated with this season.
    std::optional<std::string> draft_store_id;
    /// End date time
    std::optional<std::string> end;
    /// Strategy applied when the user's EXP exceeds the final tier threshold.
    std::optional<models::ExcessStrategy> excess_strategy;
    /// Images associated with the season.
    std::optional<std::vector<models::Image>> images;
    /// Localization, {language: localization} map
    std::optional<std::map<std::string, nlohmann::json>> localizations;
    /// Name, max length is 127
    std::optional<std::string> name;
    /// Start date time
    std::optional<std::string> start;
    /// Identifier of the ecommerce item for tier upgrades.
    std::optional<std::string> tier_item_id;
};
/// Paginated result containing experience grant history entries.
struct ExpGrantHistoryPagingSlicedResult {
    /// List of experience grant history entries.
    std::vector<models::ExpGrantHistoryInfo> data;
    std::optional<models::Paging> paging;
    /// Total number of experience grant history entries matching the query.
    std::optional<int64_t> total;
};
/// Paginated result containing a list of seasons with basic season info.
struct ListSeasonInfoPagingSlicedResult {
    /// List of seasons returned by the query.
    std::vector<models::ListSeasonInfo> data;
    std::optional<models::Paging> paging;
};
/// Error response envelope containing the error code, message, and optional permission information.
struct ErrorEntity {
    /// Internal server error stack trace in configured environment
    std::optional<std::string> dev_stack_trace;
    /// Numeric error code
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
    /// Key-value pairs substituted into the error message template.
    std::optional<std::map<std::string, std::string>> message_variables;
    std::optional<models::Permission> required_permission;
};
/// A DTO object for creating reward API call.
struct RewardCreate {
    /// Code, allowed characters from a-z0-9_:- and start/end in alphanumeric, max length is 255
    std::string code;
    /// Currency, required when reward type is CURRENCY
    std::optional<models::RewardCurrency> currency;
    /// Thumbnail image displayed for the reward.
    std::optional<models::Image> image;
    /// Unique identifier of the item granted as this reward. Required when type is ITEM. The item type must be one of: INGAMEITEM, COINS, BUNDLE.
    std::optional<std::string> item_id;
    /// Item quantity or Currency amount, default 1
    std::optional<int32_t> quantity;
    /// Type, at current only support ITEM
    std::string type;
};
/// A DTO object for reward info.
struct RewardInfo {
    /// Unique code identifying the reward within the season.
    std::string code;
    /// Currency, required when reward type is CURRENCY
    std::optional<models::RewardCurrency> currency;
    /// Thumbnail image displayed for the reward.
    std::optional<models::Image> image;
    /// Unique identifier of the item granted as this reward. Present when type is ITEM.
    std::optional<std::string> item_id;
    /// Display name of the item granted as this reward. Present when type is ITEM.
    std::optional<std::string> item_name;
    /// SKU of the item granted as this reward. Present when type is ITEM.
    std::optional<std::string> item_sku;
    /// Item category for this reward. Present when type is ITEM.
    std::optional<std::string> item_type;
    /// Namespace the reward belongs to.
    std::string namespace_;
    /// Item quantity or Currency amount, default 1
    std::optional<int32_t> quantity;
    /// Unique identifier of the season this reward belongs to.
    std::string season_id;
    /// Reward category. Valid values: CURRENCY, ITEM.
    std::string type;
};
/// A DTO object for updating reward API call.
struct RewardUpdate {
    /// Currency, required when reward type is CURRENCY
    std::optional<models::RewardCurrency> currency;
    /// Thumbnail image displayed for the reward.
    std::optional<models::Image> image;
    /// Unique identifier of the item granted as this reward. Required when type is ITEM. The item type must be one of: INGAMEITEM, COINS, BUNDLE.
    std::optional<std::string> item_id;
    /// List of field names to explicitly set to null in this update.
    std::optional<std::vector<std::string>> null_fields;
    /// Item quantity or Currency amount, default 1
    std::optional<int32_t> quantity;
    /// Type, at current only support ITEM
    std::optional<std::string> type;
};
/// A DTO object for claimable user season data.
struct ClaimableUserSeasonInfo {
    /// Claiming rewards, zero based tier index as key, rewards per pass as value
    std::map<std::string, nlohmann::json> claiming_rewards;
    /// Whether cleared all tiers
    bool cleared;
    /// Creation timestamp for the user season record. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Gained exp for current tier
    int32_t current_exp;
    /// Current tier index, zero based
    int32_t current_tier_index;
    /// Enroll date time
    std::string enrolled_at;
    /// List of pass codes the user has enrolled in for this season.
    std::vector<std::string> enrolled_passes;
    /// Unique identifier for the user season record.
    std::string id;
    /// Last tier index, zero based
    int32_t last_tier_index;
    /// Namespace the user season belongs to.
    std::string namespace_;
    /// Required exp for current tier
    int32_t required_exp;
    /// Season summary
    std::optional<models::SeasonSummary> season;
    /// Unique identifier for the season.
    std::string season_id;
    /// To claim rewards, zero based tier index as key, rewards per pass as value
    std::map<std::string, nlohmann::json> to_claim_rewards;
    /// Total experience points earned in the season.
    std::optional<int64_t> total_exp;
    /// Total paid-for exp
    std::optional<int64_t> total_paid_for_exp;
    /// Total experience points earned through gameplay activity.
    std::optional<int64_t> total_sweat_exp;
    /// Timestamp when the user season record was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// AccelByte user ID of the season participant.
    std::string user_id;
};
/// A DTO object for listing user season data.
struct ListUserSeasonInfo {
    /// Whether cleared all tiers
    bool cleared;
    /// Current tier index, zero based
    int32_t current_tier_index;
    /// Enroll date time
    std::string enrolled_at;
    /// Unique identifier for the user season enrollment record.
    std::string id;
    /// Last tier index, zero based
    int32_t last_tier_index;
    /// Namespace the enrollment belongs to.
    std::string namespace_;
    /// Season summary
    std::optional<models::SeasonSummary> season;
    /// Unique identifier of the season where the user participates.
    std::string season_id;
    /// Unique identifier of the user.
    std::string user_id;
};
/// Paginated result containing a list of season tiers.
struct TierPagingSlicedResult {
    /// List of tiers returned by the query.
    std::vector<models::Tier> data;
    std::optional<models::Paging> paging;
    /// Total number of tiers in the season.
    std::optional<int64_t> total;
};
/// A DTO object for creating tier API call.
struct TierCreate {
    /// Zero-based index position for the new tier. Use -1 to append to the end. Defaults to -1.
    std::optional<int32_t> index;
    /// Create tier quantity, default 1
    std::optional<int32_t> quantity;
    /// Tier content, default null tier
    std::optional<models::TierInput> tier;
};
/// A DTO object for season full content.
struct FullSeasonInfo {
    /// Unique identifier for the season.
    std::string id;
    /// Season artwork for display across different resolutions.
    std::optional<std::vector<models::Image>> images;
    /// Localization, {language: localization} map
    std::map<std::string, nlohmann::json> localizations;
    /// Name, max length is 127
    std::string name;
    /// Namespace the season belongs to.
    std::string namespace_;
    /// List of passes available in the season.
    std::vector<models::PassInfo> passes;
    /// Map of reward definitions available in the season, keyed by reward code.
    std::map<std::string, nlohmann::json> rewards;
    /// Ordered list of tier progression levels in the season.
    std::vector<models::Tier> tiers;
};
/// A DTO object for public user retrieving season info.
struct LocalizedSeasonInfo {
    /// Whether auto claim rewards
    bool auto_claim;
    /// Season creation timestamp. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// description info
    std::optional<std::string> description;
    /// End date time
    std::string end;
    /// Unique identifier for the season.
    std::string id;
    /// Images associated with the season.
    std::optional<std::vector<models::Image>> images;
    /// Language of the localized content. BCP 47 language tag (e.g. en, zh-Hans).
    std::string language;
    /// Name, max length is 127
    std::string name;
    /// Namespace the season belongs to.
    std::string namespace_;
    /// List of pass codes available in the season.
    std::optional<std::vector<std::string>> pass_codes;
    /// Localized pass details available in the season.
    std::vector<models::LocalizedPassInfo> passes;
    /// Season publication timestamp. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_at;
    /// Rewards available in the season, keyed by reward code.
    std::map<std::string, nlohmann::json> rewards;
    /// Start date time
    std::string start;
    /// Current status of the season. Valid values: DRAFT, PUBLISHED, RETIRED.
    std::string status;
    /// Identifier of the ecommerce item for tier upgrades.
    std::string tier_item_id;
    /// Tiers in the season, in ascending order.
    std::vector<models::Tier> tiers;
    /// Localized display title for the season.
    std::optional<std::string> title;
    /// Timestamp when the season was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Paginated result containing a list of user season enrollment records.
struct ListUserSeasonInfoPagingSlicedResult {
    /// List of user season enrollment records returned by the query.
    std::vector<models::ListUserSeasonInfo> data;
    std::optional<models::Paging> paging;
    /// Total number of user season enrollment records matching the query.
    std::optional<int64_t> total;
};

inline void from_json(nlohmann::json const& j, BulkUserProgressionRequest& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        o.user_ids = j.at("userIds").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, BulkUserProgressionRequest const& o)
{
    j = nlohmann::json{};
    if (o.user_ids.has_value())
        j["userIds"] = o.user_ids.value();
}
inline void from_json(nlohmann::json const& j, ClaimableRewards& o)
{
    if (j.contains("claimingRewards") && !j.at("claimingRewards").is_null())
        j.at("claimingRewards").get_to(o.claiming_rewards);
    if (j.contains("toClaimRewards") && !j.at("toClaimRewards").is_null())
        j.at("toClaimRewards").get_to(o.to_claim_rewards);
}
inline void to_json(nlohmann::json& j, ClaimableRewards const& o)
{
    j = nlohmann::json{
        {"claimingRewards", o.claiming_rewards},
        {"toClaimRewards", o.to_claim_rewards}};
}
inline void from_json(nlohmann::json const& j, ExcessStrategy& o)
{
    if (j.contains("currency") && !j.at("currency").is_null())
        o.currency = j.at("currency").get<std::string>();
    if (j.contains("method") && !j.at("method").is_null())
        j.at("method").get_to(o.method);
    if (j.contains("percentPerExp") && !j.at("percentPerExp").is_null())
        o.percent_per_exp = j.at("percentPerExp").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ExcessStrategy const& o)
{
    j = nlohmann::json{
        {"method", o.method}};
    if (o.currency.has_value())
        j["currency"] = o.currency.value();
    if (o.percent_per_exp.has_value())
        j["percentPerExp"] = o.percent_per_exp.value();
}
inline void from_json(nlohmann::json const& j, ExpGrantHistoryInfo& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("grantExp") && !j.at("grantExp").is_null())
        j.at("grantExp").get_to(o.grant_exp);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("seasonId") && !j.at("seasonId").is_null())
        j.at("seasonId").get_to(o.season_id);
    if (j.contains("source") && !j.at("source").is_null())
        o.source = j.at("source").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ExpGrantHistoryInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"grantExp", o.grant_exp},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"seasonId", o.season_id},
        {"userId", o.user_id}};
    if (o.source.has_value())
        j["source"] = o.source.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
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
inline void from_json(nlohmann::json const& j, Image& o)
{
    if (j.contains("as") && !j.at("as").is_null())
        o.as = j.at("as").get<std::string>();
    if (j.contains("caption") && !j.at("caption").is_null())
        o.caption = j.at("caption").get<std::string>();
    if (j.contains("height") && !j.at("height").is_null())
        j.at("height").get_to(o.height);
    if (j.contains("imageUrl") && !j.at("imageUrl").is_null())
        j.at("imageUrl").get_to(o.image_url);
    if (j.contains("smallImageUrl") && !j.at("smallImageUrl").is_null())
        o.small_image_url = j.at("smallImageUrl").get<std::string>();
    if (j.contains("width") && !j.at("width").is_null())
        j.at("width").get_to(o.width);
}
inline void to_json(nlohmann::json& j, Image const& o)
{
    j = nlohmann::json{
        {"height", o.height},
        {"imageUrl", o.image_url},
        {"width", o.width}};
    if (o.as.has_value())
        j["as"] = o.as.value();
    if (o.caption.has_value())
        j["caption"] = o.caption.value();
    if (o.small_image_url.has_value())
        j["smallImageUrl"] = o.small_image_url.value();
}
inline void from_json(nlohmann::json const& j, ItemReference& o)
{
    if (j.contains("module") && !j.at("module").is_null())
        o.module = j.at("module").get<std::string>();
    if (j.contains("references") && !j.at("references").is_null())
        o.references = j.at("references").get<std::vector<nlohmann::json>>();
}
inline void to_json(nlohmann::json& j, ItemReference const& o)
{
    j = nlohmann::json{};
    if (o.module.has_value())
        j["module"] = o.module.value();
    if (o.references.has_value())
        j["references"] = o.references.value();
}
inline void from_json(nlohmann::json const& j, ListSeasonInfo& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("defaultLanguage") && !j.at("defaultLanguage").is_null())
        j.at("defaultLanguage").get_to(o.default_language);
    if (j.contains("end") && !j.at("end").is_null())
        j.at("end").get_to(o.end);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("passCodes") && !j.at("passCodes").is_null())
        o.pass_codes = j.at("passCodes").get<std::vector<std::string>>();
    if (j.contains("publishedAt") && !j.at("publishedAt").is_null())
        o.published_at = j.at("publishedAt").get<std::string>();
    if (j.contains("start") && !j.at("start").is_null())
        j.at("start").get_to(o.start);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("tierItemId") && !j.at("tierItemId").is_null())
        j.at("tierItemId").get_to(o.tier_item_id);
    if (j.contains("tierItemName") && !j.at("tierItemName").is_null())
        j.at("tierItemName").get_to(o.tier_item_name);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ListSeasonInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"defaultLanguage", o.default_language},
        {"end", o.end},
        {"id", o.id},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"start", o.start},
        {"status", o.status},
        {"tierItemId", o.tier_item_id},
        {"tierItemName", o.tier_item_name},
        {"updatedAt", o.updated_at}};
    if (o.pass_codes.has_value())
        j["passCodes"] = o.pass_codes.value();
    if (o.published_at.has_value())
        j["publishedAt"] = o.published_at.value();
}
inline void from_json(nlohmann::json const& j, Localization& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("title") && !j.at("title").is_null())
        o.title = j.at("title").get<std::string>();
}
inline void to_json(nlohmann::json& j, Localization const& o)
{
    j = nlohmann::json{};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.title.has_value())
        j["title"] = o.title.value();
}
inline void from_json(nlohmann::json const& j, Ownership& o)
{
    if (j.contains("owned") && !j.at("owned").is_null())
        j.at("owned").get_to(o.owned);
}
inline void to_json(nlohmann::json& j, Ownership const& o)
{
    j = nlohmann::json{
        {"owned", o.owned}};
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
inline void from_json(nlohmann::json const& j, ReasonTagsResult& o)
{
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
}
inline void to_json(nlohmann::json& j, ReasonTagsResult const& o)
{
    j = nlohmann::json{
        {"tags", o.tags}};
}
inline void from_json(nlohmann::json const& j, RewardCurrency& o)
{
    if (j.contains("currencyCode") && !j.at("currencyCode").is_null())
        j.at("currencyCode").get_to(o.currency_code);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, RewardCurrency const& o)
{
    j = nlohmann::json{
        {"currencyCode", o.currency_code},
        {"namespace", o.namespace_}};
}
inline void from_json(nlohmann::json const& j, SeasonCloneRequest& o)
{
    if (j.contains("end") && !j.at("end").is_null())
        j.at("end").get_to(o.end);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("start") && !j.at("start").is_null())
        j.at("start").get_to(o.start);
}
inline void to_json(nlohmann::json& j, SeasonCloneRequest const& o)
{
    j = nlohmann::json{
        {"end", o.end},
        {"name", o.name},
        {"start", o.start}};
}
inline void from_json(nlohmann::json const& j, SeasonSummary& o)
{
    if (j.contains("end") && !j.at("end").is_null())
        j.at("end").get_to(o.end);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("passCodes") && !j.at("passCodes").is_null())
        o.pass_codes = j.at("passCodes").get<std::vector<std::string>>();
    if (j.contains("previous") && !j.at("previous").is_null())
        o.previous = std::make_unique<SeasonSummary>(j.at("previous").get<SeasonSummary>());
    if (j.contains("publishedAt") && !j.at("publishedAt").is_null())
        o.published_at = j.at("publishedAt").get<std::string>();
    if (j.contains("start") && !j.at("start").is_null())
        j.at("start").get_to(o.start);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, SeasonSummary const& o)
{
    j = nlohmann::json{
        {"end", o.end},
        {"id", o.id},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"start", o.start},
        {"status", o.status}};
    if (o.pass_codes.has_value())
        j["passCodes"] = o.pass_codes.value();
    if (o.previous != nullptr)
        j["previous"] = *o.previous;
    if (o.published_at.has_value())
        j["publishedAt"] = o.published_at.value();
}
inline void from_json(nlohmann::json const& j, Tier& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        o.id = j.at("id").get<std::string>();
    if (j.contains("requiredExp") && !j.at("requiredExp").is_null())
        o.required_exp = j.at("requiredExp").get<int32_t>();
    if (j.contains("rewards") && !j.at("rewards").is_null())
        o.rewards = j.at("rewards").get<std::map<std::string, nlohmann::json>>();
}
inline void to_json(nlohmann::json& j, Tier const& o)
{
    j = nlohmann::json{};
    if (o.id.has_value())
        j["id"] = o.id.value();
    if (o.required_exp.has_value())
        j["requiredExp"] = o.required_exp.value();
    if (o.rewards.has_value())
        j["rewards"] = o.rewards.value();
}
inline void from_json(nlohmann::json const& j, TierInput& o)
{
    if (j.contains("requiredExp") && !j.at("requiredExp").is_null())
        o.required_exp = j.at("requiredExp").get<int32_t>();
    if (j.contains("rewards") && !j.at("rewards").is_null())
        o.rewards = j.at("rewards").get<std::map<std::string, nlohmann::json>>();
}
inline void to_json(nlohmann::json& j, TierInput const& o)
{
    j = nlohmann::json{};
    if (o.required_exp.has_value())
        j["requiredExp"] = o.required_exp.value();
    if (o.rewards.has_value())
        j["rewards"] = o.rewards.value();
}
inline void from_json(nlohmann::json const& j, TierReorder& o)
{
    if (j.contains("newIndex") && !j.at("newIndex").is_null())
        o.new_index = j.at("newIndex").get<int32_t>();
}
inline void to_json(nlohmann::json& j, TierReorder const& o)
{
    j = nlohmann::json{};
    if (o.new_index.has_value())
        j["newIndex"] = o.new_index.value();
}
inline void from_json(nlohmann::json const& j, UserExpGrant& o)
{
    if (j.contains("exp") && !j.at("exp").is_null())
        o.exp = j.at("exp").get<int32_t>();
    if (j.contains("source") && !j.at("source").is_null())
        o.source = j.at("source").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, UserExpGrant const& o)
{
    j = nlohmann::json{};
    if (o.exp.has_value())
        j["exp"] = o.exp.value();
    if (o.source.has_value())
        j["source"] = o.source.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, UserPassGrant& o)
{
    if (j.contains("passCode") && !j.at("passCode").is_null())
        o.pass_code = j.at("passCode").get<std::string>();
    if (j.contains("passItemId") && !j.at("passItemId").is_null())
        o.pass_item_id = j.at("passItemId").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserPassGrant const& o)
{
    j = nlohmann::json{};
    if (o.pass_code.has_value())
        j["passCode"] = o.pass_code.value();
    if (o.pass_item_id.has_value())
        j["passItemId"] = o.pass_item_id.value();
}
inline void from_json(nlohmann::json const& j, UserPurchasable& o)
{
    if (j.contains("passItemId") && !j.at("passItemId").is_null())
        o.pass_item_id = j.at("passItemId").get<std::string>();
    if (j.contains("tierItemCount") && !j.at("tierItemCount").is_null())
        o.tier_item_count = j.at("tierItemCount").get<int32_t>();
    if (j.contains("tierItemId") && !j.at("tierItemId").is_null())
        o.tier_item_id = j.at("tierItemId").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserPurchasable const& o)
{
    j = nlohmann::json{};
    if (o.pass_item_id.has_value())
        j["passItemId"] = o.pass_item_id.value();
    if (o.tier_item_count.has_value())
        j["tierItemCount"] = o.tier_item_count.value();
    if (o.tier_item_id.has_value())
        j["tierItemId"] = o.tier_item_id.value();
}
inline void from_json(nlohmann::json const& j, UserRewardClaim& o)
{
    if (j.contains("passCode") && !j.at("passCode").is_null())
        j.at("passCode").get_to(o.pass_code);
    if (j.contains("rewardCode") && !j.at("rewardCode").is_null())
        j.at("rewardCode").get_to(o.reward_code);
    if (j.contains("tierIndex") && !j.at("tierIndex").is_null())
        j.at("tierIndex").get_to(o.tier_index);
}
inline void to_json(nlohmann::json& j, UserRewardClaim const& o)
{
    j = nlohmann::json{
        {"passCode", o.pass_code},
        {"rewardCode", o.reward_code},
        {"tierIndex", o.tier_index}};
}
inline void from_json(nlohmann::json const& j, UserSeasonSummary& o)
{
    if (j.contains("cleared") && !j.at("cleared").is_null())
        o.cleared = j.at("cleared").get<bool>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("currentExp") && !j.at("currentExp").is_null())
        o.current_exp = j.at("currentExp").get<int32_t>();
    if (j.contains("currentTierIndex") && !j.at("currentTierIndex").is_null())
        o.current_tier_index = j.at("currentTierIndex").get<int32_t>();
    if (j.contains("enrolledAt") && !j.at("enrolledAt").is_null())
        o.enrolled_at = j.at("enrolledAt").get<std::string>();
    if (j.contains("enrolledPasses") && !j.at("enrolledPasses").is_null())
        o.enrolled_passes = j.at("enrolledPasses").get<std::vector<std::string>>();
    if (j.contains("id") && !j.at("id").is_null())
        o.id = j.at("id").get<std::string>();
    if (j.contains("lastTierIndex") && !j.at("lastTierIndex").is_null())
        o.last_tier_index = j.at("lastTierIndex").get<int32_t>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("requiredExp") && !j.at("requiredExp").is_null())
        o.required_exp = j.at("requiredExp").get<int32_t>();
    if (j.contains("seasonId") && !j.at("seasonId").is_null())
        o.season_id = j.at("seasonId").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, UserSeasonSummary const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
    if (o.cleared.has_value())
        j["cleared"] = o.cleared.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.current_exp.has_value())
        j["currentExp"] = o.current_exp.value();
    if (o.current_tier_index.has_value())
        j["currentTierIndex"] = o.current_tier_index.value();
    if (o.enrolled_at.has_value())
        j["enrolledAt"] = o.enrolled_at.value();
    if (o.enrolled_passes.has_value())
        j["enrolledPasses"] = o.enrolled_passes.value();
    if (o.id.has_value())
        j["id"] = o.id.value();
    if (o.last_tier_index.has_value())
        j["lastTierIndex"] = o.last_tier_index.value();
    if (o.required_exp.has_value())
        j["requiredExp"] = o.required_exp.value();
    if (o.season_id.has_value())
        j["seasonId"] = o.season_id.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, UserTierGrant& o)
{
    if (j.contains("count") && !j.at("count").is_null())
        o.count = j.at("count").get<int32_t>();
    if (j.contains("source") && !j.at("source").is_null())
        o.source = j.at("source").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, UserTierGrant const& o)
{
    j = nlohmann::json{};
    if (o.count.has_value())
        j["count"] = o.count.value();
    if (o.source.has_value())
        j["source"] = o.source.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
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
inline void from_json(nlohmann::json const& j, LocalizedPassInfo& o)
{
    if (j.contains("autoEnroll") && !j.at("autoEnroll").is_null())
        j.at("autoEnroll").get_to(o.auto_enroll);
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("displayOrder") && !j.at("displayOrder").is_null())
        j.at("displayOrder").get_to(o.display_order);
    if (j.contains("images") && !j.at("images").is_null())
        o.images = j.at("images").get<std::vector<models::Image>>();
    if (j.contains("language") && !j.at("language").is_null())
        j.at("language").get_to(o.language);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("passItemId") && !j.at("passItemId").is_null())
        j.at("passItemId").get_to(o.pass_item_id);
    if (j.contains("seasonId") && !j.at("seasonId").is_null())
        j.at("seasonId").get_to(o.season_id);
    if (j.contains("title") && !j.at("title").is_null())
        o.title = j.at("title").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, LocalizedPassInfo const& o)
{
    j = nlohmann::json{
        {"autoEnroll", o.auto_enroll},
        {"code", o.code},
        {"createdAt", o.created_at},
        {"displayOrder", o.display_order},
        {"language", o.language},
        {"namespace", o.namespace_},
        {"passItemId", o.pass_item_id},
        {"seasonId", o.season_id},
        {"updatedAt", o.updated_at}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.images.has_value())
        j["images"] = o.images.value();
    if (o.title.has_value())
        j["title"] = o.title.value();
}
inline void from_json(nlohmann::json const& j, ItemReferenceInfo& o)
{
    if (j.contains("references") && !j.at("references").is_null())
        o.references = j.at("references").get<std::vector<models::ItemReference>>();
}
inline void to_json(nlohmann::json& j, ItemReferenceInfo const& o)
{
    j = nlohmann::json{};
    if (o.references.has_value())
        j["references"] = o.references.value();
}
inline void from_json(nlohmann::json const& j, PassCreate& o)
{
    if (j.contains("autoEnroll") && !j.at("autoEnroll").is_null())
        o.auto_enroll = j.at("autoEnroll").get<bool>();
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("displayOrder") && !j.at("displayOrder").is_null())
        j.at("displayOrder").get_to(o.display_order);
    if (j.contains("images") && !j.at("images").is_null())
        o.images = j.at("images").get<std::vector<models::Image>>();
    if (j.contains("localizations") && !j.at("localizations").is_null())
        j.at("localizations").get_to(o.localizations);
    if (j.contains("passItemId") && !j.at("passItemId").is_null())
        j.at("passItemId").get_to(o.pass_item_id);
}
inline void to_json(nlohmann::json& j, PassCreate const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"displayOrder", o.display_order},
        {"localizations", o.localizations},
        {"passItemId", o.pass_item_id}};
    if (o.auto_enroll.has_value())
        j["autoEnroll"] = o.auto_enroll.value();
    if (o.images.has_value())
        j["images"] = o.images.value();
}
inline void from_json(nlohmann::json const& j, PassInfo& o)
{
    if (j.contains("autoEnroll") && !j.at("autoEnroll").is_null())
        j.at("autoEnroll").get_to(o.auto_enroll);
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("displayOrder") && !j.at("displayOrder").is_null())
        j.at("displayOrder").get_to(o.display_order);
    if (j.contains("images") && !j.at("images").is_null())
        o.images = j.at("images").get<std::vector<models::Image>>();
    if (j.contains("localizations") && !j.at("localizations").is_null())
        j.at("localizations").get_to(o.localizations);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("passItemId") && !j.at("passItemId").is_null())
        j.at("passItemId").get_to(o.pass_item_id);
    if (j.contains("passItemName") && !j.at("passItemName").is_null())
        j.at("passItemName").get_to(o.pass_item_name);
    if (j.contains("seasonId") && !j.at("seasonId").is_null())
        j.at("seasonId").get_to(o.season_id);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, PassInfo const& o)
{
    j = nlohmann::json{
        {"autoEnroll", o.auto_enroll},
        {"code", o.code},
        {"createdAt", o.created_at},
        {"displayOrder", o.display_order},
        {"localizations", o.localizations},
        {"namespace", o.namespace_},
        {"passItemId", o.pass_item_id},
        {"passItemName", o.pass_item_name},
        {"seasonId", o.season_id},
        {"updatedAt", o.updated_at}};
    if (o.images.has_value())
        j["images"] = o.images.value();
}
inline void from_json(nlohmann::json const& j, PassUpdate& o)
{
    if (j.contains("autoEnroll") && !j.at("autoEnroll").is_null())
        o.auto_enroll = j.at("autoEnroll").get<bool>();
    if (j.contains("displayOrder") && !j.at("displayOrder").is_null())
        o.display_order = j.at("displayOrder").get<int32_t>();
    if (j.contains("images") && !j.at("images").is_null())
        o.images = j.at("images").get<std::vector<models::Image>>();
    if (j.contains("localizations") && !j.at("localizations").is_null())
        o.localizations = j.at("localizations").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("passItemId") && !j.at("passItemId").is_null())
        o.pass_item_id = j.at("passItemId").get<std::string>();
}
inline void to_json(nlohmann::json& j, PassUpdate const& o)
{
    j = nlohmann::json{};
    if (o.auto_enroll.has_value())
        j["autoEnroll"] = o.auto_enroll.value();
    if (o.display_order.has_value())
        j["displayOrder"] = o.display_order.value();
    if (o.images.has_value())
        j["images"] = o.images.value();
    if (o.localizations.has_value())
        j["localizations"] = o.localizations.value();
    if (o.pass_item_id.has_value())
        j["passItemId"] = o.pass_item_id.value();
}
inline void from_json(nlohmann::json const& j, SeasonCreate& o)
{
    if (j.contains("autoClaim") && !j.at("autoClaim").is_null())
        o.auto_claim = j.at("autoClaim").get<bool>();
    if (j.contains("defaultLanguage") && !j.at("defaultLanguage").is_null())
        o.default_language = j.at("defaultLanguage").get<std::string>();
    if (j.contains("defaultRequiredExp") && !j.at("defaultRequiredExp").is_null())
        j.at("defaultRequiredExp").get_to(o.default_required_exp);
    if (j.contains("draftStoreId") && !j.at("draftStoreId").is_null())
        j.at("draftStoreId").get_to(o.draft_store_id);
    if (j.contains("end") && !j.at("end").is_null())
        j.at("end").get_to(o.end);
    if (j.contains("excessStrategy") && !j.at("excessStrategy").is_null())
        o.excess_strategy = j.at("excessStrategy").get<models::ExcessStrategy>();
    if (j.contains("images") && !j.at("images").is_null())
        o.images = j.at("images").get<std::vector<models::Image>>();
    if (j.contains("localizations") && !j.at("localizations").is_null())
        j.at("localizations").get_to(o.localizations);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("start") && !j.at("start").is_null())
        j.at("start").get_to(o.start);
    if (j.contains("tierItemId") && !j.at("tierItemId").is_null())
        j.at("tierItemId").get_to(o.tier_item_id);
}
inline void to_json(nlohmann::json& j, SeasonCreate const& o)
{
    j = nlohmann::json{
        {"defaultRequiredExp", o.default_required_exp},
        {"draftStoreId", o.draft_store_id},
        {"end", o.end},
        {"localizations", o.localizations},
        {"name", o.name},
        {"start", o.start},
        {"tierItemId", o.tier_item_id}};
    if (o.auto_claim.has_value())
        j["autoClaim"] = o.auto_claim.value();
    if (o.default_language.has_value())
        j["defaultLanguage"] = o.default_language.value();
    if (o.excess_strategy.has_value())
        j["excessStrategy"] = o.excess_strategy.value();
    if (o.images.has_value())
        j["images"] = o.images.value();
}
inline void from_json(nlohmann::json const& j, SeasonInfo& o)
{
    if (j.contains("autoClaim") && !j.at("autoClaim").is_null())
        j.at("autoClaim").get_to(o.auto_claim);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("defaultLanguage") && !j.at("defaultLanguage").is_null())
        j.at("defaultLanguage").get_to(o.default_language);
    if (j.contains("defaultRequiredExp") && !j.at("defaultRequiredExp").is_null())
        j.at("defaultRequiredExp").get_to(o.default_required_exp);
    if (j.contains("draftStoreId") && !j.at("draftStoreId").is_null())
        j.at("draftStoreId").get_to(o.draft_store_id);
    if (j.contains("end") && !j.at("end").is_null())
        j.at("end").get_to(o.end);
    if (j.contains("excessStrategy") && !j.at("excessStrategy").is_null())
        j.at("excessStrategy").get_to(o.excess_strategy);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("images") && !j.at("images").is_null())
        o.images = j.at("images").get<std::vector<models::Image>>();
    if (j.contains("localizations") && !j.at("localizations").is_null())
        j.at("localizations").get_to(o.localizations);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("passCodes") && !j.at("passCodes").is_null())
        o.pass_codes = j.at("passCodes").get<std::vector<std::string>>();
    if (j.contains("publishedAt") && !j.at("publishedAt").is_null())
        o.published_at = j.at("publishedAt").get<std::string>();
    if (j.contains("start") && !j.at("start").is_null())
        j.at("start").get_to(o.start);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("tierItemId") && !j.at("tierItemId").is_null())
        j.at("tierItemId").get_to(o.tier_item_id);
    if (j.contains("tierItemName") && !j.at("tierItemName").is_null())
        j.at("tierItemName").get_to(o.tier_item_name);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, SeasonInfo const& o)
{
    j = nlohmann::json{
        {"autoClaim", o.auto_claim},
        {"createdAt", o.created_at},
        {"defaultLanguage", o.default_language},
        {"defaultRequiredExp", o.default_required_exp},
        {"draftStoreId", o.draft_store_id},
        {"end", o.end},
        {"excessStrategy", o.excess_strategy},
        {"id", o.id},
        {"localizations", o.localizations},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"start", o.start},
        {"status", o.status},
        {"tierItemId", o.tier_item_id},
        {"tierItemName", o.tier_item_name},
        {"updatedAt", o.updated_at}};
    if (o.images.has_value())
        j["images"] = o.images.value();
    if (o.pass_codes.has_value())
        j["passCodes"] = o.pass_codes.value();
    if (o.published_at.has_value())
        j["publishedAt"] = o.published_at.value();
}
inline void from_json(nlohmann::json const& j, SeasonUpdate& o)
{
    if (j.contains("autoClaim") && !j.at("autoClaim").is_null())
        o.auto_claim = j.at("autoClaim").get<bool>();
    if (j.contains("defaultLanguage") && !j.at("defaultLanguage").is_null())
        o.default_language = j.at("defaultLanguage").get<std::string>();
    if (j.contains("defaultRequiredExp") && !j.at("defaultRequiredExp").is_null())
        o.default_required_exp = j.at("defaultRequiredExp").get<int32_t>();
    if (j.contains("draftStoreId") && !j.at("draftStoreId").is_null())
        o.draft_store_id = j.at("draftStoreId").get<std::string>();
    if (j.contains("end") && !j.at("end").is_null())
        o.end = j.at("end").get<std::string>();
    if (j.contains("excessStrategy") && !j.at("excessStrategy").is_null())
        o.excess_strategy = j.at("excessStrategy").get<models::ExcessStrategy>();
    if (j.contains("images") && !j.at("images").is_null())
        o.images = j.at("images").get<std::vector<models::Image>>();
    if (j.contains("localizations") && !j.at("localizations").is_null())
        o.localizations = j.at("localizations").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("start") && !j.at("start").is_null())
        o.start = j.at("start").get<std::string>();
    if (j.contains("tierItemId") && !j.at("tierItemId").is_null())
        o.tier_item_id = j.at("tierItemId").get<std::string>();
}
inline void to_json(nlohmann::json& j, SeasonUpdate const& o)
{
    j = nlohmann::json{};
    if (o.auto_claim.has_value())
        j["autoClaim"] = o.auto_claim.value();
    if (o.default_language.has_value())
        j["defaultLanguage"] = o.default_language.value();
    if (o.default_required_exp.has_value())
        j["defaultRequiredExp"] = o.default_required_exp.value();
    if (o.draft_store_id.has_value())
        j["draftStoreId"] = o.draft_store_id.value();
    if (o.end.has_value())
        j["end"] = o.end.value();
    if (o.excess_strategy.has_value())
        j["excessStrategy"] = o.excess_strategy.value();
    if (o.images.has_value())
        j["images"] = o.images.value();
    if (o.localizations.has_value())
        j["localizations"] = o.localizations.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.start.has_value())
        j["start"] = o.start.value();
    if (o.tier_item_id.has_value())
        j["tierItemId"] = o.tier_item_id.value();
}
inline void from_json(nlohmann::json const& j, ExpGrantHistoryPagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
    if (j.contains("total") && !j.at("total").is_null())
        o.total = j.at("total").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ExpGrantHistoryPagingSlicedResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
    if (o.total.has_value())
        j["total"] = o.total.value();
}
inline void from_json(nlohmann::json const& j, ListSeasonInfoPagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
}
inline void to_json(nlohmann::json& j, ListSeasonInfoPagingSlicedResult const& o)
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
inline void from_json(nlohmann::json const& j, RewardCreate& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("currency") && !j.at("currency").is_null())
        o.currency = j.at("currency").get<models::RewardCurrency>();
    if (j.contains("image") && !j.at("image").is_null())
        o.image = j.at("image").get<models::Image>();
    if (j.contains("itemId") && !j.at("itemId").is_null())
        o.item_id = j.at("itemId").get<std::string>();
    if (j.contains("quantity") && !j.at("quantity").is_null())
        o.quantity = j.at("quantity").get<int32_t>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, RewardCreate const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"type", o.type}};
    if (o.currency.has_value())
        j["currency"] = o.currency.value();
    if (o.image.has_value())
        j["image"] = o.image.value();
    if (o.item_id.has_value())
        j["itemId"] = o.item_id.value();
    if (o.quantity.has_value())
        j["quantity"] = o.quantity.value();
}
inline void from_json(nlohmann::json const& j, RewardInfo& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("currency") && !j.at("currency").is_null())
        o.currency = j.at("currency").get<models::RewardCurrency>();
    if (j.contains("image") && !j.at("image").is_null())
        o.image = j.at("image").get<models::Image>();
    if (j.contains("itemId") && !j.at("itemId").is_null())
        o.item_id = j.at("itemId").get<std::string>();
    if (j.contains("itemName") && !j.at("itemName").is_null())
        o.item_name = j.at("itemName").get<std::string>();
    if (j.contains("itemSku") && !j.at("itemSku").is_null())
        o.item_sku = j.at("itemSku").get<std::string>();
    if (j.contains("itemType") && !j.at("itemType").is_null())
        o.item_type = j.at("itemType").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("quantity") && !j.at("quantity").is_null())
        o.quantity = j.at("quantity").get<int32_t>();
    if (j.contains("seasonId") && !j.at("seasonId").is_null())
        j.at("seasonId").get_to(o.season_id);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, RewardInfo const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"namespace", o.namespace_},
        {"seasonId", o.season_id},
        {"type", o.type}};
    if (o.currency.has_value())
        j["currency"] = o.currency.value();
    if (o.image.has_value())
        j["image"] = o.image.value();
    if (o.item_id.has_value())
        j["itemId"] = o.item_id.value();
    if (o.item_name.has_value())
        j["itemName"] = o.item_name.value();
    if (o.item_sku.has_value())
        j["itemSku"] = o.item_sku.value();
    if (o.item_type.has_value())
        j["itemType"] = o.item_type.value();
    if (o.quantity.has_value())
        j["quantity"] = o.quantity.value();
}
inline void from_json(nlohmann::json const& j, RewardUpdate& o)
{
    if (j.contains("currency") && !j.at("currency").is_null())
        o.currency = j.at("currency").get<models::RewardCurrency>();
    if (j.contains("image") && !j.at("image").is_null())
        o.image = j.at("image").get<models::Image>();
    if (j.contains("itemId") && !j.at("itemId").is_null())
        o.item_id = j.at("itemId").get<std::string>();
    if (j.contains("nullFields") && !j.at("nullFields").is_null())
        o.null_fields = j.at("nullFields").get<std::vector<std::string>>();
    if (j.contains("quantity") && !j.at("quantity").is_null())
        o.quantity = j.at("quantity").get<int32_t>();
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, RewardUpdate const& o)
{
    j = nlohmann::json{};
    if (o.currency.has_value())
        j["currency"] = o.currency.value();
    if (o.image.has_value())
        j["image"] = o.image.value();
    if (o.item_id.has_value())
        j["itemId"] = o.item_id.value();
    if (o.null_fields.has_value())
        j["nullFields"] = o.null_fields.value();
    if (o.quantity.has_value())
        j["quantity"] = o.quantity.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ClaimableUserSeasonInfo& o)
{
    if (j.contains("claimingRewards") && !j.at("claimingRewards").is_null())
        j.at("claimingRewards").get_to(o.claiming_rewards);
    if (j.contains("cleared") && !j.at("cleared").is_null())
        j.at("cleared").get_to(o.cleared);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("currentExp") && !j.at("currentExp").is_null())
        j.at("currentExp").get_to(o.current_exp);
    if (j.contains("currentTierIndex") && !j.at("currentTierIndex").is_null())
        j.at("currentTierIndex").get_to(o.current_tier_index);
    if (j.contains("enrolledAt") && !j.at("enrolledAt").is_null())
        j.at("enrolledAt").get_to(o.enrolled_at);
    if (j.contains("enrolledPasses") && !j.at("enrolledPasses").is_null())
        j.at("enrolledPasses").get_to(o.enrolled_passes);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("lastTierIndex") && !j.at("lastTierIndex").is_null())
        j.at("lastTierIndex").get_to(o.last_tier_index);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("requiredExp") && !j.at("requiredExp").is_null())
        j.at("requiredExp").get_to(o.required_exp);
    if (j.contains("season") && !j.at("season").is_null())
        o.season = j.at("season").get<models::SeasonSummary>();
    if (j.contains("seasonId") && !j.at("seasonId").is_null())
        j.at("seasonId").get_to(o.season_id);
    if (j.contains("toClaimRewards") && !j.at("toClaimRewards").is_null())
        j.at("toClaimRewards").get_to(o.to_claim_rewards);
    if (j.contains("totalExp") && !j.at("totalExp").is_null())
        o.total_exp = j.at("totalExp").get<int64_t>();
    if (j.contains("totalPaidForExp") && !j.at("totalPaidForExp").is_null())
        o.total_paid_for_exp = j.at("totalPaidForExp").get<int64_t>();
    if (j.contains("totalSweatExp") && !j.at("totalSweatExp").is_null())
        o.total_sweat_exp = j.at("totalSweatExp").get<int64_t>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ClaimableUserSeasonInfo const& o)
{
    j = nlohmann::json{
        {"claimingRewards", o.claiming_rewards},
        {"cleared", o.cleared},
        {"createdAt", o.created_at},
        {"currentExp", o.current_exp},
        {"currentTierIndex", o.current_tier_index},
        {"enrolledAt", o.enrolled_at},
        {"enrolledPasses", o.enrolled_passes},
        {"id", o.id},
        {"lastTierIndex", o.last_tier_index},
        {"namespace", o.namespace_},
        {"requiredExp", o.required_exp},
        {"seasonId", o.season_id},
        {"toClaimRewards", o.to_claim_rewards},
        {"updatedAt", o.updated_at},
        {"userId", o.user_id}};
    if (o.season.has_value())
        j["season"] = o.season.value();
    if (o.total_exp.has_value())
        j["totalExp"] = o.total_exp.value();
    if (o.total_paid_for_exp.has_value())
        j["totalPaidForExp"] = o.total_paid_for_exp.value();
    if (o.total_sweat_exp.has_value())
        j["totalSweatExp"] = o.total_sweat_exp.value();
}
inline void from_json(nlohmann::json const& j, ListUserSeasonInfo& o)
{
    if (j.contains("cleared") && !j.at("cleared").is_null())
        j.at("cleared").get_to(o.cleared);
    if (j.contains("currentTierIndex") && !j.at("currentTierIndex").is_null())
        j.at("currentTierIndex").get_to(o.current_tier_index);
    if (j.contains("enrolledAt") && !j.at("enrolledAt").is_null())
        j.at("enrolledAt").get_to(o.enrolled_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("lastTierIndex") && !j.at("lastTierIndex").is_null())
        j.at("lastTierIndex").get_to(o.last_tier_index);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("season") && !j.at("season").is_null())
        o.season = j.at("season").get<models::SeasonSummary>();
    if (j.contains("seasonId") && !j.at("seasonId").is_null())
        j.at("seasonId").get_to(o.season_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ListUserSeasonInfo const& o)
{
    j = nlohmann::json{
        {"cleared", o.cleared},
        {"currentTierIndex", o.current_tier_index},
        {"enrolledAt", o.enrolled_at},
        {"id", o.id},
        {"lastTierIndex", o.last_tier_index},
        {"namespace", o.namespace_},
        {"seasonId", o.season_id},
        {"userId", o.user_id}};
    if (o.season.has_value())
        j["season"] = o.season.value();
}
inline void from_json(nlohmann::json const& j, TierPagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
    if (j.contains("total") && !j.at("total").is_null())
        o.total = j.at("total").get<int64_t>();
}
inline void to_json(nlohmann::json& j, TierPagingSlicedResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
    if (o.total.has_value())
        j["total"] = o.total.value();
}
inline void from_json(nlohmann::json const& j, TierCreate& o)
{
    if (j.contains("index") && !j.at("index").is_null())
        o.index = j.at("index").get<int32_t>();
    if (j.contains("quantity") && !j.at("quantity").is_null())
        o.quantity = j.at("quantity").get<int32_t>();
    if (j.contains("tier") && !j.at("tier").is_null())
        o.tier = j.at("tier").get<models::TierInput>();
}
inline void to_json(nlohmann::json& j, TierCreate const& o)
{
    j = nlohmann::json{};
    if (o.index.has_value())
        j["index"] = o.index.value();
    if (o.quantity.has_value())
        j["quantity"] = o.quantity.value();
    if (o.tier.has_value())
        j["tier"] = o.tier.value();
}
inline void from_json(nlohmann::json const& j, FullSeasonInfo& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("images") && !j.at("images").is_null())
        o.images = j.at("images").get<std::vector<models::Image>>();
    if (j.contains("localizations") && !j.at("localizations").is_null())
        j.at("localizations").get_to(o.localizations);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("passes") && !j.at("passes").is_null())
        j.at("passes").get_to(o.passes);
    if (j.contains("rewards") && !j.at("rewards").is_null())
        j.at("rewards").get_to(o.rewards);
    if (j.contains("tiers") && !j.at("tiers").is_null())
        j.at("tiers").get_to(o.tiers);
}
inline void to_json(nlohmann::json& j, FullSeasonInfo const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"localizations", o.localizations},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"passes", o.passes},
        {"rewards", o.rewards},
        {"tiers", o.tiers}};
    if (o.images.has_value())
        j["images"] = o.images.value();
}
inline void from_json(nlohmann::json const& j, LocalizedSeasonInfo& o)
{
    if (j.contains("autoClaim") && !j.at("autoClaim").is_null())
        j.at("autoClaim").get_to(o.auto_claim);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("end") && !j.at("end").is_null())
        j.at("end").get_to(o.end);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("images") && !j.at("images").is_null())
        o.images = j.at("images").get<std::vector<models::Image>>();
    if (j.contains("language") && !j.at("language").is_null())
        j.at("language").get_to(o.language);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("passCodes") && !j.at("passCodes").is_null())
        o.pass_codes = j.at("passCodes").get<std::vector<std::string>>();
    if (j.contains("passes") && !j.at("passes").is_null())
        j.at("passes").get_to(o.passes);
    if (j.contains("publishedAt") && !j.at("publishedAt").is_null())
        o.published_at = j.at("publishedAt").get<std::string>();
    if (j.contains("rewards") && !j.at("rewards").is_null())
        j.at("rewards").get_to(o.rewards);
    if (j.contains("start") && !j.at("start").is_null())
        j.at("start").get_to(o.start);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("tierItemId") && !j.at("tierItemId").is_null())
        j.at("tierItemId").get_to(o.tier_item_id);
    if (j.contains("tiers") && !j.at("tiers").is_null())
        j.at("tiers").get_to(o.tiers);
    if (j.contains("title") && !j.at("title").is_null())
        o.title = j.at("title").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, LocalizedSeasonInfo const& o)
{
    j = nlohmann::json{
        {"autoClaim", o.auto_claim},
        {"createdAt", o.created_at},
        {"end", o.end},
        {"id", o.id},
        {"language", o.language},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"passes", o.passes},
        {"rewards", o.rewards},
        {"start", o.start},
        {"status", o.status},
        {"tierItemId", o.tier_item_id},
        {"tiers", o.tiers},
        {"updatedAt", o.updated_at}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.images.has_value())
        j["images"] = o.images.value();
    if (o.pass_codes.has_value())
        j["passCodes"] = o.pass_codes.value();
    if (o.published_at.has_value())
        j["publishedAt"] = o.published_at.value();
    if (o.title.has_value())
        j["title"] = o.title.value();
}
inline void from_json(nlohmann::json const& j, ListUserSeasonInfoPagingSlicedResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
    if (j.contains("total") && !j.at("total").is_null())
        o.total = j.at("total").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ListUserSeasonInfoPagingSlicedResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
    if (o.total.has_value())
        j["total"] = o.total.value();
}

} // namespace accelbyte::season_pass::models

#endif // !ACCELBYTE_SEASON_PASS_MODELS_H_