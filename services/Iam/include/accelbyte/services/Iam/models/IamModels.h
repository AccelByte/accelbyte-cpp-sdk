// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_MODELS_H_
#define ACCELBYTE_IAM_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::iam::models {

/// Localized validation rule description.
struct ValidationDescription {
    /// BCP 47 language tag for the localized message.
    std::string language;
    /// Localized validation error message strings.
    std::vector<std::string> message;
};
/// Active ban record for a user account, including the ban type and duration.
struct AccountUserActiveBanResponse {
    /// Active ban type for the user.
    std::string ban;
    /// Unique identifier for the ban record.
    std::string ban_id;
    /// Timestamp when the ban expires. Format: ISO 8601 (RFC 3339).
    std::string end_date;
};
/// Permission assigned to a user.
struct AccountUserPermissionsResponse {
    /// Permission action bitmask (1=Create, 2=Read, 4=Update, 8=Delete).
    int32_t action;
    /// Resource the permission applies to.
    std::string resource;
    /// Action bitmask for the scheduled permission period.
    std::optional<int32_t> sched_action;
    /// Cron expression defining when the scheduled permission is active.
    std::optional<std::string> sched_cron;
    /// Date range [start, end] in UTC defining when the scheduled permission is active.
    std::optional<std::vector<std::string>> sched_range;
};
/// Response body for a newly created test user account.
struct AccountCreateTestUserResponse {
    /// Authentication method for the account.
    std::string auth_type;
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::string country;
    /// Date of birth. Format: YYYY-MM-DD.
    std::string date_of_birth;
    /// Display name shown to other users.
    std::string display_name;
    /// Email address for the account.
    std::string email_address;
    /// Namespace the account belongs to.
    std::string namespace_;
    /// Account password in plaintext.
    std::string password;
    /// Unique display name distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Unique identifier for the user.
    std::string user_id;
    /// Login username for the account.
    std::string username;
    /// Whether the account started in a verified state.
    bool verified;
};
/// Response body for a newly created user account.
struct AccountCreateUserResponse {
    /// Authentication method for the account.
    std::string auth_type;
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::string country;
    /// Date of birth. Format: YYYY-MM-DD.
    std::string date_of_birth;
    /// Display name shown to other users.
    std::string display_name;
    /// Email address for the account.
    std::string email_address;
    /// Namespace the account belongs to.
    std::string namespace_;
    /// Unique display name distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Unique identifier for the user.
    std::string user_id;
    /// Login username for the account.
    std::string username;
};
/// Request body for upgrading a headless account to a full account.
struct AccountUpgradeHeadlessAccountRequest {
    /// Date of birth. Format: YYYY-MM-DD.
    std::optional<std::string> date_of_birth;
    /// Display name shown to other users.
    std::optional<std::string> display_name;
    /// Email address to link to the account.
    std::string email_address;
    /// Password for the upgraded account.
    std::string password;
    /// Unique display name distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Login username for the upgraded account.
    std::string username;
};
/// Request body for upgrading a headless account with email verification.
struct AccountUpgradeHeadlessAccountWithVerificationCodeRequest {
    /// Email verification code.
    std::string code;
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::optional<std::string> country;
    /// Date of birth. Format: YYYY-MM-DD.
    std::optional<std::string> date_of_birth;
    /// Display name shown to other users.
    std::optional<std::string> display_name;
    /// Email address to link to the account.
    std::string email_address;
    /// Password for the upgraded account.
    std::string password;
    /// Whether the user has confirmed they meet the age requirement.
    std::optional<bool> reach_minimum_age;
    /// Unique display name distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Login username for the upgraded account.
    std::string username;
    /// When true, validates the request without performing the upgrade.
    std::optional<bool> validate_only;
};
/// User identity information.
struct AccountUserInfo {
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::optional<std::string> country;
};
/// Permission entry defining the resource and allowed actions.
struct AccountcommonAllowedPermission {
    /// List of allowed action bitmasks for the resource.
    std::vector<int32_t> allowed_actions;
    /// Resource path this permission applies to.
    std::string resource;
};
/// Configuration for avatar URL validation.
struct AccountcommonAvatarConfig {
    /// List of allowed URL prefixes for avatar images.
    std::vector<std::string> allowed_prefixes;
    /// Whether to use the regex pattern instead of the prefix list for validation.
    bool prefer_regex;
    /// Regular expression pattern for validating avatar URLs.
    std::string regex;
};
/// Ban reason entry with code and human-readable text.
struct AccountcommonBanReason {
    /// Human-readable explanation of the ban reason.
    std::string description;
    /// Ban reason code.
    std::string reason;
};
/// Identity of the administrator who issued the ban.
struct AccountcommonBannedBy {
    /// Display name of the administrator.
    std::string display_name;
    /// AccelByte user ID of the administrator.
    std::string user_id;
};
/// Permission entry with resource path and action bitmask.
struct AccountcommonClientPermission {
    /// Bitmask value representing the allowed actions.
    int32_t action;
    /// Resource path this permission applies to.
    std::string resource;
};
/// Selected permission group with chosen actions.
struct AccountcommonClientSelectedGroup {
    /// Unique identifier for the permission group.
    std::string group_id;
    /// Action bitmasks selected for this group.
    std::vector<int32_t> selected_actions;
};
/// Localized description text in several languages.
struct AccountcommonDescription {
    /// English (US) description text.
    std::string en_us;
    /// Simplified Chinese description text.
    std::string zh_cn;
};
/// Role and group mapping for a partial role update.
struct AccountcommonGroupAndRoleMappingForPatch {
    /// Role assign namespaces, if empty, then the role must a global and will assign with * as namespace
    std::optional<std::vector<std::string>> assign_namespaces;
    /// Gmail account group, for now, we only accept email as the group name
    std::string group;
    /// Role that will assign to if match this group
    std::optional<std::string> role_id;
};
/// Role and group mapping for a full role update.
struct AccountcommonGroupAndRoleMappingForUpdate {
    /// Role assign namespaces, if empty, then the role must a global and will assign with * as namespace
    std::optional<std::vector<std::string>> assign_namespaces;
    /// Gmail account group, for now, we only accept email as the group name
    std::string group;
    /// Role that will assign to if match this group
    std::string role_id;
};
/// Localized validation description for an input field.
struct AccountcommonInputValidationDescription {
    /// Language code for this description entry.
    std::string language;
    /// Localized text describing the validation rule.
    std::vector<std::string> message;
};
/// Ban information embedded in a JWT token.
struct AccountcommonJWTBan {
    /// Ban type code.
    std::string ban;
    /// Ban disable timestamp, in ISO 8601 (RFC 3339) format.
    std::optional<std::string> disabled_date;
    /// Whether the ban is currently active.
    bool enabled;
    /// Timestamp when the ban expires. Format: ISO 8601 (RFC 3339).
    std::string end_date;
    /// Namespace the ban applies to.
    std::string targeted_namespace;
};
/// Role assignment scoped to a namespace.
struct AccountcommonNamespaceRole {
    /// Namespace where this role applies.
    std::string namespace_;
    /// IAM role ID.
    std::string role_id;
};
/// Netflix platform certificate configuration.
struct AccountcommonNetflixCertificates {
    /// Encrypted private key used for Netflix platform authentication.
    std::string encrypted_private_key;
    /// Name of the encrypted private key file.
    std::string encrypted_private_key_name;
    /// Public certificate for Netflix platform authentication.
    std::string public_certificate;
    /// Name of the public certificate file.
    std::string public_certificate_name;
    /// Root certificate authority for Netflix platform authentication.
    std::string root_certificate;
    /// Name of the root certificate file.
    std::string root_certificate_name;
};
/// Permission override for a role, replacing the default resource access.
struct AccountcommonOverrideRolePermission {
    /// List of action bitmasks that override the default permissions.
    std::vector<int32_t> actions;
    /// Resource path the override applies to.
    std::string resource;
};
/// Pagination cursor URLs for navigating result pages.
struct AccountcommonPagination {
    /// URL for the first page of results.
    std::string first;
    /// URL for the last page of results.
    std::string last;
    /// URL for the next page of results.
    std::string next;
    /// URL for the previous page of results.
    std::string previous;
};
/// Pagination cursor URLs for navigating result pages.
struct AccountcommonPaginationV1 {
    /// URL for the first page of results.
    std::string first;
    /// URL for the last page of results.
    std::string last;
    /// URL for the next page of results.
    std::string next;
    /// URL for the previous page of results.
    std::string previous;
};
/// Permission entry with resource path, action bitmask, and optional schedule constraints.
struct AccountcommonPermission {
    /// Bitmask value representing the allowed actions.
    int32_t action;
    /// Resource path this permission applies to.
    std::string resource;
    /// Action bitmask applied only during the scheduled time range.
    std::optional<int32_t> sched_action;
    /// Cron expression defining when the scheduled action is active.
    std::optional<std::string> sched_cron;
    /// Time range during which the scheduled action is active.
    std::optional<std::vector<std::string>> sched_range;
};
/// Permission entry with resource path, action bitmask, and optional schedule constraints.
struct AccountcommonPermissionV1 {
    /// Bitmask value representing the allowed actions.
    int32_t action;
    /// Resource path this permission applies to.
    std::string resource;
    /// Action bitmask applied only during the scheduled time range.
    std::optional<int32_t> sched_action;
    /// Cron expression defining when the scheduled action is active.
    std::optional<std::string> sched_cron;
    /// Time range during which the scheduled action is active.
    std::optional<std::vector<std::string>> sched_range;
};
/// Platform account linked to a user identity.
struct AccountcommonPlatformAccount {
    /// Namespace the platform account belongs to.
    std::string namespace_;
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
    /// User identifier on the third-party platform.
    std::string platform_user_id;
};
/// Historical record of a platform account link or unlink event.
struct AccountcommonPlatformLinkingHistory {
    /// Human-readable name of the platform.
    std::string platform_display_name;
    /// Third-party platform identifier.
    std::string platform_id;
    /// User identifier on the third-party platform.
    std::string platform_user_id;
};
/// User information for a linked third-party platform account.
struct AccountcommonPlatformUserInformation {
    /// Display name on the linked platform.
    std::optional<std::string> display_name;
    /// Email address associated with the platform account.
    std::optional<std::string> email_address;
    /// Platform linking timestamp, in ISO 8601 (RFC 3339) format.
    std::string linked_at;
    /// Namespace the linked platform account belongs to.
    std::string namespace_;
    /// Third-party platform identifier.
    std::string platform_id;
    /// User identifier on the third-party platform.
    std::string platform_user_id;
    /// Xbox user identifier on the linked platform.
    std::optional<std::string> xbox_user_id;
};
/// Configuration controlling how often users can update their profile.
struct AccountcommonProfileUpdateConfig {
    /// Max value is 366*24=8784 hours
    std::optional<int64_t> minimum_allowed_interval;
};
/// Cursor used for keyset-based pagination.
struct AccountcommonQueryCursor {
    /// Format is RFC3339Nano, example: 2006-01-02T15:04:05.999999999Z07:00
    std::string cursor_time;
    /// AccelByte user ID of the last result in the previous page.
    std::string user_id;
};
/// User designated as a manager of a role.
struct AccountcommonRoleManager {
    /// Display name of the manager.
    std::string display_name;
    /// Namespace this manager belongs to.
    std::string namespace_;
    /// AccelByte user ID of the manager.
    std::string user_id;
};
/// User assigned to a role.
struct AccountcommonRoleMember {
    /// Display name of the member.
    std::string display_name;
    /// Namespace this member belongs to.
    std::string namespace_;
    /// AccelByte user ID of the member.
    std::string user_id;
};
/// Platform user details for a linked third-party account.
struct AccountcommonSimpleUserPlatformInfo {
    /// Display name on the linked platform.
    std::optional<std::string> display_name;
    /// Platform linking timestamp, in ISO 8601 (RFC 3339) format.
    std::string linked_at;
    /// Namespace the linked account belongs to.
    std::string namespace_;
    /// Original namespace of the account.
    std::string origin_namespace;
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
};
struct AccountcommonStudioDomainSSOResponse {
    /// Platform ID of the SSO setting.
    std::string platform_id;
    /// Default role ID given to a person who joins the studio through SSO. Empty means no role.
    std::string role_id;
    /// Namespaces the default role applies to.
    std::vector<std::string> role_namespaces;
};
struct AccountcommonStudioSSODomainResponse {
    /// Time the setting was created.
    std::string created_at;
    /// Verified domain of the studio.
    std::string domain;
    /// Platform ID of the SSO setting.
    std::string platform_id;
    /// Default role ID given to a person who joins the studio through SSO. Empty means no role.
    std::string role_id;
    /// Namespaces the default role applies to.
    std::vector<std::string> role_namespaces;
    /// Time the setting was last updated.
    std::string updated_at;
};
/// Tag associated with a namespace.
struct AccountcommonTagResponse {
    /// Tag creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// Unique identifier for the tag.
    std::string id;
    /// Namespace the tag belongs to.
    std::string namespace_;
    /// Display name of the tag.
    std::string tag_name;
    /// Timestamp when the tag was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Linked platform account details for a user.
struct AccountcommonUserLinkedPlatform {
    /// Account group the linked platform belongs to.
    std::string account_group;
    /// Display name on the linked platform.
    std::optional<std::string> display_name;
    /// Email address on the linked platform.
    std::optional<std::string> email_address;
    /// Platform linking timestamp, in ISO 8601 (RFC 3339) format.
    std::string linked_at;
    /// Namespace the linked account belongs to.
    std::string namespace_;
    /// Original namespace of the account.
    std::string origin_namespace;
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
    /// AccelByte user ID.
    std::string user_id;
    /// Xbox user identifier for the linked Xbox account.
    std::optional<std::string> xuid;
};
/// Platform and user identity information for a linked account.
struct AccountcommonUserPlatformInfo {
    /// Third-party platform identifier.
    std::string platform_id;
    /// User identifier on the third-party platform.
    std::string platform_user_id;
    /// AccelByte user ID.
    std::string user_id;
};
/// Bloom filter parameters for probabilistic set membership testing.
struct BloomFilterJSON {
    /// Bit array encoding the Bloom filter state.
    std::vector<nlohmann::json> bits;
    /// Number of hash functions used by the filter.
    int64_t k;
    /// Total number of bits in the filter.
    int64_t m;
};
using ClientmodelDefaultFieldValueValue = nlohmann::json;
struct ClientmodelModulePackage {
    std::string module_id;
    std::string package;
};
/// Request to delete a permission group from a module.
struct ClientmodelPermissionSetDeleteGroupRequest {
    /// Unique identifier for the permission group to delete.
    std::optional<std::string> group_id;
    /// Unique identifier for the module containing the group.
    std::string module_id;
};
/// Request to update an OAuth client secret.
struct ClientmodelV3ClientUpdateSecretRequest {
    /// New secret to replace the current client secret.
    std::string new_secret;
};
/// Policy acceptance entries for a user consent submission.
struct LegalAcceptedPoliciesRequest {
    /// Whether the user accepted the policy version.
    bool is_accepted;
    /// Unique identifier for the localized policy version.
    std::string localized_policy_version_id;
    /// Unique identifier for the policy.
    std::string policy_id;
    /// Unique identifier for the policy version.
    std::string policy_version_id;
};
/// Request to assign a role to a user.
struct ModelAddUserRoleV4Request {
    /// Namespaces in which the role assignment is active.
    std::vector<std::string> assigned_namespaces;
    /// IAM role ID to assign.
    std::string role_id;
};
/// Batch user lookup request for admin operations.
struct ModelAdminBulkUserRequest {
    /// Whether to search by publisher namespace instead of game namespace.
    std::optional<bool> find_by_publisher_namespace;
    /// List of user IDs to look up.
    std::vector<std::string> user_ids;
};
/// Age restriction configuration update request.
struct ModelAgeRestrictionRequest {
    /// Required registration age.
    int32_t age_restriction;
    /// Whether age restriction is active.
    bool enable;
};
/// Current age restriction configuration for the namespace.
struct ModelAgeRestrictionResponse {
    /// Required registration age.
    int32_t age_restriction;
    /// Whether age restriction is active.
    bool enable;
};
/// Request to assign a user to a role.
struct ModelAssignUserV4Request {
    /// Namespaces in which this role assignment is active.
    std::vector<std::string> assigned_namespaces;
    /// User's namespace
    std::string namespace_;
    /// AccelByte user ID.
    std::string user_id;
};
/// Role assignment details for an assigned user.
struct ModelAssignedUserV4Response {
    /// Namespaces in which the role assignment is active.
    std::vector<std::string> assigned_namespaces;
    /// Display name of the user.
    std::string display_name;
    /// Email address of the user.
    std::string email;
    /// IAM role ID.
    std::string role_id;
    /// AccelByte user ID.
    std::string user_id;
};
/// TOTP authenticator setup response with secret key and provisioning URI.
struct ModelAuthenticatorKeyResponse {
    /// Base32-encoded TOTP secret key.
    std::string secret_key;
    /// OTP provisioning URI for QR code generation.
    std::string uri;
};
/// Request to create a ban on a user.
struct ModelBanCreateRequest {
    /// Ban type code.
    std::string ban;
    /// Admin comment explaining the reason for the ban.
    std::string comment;
    /// Timestamp when the ban expires. Format: ISO 8601 (RFC 3339).
    std::string end_date;
    /// Ban reason code.
    std::string reason;
    /// Whether to suppress ban notification to the user.
    bool skip_notif;
};
/// Request to enable or disable an existing ban.
struct ModelBanUpdateRequest {
    /// Whether the ban is active.
    bool enabled;
    /// Whether to suppress the status change notification to the user.
    bool skip_notif;
};
/// Request to update the account type for the specified users.
struct ModelBulkAccountTypeUpdateRequest {
    /// Whether to mark the accounts as test accounts.
    bool test_account;
    /// Max userId is 100
    std::vector<std::string> user_ids;
};
/// Request to ban the specified users at once.
struct ModelBulkBanCreateRequest {
    /// Ban type code.
    std::string ban;
    /// Admin comment explaining the reason for the ban.
    std::string comment;
    /// Timestamp when the ban expires. Format: ISO 8601 (RFC 3339).
    std::string end_date;
    /// Ban reason code.
    std::string reason;
    /// Whether to suppress ban notification to the users.
    bool skip_notif;
    /// List of user IDs to ban.
    std::vector<std::string> user_ids;
};
/// Result of an availability check for a user attribute.
struct ModelCheckAvailabilityResponse {
    /// Whether the requested value is available for use.
    bool accessible;
    /// Error message from the platform if the check failed.
    std::map<std::string, std::string> platform_error_message;
};
/// Request to verify whether a list of user IDs exist and are active in the namespace.
struct ModelCheckValidUserIDRequest {
    /// List of user IDs to check.
    std::vector<std::string> user_ids;
};
/// Configuration value for a namespace setting.
struct ModelConfigValueResponse {
    /// Current value of the configuration setting.
    std::map<std::string, nlohmann::json> result;
};
/// Request to update the age restriction for a country.
struct ModelCountryAgeRestrictionV3Request {
    /// Required registration age.
    int32_t age_restriction;
};
/// Request to update the country blacklist.
struct ModelCountryBlacklistRequest {
    /// List of country codes to blacklist.
    std::vector<std::string> blacklist;
};
/// Current list of blocked countries for the namespace.
struct ModelCountryBlacklistResponse {
    /// List of blacklisted country codes.
    std::vector<std::string> blacklist;
};
/// Country entry with code and display name.
struct ModelCountryResponse {
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::string code;
    /// Full display name of the country.
    std::string name;
};
/// Country configuration with age restriction and registration status.
struct ModelCountryV3Response {
    /// Required registration age for this country.
    int32_t age_restriction;
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::string country_code;
    /// Full display name of the country.
    std::string country_name;
    /// Whether registration is active for this country.
    bool enable;
};
/// Response from creating a Justice user account.
struct ModelCreateJusticeUserResponse {
    /// Namespace of the newly created Justice user.
    std::string namespace_;
    /// AccelByte user ID of the created Justice user.
    std::string user_id;
};
using ModelCursorGetUserResponseData = nlohmann::json;
/// Request to apply a ban to a specific device.
struct ModelDeviceBanRequest {
    /// Admin comment explaining the reason for the device ban.
    std::string comment;
    /// Unique identifier for the device.
    std::string device_id;
    /// Device type category.
    std::string device_type;
    /// Whether the ban is active.
    bool enabled;
    /// Timestamp when the ban expires. Format: ISO 8601 (RFC 3339).
    std::string end_date;
    /// Supplemental metadata for the device ban.
    std::map<std::string, nlohmann::json> ext;
    /// Ban reason code.
    std::string reason;
};
/// Device ban record, including the ban type, device ID, and timestamps.
struct ModelDeviceBanResponse {
    /// Unix timestamp of when the ban started.
    int64_t banned_at;
    /// User ID of the administrator who created the ban.
    std::string banned_by;
    /// Admin comment explaining the reason for the device ban.
    std::string comment;
    /// Unique identifier for the device.
    std::string device_id;
    /// Device type category.
    std::string device_type;
    /// Unix timestamp of when the ban ended.
    int64_t disabled_at;
    /// Whether the ban is currently active.
    bool enabled;
    /// Unix timestamp when the ban expires.
    int64_t end_date;
    /// Unique identifier for the ban record.
    std::string id;
    /// Namespace the ban applies to.
    std::string namespace_;
    /// Ban reason code.
    std::string reason;
    /// Namespace targeted by the ban.
    std::string target_namespace;
};
/// Request to enable or disable a device ban.
struct ModelDeviceBanUpdateRequest {
    /// Whether the ban should be active.
    bool enabled;
};
/// Device type entry, including the type name and ban count.
struct ModelDeviceTypeResponse {
    /// Device type category.
    std::string device_type;
};
/// User session details for a device login.
struct ModelDeviceUserResponse {
    /// Supplemental session metadata.
    std::optional<std::map<std::string, nlohmann::json>> ext;
    /// IP address used during the login.
    std::string ip;
    /// Unix timestamp of the last login from this device.
    int64_t last_login_time;
    /// Namespace the login occurred in.
    std::string namespace_;
    /// AccelByte user ID.
    std::string user_id;
};
/// Request to disable a two-factor authentication factor.
struct ModelDisableMFARequest {
    /// MFA factor type to disable.
    std::optional<std::string> factor;
    /// Current MFA token to confirm the disable operation.
    std::optional<std::string> mfa_token;
};
/// Request to update the email address on a user account.
struct ModelEmailUpdateRequest {
    /// Email verification code sent to confirm the change.
    std::string code;
    /// New email address to set on the account.
    std::string email_address;
};
/// Two-factor authentication configuration for a user.
struct ModelEnabledFactorsResponse {
    /// Default MFA factor to use when the user has not selected a factor.
    std::string default_;
    /// List of MFA factors currently enabled for the user.
    std::vector<std::string> enabled;
    /// Number of unused backup codes remaining.
    std::optional<int32_t> remaining_backup_code_count;
};
/// Failed ban or unban operation entry.
struct ModelFailedBanUnbanUser {
    /// Reason the ban or unban operation failed.
    std::string reason;
    /// AccelByte user ID of the failed operation.
    std::string user_id;
};
/// Update allowance status for a user profile field.
struct ModelFieldUpdateAllowStatus {
    /// Allow value [dob, username, display_name, country]
    std::string field;
    /// Unix timestamp in milliseconds when editing next becomes available. Present only when the type is `limited`.
    std::optional<int64_t> next_available_edit_time;
    /// Seconds remaining until the user can edit this field. Present only when the type is `limited`. A value of 0 means editing is currently allowed.
    std::optional<int64_t> remaining_time_in_seconds;
    /// Allow value [initial_only, limited, unlimited]
    std::string type;
};
/// Request to send a password reset email.
struct ModelForgotPasswordRequest {
    /// Email address to send the password reset link to.
    std::string email_address;
    /// Language tag for the reset email content.
    std::optional<std::string> language_tag;
};
/// Response to a password reset request.
struct ModelForgotPasswordResponse {
    /// Namespace of the password reset request.
    std::string namespace_;
};
/// Request to send a password reset email without specifying a namespace.
struct ModelForgotPasswordWithoutNamespaceRequest {
    /// OAuth client ID identifying the application making the request.
    std::optional<std::string> client_id;
    /// Email address to send the password reset link to.
    std::string email_address;
    /// Language tag for the reset email content.
    std::optional<std::string> language_tag;
};
/// Request to retrieve ban records for the specified users.
struct ModelGetBulkUserBansRequest {
    /// List of user IDs to retrieve ban records for.
    std::vector<std::string> bulk_user_id;
};
/// Publisher namespace user mapping.
struct ModelGetPublisherUserResponse {
    /// Publisher namespace.
    std::string namespace_;
    /// AccelByte user ID in the publisher namespace.
    std::string user_id;
};
/// User ID mapping across namespaces.
struct ModelGetUserMapping {
    /// Target namespace for the user mapping.
    std::string namespace_;
    /// AccelByte user ID in the target namespace.
    std::string user_id;
};
/// User ID mapping across namespaces.
struct ModelGetUserMappingV1 {
    /// Target namespace for the user mapping.
    std::string namespace_;
    /// AccelByte user ID in the target namespace.
    std::string user_id;
};
/// Internal namespace configuration for user search settings.
struct ModelInternalConfigResponse {
    /// Upper limit on search query length. Queries longer than this return empty results.
    int32_t search_query_max_length;
    /// Upper limit on search query length for email queries. Email queries longer than this return empty results.
    int32_t search_query_max_length_for_email;
    /// Required search query length. Queries shorter than this return empty results.
    int32_t search_query_min_length;
};
/// Invitation history entry for a user.
struct ModelInvitationHistoryResponse {
    /// Whether the invitation has been accepted.
    bool accepted;
    /// Invitation creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// User ID of the person who sent the invitation.
    std::string inviter;
    /// Namespace of the invitation.
    std::string namespace_;
    /// Timestamp when the invitation was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Request to invite users with role assignment.
struct ModelInviteUserRequest {
    /// Namespaces in which the role assignment is active.
    std::vector<std::string> assigned_namespaces;
    /// List of email addresses to invite.
    std::vector<std::string> email_addresses;
    /// Whether the invited users receive admin access.
    bool is_admin;
    /// Whether this invitation creates a new studio namespace.
    std::optional<bool> is_new_studio;
    /// Language tag for the invitation email content.
    std::optional<std::string> language_tag;
    /// Multi tenant studio namespace
    std::optional<std::string> namespace_;
    /// IAM role ID to assign to the invited users.
    std::optional<std::string> role_id;
};
/// Request to invite users by email address.
struct ModelInviteUserRequestV3 {
    /// List of email addresses to invite.
    std::vector<std::string> email_addresses;
    /// Whether the invited users receive admin access.
    bool is_admin;
    /// Language tag for the invitation email content.
    std::optional<std::string> language_tag;
    /// DEPRECATED. multi tenant studio namespace
    std::optional<std::string> namespace_;
    /// Roles to assign to the invited users.
    std::vector<std::string> roles;
};
/// Request to link a headless account using a one-time link code.
struct ModelLinkHeadlessAccountRequest {
    /// Namespaces selected to merge from the headless account.
    std::vector<std::string> chosen_namespaces;
    /// One-time code to confirm the headless account link.
    std::string one_time_link_code;
};
/// Request to link a platform account to a user.
struct ModelLinkPlatformAccountRequest {
    /// Third-party platform identifier.
    std::string platform_id;
    /// User identifier on the third-party platform.
    std::string platform_user_id;
};
/// Request to link a platform account and merge game progression.
struct ModelLinkPlatformAccountWithProgressionRequest {
    /// Namespaces to merge game progression from.
    std::vector<std::string> chosen_namespaces;
    /// Unique identifier for the link progression request.
    std::string request_id;
};
/// Request containing a list of email addresses.
struct ModelListEmailAddressRequest {
    /// List of email addresses.
    std::vector<std::string> list_email_address_request;
};
/// Request to update the login allowlist configuration.
struct ModelLoginAllowlistRequest {
    /// Whether the login allowlist is active. When true, only users with the specified roles can log in.
    bool active;
    /// Role IDs permitted to log in when the allowlist is active.
    std::vector<std::string> role_ids;
};
/// Current login allowlist configuration for the namespace.
struct ModelLoginAllowlistResponse {
    /// Whether the login allowlist is currently enabled.
    bool active;
    /// Namespace the allowlist configuration belongs to.
    std::string namespace_;
    /// Role IDs permitted to log in when the allowlist is active.
    std::vector<std::string> role_ids;
};
/// Request to assign a role scoped to a specific namespace.
struct ModelNamespaceRoleRequest {
    /// Required
    std::string namespace_;
    /// IAM role ID.
    std::string role_id;
};
/// Redirect URI returned after consuming a one-time code link.
struct ModelOneTimeCodeLinkRedirectionResponse {
    /// Redirect URI to navigate to after the one-time code link completes.
    std::string redirect_uri;
};
/// Request to remove a specific permission from a role.
struct ModelPermissionDeleteRequest {
    /// Bitmask of actions to remove (1=Create, 2=Read, 4=Update, 8=Delete).
    int32_t action;
    /// Permission resource string identifying the protected resource.
    std::string resource;
};
struct ModelPlatformDefaultsResponse {
    /// default OAuth scopes when no custom scopes are configured for the platform. The scopes is used for server-side token exchange or authorization url construction
    std::vector<std::string> default_scopes;
    /// platform identifier
    std::string platform_id;
};
/// Request to remove a domain from a platform SSO configuration.
struct ModelPlatformDomainDeleteRequest {
    /// Domain name to remove.
    std::string domain;
    /// SSO groups associated with the domain to remove.
    std::vector<std::string> sso_groups;
};
struct ModelPlatformInviteAcceptResponse {
    /// Redirect URI of the client that carries the authorization code and state.
    std::string redirect_uri;
};
struct ModelPlatformInviteCheckRequest {
    /// Linking token returned when the platform account is not linked to any account.
    std::string linking_token;
};
struct ModelPlatformInviteCheckResponse {
    /// Email address of the platform account. Not returned when the status is taken.
    std::optional<std::string> email_address;
    /// Display name of the platform account. Not returned when the status is taken or the platform has no display name.
    std::optional<std::string> platform_display_name;
    /// Result of the account check. Possible values: new (no account uses this email), link (an admin account uses this email and can be linked), taken (a non-admin account uses this email).
    std::string status;
};
struct ModelPlatformInviteUserRequest {
    /// Optional extra data attached to the invitation, as a JSON object string.
    std::optional<std::string> additional_data;
    /// Display name of the user. When empty, the name of the platform account is used.
    std::optional<std::string> display_name;
    /// Linking token returned when the platform account is not linked to any account.
    std::string linking_token;
    /// Namespace to invite the user into.
    std::string namespace_;
    /// Human-readable name of the namespace.
    std::string namespace_display_name;
};
struct ModelPlatformInviteUserResponse {
    /// Email address of the invited user, taken from the platform account.
    std::string email_address;
    /// ID of the created invitation.
    std::string invitation_id;
};
/// Request containing platform user IDs to look up, with optional ID type qualifier.
struct ModelPlatformUserIDRequest {
    /// Type qualifier for the platform user IDs. Valid values: OCULUS_APP_USER_ID.
    std::optional<std::string> pid_type;
    /// Max length is 100, min length is 1
    std::vector<std::string> platform_user_ids;
};
/// Request containing platform user IDs to look up.
struct ModelPlatformUserIDRequestV1 {
    /// Platform user IDs to resolve.
    std::vector<std::string> platform_user_ids;
};
/// Request to invite a user to a namespace by email.
struct ModelPublicInviteUserRequest {
    /// Optional extra data attached to the invitation.
    std::optional<std::string> additional_data;
    /// Email address of the user to invite.
    std::string email_address;
    /// BCP 47 language tag for the invitation email locale.
    std::optional<std::string> language_tag;
    /// Namespace to invite the user into.
    std::string namespace_;
    /// Human-readable namespace name shown in the invitation email.
    std::string namespace_display_name;
    /// How the invitee proves the email address. link (default): the invitation email carries an acceptance link. code: a registration verification code is emailed instead, to be verified with PublicVerifyRegistrationCode.
    std::optional<std::string> verification_method;
};
/// OpenID Connect UserInfo claims for the authenticated user.
struct ModelPublicOpenIDUserInfoResponse {
    /// Email address of the user.
    std::string email;
    /// Whether the user has verified their email address.
    bool email_verified;
    /// Full name of the user.
    std::string name;
    /// URL of the user profile picture.
    std::string picture;
    /// Subject identifier uniquely identifying the user.
    std::string sub;
};
/// Public configuration details for a third-party platform integration.
struct ModelPublicThirdPartyPlatformInfo {
    /// Unique identifier for the platform application.
    std::string app_id;
    /// OAuth client ID for the platform integration.
    std::string client_id;
    /// Deployment environment for the platform integration.
    std::string environment;
    /// Whether this platform integration is currently active.
    bool is_active;
    /// URL of the platform logo image.
    std::optional<std::string> logo_url;
    /// Third-party platform identifier.
    std::string platform_id;
    /// Display name of the third-party platform.
    std::string platform_name;
    /// Token authentication method used by the platform.
    std::string token_authentication_type;
};
/// Request to update public profile fields for the authenticated user.
struct ModelPublicUserUpdateRequest {
    /// URL of the user profile avatar image.
    std::optional<std::string> avatar_url;
    /// ISO 3166-1 alpha-2 country code.
    std::optional<std::string> country;
    /// User date of birth. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> date_of_birth;
    /// Display name shown in the UI and friend lists.
    std::optional<std::string> display_name;
    /// BCP 47 language tag for the user preferred locale.
    std::optional<std::string> language_tag;
    /// Unique display name that distinguishes the user from others with the same display name.
    std::optional<std::string> unique_display_name;
    /// Login username for the user.
    std::optional<std::string> user_name;
};
/// Request to remove a role from a user in specified namespaces.
struct ModelRemoveUserRoleV4Request {
    /// Namespaces to remove the role from.
    std::vector<std::string> assigned_namespaces;
    /// IAM role ID.
    std::string role_id;
};
/// Request to set a new password using a verification code.
struct ModelResetPasswordRequest {
    /// For tracking which client this request comes from
    std::optional<std::string> client_id;
    /// Verification code sent to the user for password reset.
    std::string code;
    /// Email address of the account to reset.
    std::string email_address;
    /// BCP 47 language tag for the response locale.
    std::optional<std::string> language_tag;
    /// New password to set for the account.
    std::string new_password;
};
/// Request to revoke all active sessions for a user.
struct ModelRevokeUserV4Request {
    /// Namespace the user belongs to.
    std::string namespace_;
    /// AccelByte user ID.
    std::string user_id;
};
/// Indicates whether a role has admin privileges.
struct ModelRoleAdminStatusResponse {
    /// Whether the role grants admin privileges.
    bool admin_role;
};
/// Request to toggle a role override on or off.
struct ModelRoleOverrideStatsUpdateRequest {
    /// Whether the override should be active.
    bool active;
};
/// Request to update a role name and configuration flags.
struct ModelRoleUpdateRequest {
    /// Whether the role is deletable.
    std::optional<bool> deletable;
    /// Whether this is a wildcard role that grants access to all resources.
    bool is_wildcard;
    /// Display name for the role.
    std::string role_name;
};
/// Request to create or update a role.
struct ModelRoleV4Request {
    /// Whether this role grants admin privileges. Defaults to false when not specified.
    bool admin_role;
    /// Whether the role is deletable.
    std::optional<bool> deletable;
    /// Whether this is a wildcard role that grants access to all resources. Defaults to false when not specified.
    bool is_wildcard;
    /// Display name for the role.
    std::string role_name;
};
/// Credentials and connection configuration for an SSO platform integration.
struct ModelSSOPlatformCredentialRequest {
    /// Assertion Consumer Service URL that receives SAML responses.
    std::string acs_url;
    /// API key for authenticating with the SSO provider.
    std::string api_key;
    /// Application ID registered with the SSO provider.
    std::string app_id;
    /// URL of the identity provider federation metadata document.
    std::string federation_metadata_url;
    /// Whether this SSO integration is currently active.
    std::optional<bool> is_active;
    /// URI to redirect the user to after SSO authentication.
    std::string redirect_uri;
    /// Client secret for authenticating with the SSO provider.
    std::string secret;
    /// SSO sign-on URL for initiating authentication.
    std::string sso_url;
};
/// SSO platform integration credentials and configuration.
struct ModelSSOPlatformCredentialResponse {
    /// Assertion Consumer Service URL that receives SAML responses.
    std::string acs_url;
    /// Application ID registered with the SSO provider.
    std::string app_id;
    /// URL of the identity provider federation metadata document.
    std::string federation_metadata_url;
    /// Whether this SSO integration is currently active.
    bool is_active;
    /// Namespace the integration belongs to.
    std::string namespace_;
    /// Third-party platform identifier.
    std::string platform_id;
    /// URI to redirect the user to after SSO authentication.
    std::string redirect_uri;
    /// Client secret for authenticating with the SSO provider.
    std::string secret;
    /// SSO sign-on URL for initiating authentication.
    std::string sso_url;
    /// First few characters of key
    std::string truncated_api_key;
};
/// Request to send a verification code to confirm a new user registration.
struct ModelSendRegisterVerificationCodeRequest {
    /// Email address to send the verification code to.
    std::string email_address;
    /// BCP 47 language tag for the verification email locale.
    std::optional<std::string> language_tag;
};
/// Request to send a verification code to the user email address.
struct ModelSendVerificationCodeRequest {
    /// OAuth client ID of the login website. Optional. When forwarding the code request: the login website of the client's studio is used when the upgrade token is not found or expired. For a forgot password code: the client tells the login website of the link only when it is of the publisher or of the user's own studio, otherwise the website of the user's namespace is used.
    std::optional<std::string> client_id;
    /// Purpose of the verification code, used to select the email template.
    std::optional<std::string> context;
    /// Email address to send the verification code to.
    std::string email_address;
    /// BCP 47 language tag for the verification email locale.
    std::optional<std::string> language_tag;
    /// Required when forwarding the code request.
    std::optional<std::string> upgrade_token;
};
/// Request to send a verification link to the user email address.
struct ModelSendVerificationLinkRequest {
    /// BCP 47 language tag for the verification email locale.
    std::optional<std::string> language_tag;
};
/// Summary of a ban applied to a user.
struct ModelSimpleUserBan {
    /// Ban type identifier.
    std::string ban;
    /// Unix timestamp when the ban expires.
    int64_t end_date;
};
struct ModelStudioDomainCreateRequest {
    /// Domain to claim, e.g. example.com. An internationalized domain is accepted in Unicode or punycode form.
    std::string domain;
};
struct ModelStudioSSODomainCreateRequest {
    /// Verified domain of the studio, e.g. example.com.
    std::string domain;
    /// Platform ID to set up SSO for.
    std::string platform_id;
    /// Default role ID given to a person who joins the studio through SSO: Studio Admin, Game Admin or View Only. Empty means no role.
    std::string role_id;
    /// Game namespaces of the studio the default role applies to, required for Game Admin and View Only. Studio Admin always applies to the studio namespace and {studio}-, so the field can be empty or hold only those. Must be empty when roleId is empty.
    std::vector<std::string> role_namespaces;
};
struct ModelStudioSSODomainUpdateRequest {
    /// Default role ID given to a person who joins the studio through SSO: Studio Admin, Game Admin or View Only. Empty means no role.
    std::string role_id;
    /// Game namespaces of the studio the default role applies to, required for Game Admin and View Only. Studio Admin always applies to the studio namespace and {studio}-, so the field can be empty or hold only those. Must be empty when roleId is empty.
    std::vector<std::string> role_namespaces;
};
/// Request to create a new user tag.
struct ModelTagCreateRequest {
    /// Name of the tag to create.
    std::string tag_name;
};
/// Details of a user tag.
struct ModelTagDetail {
    /// Unique identifier for the tag.
    std::string id;
    /// Name of the tag.
    std::optional<std::string> tag_name;
};
/// Request to rename a user tag.
struct ModelTagUpdateRequest {
    /// New name for the tag.
    std::string tag_name;
};
/// Status of a third-party platform account link for a token.
struct ModelTokenThirdPartyLinkStatusResponse {
    /// Whether the third-party account is currently linked.
    bool linked;
    /// Access token from the third-party platform.
    std::optional<std::string> platform_token;
    /// Sandbox environment identifier for the platform integration.
    std::optional<std::string> sandbox_id;
};
/// Request to update the deletion status of a user account.
struct ModelUpdateUserDeletionStatusRequest {
    /// Unix timestamp for the scheduled account deletion.
    std::optional<int64_t> deletion_date;
    /// Whether account deletion has been scheduled.
    bool enabled;
};
/// Request to enable or disable a user account.
struct ModelUpdateUserStatusRequest {
    /// Whether the account should be active and able to log in.
    bool enabled;
    /// Reason for changing the account status.
    std::optional<std::string> reason;
};
/// Request to upgrade a headless account by adding an email and password.
struct ModelUpgradeHeadlessAccountV3Request {
    /// New email address
    std::string email_address;
    /// New password
    std::string password;
};
/// Request to upgrade a headless account with full profile information and a verification code.
struct ModelUpgradeHeadlessAccountWithVerificationCodeRequest {
    /// Verification code sent to the email address.
    std::string code;
    /// ISO 3166-1 alpha-2 country code.
    std::optional<std::string> country;
    /// User date of birth. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> date_of_birth;
    /// Display name shown in the UI and friend lists.
    std::optional<std::string> display_name;
    /// Email address to associate with the upgraded account.
    std::string email_address;
    /// Password to set for the upgraded account.
    std::string password;
    /// Unique display name that distinguishes the user from others with the same display name.
    std::optional<std::string> unique_display_name;
    /// When true, validates the request without making changes.
    std::optional<bool> validate_only;
};
/// Active ban record for a user account, including the ban type and duration.
struct ModelUserActiveBanResponse {
    /// Ban type identifier.
    std::string ban;
    /// Ban record ID.
    std::string ban_id;
    /// Timestamp when the ban expires. Format: ISO 8601 (RFC 3339).
    std::string end_date;
    /// Namespace the ban applies to.
    std::string targeted_namespace;
};
/// Request to bulk-update a setting for the specified users.
struct ModelUserBulkUpdateRequest {
    /// Whether to bypass the login queue for these users.
    bool skip_login_queue;
};
/// Newly created user account details.
struct ModelUserCreateResponse {
    /// Authentication method for the account.
    std::string auth_type;
    /// ISO 3166-1 alpha-2 country code.
    std::string country;
    /// User date of birth. Format: ISO 8601 (RFC 3339).
    std::string date_of_birth;
    /// Display name shown in the UI and friend lists.
    std::string display_name;
    /// Email address of the new account.
    std::string email_address;
    /// Namespace of the newly created user.
    std::string namespace_;
    /// Unique display name that distinguishes the user from others with the same display name.
    std::optional<std::string> unique_display_name;
    /// AccelByte user ID.
    std::string user_id;
};
/// Deletion scheduling status for a user account.
struct ModelUserDeletionStatusResponse {
    /// Whether the account is pending deletion.
    bool deletion_status;
};
/// Request containing a list of user IDs.
struct ModelUserIDsRequest {
    /// User IDs to process.
    std::vector<std::string> user_ids;
};
/// Request to update user login credentials.
struct ModelUserIdentityUpdateRequest {
    /// New email address for the account.
    std::optional<std::string> email_address;
    /// Current password to confirm the identity change.
    std::optional<std::string> password;
};
/// Basic user profile information.
struct ModelUserInfoResponse {
    /// Display name shown in the UI and friend lists.
    std::string display_name;
    /// Email address of the user.
    std::string email_address;
    /// Namespace the user belongs to.
    std::string namespace_;
    /// Unique display name that distinguishes the user from others with the same display name.
    std::optional<std::string> unique_display_name;
    /// AccelByte user ID.
    std::string user_id;
};
/// Request to check user input fields before submission.
struct ModelUserInputValidationRequest {
    /// Display name value to check.
    std::optional<std::string> display_name;
    /// Password value to check.
    std::optional<std::string> password;
    /// Unique display name value to check.
    std::optional<std::string> unique_display_name;
    /// Username value to check.
    std::optional<std::string> username;
};
/// Result of a user input field validation check.
struct ModelUserInputValidationResponse {
    /// Validation error message, if the input is invalid.
    std::optional<std::string> message;
    /// Whether the input passes all validation rules.
    bool valid;
};
/// Record of a namespace invitation sent to a user.
struct ModelUserInvitationHistory {
    /// Whether the invitation has been accepted.
    bool accepted;
    /// Email address or identifier of the invited user.
    std::string invitee;
    /// Timestamp when the invitation status was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Single login event record for a user.
struct ModelUserLoginHistoryResponse {
    /// Name of the application used to log in.
    std::string application_name;
    /// City derived from the login IP address.
    std::string city;
    /// Country derived from the login IP address.
    std::string country;
    /// Unique identifier for the device used to log in.
    std::string device_id;
    /// State or region derived from the login IP address.
    std::string state;
    /// Unix timestamp of the login event.
    int64_t timestamp;
    /// Name of the device used to log in.
    std::string device_name;
};
/// Multi-factor authentication status for a user.
struct ModelUserMFAStatusResponse {
    /// The default MFA method the user authenticates with.
    std::optional<std::string> default_factor;
    /// Whether MFA is active for the user.
    bool enabled;
    /// MFA methods the user has enabled.
    std::optional<std::vector<std::string>> enabled_factors;
};
/// MFA challenge token issued during a login requiring multi-factor verification.
struct ModelUserMFATokenResponse {
    /// Token used to complete the MFA challenge step.
    std::string mfa_token;
};
/// Request to change the user account password, with optional MFA verification.
struct ModelUserPasswordUpdateV3Request {
    /// BCP 47 language tag for the notification email locale.
    std::string language_tag;
    /// MFA token to verify the identity change. Required when MFA is active.
    std::optional<std::string> mfa_token;
    /// New password to set.
    std::string new_password;
    /// Current password to confirm the identity.
    std::string old_password;
};
/// Permission entry assigned to a user, with optional schedule.
struct ModelUserPermissionsResponse {
    /// Bitmask of permitted actions (1=Create, 2=Read, 4=Update, 8=Delete).
    int32_t action;
    /// Permission resource string identifying the protected resource.
    std::string resource;
    /// Bitmask of actions granted during the scheduled window.
    std::optional<int32_t> sched_action;
    /// Cron expression defining when the scheduled action applies.
    std::optional<std::string> sched_cron;
    /// Date range during which the schedule is valid.
    std::optional<std::vector<std::string>> sched_range;
};
/// Platform account information linked to an AccelByte user, including display name and avatar from the third-party platform.
struct ModelUserPlatformInfo {
    /// Avatar URL from the linked platform account.
    std::optional<std::string> platform_avatar_url;
    /// Display name from the linked platform account.
    std::optional<std::string> platform_display_name;
    /// Platform group the linked account belongs to.
    std::optional<std::string> platform_group;
    /// Third-party platform identifier.
    std::string platform_id;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
};
/// Record of a platform account link or unlink action performed on a user account.
struct ModelUserPlatformLinkHistory {
    /// Action performed on the platform link. Valid values: LINK, UNLINK.
    std::string action;
    /// Identifier of the actor who performed the action.
    std::string actor;
    /// Actor who performed the action.
    std::string actor_type;
    /// Unix timestamp of the link action.
    int64_t created_at;
    /// Namespace the link history record belongs to.
    std::string namespace_;
    /// Name of the third-party platform.
    std::string platform;
    /// Display name of the platform account at the time of the action.
    std::string platform_display_name;
    /// Third-party platform identifier.
    std::string platform_id;
    /// User identifier on the third-party platform.
    std::string platform_user_id;
    /// Unique identifier for the publisher-namespace user account.
    std::string publisher_user_id;
};
/// Platform-specific metadata associated with a user account.
struct ModelUserPlatformMetadata {
    /// Key-value metadata for the platform account.
    std::map<std::string, nlohmann::json> metadata;
    /// The namespace of this metadata query from
    std::string namespace_;
    /// User identifier on the third-party platform.
    std::string platform_user_id;
    /// Publisher user ID for the account. Deprecated; will be retired in a future release.
    std::string user_id;
};
/// Public profile information for a user, including display name, avatar, and creation timestamp.
struct ModelUserPublicInfoResponse {
    /// URL of the user's avatar image.
    std::optional<std::string> avatar_url;
    /// User account creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// User's display name.
    std::string display_name;
    /// User's unique display name.
    std::optional<std::string> unique_display_name;
    /// Unique identifier for the user.
    std::string user_id;
};
/// IAM role assignment for a user, including the role name and the namespaces it applies to.
struct ModelUserRolesV4Response {
    /// Namespaces where the role applies.
    std::vector<std::string> assigned_namespaces;
    /// IAM role ID.
    std::string role_id;
    /// Human-readable name of the role.
    std::string role_name;
};
/// Account state flags for a user, including verification and deletion status.
struct ModelUserStateResponse {
    /// Whether the user has verified their email address.
    bool email_verified;
    /// Whether the account is active and able to log in.
    bool enabled;
    /// Whether the account has a verified email address, making it a full account.
    bool full_account;
    /// Whether the account is marked as a test account.
    bool test_account;
};
/// Fields available for updating a user profile (v3).
struct ModelUserUpdateRequest {
    /// URL of the user's avatar image.
    std::optional<std::string> avatar_url;
    /// ISO 3166-1 alpha-2 country code for the user's account.
    std::optional<std::string> country;
    /// User's date of birth. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> date_of_birth;
    /// User's display name.
    std::optional<std::string> display_name;
    /// BCP 47 language tag representing the preferred language.
    std::optional<std::string> language_tag;
    /// Whether the user bypasses the login queue.
    std::optional<bool> skip_login_queue;
    /// List of tags for the account. Between 0 and 5 tags.
    std::optional<std::vector<std::string>> tags;
    /// User's unique display name.
    std::optional<std::string> unique_display_name;
    /// User's login username.
    std::optional<std::string> user_name;
};
/// Verification code submission for confirming a user contact method (v3).
struct ModelUserVerificationRequest {
    /// Verification code sent to the contact method.
    std::string code;
    /// Contact method to verify. Valid values: email, phone.
    std::string contact_type;
    /// BCP 47 language tag for localizing the verification message.
    std::optional<std::string> language_tag;
    /// Whether to check the code without applying the verification.
    std::optional<bool> validate_only;
};
/// Verification code submission for confirming a user contact method.
struct ModelUserVerificationRequestV1 {
    /// Verification code sent to the contact method.
    std::string code;
    /// Contact method to verify. Valid values: email, phone.
    std::string contact_type;
    /// BCP 47 language tag for localizing the verification message.
    std::string language_tag;
    /// Whether to check the code without applying the verification.
    bool validate_only;
};
/// Request to retrieve platform account information for the specified users.
struct ModelUsersPlatformInfosRequest {
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
    /// Max count 100
    std::vector<std::string> user_ids;
};
/// Result of a user ID validation check.
struct ModelValidUserIDResponse {
    /// Whether the user exists.
    bool exists;
    /// Unique identifier for the user.
    std::string user_id;
};
/// Verification codes for specific account actions, such as registration, upgrade, password reset, and email change.
struct ModelVerificationCodeResponse {
    /// Verification code for account registration.
    std::string account_registration;
    /// Verification code for account upgrade.
    std::string account_upgrade;
    /// Verification code for password reset.
    std::string password_reset;
    /// Timestamp of the last email update verification. Format: ISO 8601 (RFC 3339).
    std::string update_email;
};
/// Registration verification code and the associated email address.
struct ModelVerifyRegistrationCode {
    /// Verification code to confirm registration.
    std::string code;
    /// Email address associated with the registration request.
    std::string email_address;
    /// Studio namespace of a pending invitation created with verificationMethod code. When set, a valid code returns that invitation's ID.
    std::optional<std::string> namespace_;
};
struct ModelVerifyRegistrationCodeResponse {
    /// ID of the pending invitation for the studio namespace in the request.
    std::string invitation_id;
};
/// Response containing a web linking URL and state token for third-party platform linking.
struct ModelWebLinkingResponse {
    /// State token for verifying the linking callback.
    std::string state;
    /// URL to redirect the user to for linking the third-party platform account.
    std::string third_party_url;
};
/// Request to remove an active ban from a user account.
struct ModelUserUnbanCreateRequest {
    /// Ban record ID.
    std::string ban_id;
    /// AccelByte user ID.
    std::string user_id;
};
struct OauthcommonASMetadataResponse {
    std::string authorization_endpoint;
    std::optional<bool> authorization_response_iss_parameter_supported;
    std::optional<bool> client_id_metadata_document_supported;
    std::vector<std::string> code_challenge_methods_supported;
    std::vector<std::string> grant_types_supported;
    std::string issuer;
    std::string jwks_uri;
    std::optional<std::string> registration_endpoint;
    std::vector<std::string> response_types_supported;
    std::vector<std::string> scopes_supported;
    std::string token_endpoint;
    std::vector<std::string> token_endpoint_auth_methods_supported;
};
/// JSON Web Key (JWK) containing the public key parameters for token verification.
struct OauthcommonJWKKey {
    /// Algorithm intended for use with the key (e.g., RS256).
    std::optional<std::string> alg;
    /// RSA public key exponent, base64url-encoded.
    std::optional<std::string> e;
    /// Key ID used to identify this key.
    std::optional<std::string> kid;
    /// Key type (e.g., RSA).
    std::string kty;
    /// RSA public key modulus, base64url-encoded.
    std::optional<std::string> n;
    /// Intended use of the key. Valid values: sig (signature verification), enc (encryption).
    std::optional<std::string> use;
};
/// Record of a revoked user, including the revocation timestamp.
struct OauthcommonUserRevocationListRecord {
    /// Unique identifier for the revoked user.
    std::string id;
    /// User revocation timestamp, in ISO 8601 (RFC 3339) format.
    std::string revoked_at;
};
struct OauthmodelClientRegisterResponse {
    std::optional<std::string> application_type;
    std::string client_id;
    int64_t client_id_issued_at;
    std::string client_name;
    std::optional<std::string> client_uri;
    std::optional<std::vector<std::string>> grant_types;
    std::string namespace_;
    std::vector<std::string> redirect_uris;
    std::optional<std::vector<std::string>> response_types;
    std::optional<std::vector<std::string>> scopes;
    std::optional<std::string> token_endpoint_auth_method;
};
struct OauthmodelClientRegistrationRequest {
    /// OIDC application type: 'web' or 'native'. When omitted, redirect URIs are validated against the configured allowlist (legacy behavior; note this differs from OIDC's 'web' default). 'native' accepts loopback redirect URIs (e.g. http://127.0.0.1:{port}, http://localhost:{port}) without allowlisting per RFC 8252; 'web' rejects loopback redirect URIs.
    std::optional<std::string> application_type;
    std::string client_name;
    std::optional<std::string> client_uri;
    /// valid: authorization_code, refresh_token, default is:['authorization_code', 'refresh_token']
    std::optional<std::vector<std::string>> grant_types;
    std::vector<std::string> redirect_uris;
    /// valid: code, default is 'code'
    std::optional<std::vector<std::string>> response_types;
    /// valid value: [openid|email|offline_access|account|commerce|social|publishing|analytics]. offline_access is accepted for OIDC-style refresh token requests and requires no additional grant: refresh tokens are issued for authorization code grants regardless.
    std::optional<std::vector<std::string>> scopes;
    /// Currently, it only supports 'none', which is the default value. Any other valid values will always be substituted with 'none'.
    std::optional<std::string> token_endpoint_auth_method;
};
struct OauthmodelConsentDetailsResponse {
    std::string client_host;
    std::string client_id;
    std::string client_name;
    std::string redirect_uri;
    std::string redirect_uri_host;
    bool redirect_uri_is_loopback;
    std::string registration_type;
    std::string request_id;
    std::vector<std::string> requested_scopes;
};
/// Country and region location detected from the request.
struct OauthmodelCountryLocationResponse {
    /// City name detected from the request origin.
    std::string city;
    /// ISO 3166-1 alpha-2 country code detected from the request origin.
    std::string country_code;
    /// Full country name detected from the request origin.
    std::string country_name;
    /// State or province detected from the request origin.
    std::string state;
};
/// One-time linking code and URL for initiating a third-party platform account link.
struct OauthmodelOneTimeLinkingCodeResponse {
    /// Number of seconds until the code expires.
    int64_t exp;
    /// One-time code used to complete the platform account linking.
    std::string one_time_link_code;
    /// URL to redirect the user to for completing the platform account linking.
    std::string one_time_link_url;
};
/// Validation result for a one-time platform linking code.
struct OauthmodelOneTimeLinkingCodeValidationResponse {
    /// Whether the one-time linking code has expired.
    bool expired;
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
    /// Whether the one-time linking code is valid.
    bool valid;
};
/// Refreshed platform token data including user profile details from the third-party platform.
struct OauthmodelPlatformTokenRefreshResponse {
    /// Avatar URL from the linked platform account.
    std::optional<std::string> avatar_url;
    /// ISO 3166-1 alpha-2 country code from the platform account.
    std::optional<std::string> country;
    /// Display name from the linked platform account.
    std::optional<std::string> display_name;
    /// Unix timestamp when the platform token expires.
    std::optional<int64_t> platform_token_expires_at;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
};
/// Short-lived authorization code for obtaining a target namespace token.
struct OauthmodelTargetTokenCodeResponse {
    /// Authorization code for exchanging a target namespace token.
    std::string code;
};
/// HATEOAS link describing an action available on a login queue ticket.
struct OauthmodelTicketEndpointAction {
    /// Name of the action (e.g., cancel, refresh).
    std::string action;
    /// URL for invoking the action.
    std::string href;
};
/// Token introspection result containing claims about the token subject and validity.
struct OauthmodelTokenIntrospectResponse {
    /// Whether the token is currently active and valid.
    bool active;
    /// Intended audience of the token.
    std::optional<std::string> aud;
    /// OAuth client ID that issued the token.
    std::optional<std::string> client_id;
    /// Unix timestamp when the token expires.
    std::optional<int64_t> exp;
    /// Unix timestamp of token issuance.
    std::optional<int64_t> iat;
    /// Space-separated list of OAuth scopes granted to the token.
    std::optional<std::string> scope;
    /// Subject identifier (user ID) for the token.
    std::optional<std::string> sub;
};
/// Third-party platform token information associated with the authenticated user.
struct OauthmodelTokenThirdPartyResponse {
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
    /// Access token issued by the third-party platform.
    std::string platform_token;
    /// Unix timestamp when the platform token expires.
    std::optional<int64_t> platform_token_expires_at;
    /// Sandbox identifier for the platform account, if applicable.
    std::optional<std::string> sand_box_id;
};
/// Active ban record embedded in a token response.
struct OauthmodelUserBan {
    /// Administrative comment explaining the reason for the ban.
    std::string comment;
    /// Unix timestamp when the ban expires.
    int64_t end_date;
    /// Reason code for the ban.
    std::string reason;
};
/// Total DLC entitlement count for a user.
struct PlatformDLCAggResponse {
    /// Total number of DLC entitlements owned by the user.
    int32_t total_count;
};
/// Wallet balance summary for a user in a specific currency.
struct PlatformWalletAggResponse {
    /// User's wallet balance in the smallest currency unit.
    int64_t balance;
    /// ISO 4217 currency code for the wallet.
    std::string currency_code;
    /// Currency symbol for the wallet currency.
    std::string currency_symbol;
};
/// Permission entry defining a resource and the allowed actions.
struct RestPermission {
    /// Bitmask of permitted actions (1=Create, 2=Read, 4=Update, 8=Delete).
    int32_t action;
    /// Permission resource string identifying the protected resource.
    std::string resource;
};
/// User account details.
struct AccountUserResponse {
    /// Authentication method used for this account.
    std::string auth_type;
    /// List of active bans on this account.
    std::vector<models::AccountUserActiveBanResponse> bans;
    /// Country code for the user. Format: ISO 3166-1 alpha-2.
    std::string country;
    /// Account creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// Date of birth. Format: YYYY-MM-DD.
    std::string date_of_birth;
    /// Whether the account is pending deletion.
    bool deletion_status;
    /// Display name shown to other users.
    std::string display_name;
    /// Email address associated with the account.
    std::string email_address;
    /// Whether the user has verified their email address.
    bool email_verified;
    /// Whether the account is active.
    bool enabled;
    /// Timestamp when the date of birth was last updated. Format: ISO 8601 (RFC 3339).
    std::string last_date_of_birth_changed_time;
    /// Timestamp when the account enabled status was last changed. Format: ISO 8601 (RFC 3339).
    std::string last_enabled_changed_time;
    /// Namespace the account belongs to.
    std::string namespace_;
    /// New email address pending verification.
    std::optional<std::string> new_email_address;
    /// Previous email address before the update.
    std::string old_email_address;
    /// List of permissions assigned to the user.
    std::vector<models::AccountUserPermissionsResponse> permissions;
    /// Phone number associated with the account.
    std::optional<std::string> phone_number;
    /// Whether the user has verified their phone number.
    bool phone_verified;
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
    /// List of roles assigned to the user.
    std::vector<std::string> roles;
    /// Unique display name that is distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Unique identifier for the user.
    std::string user_id;
    /// Login username for the account.
    std::optional<std::string> username;
};
/// Response body for a bulk test user creation request.
struct AccountCreateTestUsersResponse {
    /// List of newly created test user accounts.
    std::vector<models::AccountCreateTestUserResponse> data;
};
/// Permission group with selectable actions.
struct AccountcommonPermissionGroup {
    /// Group display name.
    std::string group;
    /// Unique identifier for the permission group.
    std::string group_id;
    /// List of permissions in this group.
    std::vector<models::AccountcommonAllowedPermission> permissions;
};
/// Input validation rules for a user field, including character restrictions and length limits.
struct Validation {
    /// Allow all special Characters non words.
    bool allow_all_special_characters;
    /// Permits digit characters (0-9).
    bool allow_digit;
    /// Permits letter characters.
    bool allow_letter;
    /// Permits space characters.
    bool allow_space;
    /// Permits Unicode characters.
    bool allow_unicode;
    /// Avatar URL validation configuration. When provided, overrides all other validation rules.
    std::optional<models::AccountcommonAvatarConfig> avatar_config;
    /// List of blocked words not allowed in the field value.
    std::vector<std::string> blocked_word;
    /// Localized validation error messages.
    std::vector<models::ValidationDescription> description;
    /// Uses a custom regular expression for validation.
    bool is_custom_regex;
    /// Required letter case for the field value.
    std::string letter_case;
    /// Upper limit on character count.
    int32_t max_length;
    /// Upper limit on consecutive alphanumeric characters.
    int32_t max_repeating_alpha_num;
    /// Upper limit on consecutive special characters.
    int32_t max_repeating_special_character;
    /// Required count of distinct character types.
    int32_t min_char_type;
    /// Required character count.
    int32_t min_length;
    /// Profanity filter level applied to the field value.
    std::string profanity_filter;
    /// Custom regular expression pattern for validation.
    std::string regex;
    /// Allowed positions for special characters in the field value.
    std::string special_character_location;
    /// List of allowed special characters.
    std::vector<std::string> special_characters;
};
/// Validation rules for an input field, including character restrictions and length limits.
struct ModelInputValidationConfigVersion {
    /// Permits all special characters.
    bool allow_all_special_characters;
    /// Permits digits.
    bool allow_digit;
    /// Permits letters.
    bool allow_letter;
    /// Permits spaces.
    bool allow_space;
    /// Permits Unicode characters.
    bool allow_unicode;
    /// Avatar URL validation configuration. When present, overrides all other validation settings.
    std::optional<models::AccountcommonAvatarConfig> avatar_config;
    /// List of disallowed words.
    std::vector<std::string> blocked_word;
    /// Uses a custom regex pattern instead of the standard rules.
    bool is_custom_regex;
    /// Letter case rule for input.
    std::string letter_case;
    /// Upper limit on character length.
    int32_t max_length;
    /// Upper limit on consecutive repeating alphanumeric characters.
    int32_t max_repeating_alpha_num;
    /// Upper limit on consecutive repeating special characters.
    int32_t max_repeating_special_character;
    /// Required count of distinct character types.
    int32_t min_char_type;
    /// Required character length.
    int32_t min_length;
    /// Profanity filter mode applied to input.
    std::optional<std::string> profanity_filter;
    /// Regular expression pattern for custom validation.
    std::string regex;
    /// Allowed positions for special characters in input.
    std::string special_character_location;
    /// List of allowed special characters.
    std::vector<std::string> special_characters;
    /// Configuration version number.
    int32_t version;
};
/// Collection of available ban reasons.
struct AccountcommonBanReasons {
    /// List of available ban reason entries.
    std::vector<models::AccountcommonBanReason> reasons;
};
/// Ban record for a user including status and duration.
struct ModelUserBanResponse {
    /// Ban type identifier.
    std::string ban;
    /// Ban record ID.
    std::string ban_id;
    models::AccountcommonBannedBy banned_by;
    /// Internal note explaining the reason for the ban.
    std::string comment;
    /// Ban creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// Ban disable timestamp, in ISO 8601 (RFC 3339) format.
    std::string disabled_date;
    /// Whether the ban is currently active.
    bool enabled;
    /// Timestamp when the ban expires. Format: ISO 8601 (RFC 3339).
    std::string end_date;
    /// Namespace the ban applies to.
    std::string namespace_;
    /// Ban reason shown to the user.
    std::string reason;
    /// AccelByte user ID.
    std::string user_id;
};
/// Ban record for a user with current active status.
struct ModelUserBanWithStatus {
    /// Whether the ban is currently in effect.
    bool active;
    /// Ban type identifier.
    std::string ban;
    /// Ban record ID.
    std::string ban_id;
    models::AccountcommonBannedBy banned_by;
    /// Internal note explaining the reason for the ban.
    std::string comment;
    /// Ban creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// Ban disable timestamp, in ISO 8601 (RFC 3339) format.
    std::string disabled_date;
    /// Whether the ban record is active.
    bool enabled;
    /// Timestamp when the ban expires. Format: ISO 8601 (RFC 3339).
    std::string end_date;
    /// Namespace the ban applies to.
    std::string namespace_;
    /// Ban reason shown to the user.
    std::string reason;
    /// AccelByte user ID.
    std::string user_id;
};
/// Collection of client permissions.
struct AccountcommonClientPermissions {
    /// List of permission entries.
    std::vector<models::AccountcommonClientPermission> permissions;
};
/// Permission settings for a client module, including the resource and action scope.
struct AccountcommonClientModulePermission {
    /// Unique identifier for the module.
    std::string module_id;
    /// Permission groups selected for this module.
    std::vector<models::AccountcommonClientSelectedGroup> selected_groups;
};
/// Ban type and reason details.
struct AccountcommonBan {
    /// Ban type code.
    std::string ban;
    /// Human-readable explanation of the ban.
    std::optional<std::string> description;
    std::optional<models::AccountcommonDescription> descriptions;
    /// Ban category code.
    std::string type;
};
/// Partial update for SSO configuration.
struct AccountcommonSsoConfigPatchReq {
    /// This is optional
    std::optional<std::map<std::string, nlohmann::json>> google_key;
    /// Updated group-to-role mapping configurations.
    std::optional<std::vector<models::AccountcommonGroupAndRoleMappingForPatch>> group_configs;
};
/// SSO configuration with Google key and group-to-role mappings.
struct AccountcommonSsoConfig {
    /// Can't be null, If empty, need set it as {}'
    std::map<std::string, nlohmann::json> google_key;
    /// Group-to-role mapping configurations for SSO login.
    std::vector<models::AccountcommonGroupAndRoleMappingForUpdate> group_configs;
};
/// Validation rules for an input string, including character restrictions, length limits, and regex patterns.
struct ModelValidationDetail {
    /// Permits all special characters.
    bool allow_all_special_characters;
    /// Permits digit characters (0–9).
    bool allow_digit;
    /// Permits letter characters (a–z, A–Z).
    bool allow_letter;
    /// Permits space characters.
    bool allow_space;
    /// Permits Unicode characters beyond ASCII.
    bool allow_unicode;
    /// Optional avatar validation config override. When present, this configuration takes precedence over global validation settings.
    std::optional<models::AccountcommonAvatarConfig> avatar_config;
    /// List of words blocked from use in this input field.
    std::vector<std::string> blocked_word;
    /// List of human-readable validation rule descriptions.
    std::vector<models::AccountcommonInputValidationDescription> description;
    /// Uses a custom regex pattern instead of the built-in rules.
    bool is_custom_regex;
    /// Letter case restriction. Valid values: lowercase, uppercase, mixed.
    std::string letter_case;
    /// Upper limit on character count.
    int32_t max_length;
    /// Upper limit on consecutive repeating alphanumeric characters.
    int32_t max_repeating_alpha_num;
    /// Upper limit on consecutive repeating special characters.
    int32_t max_repeating_special_character;
    /// Required count of distinct character types.
    int32_t min_char_type;
    /// Required character count.
    int32_t min_length;
    /// Profanity filtering level applied to the input.
    std::optional<std::string> profanity_filter;
    /// Custom regular expression pattern the input must match.
    std::string regex;
    /// Allowed position(s) for special characters within the input.
    std::string special_character_location;
    /// List of permitted special characters.
    std::vector<std::string> special_characters;
};
/// Public validation rules for an input string, including character restrictions and length limits.
struct ModelValidationDetailPublic {
    /// Permits all special characters.
    bool allow_all_special_characters;
    /// Permits digit characters (0-9).
    bool allow_digit;
    /// Permits letter characters (a-z, A-Z).
    bool allow_letter;
    /// Permits space characters.
    bool allow_space;
    /// Permits Unicode characters beyond ASCII.
    bool allow_unicode;
    /// Optional avatar validation config override. When present, this configuration takes precedence over global validation settings.
    std::optional<models::AccountcommonAvatarConfig> avatar_config;
    /// List of words blocked from use in this input field.
    std::vector<std::string> blocked_word;
    models::AccountcommonInputValidationDescription description;
    /// Uses a custom regex pattern instead of the built-in rules.
    bool is_custom_regex;
    /// Letter case restriction. Valid values: lowercase, uppercase, mixed.
    std::string letter_case;
    /// Upper limit on character count.
    int32_t max_length;
    /// Upper limit on consecutive repeating alphanumeric characters.
    int32_t max_repeating_alpha_num;
    /// Upper limit on consecutive repeating special characters.
    int32_t max_repeating_special_character;
    /// Required count of distinct character types.
    int32_t min_char_type;
    /// Required character count.
    int32_t min_length;
    /// Profanity filtering level applied to the input.
    std::optional<std::string> profanity_filter;
    /// Custom regular expression pattern the input must match.
    std::string regex;
    /// Allowed position(s) for special characters within the input.
    std::string special_character_location;
    /// List of permitted special characters.
    std::vector<std::string> special_characters;
};
/// Namespace invitation details sent to a user.
struct ModelUserInvitation {
    /// URL the invitee follows to accept the invitation.
    std::optional<std::string> acceptance_link;
    /// Optional extra data attached to the invitation.
    std::optional<std::string> additional_data;
    /// Invitation creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// Email address of the invited user.
    std::string email;
    /// Timestamp when the invitation expires. Format: ISO 8601 (RFC 3339).
    std::string expired_at;
    /// Unique identifier for the invitation.
    std::optional<std::string> id;
    /// Whether this invitation creates a new studio namespace.
    std::optional<bool> is_new_studio;
    /// BCP 47 language tag for the invitation email locale.
    std::optional<std::string> language_tag;
    /// Namespace of the invitation.
    std::optional<std::string> namespace_;
    /// Human-readable namespace name shown in the invitation email.
    std::optional<std::string> namespace_display_name;
    /// Platform of the account that created the invitation through platform sign up. Such an invitation can only be accepted with that platform account.
    std::optional<std::string> platform_id;
    /// User ID on the platform of the account that created the invitation through platform sign up.
    std::optional<std::string> platform_user_id;
    /// Roles to assign to the user upon accepting the invitation.
    std::vector<models::AccountcommonNamespaceRole> roles;
    /// Studio namespace associated with the invitation.
    std::optional<std::string> studio_namespace;
    /// How the invitee proves the email address: code, or empty for the acceptance link.
    std::optional<std::string> verification_method;
};
/// Replacement permission set for a role.
struct AccountcommonReplaceRolePermission {
    models::AccountcommonOverrideRolePermission replacement;
    /// List of permissions that replace the role's current permission set.
    std::string target;
};
/// Original permissions before any role overrides.
struct ModelRoleOverrideSourceResponse {
    /// Base role permissions.
    std::vector<models::AccountcommonOverrideRolePermission> permissions;
};
/// Paginated platform linking history.
struct ModelLinkingHistoryResponseWithPagination {
    /// Publisher user id which linked to this platform account
    std::vector<std::string> data;
    models::AccountcommonPagination paging;
    /// Total number of linking history entries.
    int32_t total_data;
};
/// Paginated list of role names.
struct ModelRoleNamesResponse {
    /// Role name entries.
    std::vector<std::string> data;
    models::AccountcommonPagination paging;
};
/// Collection of permissions.
struct AccountcommonPermissions {
    /// List of permission entries.
    std::vector<models::AccountcommonPermission> permissions;
};
/// Role details including permissions and configuration flags.
struct ModelRoleResponse {
    /// Whether this role grants admin privileges.
    bool admin_role;
    /// Whether this is a wildcard role that grants access to all resources.
    bool is_wildcard;
    /// Permissions granted by this role.
    std::vector<models::AccountcommonPermission> permissions;
    /// IAM role ID.
    std::string role_id;
    /// Display name of the role.
    std::string role_name;
};
/// Role details including permissions and configuration flags.
struct ModelRoleV4Response {
    /// Whether this role grants admin privileges.
    bool admin_role;
    /// Whether this is a wildcard role that grants access to all resources.
    bool is_wildcard;
    /// Permissions granted by this role.
    std::vector<models::AccountcommonPermission> permissions;
    /// IAM role ID.
    std::string role_id;
    /// Display name of the role.
    std::string role_name;
};
/// OAuth token response (v3) containing the access token, refresh token, and associated user claims.
struct OauthmodelTokenResponse {
    /// JWT access token for authenticating requests.
    std::string access_token;
    /// List of active ban records for the user. Only present for user tokens.
    std::optional<std::vector<models::AccountcommonJWTBan>> bans;
    /// User's display name. Only present for user tokens.
    std::optional<std::string> display_name;
    /// Number of seconds until the access token expires.
    int32_t expires_in;
    /// Whether the user has complied with required legal agreements.
    std::optional<bool> is_comply;
    /// JWT flags bitmask encoding supplemental token properties.
    std::optional<int32_t> jflgs;
    /// Namespace of the token.
    std::string namespace_;
    /// List of namespace-scoped roles assigned to the user. Only present for user tokens.
    std::optional<std::vector<models::AccountcommonNamespaceRole>> namespace_roles;
    /// List of explicit permissions granted to the user.
    std::vector<models::AccountcommonPermission> permissions;
    /// Third-party platform identifier for the linked platform account.
    std::optional<std::string> platform_id;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
    /// Number of seconds until the refresh token expires. Only present for user tokens.
    std::optional<int32_t> refresh_expires_in;
    /// JWT refresh token for obtaining a new access token. Only present for user tokens.
    std::optional<std::string> refresh_token;
    /// List of IAM role IDs assigned to the user. Deprecated; use namespace_roles instead.
    std::optional<std::vector<std::string>> roles;
    /// Space-separated list of OAuth scopes granted to the token.
    std::string scope;
    /// Third-party platform identifier for a simultaneously logged-in platform account.
    std::optional<std::string> simultaneous_platform_id;
    /// User identifier on the simultaneously logged-in third-party platform.
    std::optional<std::string> simultaneous_platform_user_id;
    /// Token type. Valid values: Bearer.
    std::string token_type;
    /// User's unique display name.
    std::optional<std::string> unique_display_name;
    /// Unique identifier for the user. Only present for user tokens.
    std::optional<std::string> user_id;
    /// Xbox user identifier (XUID) for linked Xbox accounts.
    std::optional<std::string> xuid;
};
/// OAuth token response with device cookie, containing the access token, refresh token, and user claims.
struct OauthmodelTokenWithDeviceCookieResponse {
    /// JWT access token for authenticating requests.
    std::string access_token;
    /// Authentication Trust Id for device cookie validation. Only exist when login using grant_type=password and no existing Auth-Trust-Id given from request header
    std::optional<std::string> auth_trust_id;
    /// List of active ban records for the user. Only present for user tokens.
    std::optional<std::vector<models::AccountcommonJWTBan>> bans;
    /// User's display name. Only present for user tokens.
    std::optional<std::string> display_name;
    /// Number of seconds until the access token expires.
    int32_t expires_in;
    /// Whether the user has complied with required legal agreements.
    std::optional<bool> is_comply;
    /// JWT flags bitmask encoding supplemental token properties.
    std::optional<int32_t> jflgs;
    /// Namespace of the token.
    std::string namespace_;
    /// List of namespace-scoped roles assigned to the user. Only present for user tokens.
    std::optional<std::vector<models::AccountcommonNamespaceRole>> namespace_roles;
    /// List of explicit permissions granted to the user.
    std::vector<models::AccountcommonPermission> permissions;
    /// Third-party platform identifier for the linked platform account.
    std::optional<std::string> platform_id;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
    /// Number of seconds until the refresh token expires. Only present for user tokens.
    std::optional<int32_t> refresh_expires_in;
    /// JWT refresh token for obtaining a new access token. Only present for user tokens.
    std::optional<std::string> refresh_token;
    /// List of IAM role IDs assigned to the user. Deprecated; use namespace_roles instead.
    std::optional<std::vector<std::string>> roles;
    /// Space-separated list of OAuth scopes granted to the token.
    std::string scope;
    /// Third-party platform identifier for a simultaneously logged-in platform account.
    std::optional<std::string> simultaneous_platform_id;
    /// User identifier on the simultaneously logged-in third-party platform.
    std::optional<std::string> simultaneous_platform_user_id;
    /// Token type. Valid values: Bearer.
    std::string token_type;
    /// User's unique display name.
    std::optional<std::string> unique_display_name;
    /// Unique identifier for the user. Only present for user tokens.
    std::optional<std::string> user_id;
    /// Xbox user identifier (XUID) for linked Xbox accounts.
    std::optional<std::string> xuid;
};
/// Collection of permissions.
struct AccountcommonPermissionsV1 {
    /// List of permission entries.
    std::vector<models::AccountcommonPermissionV1> permissions;
};
/// Permissions granted by a role.
struct ModelRolePermissionResponse {
    /// Permission entries assigned to the role.
    std::vector<models::AccountcommonPermissionV1> permissions;
};
/// Role details including permissions and configuration flags.
struct ModelRoleResponseV1 {
    /// Whether this is a wildcard role that grants access to all resources.
    bool is_wildcard;
    /// Permissions granted by this role.
    std::vector<models::AccountcommonPermissionV1> permissions;
    /// IAM role ID.
    std::string role_id;
    /// Display name of the role.
    std::string role_name;
};
/// OAuth token response containing the access token, refresh token, and associated user claims.
struct OauthmodelTokenResponseV1 {
    /// JWT access token for authenticating requests.
    std::string access_token;
    /// List of active ban records for the user. Only present for user tokens.
    std::vector<models::AccountcommonJWTBan> bans;
    /// Will get from xbox dpi if it exists
    std::optional<std::string> device_id;
    /// User's display name. Only present for user tokens.
    std::string display_name;
    /// Number of seconds until the access token expires.
    int32_t expires_in;
    /// Whether the user has complied with required legal agreements.
    std::optional<bool> is_comply;
    /// JWT flags bitmask encoding supplemental token properties.
    std::optional<int32_t> jflgs;
    /// Namespace of the token.
    std::string namespace_;
    /// List of namespace-scoped roles assigned to the user. Only present for user tokens.
    std::vector<models::AccountcommonNamespaceRole> namespace_roles;
    /// List of explicit permissions granted to the user.
    std::vector<models::AccountcommonPermissionV1> permissions;
    /// Third-party platform identifier for the linked platform account.
    std::optional<std::string> platform_id;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
    /// Number of seconds until the refresh token expires. Only present for user tokens.
    std::optional<int32_t> refresh_expires_in;
    /// JWT refresh token for obtaining a new access token. Only present for user tokens.
    std::string refresh_token;
    /// List of IAM role IDs assigned to the user.
    std::vector<std::string> roles;
    /// Token type. Valid values: Bearer.
    std::string token_type;
    /// Unique identifier for the user. Only present for user tokens.
    std::string user_id;
};
/// User with their linked platform account details.
struct AccountcommonUserWithLinkedPlatformAccounts {
    /// Display name of the user.
    std::string display_name;
    /// Email address of the user.
    std::string email_address;
    /// List of linked platform accounts.
    std::vector<models::AccountcommonPlatformAccount> linked_platforms;
    /// Namespace the user belongs to.
    std::string namespace_;
    /// Unique display name distinct across the namespace.
    std::string unique_display_name;
    /// AccelByte user ID.
    std::string user_id;
};
/// User with their linked platform account details.
struct AccountcommonUserWithPlatformAccounts {
    /// List of linked platform accounts.
    std::vector<models::AccountcommonPlatformAccount> linked_platforms;
    /// Namespace the user belongs to.
    std::string namespace_;
    /// AccelByte user ID.
    std::string user_id;
};
/// User profile and platform account information.
struct AccountcommonUserInformation {
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::optional<std::string> country;
    /// Display name shown to other users.
    std::optional<std::string> display_name;
    /// List of email addresses associated with the account.
    std::vector<std::string> email_addresses;
    /// Phone number associated with the account.
    std::optional<std::string> phone_number;
    /// List of linked third-party platform accounts.
    std::vector<models::AccountcommonPlatformUserInformation> platform_users;
    /// Unique display name distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Login username for the account.
    std::optional<std::string> username;
    /// Xbox user identifier for the linked Xbox account.
    std::optional<std::string> xbox_user_id;
};
/// Profile field update strategy with allowed frequency and timing constraints.
struct ModelSimpleProfileUpdateStrategyConfigs {
    /// Applies only when type is `limited`.
    std::optional<models::AccountcommonProfileUpdateConfig> config;
    /// Strategy creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// Allow value [dob, username, display_name, country]
    std::string field;
    /// Update frequency strategy. Valid values: initial_only, limited, unlimited.
    std::string type;
    /// Timestamp when the strategy was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Request to update the profile field update strategy configuration.
struct ModelUpdateProfileUpdateStrategyConfigRequest {
    /// Applies only when type is `limited`.
    std::optional<models::AccountcommonProfileUpdateConfig> config;
    /// Update frequency strategy. Valid values: initial_only, limited, unlimited.
    std::optional<std::string> type;
};
/// Cursor-based request for retrieving a page of users.
struct ModelCursorGetUserRequest {
    std::optional<models::AccountcommonQueryCursor> cursor;
    /// Selected field
    std::optional<std::vector<std::string>> fields;
    /// Limit, 1~2000
    int32_t limit;
};
/// Paginated list of managers assigned to a role.
struct ModelRoleManagersResponses {
    /// Role manager entries.
    std::vector<models::AccountcommonRoleManager> data;
    models::AccountcommonPagination paging;
};
/// Role details including permissions and the list of managers.
struct ModelRoleResponseWithManagers {
    /// Whether this role grants admin privileges.
    bool admin_role;
    /// Whether this is a wildcard role that grants access to all resources.
    bool is_wildcard;
    /// Users who manage this role.
    std::vector<models::AccountcommonRoleManager> managers;
    /// Permissions granted by this role.
    std::vector<models::AccountcommonPermission> permissions;
    /// IAM role ID.
    std::string role_id;
    /// Display name of the role.
    std::string role_name;
};
/// Role definition with permissions, members, and managers.
struct AccountcommonRole {
    /// Whether this is an admin role with elevated privileges.
    bool admin_role;
    /// Whether this role grants access to all resources in the namespace.
    bool is_wildcard;
    /// List of users who can manage this role.
    std::vector<models::AccountcommonRoleManager> managers;
    /// List of users assigned this role.
    std::vector<models::AccountcommonRoleMember> members;
    /// Permissions granted by this role.
    std::vector<models::AccountcommonPermission> permissions;
    /// IAM role ID.
    std::string role_id;
    /// Display name of the role.
    std::string role_name;
};
/// Request to create a new role with permissions, managers, and members.
struct ModelRoleCreateV3Request {
    /// Whether this role grants admin privileges.
    bool admin_role;
    /// Whether the role is deletable. Defaults to true when not specified.
    std::optional<bool> deletable;
    /// Whether this is a wildcard role that grants access to all resources.
    bool is_wildcard;
    /// Users allowed to manage this role.
    std::vector<models::AccountcommonRoleManager> managers;
    /// Users assigned to this role.
    std::vector<models::AccountcommonRoleMember> members;
    /// Permissions granted by this role.
    std::vector<models::AccountcommonPermission> permissions;
    /// Display name for the role.
    std::string role_name;
};
/// Paginated list of members assigned to a role.
struct ModelRoleMembersResponse {
    /// Role member entries.
    std::vector<models::AccountcommonRoleMember> data;
    models::AccountcommonPagination paging;
};
/// Linked platform details for a user, including link status and identity.
struct AccountcommonDistinctLinkedPlatform {
    /// List of linked platform user details.
    std::optional<std::vector<models::AccountcommonSimpleUserPlatformInfo>> details;
    /// Platform linking timestamp, in ISO 8601 (RFC 3339) format.
    std::string linked_at;
    /// URL of the platform logo image.
    std::optional<std::string> logo_url;
    /// Human-readable name of the platform.
    std::optional<std::string> platform_display_name;
    /// Group identifier for the platform.
    std::string platform_group;
    /// Internal identifier of the platform.
    std::string platform_name;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
    /// Link status of the platform account. Valid values: LINKED, RESTRICTIVELY_UNLINKED, UNLINKED, ALL.
    std::string status;
};
struct AccountcommonStudioDomainResponse {
    /// Verification code. Only set while the domain is pending and the code has not expired.
    std::optional<std::string> code;
    /// Time the domain was added.
    std::string created_at;
    /// Domain in lower-case ASCII (punycode) form.
    std::string domain;
    /// Time the verification code expires.
    std::optional<std::string> expires_at;
    /// Time of the last DNS check.
    std::optional<std::string> last_check_at;
    /// Result of the last DNS check.
    std::optional<std::string> last_check_result;
    /// Result of the verification attempt.
    std::optional<std::string> message;
    /// SSO settings of the domain.
    std::vector<models::AccountcommonStudioDomainSSOResponse> sso_domains;
    /// Verification status of the domain.
    std::string status;
    /// Namespace of the studio that claims the domain. Only set in the list of all studios.
    std::optional<std::string> studio_namespace;
    /// Name of the DNS TXT record to add. Only set while the domain is pending and the code has not expired.
    std::optional<std::string> txt_record_name;
    /// Value of the DNS TXT record to add. Only set while the domain is pending and the code has not expired.
    std::optional<std::string> txt_record_value;
    /// Time the domain was last updated.
    std::string updated_at;
    /// Time the domain was verified.
    std::optional<std::string> verified_at;
    /// User ID that verified the domain, or system when the periodic check verified it.
    std::optional<std::string> verified_by;
};
struct AccountcommonStudioSSODomainsResponse {
    /// List of SSO settings.
    std::vector<models::AccountcommonStudioSSODomainResponse> data;
};
/// Paginated list of tags.
struct AccountcommonTagsGetResponse {
    /// List of tag entries.
    std::vector<models::AccountcommonTagResponse> data;
    models::AccountcommonPagination paging;
};
/// List of linked platform accounts for a user.
struct AccountcommonUserLinkedPlatformsResponse {
    /// List of linked platform account entries.
    std::vector<models::AccountcommonUserLinkedPlatform> data;
    models::AccountcommonPagination paging;
};
/// Map of user IDs to their linked platform accounts.
struct AccountcommonUserPlatforms {
    /// Mapping of user IDs to platform account lists.
    std::vector<models::AccountcommonUserPlatformInfo> user_id_platforms;
};
/// Default value for a named field in a client template.
struct ClientmodelDefaultFieldValue {
    /// Name of the field this default value applies to.
    std::string field;
    models::ClientmodelDefaultFieldValueValue value;
};
struct ClientmodelUpsertPermissionModulePackageRequest {
    std::vector<models::ClientmodelModulePackage> data;
};
/// Request body for creating a test user account.
struct AccountCreateTestUserRequest {
    /// List of policies the user has agreed to.
    std::optional<std::vector<models::LegalAcceptedPoliciesRequest>> accepted_policies;
    /// Authentication method for the account. Valid values: EMAILPASSWD.
    std::string auth_type;
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::string country;
    /// Date of birth. Format: YYYY-MM-DD.
    std::string date_of_birth;
    /// Display name shown to other users.
    std::string display_name;
    /// Email address for the account.
    std::string email_address;
    /// Account password in plaintext.
    std::string password;
    /// MD5 hash of the account password.
    std::string password_md5_sum;
    /// Unique display name distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Login username for the account.
    std::string username;
    /// Whether the test account should start in a verified state.
    bool verified;
};
/// Request body for bulk creating test user accounts.
struct AccountCreateTestUsersRequest {
    /// List of policies the users have agreed to.
    std::optional<std::vector<models::LegalAcceptedPoliciesRequest>> accepted_policies;
    /// Number of test users to create.
    int32_t count;
    models::AccountUserInfo user_info;
};
/// Request body for creating a new user account.
struct AccountCreateUserRequest {
    /// List of policies the user has agreed to.
    std::optional<std::vector<models::LegalAcceptedPoliciesRequest>> accepted_policies;
    /// Authentication method for the account. Valid values: EMAILPASSWD.
    std::string auth_type;
    /// Email verification code, required when mandatoryEmailVerificationEnabled is true.
    std::optional<std::string> code;
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::string country;
    /// Date of birth. Format: YYYY-MM-DD.
    std::optional<std::string> date_of_birth;
    /// Display name shown to other users.
    std::optional<std::string> display_name;
    /// Email address for the account.
    std::string email_address;
    /// Account password.
    std::optional<std::string> password;
    /// MD5 hash of the account password.
    std::optional<std::string> password_md5_sum;
    /// Whether the user has confirmed they meet the age requirement.
    std::optional<bool> reach_minimum_age;
    /// Unique display name distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Login username for the account.
    std::string username;
};
/// Request body for upgrading a headless account with email verification using a forward redirect.
struct AccountUpgradeHeadlessAccountWithVerificationCodeForwardRequest {
    /// List of policies the user has agreed to.
    std::optional<std::vector<models::LegalAcceptedPoliciesRequest>> accepted_policies;
    /// OAuth client ID of the login website. Optional, only used to redirect to the login website of the client's studio when the upgrade code is not found or expired.
    std::optional<std::string> client_id;
    /// Email verification code.
    std::string code;
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::optional<std::string> country;
    /// Date of birth. Format: YYYY-MM-DD.
    std::optional<std::string> date_of_birth;
    /// Display name shown to other users.
    std::optional<std::string> display_name;
    /// Email address to link to the account.
    std::string email_address;
    /// Password for the upgraded account.
    std::string password;
    /// Whether the user has confirmed they meet the age requirement.
    std::optional<bool> reach_minimum_age;
    /// Unique display name distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Login username for the upgraded account.
    std::string username;
    /// When true, validates the request without performing the upgrade.
    std::optional<bool> validate_only;
};
struct ModelPlatformInviteAcceptRequest {
    /// List of policies the user has agreed to.
    std::optional<std::vector<models::LegalAcceptedPoliciesRequest>> accepted_policies;
    /// Country code. Format: ISO 3166-1 alpha-2.
    std::string country;
    /// Linking token returned when the platform account is not linked to any account.
    std::string linking_token;
    /// Whether the user has confirmed they meet the age requirement.
    bool reach_minimum_age;
};
/// Request to register a new user account.
struct ModelUserCreateRequest {
    /// MD5 hash of the password as an alternative to the plaintext password field.
    std::optional<std::string> password_md5_sum;
    /// Legal policies accepted by the user during registration.
    std::optional<std::vector<models::LegalAcceptedPoliciesRequest>> accepted_policies;
    /// Authentication method for the new account.
    std::string auth_type;
    /// Invitation or referral code, if applicable.
    std::string code;
    /// ISO 3166-1 alpha-2 country code.
    std::string country;
    /// User date of birth. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> date_of_birth;
    /// Display name shown in the UI and friend lists.
    std::string display_name;
    /// Email address for the new account.
    std::string email_address;
    /// Password for the new account.
    std::string password;
    /// Whether the user has confirmed they meet the age requirement.
    bool reach_minimum_age;
    /// Unique display name that distinguishes the user from others with the same display name.
    std::optional<std::string> unique_display_name;
};
/// Paginated list of users assigned to a role.
struct ModelListAssignedUsersV4Response {
    /// List of assigned user entries.
    std::vector<models::ModelAssignedUserV4Response> data;
    models::AccountcommonPagination paging;
};
/// Paginated user list with cursor for continued retrieval.
struct ModelCursorGetUserResponse {
    models::AccountcommonQueryCursor cursor;
    /// List of user entries in this page.
    std::vector<models::ModelCursorGetUserResponseData> data;
};
/// List of banned devices.
struct ModelDeviceBannedResponse {
    /// List of device ban entries.
    std::vector<models::ModelDeviceBanResponse> data;
    models::AccountcommonPaginationV1 paging;
};
/// List of device ban records.
struct ModelDeviceBansResponse {
    /// List of device ban entries.
    std::vector<models::ModelDeviceBanResponse> data;
};
/// Device details including type, IP address, and last login.
struct ModelDeviceResponse {
    std::optional<models::ModelDeviceBanResponse> ban;
    /// Unique identifier for the device.
    std::string device_id;
    /// Device type category.
    std::string device_type;
    /// Supplemental device metadata.
    std::optional<std::map<std::string, nlohmann::json>> ext;
    /// IP address of the device.
    std::string ip;
    /// Unix timestamp of the last login from this device.
    int64_t last_login_time;
};
/// List of device types with associated ban counts.
struct ModelDeviceTypesResponse {
    /// List of device type entries.
    std::vector<models::ModelDeviceTypeResponse> data;
};
/// List of user sessions for a device.
struct ModelDeviceUsersResponse {
    /// List of user session entries.
    std::vector<models::ModelDeviceUserResponse> users;
};
/// Update-allow status for each field in the user profile.
struct ModelUserProfileUpdateAllowStatus {
    /// List of per-field update-allow status entries.
    std::vector<models::ModelFieldUpdateAllowStatus> status;
};
/// Paginated list of invitation history entries.
struct ModelListInvitationHistoriesV4Response {
    /// List of invitation history entries.
    std::vector<models::ModelInvitationHistoryResponse> data;
    models::AccountcommonPagination paging;
};
/// Batch update request containing a list of user IDs to update.
struct ModelUsersUpdateRequest {
    models::ModelUserBulkUpdateRequest update_request;
    /// List of user IDs to include in the batch update.
    std::vector<std::string> user_ids;
};
/// List of user profile information entries.
struct ModelListUserInformationResult {
    /// List of user information entries.
    std::vector<models::ModelUserInfoResponse> data;
};
/// Paginated list of namespace invitation history records.
struct ModelNamespaceInvitationHistoryUserV4Response {
    /// Invitation history entries.
    std::vector<models::ModelUserInvitationHistory> data;
    models::AccountcommonPagination paging;
};
/// Paginated list of login history records.
struct ModelLoginHistoriesResponse {
    /// Login history entries.
    std::vector<models::ModelUserLoginHistoryResponse> data;
    models::AccountcommonPaginationV1 paging;
};
/// Public profile information for a user.
struct ModelPublicUserInformation {
    /// Account creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// Display name shown in the UI and friend lists.
    std::string display_name;
    /// Namespace the user belongs to.
    std::string namespace_;
    /// Unique display name that distinguishes the user from others with the same display name.
    std::optional<std::string> unique_display_name;
    /// AccelByte user ID.
    std::string user_id;
    /// Login username for the user.
    std::string user_name;
    /// Platform accounts linked to this user.
    std::optional<std::vector<models::ModelUserPlatformInfo>> user_platform_infos;
};
/// User profile and linked platform account information, including display name, avatar, and per-platform details.
struct ModelUserPlatformInfos {
    /// User's avatar URL.
    std::optional<std::string> avatar_url;
    /// User account creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// User's display name.
    std::optional<std::string> display_name;
    /// List of linked platform account details.
    std::vector<models::ModelUserPlatformInfo> platform_infos;
    /// User's unique display name.
    std::optional<std::string> unique_display_name;
    /// Unique identifier for the user.
    std::string user_id;
};
/// User account details including identity, profile, contact info, linked platforms, and role assignments (v3).
struct ModelUserResponse {
    /// Authentication type used for the account.
    std::string auth_type;
    /// URL of the user's avatar image.
    std::optional<std::string> avatar_url;
    /// List of active ban records for the user.
    std::vector<models::ModelUserActiveBanResponse> bans;
    /// ISO 3166-1 alpha-2 country code for the user's account.
    std::string country;
    /// User account creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// User's date of birth. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> date_of_birth;
    /// Scheduled deletion date if the account has a pending deletion request. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> deletion_date;
    /// Whether the account is pending deletion.
    bool deletion_status;
    /// User's display name.
    std::string display_name;
    /// User's primary email address.
    std::string email_address;
    /// Whether the user has verified their email address.
    bool email_verified;
    /// Whether the account is active and able to log in.
    bool enabled;
    /// Timestamp when the date of birth was last changed. Format: ISO 8601 (RFC 3339).
    std::string last_date_of_birth_changed_time;
    /// Timestamp when the account enabled status was last changed. Format: ISO 8601 (RFC 3339).
    std::string last_enabled_changed_time;
    /// Namespace the user account belongs to.
    std::string namespace_;
    /// List of namespace-scoped roles assigned to the user.
    std::vector<models::AccountcommonNamespaceRole> namespace_roles;
    /// Pending new email address awaiting verification.
    std::optional<std::string> new_email_address;
    /// Previous email address before the most recent change.
    std::optional<std::string> old_email_address;
    /// List of explicit permissions granted to the user.
    std::vector<models::ModelUserPermissionsResponse> permissions;
    /// User's phone number.
    std::optional<std::string> phone_number;
    /// Whether the user has verified their phone number.
    bool phone_verified;
    /// Avatar URL from the linked platform account.
    std::optional<std::string> platform_avatar_url;
    /// Display name from the linked platform account.
    std::optional<std::string> platform_display_name;
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
    /// List of linked platform account details.
    std::optional<std::vector<models::ModelUserPlatformInfo>> platform_infos;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
    /// List of IAM role IDs assigned to the user.
    std::vector<std::string> roles;
    /// Whether the user bypasses the login queue.
    std::optional<bool> skip_login_queue;
    /// List of tags associated with the user account.
    std::optional<std::vector<models::ModelTagDetail>> tags;
    /// Whether the account is marked as a test account.
    std::optional<bool> test_account;
    /// User's unique display name.
    std::optional<std::string> unique_display_name;
    /// Unique identifier for the user.
    std::string user_id;
    /// User's login username.
    std::optional<std::string> user_name;
};
/// User profile with linked platform account details.
struct ModelUserWithPlatformInfo {
    /// URL of the user's avatar image.
    std::optional<std::string> avatar_url;
    /// User's display name.
    std::optional<std::string> display_name;
    /// List of linked platform account details.
    std::vector<models::ModelUserPlatformInfo> platform_infos;
    /// User's unique display name.
    std::optional<std::string> unique_display_name;
    /// Unique identifier for the user.
    std::string user_id;
    /// User's login username.
    std::optional<std::string> username;
    /// Xbox user identifier (XUID) for linked Xbox accounts.
    std::optional<std::string> xuid;
};
/// Paginated list of platform account link history records for a user.
struct ModelUserPlatformLinkHistories {
    /// List of platform link history entries.
    std::vector<models::ModelUserPlatformLinkHistory> data;
};
/// Paginated list of roles assigned to a user.
struct ModelListUserRolesV4Response {
    /// List of user role records.
    std::vector<models::ModelUserRolesV4Response> data;
    models::AccountcommonPagination paging;
};
/// List of valid user IDs matching the query.
struct ModelListValidUserIDResponse {
    /// Validated user ID entries.
    std::vector<models::ModelValidUserIDResponse> data;
};
/// Request to unban the specified users at once.
struct ModelBulkUnbanCreateRequest {
    /// List of ban record IDs to remove.
    std::optional<std::vector<models::ModelUserUnbanCreateRequest>> bans;
};
/// JSON Web Key Set (JWKS) containing the public keys used for token verification.
struct OauthcommonJWKSet {
    /// List of JSON Web Keys.
    std::vector<models::OauthcommonJWKKey> keys;
};
/// List of revoked users and their revocation timestamps.
struct OauthapiRevocationList {
    models::BloomFilterJSON revoked_tokens;
    /// List of revoked user records.
    std::vector<models::OauthcommonUserRevocationListRecord> revoked_users;
};
/// Login queue ticket with position information and polling intervals.
struct OauthmodelLoginQueueTicketResponse {
    models::OauthmodelTicketEndpointAction cancel;
    /// Estimated waiting time in the queue, in seconds.
    int32_t estimated_waiting_time_in_seconds;
    /// Interval in seconds at which the client should poll for queue status updates.
    int32_t player_polling_time_in_seconds;
    /// Current position in the login queue.
    int32_t position;
    /// Unix timestamp after which the reconnect window expires.
    int64_t reconnect_expired_at;
    models::OauthmodelTicketEndpointAction refresh;
    /// Queue ticket identifier for the current login session.
    std::string ticket;
};
/// Account progression summary including wallets and login history.
struct ModelProgressionInfo {
    /// Unix timestamp of account creation.
    int64_t created_at;
    std::optional<models::PlatformDLCAggResponse> dlcs;
    /// Unix timestamp of the most recent login.
    std::optional<int64_t> last_login_time;
    /// Namespace the user belongs to.
    std::string namespace_;
    std::optional<models::ModelSimpleUserBan> user_ban;
    /// Wallet balances associated with the user.
    std::optional<std::vector<models::PlatformWalletAggResponse>> wallets;
};
/// Standard error response returned when an operation fails.
struct RestErrorResponse {
    /// AccelByte numeric error code identifying the error type.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
    /// Key-value variables for constructing the error message.
    std::optional<std::map<std::string, std::string>> message_variables;
    std::optional<models::RestPermission> required_permission;
};
/// Permission set grouping module permissions with documentation.
struct AccountcommonClientPermissionSet {
    /// URL linking to the module permission documentation.
    std::string doc_link;
    /// Permission groups in this set.
    std::vector<models::AccountcommonPermissionGroup> groups;
    /// Module name for this permission set.
    std::string module;
    /// Unique identifier for the module.
    std::string module_id;
    std::optional<std::string> package;
};
/// Request to create or update a permission set.
struct ClientmodelPermissionSetUpsertRequest {
    /// URL linking to the module permission documentation.
    std::string doc_link;
    /// Permission groups in this set.
    std::vector<models::AccountcommonPermissionGroup> groups;
    /// Module name for this permission set.
    std::string module;
    /// Unique identifier for the module.
    std::string module_id;
    std::string package;
};
/// Payload for updating input validation configuration.
struct ModelInputValidationUpdatePayload {
    /// Field name to update validation for.
    std::string field;
    /// Input validation rules for a user field, including character restrictions and length limits.
    models::Validation validation;
};
/// Paginated list of user bans.
struct ModelGetUserBanV3Response {
    /// List of ban records.
    std::vector<models::ModelUserBanResponse> data;
    models::AccountcommonPagination paging;
};
/// Results of a bulk ban operation.
struct ModelListBulkUserBanResponse {
    /// List of ban operations that failed.
    std::vector<models::ModelFailedBanUnbanUser> failed_bans;
    /// List of ban records successfully created.
    std::vector<models::ModelUserBanResponse> success_bans;
};
/// Summary of active and inactive bans for a user.
struct ModelGetUserBanSummary {
    /// Number of active bans.
    int32_t active_count;
    /// List of ban records.
    std::vector<models::ModelUserBanWithStatus> data;
    /// Number of inactive bans.
    int32_t inactive_count;
    /// Total number of bans.
    int32_t total_count;
};
/// OAuth 2.0 client creation request.
struct ClientmodelClientCreationV3Request {
    /// Allowed audiences for tokens issued to this client.
    std::vector<std::string> audiences;
    /// Base URI of the client application.
    std::string base_uri;
    /// OAuth client ID.
    std::string client_id;
    /// Human-readable name for the client.
    std::string client_name;
    /// Permissions granted to this client.
    std::optional<std::vector<models::AccountcommonPermission>> client_permissions;
    /// Target platform for this client.
    std::string client_platform;
    /// Whether this client is deletable.
    std::optional<bool> deletable;
    /// Length 0~1024
    std::string description;
    /// Module-level permissions for this client.
    std::optional<std::vector<models::AccountcommonClientModulePermission>> module_permissions;
    /// Namespace the client belongs to.
    std::string namespace_;
    /// Min value 1 second, max value 86400 seconds
    std::optional<int32_t> oauth_access_token_expiration;
    /// Valid time unit: SECONDS, MINUTES, or HOURS
    std::optional<std::string> oauth_access_token_expiration_time_unit;
    /// OAuth client type. Valid values: Confidential, Public.
    std::string oauth_client_type;
    /// Min value 1 seconds, max value 2592000 seconds
    std::optional<int32_t> oauth_refresh_token_expiration;
    /// Valid time unit: SECONDS, MINUTES, HOURS or DAYS
    std::optional<std::string> oauth_refresh_token_expiration_time_unit;
    /// Allowed redirect URI for OAuth callbacks.
    std::string redirect_uri;
    /// OAuth scopes this client can request.
    std::optional<std::vector<std::string>> scopes;
    /// Client secret for confidential clients.
    std::string secret;
    /// Exempt this client from login queue
    bool skip_login_queue;
    /// Whether two-factor authentication is required for this client.
    std::optional<bool> two_factor_enabled;
};
/// OAuth 2.0 client update request.
struct ClientmodelClientUpdateV3Request {
    /// Allowed audiences for tokens issued to this client.
    std::optional<std::vector<std::string>> audiences;
    /// Base URI of the client application.
    std::optional<std::string> base_uri;
    /// Updated human-readable name for the client.
    std::optional<std::string> client_name;
    /// Updated permissions granted to this client.
    std::optional<std::vector<models::AccountcommonPermission>> client_permissions;
    /// Target platform for this client.
    std::string client_platform;
    /// Whether this client is deletable.
    std::optional<bool> deletable;
    /// Length 0~1024
    std::string description;
    /// Updated module-level permissions for this client.
    std::optional<std::vector<models::AccountcommonClientModulePermission>> module_permissions;
    /// DEPRECATED, this field is no longer used
    std::optional<std::string> namespace_;
    /// Min value 1 second, max value 86400 seconds
    std::optional<int32_t> oauth_access_token_expiration;
    /// Valid time unit: SECONDS, MINUTES, or HOURS. Default is SECONDS
    std::optional<std::string> oauth_access_token_expiration_time_unit;
    /// Min value 1 seconds, max value 2592000 seconds
    std::optional<int32_t> oauth_refresh_token_expiration;
    /// Valid time unit: SECONDS, MINUTES, HOURS or DAYS. Default is MINUTES
    std::optional<std::string> oauth_refresh_token_expiration_time_unit;
    /// Updated redirect URI for OAuth callbacks.
    std::optional<std::string> redirect_uri;
    /// OAuth scopes this client can request.
    std::optional<std::vector<std::string>> scopes;
    /// Exempt this client from login queue
    std::optional<bool> skip_login_queue;
    /// Whether two-factor authentication is required for this client.
    std::optional<bool> two_factor_enabled;
};
/// OAuth 2.0 client details.
struct ClientmodelClientV3Response {
    /// Allowed audiences for tokens issued to this client.
    std::vector<std::string> audiences;
    /// Base URI of the client application.
    std::string base_uri;
    std::optional<std::string> cimd_url;
    /// OAuth client ID.
    std::string client_id;
    /// Human-readable name of the client.
    std::string client_name;
    /// Permissions granted to this client.
    std::vector<models::AccountcommonPermission> client_permissions;
    /// Target platform for this client.
    std::string client_platform;
    /// Client creation timestamp, in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// Human-readable description of the client.
    std::string description;
    /// Timestamp when the client was last updated. Format: ISO 8601 (RFC 3339).
    std::string modified_at;
    /// Module-level permissions for this client.
    std::optional<std::vector<models::AccountcommonClientModulePermission>> module_permissions;
    /// Namespace the client belongs to.
    std::string namespace_;
    /// Access token lifetime in the configured time unit.
    std::optional<int32_t> oauth_access_token_expiration;
    /// Time unit for the access token lifetime value.
    std::optional<std::string> oauth_access_token_expiration_time_unit;
    /// OAuth client type. Valid values: Confidential, Public.
    std::string oauth_client_type;
    /// Refresh token lifetime in the configured time unit.
    std::optional<int32_t> oauth_refresh_token_expiration;
    /// Time unit for the refresh token lifetime value.
    std::optional<std::string> oauth_refresh_token_expiration_time_unit;
    /// Parent namespace for the client.
    std::optional<std::string> parent_namespace;
    /// Allowed redirect URI for OAuth callbacks.
    std::string redirect_uri;
    std::optional<std::string> registration_type;
    /// Roles assigned to this client.
    std::optional<std::vector<std::string>> roles;
    /// OAuth scopes this client can request.
    std::vector<std::string> scopes;
    /// Whether this client bypasses the login queue.
    bool skip_login_queue;
    /// Whether two-factor authentication is required for this client.
    bool two_factor_enabled;
};
/// Collection of ban entries.
struct AccountcommonBans {
    /// List of ban entries.
    std::vector<models::AccountcommonBan> bans;
};
/// Request to partially update a platform SSO domain configuration.
struct ModelPlatformDomainPatchRequest {
    /// OAuth client IDs affected by this domain configuration.
    std::optional<std::vector<std::string>> affected_client_i_ds;
    /// Namespaces assigned to this domain.
    std::optional<std::vector<std::string>> assigned_namespaces;
    /// Domain name to update.
    std::string domain;
    /// IAM role ID.
    std::optional<std::string> role_id;
    std::optional<models::AccountcommonSsoConfigPatchReq> sso_cfg;
};
/// Registered email domain configuration for a role.
struct AccountcommonRegisteredDomain {
    /// Client IDs affected by this domain registration.
    std::vector<std::string> affected_client_i_ds;
    /// Registered email domain.
    std::string domain;
    /// Namespaces this domain registration applies to.
    std::vector<std::string> namespaces;
    /// IAM role ID assigned to users with this email domain.
    std::string role_id;
    std::optional<models::AccountcommonSsoConfig> sso_cfg;
};
/// Request to replace a platform SSO domain configuration.
struct ModelPlatformDomainUpdateRequest {
    /// OAuth client IDs affected by this domain configuration.
    std::vector<std::string> affected_client_i_ds;
    /// Namespaces assigned to this domain.
    std::vector<std::string> assigned_namespaces;
    /// Domain name to update.
    std::string domain;
    /// IAM role ID.
    std::string role_id;
    std::optional<models::AccountcommonSsoConfig> sso_cfg;
};
/// Input validation rules for a specific field, including length limits, allowed characters, and regex settings.
struct ModelInputValidationData {
    /// Field name this validation applies to.
    std::string field;
    models::ModelValidationDetail validation;
};
/// Public input validation configuration for a specific field.
struct ModelInputValidationDataPublic {
    /// Field name this validation applies to.
    std::string field;
    models::ModelValidationDetailPublic validation;
};
/// Response to a user invitation request.
struct ModelInviteUserResponse {
    /// List of invited user details.
    std::vector<models::ModelUserInvitation> data;
};
/// Role permission override configuration for a namespace or identity.
struct ModelRoleOverrideResponse {
    /// Whether the override is currently in effect.
    bool active;
    /// Permissions added on top of the base role.
    std::vector<models::AccountcommonOverrideRolePermission> additions;
    /// Override creation timestamp, in ISO 8601 (RFC 3339) format.
    std::optional<std::string> created_at;
    /// Permissions removed from the base role.
    std::vector<models::AccountcommonOverrideRolePermission> exclusions;
    /// Identity the override applies to.
    std::string identity;
    /// Namespace the override belongs to.
    std::string namespace_;
    /// Permissions that replace specific base role permissions.
    std::vector<models::AccountcommonOverrideRolePermission> overrides;
    /// Permissions that fully replace base role permissions.
    std::vector<models::AccountcommonReplaceRolePermission> replacements;
    /// Timestamp when the override was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Request to update role permission overrides.
struct ModelRoleOverrideUpdateRequest {
    /// Permissions to add on top of the base role.
    std::vector<models::AccountcommonOverrideRolePermission> additions;
    /// Permissions to remove from the base role.
    std::vector<models::AccountcommonOverrideRolePermission> exclusions;
    /// Permissions that replace specific base role permissions.
    std::vector<models::AccountcommonOverrideRolePermission> overrides;
    /// Permissions that fully replace base role permissions.
    std::vector<models::AccountcommonReplaceRolePermission> replacements;
};
/// Paginated list of roles.
struct ModelListRoleV4Response {
    /// List of role entries.
    std::vector<models::ModelRoleV4Response> data;
    models::AccountcommonPagination paging;
};
/// Platform account entries that conflict with an existing user identity.
struct AccountcommonConflictedUserPlatformAccounts {
    /// User identifier on the third-party platform.
    std::string platform_user_id;
    /// Publisher accounts linked to this platform identity.
    std::vector<models::AccountcommonUserWithLinkedPlatformAccounts> publisher_accounts;
};
/// Paginated list of users with linked platform accounts.
struct AccountcommonListUsersWithPlatformAccountsResponse {
    /// List of user entries with platform account details.
    std::vector<models::AccountcommonUserWithPlatformAccounts> data;
    models::AccountcommonPagination paging;
    /// Total number of users matching the query.
    int64_t total_data;
};
/// Profile update strategy configuration for the namespace.
struct ModelGetProfileUpdateStrategyConfigResponse {
    /// Map of field names to their update strategy configurations.
    std::vector<models::ModelSimpleProfileUpdateStrategyConfigs> data;
};
/// Paginated list of roles with their managers.
struct ModelRoleResponseWithManagersAndPagination {
    /// Role entries including manager information.
    std::vector<models::ModelRoleResponseWithManagers> data;
    models::AccountcommonPagination paging;
};
/// List of distinct linked platform entries for a user.
struct AccountcommonDistinctPlatformResponse {
    /// List of distinct platform entries.
    std::vector<models::AccountcommonDistinctLinkedPlatform> platforms;
};
struct AccountcommonStudioDomainsResponse {
    /// List of studio domains.
    std::vector<models::AccountcommonStudioDomainResponse> data;
    /// Pagination links.
    std::optional<models::AccountcommonPagination> paging;
};
/// Template defining default values and required fields for OAuth client creation.
struct ClientmodelClientTemplate {
    /// Permissions required for the client template.
    std::vector<models::AccountcommonClientModulePermission> basic_required_permissions;
    /// Default field values applied when creating a client from this template.
    std::vector<models::ClientmodelDefaultFieldValue> default_values;
    /// Human-readable description of the client template.
    std::string description;
    /// Unique identifier for the template.
    std::string id;
    std::string package;
    /// Fields required when creating a client from this template.
    std::vector<std::string> required_fields;
    /// Template type category.
    std::string type;
};
/// List of devices associated with a user.
struct ModelDevicesResponse {
    /// List of device entries.
    std::vector<models::ModelDeviceResponse> devices;
};
/// Paginated list of public user profiles.
struct ModelPublicUserInformationResponse {
    /// Public user profile entries.
    std::vector<models::ModelPublicUserInformation> data;
    models::AccountcommonPagination paging;
};
/// Response containing platform account information for the specified users.
struct ModelUsersPlatformInfosResponse {
    /// List of user platform account info records.
    std::vector<models::ModelUserPlatformInfos> data;
};
/// Paginated list of users.
struct ModelGetUsersResponseWithPagination {
    /// List of user entries.
    std::vector<models::ModelUserResponse> data;
    models::AccountcommonPagination paging;
};
/// Paginated list of user entries.
struct ModelListUserResponse {
    /// List of user records.
    std::vector<models::ModelUserResponse> data;
};
/// Paginated user search results.
struct ModelSearchUsersResponseWithPagination {
    /// Matching user records.
    std::vector<models::ModelUserResponse> data;
    models::AccountcommonPagination paging;
    /// Total number of matching users across all pages.
    int32_t total_data;
};
/// Bulk lookup results for user platform accounts.
struct ModelListBulkUserPlatformsResponse {
    /// List of user platform account entries.
    std::vector<models::ModelUserWithPlatformInfo> data;
};
/// OAuth error response containing error details, MFA state, and platform linking information.
struct OauthmodelErrorResponse {
    /// OAuth client ID.
    std::optional<std::string> client_id;
    /// Default MFA factor configured for the user.
    std::optional<std::string> default_factor;
    /// Email address associated with the account, used for MFA or linking flows.
    std::optional<std::string> email;
    /// OAuth error code (e.g., invalid_grant, access_denied).
    std::string error;
    /// Human-readable description of the error.
    std::optional<std::string> error_description;
    /// URI identifying a page with more information about the error.
    std::optional<std::string> error_uri;
    /// List of available MFA factors for the user.
    std::optional<std::vector<std::string>> factors;
    /// Token used to complete a platform account linking flow.
    std::optional<std::string> linking_token;
    std::optional<models::OauthmodelLoginQueueTicketResponse> login_queue_ticket;
    /// Key-value variables for constructing the error message.
    std::optional<std::map<std::string, std::string>> message_variables;
    /// MFA session token required to complete multi-factor authentication.
    std::optional<std::string> mfa_token;
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
    /// Number of backup codes remaining for MFA recovery.
    std::optional<int32_t> remaining_backup_code_count;
    std::optional<models::OauthmodelUserBan> user_ban;
};
/// Account progression details showing identity and platform status.
struct ModelAccountProgressionInfo {
    /// Display name of the account.
    std::optional<std::string> display_name;
    /// Email address of the account.
    std::optional<std::string> email;
    /// For headlessAccount: list of all namespaces from this headless account. For currentAccount: list of all namespaces that conflict with headlessAccount
    std::vector<std::string> linked_games;
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
    /// Progression data of each game account
    std::optional<std::vector<models::ModelProgressionInfo>> progressions;
    /// Unique display name distinct across the namespace.
    std::optional<std::string> unique_display_name;
    /// Login username of the account.
    std::optional<std::string> user_name;
};
/// List of client permission sets.
struct ClientmodelListClientPermissionSet {
    /// List of permission set entries.
    std::vector<models::AccountcommonClientPermissionSet> client_permissions;
};
/// Request to upsert a list of permission modules.
struct ClientmodelListUpsertModulesRequest {
    /// Permission modules to upsert.
    std::vector<models::ClientmodelPermissionSetUpsertRequest> modules;
};
/// Batch update request for OAuth clients.
struct ClientmodelClientsUpdateRequest {
    /// Required and max count is 50
    std::vector<std::string> client_ids;
    models::ClientmodelClientUpdateV3Request client_update_request;
};
/// List of OAuth client entries.
struct ClientmodelClientsV3Response {
    /// List of OAuth client details.
    std::vector<models::ClientmodelClientV3Response> data;
    models::AccountcommonPagination paging;
};
/// List of registered platform SSO domains.
struct ModelPlatformDomainResponse {
    /// Registered SSO domain entries.
    std::vector<models::AccountcommonRegisteredDomain> registered_domains;
};
/// Platform credentials and endpoints for a third-party login integration.
struct ModelThirdPartyLoginPlatformCredentialRequest {
    /// Assertion Consumer Service URL where the identity provider redirects with its authentication response.
    std::string acsurl;
    /// AWS region where the Cognito user pool resides.
    std::string aws_cognito_region;
    /// AWSCognitoUserPool is aws cognito user pool id
    std::string aws_cognito_user_pool;
    /// Allowed clients that can show this login method
    std::optional<std::vector<std::string>> allowed_clients;
    /// Application ID registered with the third-party platform.
    std::string app_id;
    /// Allowlist of platform application IDs permitted to authenticate into this namespace. Accepted only for a platform that authenticates its ticket against an application ID, which today means steam alone, and only while EnableMultipleAppIds is true - where it must be non-empty and must contain AppId.
    std::optional<std::vector<std::string>> app_ids;
    /// Authorization URL for obtaining an authorization code from the third-party platform.
    std::string authorization_endpoint;
    /// OAuth client ID for the third-party platform.
    std::string client_id;
    /// Specify which string fields need set empty value.
    std::optional<std::vector<std::string>> empty_str_field_list;
    /// Whether this credential accepts more than one platform application ID. Can be enabled only for a platform that authenticates its ticket against one, which today means steam alone. While false the namespace authenticates against AppId alone.
    std::optional<bool> enable_multiple_app_ids;
    /// A flag indicates whether enable server license validation
    std::optional<bool> enable_server_license_validation;
    /// Deployment environment for the platform integration.
    std::string environment;
    /// Arbitrary JSON metadata. Not interpreted by IAM and has no schema; max 5120 bytes once serialized, otherwise 400. Replaces the stored object entirely: omit to leave it unchanged, send {} to clear it. To change one key, read the credential first and send the merged object back, otherwise keys written by another client are dropped. Example: {'appIdNames':{'480':'Main','730':'Demo'}}
    std::optional<std::map<std::string, nlohmann::json>> ext;
    /// URL of the identity provider federation metadata used to establish a trust relationship.
    std::string federation_metadata_url;
    /// Whether this integration uses the generic OAuth/OpenID Connect flow.
    bool generic_oauth_flow;
    /// A flag indicates whether need to include puid in access token claim
    std::optional<bool> include_puid;
    /// Whether this platform integration is currently active.
    std::optional<bool> is_active;
    /// Issuer of 3rd party identity provider. Used for generic oauth flow.
    std::string issuer;
    /// JWKS URL for validating the third-party user ID token.
    std::string jwks_endpoint;
    /// Apple key id
    std::string key_id;
    /// Login method logo url
    std::optional<std::string> logo_url;
    /// JSON object containing credentials for Netflix platform integration.
    models::AccountcommonNetflixCertificates netflix_certificates;
    /// Organization ID for the third-party platform account.
    std::string organization_id;
    /// Display name of the third-party platform.
    std::string platform_name;
    /// Private key used to decrypt JWT token
    std::optional<std::string> private_key;
    /// URI to redirect the user to after third-party authentication.
    std::string redirect_uri;
    /// Domains allowed to create users and grant roles.
    std::vector<models::AccountcommonRegisteredDomain> registered_domains;
    /// Xbox relying party
    std::optional<std::string> relying_party;
    /// Sandbox environment identifier for the platform integration.
    std::optional<std::string> sandbox_id;
    /// Client secret for authenticating with the third-party platform.
    std::string secret;
    /// Apple team id
    std::string team_id;
    /// Token type used to authenticate the third-party user in the generic OAuth flow. Valid values: idToken, code, bearerToken.
    std::string token_authentication_type;
    /// JSON object mapping how to retrieve values from ID token claims or userinfo responses. Allowed fields: userIdentity, name, email, avatarUrl.
    std::optional<std::map<std::string, std::string>> token_claims_mapping;
    /// URL used to exchange an authorization code for a token.
    std::string token_endpoint;
    /// URL used to retrieve the third-party user profile using their access token.
    std::string user_info_endpoint;
    /// HTTP method used to call the user info URL.
    std::string user_info_http_method;
    /// Google Admin Console service account key for Google Workspace integration.
    std::optional<std::string> google_admin_console_key;
    /// Scopes for generic OAuth Authorization code flow. Default is [openid, profile, email]
    std::optional<std::vector<std::string>> scopes;
};
/// Platform credentials and endpoints for a third-party login integration.
struct ModelThirdPartyLoginPlatformCredentialResponse {
    /// Assertion Consumer Service URL where the identity provider redirects with its authentication response.
    std::string acsurl;
    /// AWS region where the Cognito user pool resides.
    std::string aws_cognito_region;
    /// AWSCognitoUserPool is aws cognito user pool id
    std::string aws_cognito_user_pool;
    /// Allowed clients that can show this login method
    std::optional<std::vector<std::string>> allowed_clients;
    /// Application ID registered with the third-party platform.
    std::string app_id;
    /// Allowlist of platform application IDs permitted to authenticate into this namespace, honoured only while EnableMultipleAppIds is true. Set only for a platform that authenticates its ticket against an application ID, which today means steam alone.
    std::optional<std::vector<std::string>> app_ids;
    /// Authorization URL for obtaining an authorization code from the third-party platform.
    std::optional<std::string> authorization_endpoint;
    /// OAuth client ID for the third-party platform.
    std::string client_id;
    /// Whether this credential accepts more than one platform application ID. Only a platform that authenticates its ticket against one can enable it, which today means steam alone.
    bool enable_multiple_app_ids;
    /// A flag indicates whether enable server license validation, only available on ps5, ps4, xbl
    bool enable_server_license_validation;
    /// Deployment environment for the platform integration.
    std::string environment;
    /// Arbitrary JSON metadata, returned as stored and omitted when never set. Not interpreted by IAM and has no schema; may contain keys written by other clients, so check presence and type before reading. Example: {'appIdNames':{'480':'Main','730':'Demo'}}
    std::optional<std::map<std::string, nlohmann::json>> ext;
    /// URL of the identity provider federation metadata used to establish a trust relationship.
    std::string federation_metadata_url;
    /// Whether this integration uses the generic OAuth/OpenID Connect flow.
    bool generic_oauth_flow;
    /// A flag indicates whether need to include puid in access token claim
    std::optional<bool> include_puid;
    /// Whether this platform integration is currently active.
    bool is_active;
    /// Issuer of 3rd party identity provider. Used for generic oauth flow.
    std::string issuer;
    /// JWKS URL for validating the third-party user ID token.
    std::string jwks_endpoint;
    /// Key identifier used for token signing.
    std::string key_id;
    /// Login method logo url
    std::optional<std::string> logo_url;
    /// Namespace the integration belongs to.
    std::string namespace_;
    /// JSON object containing credentials for Netflix platform integration.
    std::optional<models::AccountcommonNetflixCertificates> netflix_certificates;
    /// Organization ID for the third-party platform account.
    std::string organization_id;
    /// Third-party platform identifier.
    std::string platform_id;
    /// Display name of the third-party platform.
    std::string platform_name;
    /// Private key used to decrypt JWT token
    std::optional<std::string> private_key;
    /// URI to redirect the user to after third-party authentication.
    std::string redirect_uri;
    /// Xbox relying party
    std::optional<std::string> relying_party;
    /// Sandbox environment identifier for the platform integration.
    std::optional<std::string> sandbox_id;
    /// Client secret for authenticating with the third-party platform.
    std::string secret;
    /// Team ID for Apple developer account integration.
    std::string team_id;
    /// Token type used to authenticate the third-party user in the generic OAuth flow. Valid values: idToken, code, bearerToken.
    std::string token_authentication_type;
    /// JSON object mapping how to retrieve values from ID token claims or userinfo responses for the generic OAuth flow.
    std::optional<std::map<std::string, std::string>> token_claims_mapping;
    /// URL used to exchange an authorization code for a token.
    std::optional<std::string> token_endpoint;
    /// URL used to retrieve the third-party user profile using their access token.
    std::optional<std::string> user_info_endpoint;
    /// HTTP method used to call the user info URL.
    std::optional<std::string> user_info_http_method;
    /// Domains allowed to create users and grant roles.
    std::optional<std::vector<models::AccountcommonRegisteredDomain>> registered_domains;
    /// Scopes for generic OAuth Authorization code flow
    std::optional<std::vector<std::string>> scopes;
};
/// Input validation rules and version.
struct ModelInputValidationsResponse {
    /// List of input validation configurations.
    std::vector<models::ModelInputValidationData> data;
    bool from_default;
    /// Validation rule set version.
    int32_t version;
};
/// Public input validation rules and version.
struct ModelInputValidationsPublicResponse {
    /// List of input validation configurations.
    std::vector<models::ModelInputValidationDataPublic> data;
    /// Validation rule set version.
    int32_t version;
};
/// Error response for conflicts caused by a prior platform account link conflict.
struct RestErrorResponseWithConflictedUserPlatformAccounts {
    /// AccelByte numeric error code identifying the error type.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
    std::optional<models::AccountcommonConflictedUserPlatformAccounts> message_variables;
    /// Previously linked platform account. Present when error code 10200 occurs and the user attempted to link a different account on the same platform.
    std::optional<models::AccountcommonPlatformLinkingHistory> previous_linked_platform_account;
};
/// List of available client templates.
struct ClientmodelListTemplatesResponse {
    /// List of client template entries.
    std::vector<models::ClientmodelClientTemplate> client_templates;
};
/// Platform link conflict details for a headless account.
struct ModelGetLinkHeadlessAccountConflictResponse {
    /// Linked account details for the current user. Present when there is no platform link conflict and the platform is not already linked.
    std::optional<models::ModelAccountProgressionInfo> current_account;
    /// Headless account details involved in the link attempt. Present when there is no platform link conflict and the platform is not already linked.
    std::optional<models::ModelAccountProgressionInfo> headless_account;
    /// If full account already linked to this platform
    bool platform_already_linked;
    /// Third-party platform identifier.
    std::string platform_id;
    /// If linked to this platform's other account
    bool platform_link_conflict;
};
struct ModelLinkRequestResponse {
    std::string client_id;
    std::optional<std::string> conflict_publisher_user_id;
    std::optional<std::vector<std::string>> conflict_user_linked_games;
    std::optional<std::vector<std::string>> current_user_linked_games;
    std::optional<models::RestErrorResponseWithConflictedUserPlatformAccounts> error;
    std::optional<int32_t> expiration;
    std::string namespace_;
    std::map<std::string, nlohmann::json> payload;
    std::optional<std::string> platform_display_name;
    std::optional<std::string> platform_id;
    std::optional<std::string> platform_user_id;
    std::string redirect_uri;
    std::string request_id;
    /// Enum: SUCCESS, PENDING, FAILED
    std::string status;
    std::optional<std::string> user_id;
};
struct ModelReAuthRequest {
    /// OAuth client ID associated with the link request.
    std::string client_id;
    /// User ID of the conflicting publisher account.
    std::optional<std::string> conflict_publisher_user_id;
    /// Games linked to the conflicting user account.
    std::optional<std::vector<std::string>> conflict_user_linked_games;
    /// Games linked to the current user account.
    std::optional<std::vector<std::string>> current_user_linked_games;
    std::optional<models::RestErrorResponseWithConflictedUserPlatformAccounts> error;
    /// Link request lifetime in seconds.
    std::optional<int32_t> expiration;
    /// Namespace the link request belongs to.
    std::string namespace_;
    /// Name of the linking operation.
    std::string operation_name;
    /// Supplemental data for the link request.
    std::map<std::string, nlohmann::json> payload;
    /// User display name on the third-party platform.
    std::optional<std::string> platform_display_name;
    /// Third-party platform identifier.
    std::optional<std::string> platform_id;
    /// User identifier on the third-party platform.
    std::optional<std::string> platform_user_id;
    /// Redirect URI used after the linking flow completes.
    std::string redirect_uri;
    /// OAuth refresh token for the linked session.
    std::optional<std::string> refresh_token;
    /// Unique identifier for this link request.
    std::string request_id;
    /// Current status of the link request.
    std::string status;
    /// AccelByte user ID initiating the link.
    std::optional<std::string> user_id;
};
struct ModelWebReauthProcessResponse {
    /// Populated only for operation=GDPR, when it succeeded and the service returns the token too (GDPR_TOKEN_RESPONSE_ENABLED). The short-lived gdpr_token, to send in the GDPR-Token header of the headless GDPR requests when the browser does not send the gdpr_token cookie.
    std::optional<std::string> gdpr_token;
    /// Populated only for operation=LINK. Contains platform linking details.
    std::optional<models::ModelLinkRequestResponse> link_response;
    /// Operation type for this re-auth request. Enum: LINK, GDPR
    std::string operation;
    /// Enum: SUCCESS, PENDING, FAILED
    std::string status;
};

inline void from_json(nlohmann::json const& j, ValidationDescription& o)
{
    if (j.contains("language") && !j.at("language").is_null())
        j.at("language").get_to(o.language);
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
}
inline void to_json(nlohmann::json& j, ValidationDescription const& o)
{
    j = nlohmann::json{
        {"language", o.language},
        {"message", o.message}};
}
inline void from_json(nlohmann::json const& j, AccountUserActiveBanResponse& o)
{
    if (j.contains("ban") && !j.at("ban").is_null())
        j.at("ban").get_to(o.ban);
    if (j.contains("banId") && !j.at("banId").is_null())
        j.at("banId").get_to(o.ban_id);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
}
inline void to_json(nlohmann::json& j, AccountUserActiveBanResponse const& o)
{
    j = nlohmann::json{
        {"ban", o.ban},
        {"banId", o.ban_id},
        {"endDate", o.end_date}};
}
inline void from_json(nlohmann::json const& j, AccountUserPermissionsResponse& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
    if (j.contains("schedAction") && !j.at("schedAction").is_null())
        o.sched_action = j.at("schedAction").get<int32_t>();
    if (j.contains("schedCron") && !j.at("schedCron").is_null())
        o.sched_cron = j.at("schedCron").get<std::string>();
    if (j.contains("schedRange") && !j.at("schedRange").is_null())
        o.sched_range = j.at("schedRange").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, AccountUserPermissionsResponse const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resource", o.resource}};
    if (o.sched_action.has_value())
        j["schedAction"] = o.sched_action.value();
    if (o.sched_cron.has_value())
        j["schedCron"] = o.sched_cron.value();
    if (o.sched_range.has_value())
        j["schedRange"] = o.sched_range.value();
}
inline void from_json(nlohmann::json const& j, AccountCreateTestUserResponse& o)
{
    if (j.contains("authType") && !j.at("authType").is_null())
        j.at("authType").get_to(o.auth_type);
    if (j.contains("country") && !j.at("country").is_null())
        j.at("country").get_to(o.country);
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        j.at("dateOfBirth").get_to(o.date_of_birth);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
    if (j.contains("verified") && !j.at("verified").is_null())
        j.at("verified").get_to(o.verified);
}
inline void to_json(nlohmann::json& j, AccountCreateTestUserResponse const& o)
{
    j = nlohmann::json{
        {"authType", o.auth_type},
        {"country", o.country},
        {"dateOfBirth", o.date_of_birth},
        {"displayName", o.display_name},
        {"emailAddress", o.email_address},
        {"namespace", o.namespace_},
        {"password", o.password},
        {"userId", o.user_id},
        {"username", o.username},
        {"verified", o.verified}};
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, AccountCreateUserResponse& o)
{
    if (j.contains("authType") && !j.at("authType").is_null())
        j.at("authType").get_to(o.auth_type);
    if (j.contains("country") && !j.at("country").is_null())
        j.at("country").get_to(o.country);
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        j.at("dateOfBirth").get_to(o.date_of_birth);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, AccountCreateUserResponse const& o)
{
    j = nlohmann::json{
        {"authType", o.auth_type},
        {"country", o.country},
        {"dateOfBirth", o.date_of_birth},
        {"displayName", o.display_name},
        {"emailAddress", o.email_address},
        {"namespace", o.namespace_},
        {"userId", o.user_id},
        {"username", o.username}};
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, AccountUpgradeHeadlessAccountRequest& o)
{
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, AccountUpgradeHeadlessAccountRequest const& o)
{
    j = nlohmann::json{
        {"emailAddress", o.email_address},
        {"password", o.password},
        {"username", o.username}};
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, AccountUpgradeHeadlessAccountWithVerificationCodeRequest& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("country") && !j.at("country").is_null())
        o.country = j.at("country").get<std::string>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("reachMinimumAge") && !j.at("reachMinimumAge").is_null())
        o.reach_minimum_age = j.at("reachMinimumAge").get<bool>();
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
    if (j.contains("validateOnly") && !j.at("validateOnly").is_null())
        o.validate_only = j.at("validateOnly").get<bool>();
}
inline void to_json(nlohmann::json& j, AccountUpgradeHeadlessAccountWithVerificationCodeRequest const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"emailAddress", o.email_address},
        {"password", o.password},
        {"username", o.username}};
    if (o.country.has_value())
        j["country"] = o.country.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.reach_minimum_age.has_value())
        j["reachMinimumAge"] = o.reach_minimum_age.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.validate_only.has_value())
        j["validateOnly"] = o.validate_only.value();
}
inline void from_json(nlohmann::json const& j, AccountUserInfo& o)
{
    if (j.contains("country") && !j.at("country").is_null())
        o.country = j.at("country").get<std::string>();
}
inline void to_json(nlohmann::json& j, AccountUserInfo const& o)
{
    j = nlohmann::json{};
    if (o.country.has_value())
        j["country"] = o.country.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonAllowedPermission& o)
{
    if (j.contains("allowedActions") && !j.at("allowedActions").is_null())
        j.at("allowedActions").get_to(o.allowed_actions);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
}
inline void to_json(nlohmann::json& j, AccountcommonAllowedPermission const& o)
{
    j = nlohmann::json{
        {"allowedActions", o.allowed_actions},
        {"resource", o.resource}};
}
inline void from_json(nlohmann::json const& j, AccountcommonAvatarConfig& o)
{
    if (j.contains("allowedPrefixes") && !j.at("allowedPrefixes").is_null())
        j.at("allowedPrefixes").get_to(o.allowed_prefixes);
    if (j.contains("preferRegex") && !j.at("preferRegex").is_null())
        j.at("preferRegex").get_to(o.prefer_regex);
    if (j.contains("regex") && !j.at("regex").is_null())
        j.at("regex").get_to(o.regex);
}
inline void to_json(nlohmann::json& j, AccountcommonAvatarConfig const& o)
{
    j = nlohmann::json{
        {"allowedPrefixes", o.allowed_prefixes},
        {"preferRegex", o.prefer_regex},
        {"regex", o.regex}};
}
inline void from_json(nlohmann::json const& j, AccountcommonBanReason& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
}
inline void to_json(nlohmann::json& j, AccountcommonBanReason const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"reason", o.reason}};
}
inline void from_json(nlohmann::json const& j, AccountcommonBannedBy& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, AccountcommonBannedBy const& o)
{
    j = nlohmann::json{
        {"displayName", o.display_name},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, AccountcommonClientPermission& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
}
inline void to_json(nlohmann::json& j, AccountcommonClientPermission const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resource", o.resource}};
}
inline void from_json(nlohmann::json const& j, AccountcommonClientSelectedGroup& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("selectedActions") && !j.at("selectedActions").is_null())
        j.at("selectedActions").get_to(o.selected_actions);
}
inline void to_json(nlohmann::json& j, AccountcommonClientSelectedGroup const& o)
{
    j = nlohmann::json{
        {"groupId", o.group_id},
        {"selectedActions", o.selected_actions}};
}
inline void from_json(nlohmann::json const& j, AccountcommonDescription& o)
{
    if (j.contains("en-US") && !j.at("en-US").is_null())
        j.at("en-US").get_to(o.en_us);
    if (j.contains("zh-CN") && !j.at("zh-CN").is_null())
        j.at("zh-CN").get_to(o.zh_cn);
}
inline void to_json(nlohmann::json& j, AccountcommonDescription const& o)
{
    j = nlohmann::json{
        {"en-US", o.en_us},
        {"zh-CN", o.zh_cn}};
}
inline void from_json(nlohmann::json const& j, AccountcommonGroupAndRoleMappingForPatch& o)
{
    if (j.contains("assignNamespaces") && !j.at("assignNamespaces").is_null())
        o.assign_namespaces = j.at("assignNamespaces").get<std::vector<std::string>>();
    if (j.contains("group") && !j.at("group").is_null())
        j.at("group").get_to(o.group);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        o.role_id = j.at("roleId").get<std::string>();
}
inline void to_json(nlohmann::json& j, AccountcommonGroupAndRoleMappingForPatch const& o)
{
    j = nlohmann::json{
        {"group", o.group}};
    if (o.assign_namespaces.has_value())
        j["assignNamespaces"] = o.assign_namespaces.value();
    if (o.role_id.has_value())
        j["roleId"] = o.role_id.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonGroupAndRoleMappingForUpdate& o)
{
    if (j.contains("assignNamespaces") && !j.at("assignNamespaces").is_null())
        o.assign_namespaces = j.at("assignNamespaces").get<std::vector<std::string>>();
    if (j.contains("group") && !j.at("group").is_null())
        j.at("group").get_to(o.group);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
}
inline void to_json(nlohmann::json& j, AccountcommonGroupAndRoleMappingForUpdate const& o)
{
    j = nlohmann::json{
        {"group", o.group},
        {"roleId", o.role_id}};
    if (o.assign_namespaces.has_value())
        j["assignNamespaces"] = o.assign_namespaces.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonInputValidationDescription& o)
{
    if (j.contains("language") && !j.at("language").is_null())
        j.at("language").get_to(o.language);
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
}
inline void to_json(nlohmann::json& j, AccountcommonInputValidationDescription const& o)
{
    j = nlohmann::json{
        {"language", o.language},
        {"message", o.message}};
}
inline void from_json(nlohmann::json const& j, AccountcommonJWTBan& o)
{
    if (j.contains("ban") && !j.at("ban").is_null())
        j.at("ban").get_to(o.ban);
    if (j.contains("disabledDate") && !j.at("disabledDate").is_null())
        o.disabled_date = j.at("disabledDate").get<std::string>();
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
    if (j.contains("targetedNamespace") && !j.at("targetedNamespace").is_null())
        j.at("targetedNamespace").get_to(o.targeted_namespace);
}
inline void to_json(nlohmann::json& j, AccountcommonJWTBan const& o)
{
    j = nlohmann::json{
        {"ban", o.ban},
        {"enabled", o.enabled},
        {"endDate", o.end_date},
        {"targetedNamespace", o.targeted_namespace}};
    if (o.disabled_date.has_value())
        j["disabledDate"] = o.disabled_date.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonNamespaceRole& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
}
inline void to_json(nlohmann::json& j, AccountcommonNamespaceRole const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"roleId", o.role_id}};
}
inline void from_json(nlohmann::json const& j, AccountcommonNetflixCertificates& o)
{
    if (j.contains("encryptedPrivateKey") && !j.at("encryptedPrivateKey").is_null())
        j.at("encryptedPrivateKey").get_to(o.encrypted_private_key);
    if (j.contains("encryptedPrivateKeyName") && !j.at("encryptedPrivateKeyName").is_null())
        j.at("encryptedPrivateKeyName").get_to(o.encrypted_private_key_name);
    if (j.contains("publicCertificate") && !j.at("publicCertificate").is_null())
        j.at("publicCertificate").get_to(o.public_certificate);
    if (j.contains("publicCertificateName") && !j.at("publicCertificateName").is_null())
        j.at("publicCertificateName").get_to(o.public_certificate_name);
    if (j.contains("rootCertificate") && !j.at("rootCertificate").is_null())
        j.at("rootCertificate").get_to(o.root_certificate);
    if (j.contains("rootCertificateName") && !j.at("rootCertificateName").is_null())
        j.at("rootCertificateName").get_to(o.root_certificate_name);
}
inline void to_json(nlohmann::json& j, AccountcommonNetflixCertificates const& o)
{
    j = nlohmann::json{
        {"encryptedPrivateKey", o.encrypted_private_key},
        {"encryptedPrivateKeyName", o.encrypted_private_key_name},
        {"publicCertificate", o.public_certificate},
        {"publicCertificateName", o.public_certificate_name},
        {"rootCertificate", o.root_certificate},
        {"rootCertificateName", o.root_certificate_name}};
}
inline void from_json(nlohmann::json const& j, AccountcommonOverrideRolePermission& o)
{
    if (j.contains("actions") && !j.at("actions").is_null())
        j.at("actions").get_to(o.actions);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
}
inline void to_json(nlohmann::json& j, AccountcommonOverrideRolePermission const& o)
{
    j = nlohmann::json{
        {"actions", o.actions},
        {"resource", o.resource}};
}
inline void from_json(nlohmann::json const& j, AccountcommonPagination& o)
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
inline void to_json(nlohmann::json& j, AccountcommonPagination const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, AccountcommonPaginationV1& o)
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
inline void to_json(nlohmann::json& j, AccountcommonPaginationV1 const& o)
{
    j = nlohmann::json{
        {"First", o.first},
        {"Last", o.last},
        {"Next", o.next},
        {"Previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, AccountcommonPermission& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
    if (j.contains("schedAction") && !j.at("schedAction").is_null())
        o.sched_action = j.at("schedAction").get<int32_t>();
    if (j.contains("schedCron") && !j.at("schedCron").is_null())
        o.sched_cron = j.at("schedCron").get<std::string>();
    if (j.contains("schedRange") && !j.at("schedRange").is_null())
        o.sched_range = j.at("schedRange").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, AccountcommonPermission const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resource", o.resource}};
    if (o.sched_action.has_value())
        j["schedAction"] = o.sched_action.value();
    if (o.sched_cron.has_value())
        j["schedCron"] = o.sched_cron.value();
    if (o.sched_range.has_value())
        j["schedRange"] = o.sched_range.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonPermissionV1& o)
{
    if (j.contains("Action") && !j.at("Action").is_null())
        j.at("Action").get_to(o.action);
    if (j.contains("Resource") && !j.at("Resource").is_null())
        j.at("Resource").get_to(o.resource);
    if (j.contains("SchedAction") && !j.at("SchedAction").is_null())
        o.sched_action = j.at("SchedAction").get<int32_t>();
    if (j.contains("SchedCron") && !j.at("SchedCron").is_null())
        o.sched_cron = j.at("SchedCron").get<std::string>();
    if (j.contains("SchedRange") && !j.at("SchedRange").is_null())
        o.sched_range = j.at("SchedRange").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, AccountcommonPermissionV1 const& o)
{
    j = nlohmann::json{
        {"Action", o.action},
        {"Resource", o.resource}};
    if (o.sched_action.has_value())
        j["SchedAction"] = o.sched_action.value();
    if (o.sched_cron.has_value())
        j["SchedCron"] = o.sched_cron.value();
    if (o.sched_range.has_value())
        j["SchedRange"] = o.sched_range.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonPlatformAccount& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        j.at("platformUserId").get_to(o.platform_user_id);
}
inline void to_json(nlohmann::json& j, AccountcommonPlatformAccount const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"platformUserId", o.platform_user_id}};
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonPlatformLinkingHistory& o)
{
    if (j.contains("platformDisplayName") && !j.at("platformDisplayName").is_null())
        j.at("platformDisplayName").get_to(o.platform_display_name);
    if (j.contains("platformID") && !j.at("platformID").is_null())
        j.at("platformID").get_to(o.platform_id);
    if (j.contains("platformUserID") && !j.at("platformUserID").is_null())
        j.at("platformUserID").get_to(o.platform_user_id);
}
inline void to_json(nlohmann::json& j, AccountcommonPlatformLinkingHistory const& o)
{
    j = nlohmann::json{
        {"platformDisplayName", o.platform_display_name},
        {"platformID", o.platform_id},
        {"platformUserID", o.platform_user_id}};
}
inline void from_json(nlohmann::json const& j, AccountcommonPlatformUserInformation& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("linkedAt") && !j.at("linkedAt").is_null())
        j.at("linkedAt").get_to(o.linked_at);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        j.at("platformUserId").get_to(o.platform_user_id);
    if (j.contains("xboxUserId") && !j.at("xboxUserId").is_null())
        o.xbox_user_id = j.at("xboxUserId").get<std::string>();
}
inline void to_json(nlohmann::json& j, AccountcommonPlatformUserInformation const& o)
{
    j = nlohmann::json{
        {"linkedAt", o.linked_at},
        {"namespace", o.namespace_},
        {"platformId", o.platform_id},
        {"platformUserId", o.platform_user_id}};
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.xbox_user_id.has_value())
        j["xboxUserId"] = o.xbox_user_id.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonProfileUpdateConfig& o)
{
    if (j.contains("minimumAllowedInterval") && !j.at("minimumAllowedInterval").is_null())
        o.minimum_allowed_interval = j.at("minimumAllowedInterval").get<int64_t>();
}
inline void to_json(nlohmann::json& j, AccountcommonProfileUpdateConfig const& o)
{
    j = nlohmann::json{};
    if (o.minimum_allowed_interval.has_value())
        j["minimumAllowedInterval"] = o.minimum_allowed_interval.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonQueryCursor& o)
{
    if (j.contains("cursorTime") && !j.at("cursorTime").is_null())
        j.at("cursorTime").get_to(o.cursor_time);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, AccountcommonQueryCursor const& o)
{
    j = nlohmann::json{
        {"cursorTime", o.cursor_time},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, AccountcommonRoleManager& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, AccountcommonRoleManager const& o)
{
    j = nlohmann::json{
        {"displayName", o.display_name},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, AccountcommonRoleMember& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, AccountcommonRoleMember const& o)
{
    j = nlohmann::json{
        {"displayName", o.display_name},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, AccountcommonSimpleUserPlatformInfo& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("linkedAt") && !j.at("linkedAt").is_null())
        j.at("linkedAt").get_to(o.linked_at);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("originNamespace") && !j.at("originNamespace").is_null())
        j.at("originNamespace").get_to(o.origin_namespace);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
}
inline void to_json(nlohmann::json& j, AccountcommonSimpleUserPlatformInfo const& o)
{
    j = nlohmann::json{
        {"linkedAt", o.linked_at},
        {"namespace", o.namespace_},
        {"originNamespace", o.origin_namespace}};
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonStudioDomainSSOResponse& o)
{
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("roleNamespaces") && !j.at("roleNamespaces").is_null())
        j.at("roleNamespaces").get_to(o.role_namespaces);
}
inline void to_json(nlohmann::json& j, AccountcommonStudioDomainSSOResponse const& o)
{
    j = nlohmann::json{
        {"platformId", o.platform_id},
        {"roleId", o.role_id},
        {"roleNamespaces", o.role_namespaces}};
}
inline void from_json(nlohmann::json const& j, AccountcommonStudioSSODomainResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("domain") && !j.at("domain").is_null())
        j.at("domain").get_to(o.domain);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("roleNamespaces") && !j.at("roleNamespaces").is_null())
        j.at("roleNamespaces").get_to(o.role_namespaces);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, AccountcommonStudioSSODomainResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"domain", o.domain},
        {"platformId", o.platform_id},
        {"roleId", o.role_id},
        {"roleNamespaces", o.role_namespaces},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, AccountcommonTagResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("tagName") && !j.at("tagName").is_null())
        j.at("tagName").get_to(o.tag_name);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, AccountcommonTagResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"tagName", o.tag_name},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, AccountcommonUserLinkedPlatform& o)
{
    if (j.contains("accountGroup") && !j.at("accountGroup").is_null())
        j.at("accountGroup").get_to(o.account_group);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("linkedAt") && !j.at("linkedAt").is_null())
        j.at("linkedAt").get_to(o.linked_at);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("originNamespace") && !j.at("originNamespace").is_null())
        j.at("originNamespace").get_to(o.origin_namespace);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        o.platform_user_id = j.at("platformUserId").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("xuid") && !j.at("xuid").is_null())
        o.xuid = j.at("xuid").get<std::string>();
}
inline void to_json(nlohmann::json& j, AccountcommonUserLinkedPlatform const& o)
{
    j = nlohmann::json{
        {"accountGroup", o.account_group},
        {"linkedAt", o.linked_at},
        {"namespace", o.namespace_},
        {"originNamespace", o.origin_namespace},
        {"userId", o.user_id}};
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
    if (o.platform_user_id.has_value())
        j["platformUserId"] = o.platform_user_id.value();
    if (o.xuid.has_value())
        j["xuid"] = o.xuid.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonUserPlatformInfo& o)
{
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        j.at("platformUserId").get_to(o.platform_user_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, AccountcommonUserPlatformInfo const& o)
{
    j = nlohmann::json{
        {"platformId", o.platform_id},
        {"platformUserId", o.platform_user_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, BloomFilterJSON& o)
{
    if (j.contains("bits") && !j.at("bits").is_null())
        j.at("bits").get_to(o.bits);
    if (j.contains("k") && !j.at("k").is_null())
        j.at("k").get_to(o.k);
    if (j.contains("m") && !j.at("m").is_null())
        j.at("m").get_to(o.m);
}
inline void to_json(nlohmann::json& j, BloomFilterJSON const& o)
{
    j = nlohmann::json{
        {"bits", o.bits},
        {"k", o.k},
        {"m", o.m}};
}
inline void from_json(nlohmann::json const& j, ClientmodelModulePackage& o)
{
    if (j.contains("moduleId") && !j.at("moduleId").is_null())
        j.at("moduleId").get_to(o.module_id);
    if (j.contains("package") && !j.at("package").is_null())
        j.at("package").get_to(o.package);
}
inline void to_json(nlohmann::json& j, ClientmodelModulePackage const& o)
{
    j = nlohmann::json{
        {"moduleId", o.module_id},
        {"package", o.package}};
}
inline void from_json(nlohmann::json const& j, ClientmodelPermissionSetDeleteGroupRequest& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        o.group_id = j.at("groupId").get<std::string>();
    if (j.contains("moduleId") && !j.at("moduleId").is_null())
        j.at("moduleId").get_to(o.module_id);
}
inline void to_json(nlohmann::json& j, ClientmodelPermissionSetDeleteGroupRequest const& o)
{
    j = nlohmann::json{
        {"moduleId", o.module_id}};
    if (o.group_id.has_value())
        j["groupId"] = o.group_id.value();
}
inline void from_json(nlohmann::json const& j, ClientmodelV3ClientUpdateSecretRequest& o)
{
    if (j.contains("newSecret") && !j.at("newSecret").is_null())
        j.at("newSecret").get_to(o.new_secret);
}
inline void to_json(nlohmann::json& j, ClientmodelV3ClientUpdateSecretRequest const& o)
{
    j = nlohmann::json{
        {"newSecret", o.new_secret}};
}
inline void from_json(nlohmann::json const& j, LegalAcceptedPoliciesRequest& o)
{
    if (j.contains("isAccepted") && !j.at("isAccepted").is_null())
        j.at("isAccepted").get_to(o.is_accepted);
    if (j.contains("localizedPolicyVersionId") && !j.at("localizedPolicyVersionId").is_null())
        j.at("localizedPolicyVersionId").get_to(o.localized_policy_version_id);
    if (j.contains("policyId") && !j.at("policyId").is_null())
        j.at("policyId").get_to(o.policy_id);
    if (j.contains("policyVersionId") && !j.at("policyVersionId").is_null())
        j.at("policyVersionId").get_to(o.policy_version_id);
}
inline void to_json(nlohmann::json& j, LegalAcceptedPoliciesRequest const& o)
{
    j = nlohmann::json{
        {"isAccepted", o.is_accepted},
        {"localizedPolicyVersionId", o.localized_policy_version_id},
        {"policyId", o.policy_id},
        {"policyVersionId", o.policy_version_id}};
}
inline void from_json(nlohmann::json const& j, ModelAddUserRoleV4Request& o)
{
    if (j.contains("assignedNamespaces") && !j.at("assignedNamespaces").is_null())
        j.at("assignedNamespaces").get_to(o.assigned_namespaces);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
}
inline void to_json(nlohmann::json& j, ModelAddUserRoleV4Request const& o)
{
    j = nlohmann::json{
        {"assignedNamespaces", o.assigned_namespaces},
        {"roleId", o.role_id}};
}
inline void from_json(nlohmann::json const& j, ModelAdminBulkUserRequest& o)
{
    if (j.contains("findByPublisherNamespace") && !j.at("findByPublisherNamespace").is_null())
        o.find_by_publisher_namespace = j.at("findByPublisherNamespace").get<bool>();
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelAdminBulkUserRequest const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
    if (o.find_by_publisher_namespace.has_value())
        j["findByPublisherNamespace"] = o.find_by_publisher_namespace.value();
}
inline void from_json(nlohmann::json const& j, ModelAgeRestrictionRequest& o)
{
    if (j.contains("ageRestriction") && !j.at("ageRestriction").is_null())
        j.at("ageRestriction").get_to(o.age_restriction);
    if (j.contains("enable") && !j.at("enable").is_null())
        j.at("enable").get_to(o.enable);
}
inline void to_json(nlohmann::json& j, ModelAgeRestrictionRequest const& o)
{
    j = nlohmann::json{
        {"ageRestriction", o.age_restriction},
        {"enable", o.enable}};
}
inline void from_json(nlohmann::json const& j, ModelAgeRestrictionResponse& o)
{
    if (j.contains("ageRestriction") && !j.at("ageRestriction").is_null())
        j.at("ageRestriction").get_to(o.age_restriction);
    if (j.contains("enable") && !j.at("enable").is_null())
        j.at("enable").get_to(o.enable);
}
inline void to_json(nlohmann::json& j, ModelAgeRestrictionResponse const& o)
{
    j = nlohmann::json{
        {"ageRestriction", o.age_restriction},
        {"enable", o.enable}};
}
inline void from_json(nlohmann::json const& j, ModelAssignUserV4Request& o)
{
    if (j.contains("assignedNamespaces") && !j.at("assignedNamespaces").is_null())
        j.at("assignedNamespaces").get_to(o.assigned_namespaces);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelAssignUserV4Request const& o)
{
    j = nlohmann::json{
        {"assignedNamespaces", o.assigned_namespaces},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelAssignedUserV4Response& o)
{
    if (j.contains("assignedNamespaces") && !j.at("assignedNamespaces").is_null())
        j.at("assignedNamespaces").get_to(o.assigned_namespaces);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("email") && !j.at("email").is_null())
        j.at("email").get_to(o.email);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelAssignedUserV4Response const& o)
{
    j = nlohmann::json{
        {"assignedNamespaces", o.assigned_namespaces},
        {"displayName", o.display_name},
        {"email", o.email},
        {"roleId", o.role_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelAuthenticatorKeyResponse& o)
{
    if (j.contains("secretKey") && !j.at("secretKey").is_null())
        j.at("secretKey").get_to(o.secret_key);
    if (j.contains("uri") && !j.at("uri").is_null())
        j.at("uri").get_to(o.uri);
}
inline void to_json(nlohmann::json& j, ModelAuthenticatorKeyResponse const& o)
{
    j = nlohmann::json{
        {"secretKey", o.secret_key},
        {"uri", o.uri}};
}
inline void from_json(nlohmann::json const& j, ModelBanCreateRequest& o)
{
    if (j.contains("ban") && !j.at("ban").is_null())
        j.at("ban").get_to(o.ban);
    if (j.contains("comment") && !j.at("comment").is_null())
        j.at("comment").get_to(o.comment);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("skipNotif") && !j.at("skipNotif").is_null())
        j.at("skipNotif").get_to(o.skip_notif);
}
inline void to_json(nlohmann::json& j, ModelBanCreateRequest const& o)
{
    j = nlohmann::json{
        {"ban", o.ban},
        {"comment", o.comment},
        {"endDate", o.end_date},
        {"reason", o.reason},
        {"skipNotif", o.skip_notif}};
}
inline void from_json(nlohmann::json const& j, ModelBanUpdateRequest& o)
{
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("skipNotif") && !j.at("skipNotif").is_null())
        j.at("skipNotif").get_to(o.skip_notif);
}
inline void to_json(nlohmann::json& j, ModelBanUpdateRequest const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled},
        {"skipNotif", o.skip_notif}};
}
inline void from_json(nlohmann::json const& j, ModelBulkAccountTypeUpdateRequest& o)
{
    if (j.contains("testAccount") && !j.at("testAccount").is_null())
        j.at("testAccount").get_to(o.test_account);
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelBulkAccountTypeUpdateRequest const& o)
{
    j = nlohmann::json{
        {"testAccount", o.test_account},
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelBulkBanCreateRequest& o)
{
    if (j.contains("ban") && !j.at("ban").is_null())
        j.at("ban").get_to(o.ban);
    if (j.contains("comment") && !j.at("comment").is_null())
        j.at("comment").get_to(o.comment);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("skipNotif") && !j.at("skipNotif").is_null())
        j.at("skipNotif").get_to(o.skip_notif);
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelBulkBanCreateRequest const& o)
{
    j = nlohmann::json{
        {"ban", o.ban},
        {"comment", o.comment},
        {"endDate", o.end_date},
        {"reason", o.reason},
        {"skipNotif", o.skip_notif},
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelCheckAvailabilityResponse& o)
{
    if (j.contains("Accessible") && !j.at("Accessible").is_null())
        j.at("Accessible").get_to(o.accessible);
    if (j.contains("PlatformErrorMessage") && !j.at("PlatformErrorMessage").is_null())
        j.at("PlatformErrorMessage").get_to(o.platform_error_message);
}
inline void to_json(nlohmann::json& j, ModelCheckAvailabilityResponse const& o)
{
    j = nlohmann::json{
        {"Accessible", o.accessible},
        {"PlatformErrorMessage", o.platform_error_message}};
}
inline void from_json(nlohmann::json const& j, ModelCheckValidUserIDRequest& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelCheckValidUserIDRequest const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelConfigValueResponse& o)
{
    if (j.contains("result") && !j.at("result").is_null())
        j.at("result").get_to(o.result);
}
inline void to_json(nlohmann::json& j, ModelConfigValueResponse const& o)
{
    j = nlohmann::json{
        {"result", o.result}};
}
inline void from_json(nlohmann::json const& j, ModelCountryAgeRestrictionV3Request& o)
{
    if (j.contains("ageRestriction") && !j.at("ageRestriction").is_null())
        j.at("ageRestriction").get_to(o.age_restriction);
}
inline void to_json(nlohmann::json& j, ModelCountryAgeRestrictionV3Request const& o)
{
    j = nlohmann::json{
        {"ageRestriction", o.age_restriction}};
}
inline void from_json(nlohmann::json const& j, ModelCountryBlacklistRequest& o)
{
    if (j.contains("blacklist") && !j.at("blacklist").is_null())
        j.at("blacklist").get_to(o.blacklist);
}
inline void to_json(nlohmann::json& j, ModelCountryBlacklistRequest const& o)
{
    j = nlohmann::json{
        {"blacklist", o.blacklist}};
}
inline void from_json(nlohmann::json const& j, ModelCountryBlacklistResponse& o)
{
    if (j.contains("blacklist") && !j.at("blacklist").is_null())
        j.at("blacklist").get_to(o.blacklist);
}
inline void to_json(nlohmann::json& j, ModelCountryBlacklistResponse const& o)
{
    j = nlohmann::json{
        {"blacklist", o.blacklist}};
}
inline void from_json(nlohmann::json const& j, ModelCountryResponse& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelCountryResponse const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelCountryV3Response& o)
{
    if (j.contains("ageRestriction") && !j.at("ageRestriction").is_null())
        j.at("ageRestriction").get_to(o.age_restriction);
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        j.at("countryCode").get_to(o.country_code);
    if (j.contains("countryName") && !j.at("countryName").is_null())
        j.at("countryName").get_to(o.country_name);
    if (j.contains("enable") && !j.at("enable").is_null())
        j.at("enable").get_to(o.enable);
}
inline void to_json(nlohmann::json& j, ModelCountryV3Response const& o)
{
    j = nlohmann::json{
        {"ageRestriction", o.age_restriction},
        {"countryCode", o.country_code},
        {"countryName", o.country_name},
        {"enable", o.enable}};
}
inline void from_json(nlohmann::json const& j, ModelCreateJusticeUserResponse& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelCreateJusticeUserResponse const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelDeviceBanRequest& o)
{
    if (j.contains("comment") && !j.at("comment").is_null())
        j.at("comment").get_to(o.comment);
    if (j.contains("deviceId") && !j.at("deviceId").is_null())
        j.at("deviceId").get_to(o.device_id);
    if (j.contains("deviceType") && !j.at("deviceType").is_null())
        j.at("deviceType").get_to(o.device_type);
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
    if (j.contains("ext") && !j.at("ext").is_null())
        j.at("ext").get_to(o.ext);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
}
inline void to_json(nlohmann::json& j, ModelDeviceBanRequest const& o)
{
    j = nlohmann::json{
        {"comment", o.comment},
        {"deviceId", o.device_id},
        {"deviceType", o.device_type},
        {"enabled", o.enabled},
        {"endDate", o.end_date},
        {"ext", o.ext},
        {"reason", o.reason}};
}
inline void from_json(nlohmann::json const& j, ModelDeviceBanResponse& o)
{
    if (j.contains("bannedAt") && !j.at("bannedAt").is_null())
        j.at("bannedAt").get_to(o.banned_at);
    if (j.contains("bannedBy") && !j.at("bannedBy").is_null())
        j.at("bannedBy").get_to(o.banned_by);
    if (j.contains("comment") && !j.at("comment").is_null())
        j.at("comment").get_to(o.comment);
    if (j.contains("deviceId") && !j.at("deviceId").is_null())
        j.at("deviceId").get_to(o.device_id);
    if (j.contains("deviceType") && !j.at("deviceType").is_null())
        j.at("deviceType").get_to(o.device_type);
    if (j.contains("disabledAt") && !j.at("disabledAt").is_null())
        j.at("disabledAt").get_to(o.disabled_at);
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("targetNamespace") && !j.at("targetNamespace").is_null())
        j.at("targetNamespace").get_to(o.target_namespace);
}
inline void to_json(nlohmann::json& j, ModelDeviceBanResponse const& o)
{
    j = nlohmann::json{
        {"bannedAt", o.banned_at},
        {"bannedBy", o.banned_by},
        {"comment", o.comment},
        {"deviceId", o.device_id},
        {"deviceType", o.device_type},
        {"disabledAt", o.disabled_at},
        {"enabled", o.enabled},
        {"endDate", o.end_date},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"reason", o.reason},
        {"targetNamespace", o.target_namespace}};
}
inline void from_json(nlohmann::json const& j, ModelDeviceBanUpdateRequest& o)
{
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
}
inline void to_json(nlohmann::json& j, ModelDeviceBanUpdateRequest const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled}};
}
inline void from_json(nlohmann::json const& j, ModelDeviceTypeResponse& o)
{
    if (j.contains("deviceType") && !j.at("deviceType").is_null())
        j.at("deviceType").get_to(o.device_type);
}
inline void to_json(nlohmann::json& j, ModelDeviceTypeResponse const& o)
{
    j = nlohmann::json{
        {"deviceType", o.device_type}};
}
inline void from_json(nlohmann::json const& j, ModelDeviceUserResponse& o)
{
    if (j.contains("ext") && !j.at("ext").is_null())
        o.ext = j.at("ext").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("ip") && !j.at("ip").is_null())
        j.at("ip").get_to(o.ip);
    if (j.contains("lastLoginTime") && !j.at("lastLoginTime").is_null())
        j.at("lastLoginTime").get_to(o.last_login_time);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelDeviceUserResponse const& o)
{
    j = nlohmann::json{
        {"ip", o.ip},
        {"lastLoginTime", o.last_login_time},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
    if (o.ext.has_value())
        j["ext"] = o.ext.value();
}
inline void from_json(nlohmann::json const& j, ModelDisableMFARequest& o)
{
    if (j.contains("factor") && !j.at("factor").is_null())
        o.factor = j.at("factor").get<std::string>();
    if (j.contains("mfaToken") && !j.at("mfaToken").is_null())
        o.mfa_token = j.at("mfaToken").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelDisableMFARequest const& o)
{
    j = nlohmann::json{};
    if (o.factor.has_value())
        j["factor"] = o.factor.value();
    if (o.mfa_token.has_value())
        j["mfaToken"] = o.mfa_token.value();
}
inline void from_json(nlohmann::json const& j, ModelEmailUpdateRequest& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
}
inline void to_json(nlohmann::json& j, ModelEmailUpdateRequest const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"emailAddress", o.email_address}};
}
inline void from_json(nlohmann::json const& j, ModelEnabledFactorsResponse& o)
{
    if (j.contains("default") && !j.at("default").is_null())
        j.at("default").get_to(o.default_);
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("remainingBackupCodeCount") && !j.at("remainingBackupCodeCount").is_null())
        o.remaining_backup_code_count = j.at("remainingBackupCodeCount").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ModelEnabledFactorsResponse const& o)
{
    j = nlohmann::json{
        {"default", o.default_},
        {"enabled", o.enabled}};
    if (o.remaining_backup_code_count.has_value())
        j["remainingBackupCodeCount"] = o.remaining_backup_code_count.value();
}
inline void from_json(nlohmann::json const& j, ModelFailedBanUnbanUser& o)
{
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelFailedBanUnbanUser const& o)
{
    j = nlohmann::json{
        {"reason", o.reason},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelFieldUpdateAllowStatus& o)
{
    if (j.contains("field") && !j.at("field").is_null())
        j.at("field").get_to(o.field);
    if (j.contains("nextAvailableEditTime") && !j.at("nextAvailableEditTime").is_null())
        o.next_available_edit_time = j.at("nextAvailableEditTime").get<int64_t>();
    if (j.contains("remainingTimeInSeconds") && !j.at("remainingTimeInSeconds").is_null())
        o.remaining_time_in_seconds = j.at("remainingTimeInSeconds").get<int64_t>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelFieldUpdateAllowStatus const& o)
{
    j = nlohmann::json{
        {"field", o.field},
        {"type", o.type}};
    if (o.next_available_edit_time.has_value())
        j["nextAvailableEditTime"] = o.next_available_edit_time.value();
    if (o.remaining_time_in_seconds.has_value())
        j["remainingTimeInSeconds"] = o.remaining_time_in_seconds.value();
}
inline void from_json(nlohmann::json const& j, ModelForgotPasswordRequest& o)
{
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelForgotPasswordRequest const& o)
{
    j = nlohmann::json{
        {"emailAddress", o.email_address}};
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
}
inline void from_json(nlohmann::json const& j, ModelForgotPasswordResponse& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, ModelForgotPasswordResponse const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_}};
}
inline void from_json(nlohmann::json const& j, ModelForgotPasswordWithoutNamespaceRequest& o)
{
    if (j.contains("clientId") && !j.at("clientId").is_null())
        o.client_id = j.at("clientId").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelForgotPasswordWithoutNamespaceRequest const& o)
{
    j = nlohmann::json{
        {"emailAddress", o.email_address}};
    if (o.client_id.has_value())
        j["clientId"] = o.client_id.value();
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
}
inline void from_json(nlohmann::json const& j, ModelGetBulkUserBansRequest& o)
{
    if (j.contains("bulkUserId") && !j.at("bulkUserId").is_null())
        j.at("bulkUserId").get_to(o.bulk_user_id);
}
inline void to_json(nlohmann::json& j, ModelGetBulkUserBansRequest const& o)
{
    j = nlohmann::json{
        {"bulkUserId", o.bulk_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelGetPublisherUserResponse& o)
{
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        j.at("Namespace").get_to(o.namespace_);
    if (j.contains("UserId") && !j.at("UserId").is_null())
        j.at("UserId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelGetPublisherUserResponse const& o)
{
    j = nlohmann::json{
        {"Namespace", o.namespace_},
        {"UserId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelGetUserMapping& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelGetUserMapping const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelGetUserMappingV1& o)
{
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        j.at("Namespace").get_to(o.namespace_);
    if (j.contains("UserId") && !j.at("UserId").is_null())
        j.at("UserId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelGetUserMappingV1 const& o)
{
    j = nlohmann::json{
        {"Namespace", o.namespace_},
        {"UserId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelInternalConfigResponse& o)
{
    if (j.contains("searchQueryMaxLength") && !j.at("searchQueryMaxLength").is_null())
        j.at("searchQueryMaxLength").get_to(o.search_query_max_length);
    if (j.contains("searchQueryMaxLengthForEmail") && !j.at("searchQueryMaxLengthForEmail").is_null())
        j.at("searchQueryMaxLengthForEmail").get_to(o.search_query_max_length_for_email);
    if (j.contains("searchQueryMinLength") && !j.at("searchQueryMinLength").is_null())
        j.at("searchQueryMinLength").get_to(o.search_query_min_length);
}
inline void to_json(nlohmann::json& j, ModelInternalConfigResponse const& o)
{
    j = nlohmann::json{
        {"searchQueryMaxLength", o.search_query_max_length},
        {"searchQueryMaxLengthForEmail", o.search_query_max_length_for_email},
        {"searchQueryMinLength", o.search_query_min_length}};
}
inline void from_json(nlohmann::json const& j, ModelInvitationHistoryResponse& o)
{
    if (j.contains("accepted") && !j.at("accepted").is_null())
        j.at("accepted").get_to(o.accepted);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("inviter") && !j.at("inviter").is_null())
        j.at("inviter").get_to(o.inviter);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelInvitationHistoryResponse const& o)
{
    j = nlohmann::json{
        {"accepted", o.accepted},
        {"createdAt", o.created_at},
        {"inviter", o.inviter},
        {"namespace", o.namespace_},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ModelInviteUserRequest& o)
{
    if (j.contains("assignedNamespaces") && !j.at("assignedNamespaces").is_null())
        j.at("assignedNamespaces").get_to(o.assigned_namespaces);
    if (j.contains("emailAddresses") && !j.at("emailAddresses").is_null())
        j.at("emailAddresses").get_to(o.email_addresses);
    if (j.contains("isAdmin") && !j.at("isAdmin").is_null())
        j.at("isAdmin").get_to(o.is_admin);
    if (j.contains("isNewStudio") && !j.at("isNewStudio").is_null())
        o.is_new_studio = j.at("isNewStudio").get<bool>();
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("roleId") && !j.at("roleId").is_null())
        o.role_id = j.at("roleId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelInviteUserRequest const& o)
{
    j = nlohmann::json{
        {"assignedNamespaces", o.assigned_namespaces},
        {"emailAddresses", o.email_addresses},
        {"isAdmin", o.is_admin}};
    if (o.is_new_studio.has_value())
        j["isNewStudio"] = o.is_new_studio.value();
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.role_id.has_value())
        j["roleId"] = o.role_id.value();
}
inline void from_json(nlohmann::json const& j, ModelInviteUserRequestV3& o)
{
    if (j.contains("emailAddresses") && !j.at("emailAddresses").is_null())
        j.at("emailAddresses").get_to(o.email_addresses);
    if (j.contains("isAdmin") && !j.at("isAdmin").is_null())
        j.at("isAdmin").get_to(o.is_admin);
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("roles") && !j.at("roles").is_null())
        j.at("roles").get_to(o.roles);
}
inline void to_json(nlohmann::json& j, ModelInviteUserRequestV3 const& o)
{
    j = nlohmann::json{
        {"emailAddresses", o.email_addresses},
        {"isAdmin", o.is_admin},
        {"roles", o.roles}};
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
}
inline void from_json(nlohmann::json const& j, ModelLinkHeadlessAccountRequest& o)
{
    if (j.contains("chosenNamespaces") && !j.at("chosenNamespaces").is_null())
        j.at("chosenNamespaces").get_to(o.chosen_namespaces);
    if (j.contains("oneTimeLinkCode") && !j.at("oneTimeLinkCode").is_null())
        j.at("oneTimeLinkCode").get_to(o.one_time_link_code);
}
inline void to_json(nlohmann::json& j, ModelLinkHeadlessAccountRequest const& o)
{
    j = nlohmann::json{
        {"chosenNamespaces", o.chosen_namespaces},
        {"oneTimeLinkCode", o.one_time_link_code}};
}
inline void from_json(nlohmann::json const& j, ModelLinkPlatformAccountRequest& o)
{
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        j.at("platformUserId").get_to(o.platform_user_id);
}
inline void to_json(nlohmann::json& j, ModelLinkPlatformAccountRequest const& o)
{
    j = nlohmann::json{
        {"platformId", o.platform_id},
        {"platformUserId", o.platform_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelLinkPlatformAccountWithProgressionRequest& o)
{
    if (j.contains("chosenNamespaces") && !j.at("chosenNamespaces").is_null())
        j.at("chosenNamespaces").get_to(o.chosen_namespaces);
    if (j.contains("requestId") && !j.at("requestId").is_null())
        j.at("requestId").get_to(o.request_id);
}
inline void to_json(nlohmann::json& j, ModelLinkPlatformAccountWithProgressionRequest const& o)
{
    j = nlohmann::json{
        {"chosenNamespaces", o.chosen_namespaces},
        {"requestId", o.request_id}};
}
inline void from_json(nlohmann::json const& j, ModelListEmailAddressRequest& o)
{
    if (j.contains("listEmailAddressRequest") && !j.at("listEmailAddressRequest").is_null())
        j.at("listEmailAddressRequest").get_to(o.list_email_address_request);
}
inline void to_json(nlohmann::json& j, ModelListEmailAddressRequest const& o)
{
    j = nlohmann::json{
        {"listEmailAddressRequest", o.list_email_address_request}};
}
inline void from_json(nlohmann::json const& j, ModelLoginAllowlistRequest& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("roleIds") && !j.at("roleIds").is_null())
        j.at("roleIds").get_to(o.role_ids);
}
inline void to_json(nlohmann::json& j, ModelLoginAllowlistRequest const& o)
{
    j = nlohmann::json{
        {"active", o.active},
        {"roleIds", o.role_ids}};
}
inline void from_json(nlohmann::json const& j, ModelLoginAllowlistResponse& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("roleIds") && !j.at("roleIds").is_null())
        j.at("roleIds").get_to(o.role_ids);
}
inline void to_json(nlohmann::json& j, ModelLoginAllowlistResponse const& o)
{
    j = nlohmann::json{
        {"active", o.active},
        {"namespace", o.namespace_},
        {"roleIds", o.role_ids}};
}
inline void from_json(nlohmann::json const& j, ModelNamespaceRoleRequest& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
}
inline void to_json(nlohmann::json& j, ModelNamespaceRoleRequest const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"roleId", o.role_id}};
}
inline void from_json(nlohmann::json const& j, ModelOneTimeCodeLinkRedirectionResponse& o)
{
    if (j.contains("redirectUri") && !j.at("redirectUri").is_null())
        j.at("redirectUri").get_to(o.redirect_uri);
}
inline void to_json(nlohmann::json& j, ModelOneTimeCodeLinkRedirectionResponse const& o)
{
    j = nlohmann::json{
        {"redirectUri", o.redirect_uri}};
}
inline void from_json(nlohmann::json const& j, ModelPermissionDeleteRequest& o)
{
    if (j.contains("Action") && !j.at("Action").is_null())
        j.at("Action").get_to(o.action);
    if (j.contains("Resource") && !j.at("Resource").is_null())
        j.at("Resource").get_to(o.resource);
}
inline void to_json(nlohmann::json& j, ModelPermissionDeleteRequest const& o)
{
    j = nlohmann::json{
        {"Action", o.action},
        {"Resource", o.resource}};
}
inline void from_json(nlohmann::json const& j, ModelPlatformDefaultsResponse& o)
{
    if (j.contains("defaultScopes") && !j.at("defaultScopes").is_null())
        j.at("defaultScopes").get_to(o.default_scopes);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
}
inline void to_json(nlohmann::json& j, ModelPlatformDefaultsResponse const& o)
{
    j = nlohmann::json{
        {"defaultScopes", o.default_scopes},
        {"platformId", o.platform_id}};
}
inline void from_json(nlohmann::json const& j, ModelPlatformDomainDeleteRequest& o)
{
    if (j.contains("domain") && !j.at("domain").is_null())
        j.at("domain").get_to(o.domain);
    if (j.contains("ssoGroups") && !j.at("ssoGroups").is_null())
        j.at("ssoGroups").get_to(o.sso_groups);
}
inline void to_json(nlohmann::json& j, ModelPlatformDomainDeleteRequest const& o)
{
    j = nlohmann::json{
        {"domain", o.domain},
        {"ssoGroups", o.sso_groups}};
}
inline void from_json(nlohmann::json const& j, ModelPlatformInviteAcceptResponse& o)
{
    if (j.contains("redirectUri") && !j.at("redirectUri").is_null())
        j.at("redirectUri").get_to(o.redirect_uri);
}
inline void to_json(nlohmann::json& j, ModelPlatformInviteAcceptResponse const& o)
{
    j = nlohmann::json{
        {"redirectUri", o.redirect_uri}};
}
inline void from_json(nlohmann::json const& j, ModelPlatformInviteCheckRequest& o)
{
    if (j.contains("linkingToken") && !j.at("linkingToken").is_null())
        j.at("linkingToken").get_to(o.linking_token);
}
inline void to_json(nlohmann::json& j, ModelPlatformInviteCheckRequest const& o)
{
    j = nlohmann::json{
        {"linkingToken", o.linking_token}};
}
inline void from_json(nlohmann::json const& j, ModelPlatformInviteCheckResponse& o)
{
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("platformDisplayName") && !j.at("platformDisplayName").is_null())
        o.platform_display_name = j.at("platformDisplayName").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelPlatformInviteCheckResponse const& o)
{
    j = nlohmann::json{
        {"status", o.status}};
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.platform_display_name.has_value())
        j["platformDisplayName"] = o.platform_display_name.value();
}
inline void from_json(nlohmann::json const& j, ModelPlatformInviteUserRequest& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("linkingToken") && !j.at("linkingToken").is_null())
        j.at("linkingToken").get_to(o.linking_token);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("namespaceDisplayName") && !j.at("namespaceDisplayName").is_null())
        j.at("namespaceDisplayName").get_to(o.namespace_display_name);
}
inline void to_json(nlohmann::json& j, ModelPlatformInviteUserRequest const& o)
{
    j = nlohmann::json{
        {"linkingToken", o.linking_token},
        {"namespace", o.namespace_},
        {"namespaceDisplayName", o.namespace_display_name}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
}
inline void from_json(nlohmann::json const& j, ModelPlatformInviteUserResponse& o)
{
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("invitationId") && !j.at("invitationId").is_null())
        j.at("invitationId").get_to(o.invitation_id);
}
inline void to_json(nlohmann::json& j, ModelPlatformInviteUserResponse const& o)
{
    j = nlohmann::json{
        {"emailAddress", o.email_address},
        {"invitationId", o.invitation_id}};
}
inline void from_json(nlohmann::json const& j, ModelPlatformUserIDRequest& o)
{
    if (j.contains("pidType") && !j.at("pidType").is_null())
        o.pid_type = j.at("pidType").get<std::string>();
    if (j.contains("platformUserIds") && !j.at("platformUserIds").is_null())
        j.at("platformUserIds").get_to(o.platform_user_ids);
}
inline void to_json(nlohmann::json& j, ModelPlatformUserIDRequest const& o)
{
    j = nlohmann::json{
        {"platformUserIds", o.platform_user_ids}};
    if (o.pid_type.has_value())
        j["pidType"] = o.pid_type.value();
}
inline void from_json(nlohmann::json const& j, ModelPlatformUserIDRequestV1& o)
{
    if (j.contains("platformUserIds") && !j.at("platformUserIds").is_null())
        j.at("platformUserIds").get_to(o.platform_user_ids);
}
inline void to_json(nlohmann::json& j, ModelPlatformUserIDRequestV1 const& o)
{
    j = nlohmann::json{
        {"platformUserIds", o.platform_user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelPublicInviteUserRequest& o)
{
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("namespaceDisplayName") && !j.at("namespaceDisplayName").is_null())
        j.at("namespaceDisplayName").get_to(o.namespace_display_name);
    if (j.contains("verificationMethod") && !j.at("verificationMethod").is_null())
        o.verification_method = j.at("verificationMethod").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelPublicInviteUserRequest const& o)
{
    j = nlohmann::json{
        {"emailAddress", o.email_address},
        {"namespace", o.namespace_},
        {"namespaceDisplayName", o.namespace_display_name}};
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
    if (o.verification_method.has_value())
        j["verificationMethod"] = o.verification_method.value();
}
inline void from_json(nlohmann::json const& j, ModelPublicOpenIDUserInfoResponse& o)
{
    if (j.contains("email") && !j.at("email").is_null())
        j.at("email").get_to(o.email);
    if (j.contains("email_verified") && !j.at("email_verified").is_null())
        j.at("email_verified").get_to(o.email_verified);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("picture") && !j.at("picture").is_null())
        j.at("picture").get_to(o.picture);
    if (j.contains("sub") && !j.at("sub").is_null())
        j.at("sub").get_to(o.sub);
}
inline void to_json(nlohmann::json& j, ModelPublicOpenIDUserInfoResponse const& o)
{
    j = nlohmann::json{
        {"email", o.email},
        {"email_verified", o.email_verified},
        {"name", o.name},
        {"picture", o.picture},
        {"sub", o.sub}};
}
inline void from_json(nlohmann::json const& j, ModelPublicThirdPartyPlatformInfo& o)
{
    if (j.contains("AppId") && !j.at("AppId").is_null())
        j.at("AppId").get_to(o.app_id);
    if (j.contains("ClientId") && !j.at("ClientId").is_null())
        j.at("ClientId").get_to(o.client_id);
    if (j.contains("Environment") && !j.at("Environment").is_null())
        j.at("Environment").get_to(o.environment);
    if (j.contains("IsActive") && !j.at("IsActive").is_null())
        j.at("IsActive").get_to(o.is_active);
    if (j.contains("LogoURL") && !j.at("LogoURL").is_null())
        o.logo_url = j.at("LogoURL").get<std::string>();
    if (j.contains("PlatformId") && !j.at("PlatformId").is_null())
        j.at("PlatformId").get_to(o.platform_id);
    if (j.contains("PlatformName") && !j.at("PlatformName").is_null())
        j.at("PlatformName").get_to(o.platform_name);
    if (j.contains("TokenAuthenticationType") && !j.at("TokenAuthenticationType").is_null())
        j.at("TokenAuthenticationType").get_to(o.token_authentication_type);
}
inline void to_json(nlohmann::json& j, ModelPublicThirdPartyPlatformInfo const& o)
{
    j = nlohmann::json{
        {"AppId", o.app_id},
        {"ClientId", o.client_id},
        {"Environment", o.environment},
        {"IsActive", o.is_active},
        {"PlatformId", o.platform_id},
        {"PlatformName", o.platform_name},
        {"TokenAuthenticationType", o.token_authentication_type}};
    if (o.logo_url.has_value())
        j["LogoURL"] = o.logo_url.value();
}
inline void from_json(nlohmann::json const& j, ModelPublicUserUpdateRequest& o)
{
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("country") && !j.at("country").is_null())
        o.country = j.at("country").get<std::string>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userName") && !j.at("userName").is_null())
        o.user_name = j.at("userName").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelPublicUserUpdateRequest const& o)
{
    j = nlohmann::json{};
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.country.has_value())
        j["country"] = o.country.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.user_name.has_value())
        j["userName"] = o.user_name.value();
}
inline void from_json(nlohmann::json const& j, ModelRemoveUserRoleV4Request& o)
{
    if (j.contains("assignedNamespaces") && !j.at("assignedNamespaces").is_null())
        j.at("assignedNamespaces").get_to(o.assigned_namespaces);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
}
inline void to_json(nlohmann::json& j, ModelRemoveUserRoleV4Request const& o)
{
    j = nlohmann::json{
        {"assignedNamespaces", o.assigned_namespaces},
        {"roleId", o.role_id}};
}
inline void from_json(nlohmann::json const& j, ModelResetPasswordRequest& o)
{
    if (j.contains("clientId") && !j.at("clientId").is_null())
        o.client_id = j.at("clientId").get<std::string>();
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
    if (j.contains("newPassword") && !j.at("newPassword").is_null())
        j.at("newPassword").get_to(o.new_password);
}
inline void to_json(nlohmann::json& j, ModelResetPasswordRequest const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"emailAddress", o.email_address},
        {"newPassword", o.new_password}};
    if (o.client_id.has_value())
        j["clientId"] = o.client_id.value();
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
}
inline void from_json(nlohmann::json const& j, ModelRevokeUserV4Request& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelRevokeUserV4Request const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelRoleAdminStatusResponse& o)
{
    if (j.contains("adminRole") && !j.at("adminRole").is_null())
        j.at("adminRole").get_to(o.admin_role);
}
inline void to_json(nlohmann::json& j, ModelRoleAdminStatusResponse const& o)
{
    j = nlohmann::json{
        {"adminRole", o.admin_role}};
}
inline void from_json(nlohmann::json const& j, ModelRoleOverrideStatsUpdateRequest& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
}
inline void to_json(nlohmann::json& j, ModelRoleOverrideStatsUpdateRequest const& o)
{
    j = nlohmann::json{
        {"active", o.active}};
}
inline void from_json(nlohmann::json const& j, ModelRoleUpdateRequest& o)
{
    if (j.contains("deletable") && !j.at("deletable").is_null())
        o.deletable = j.at("deletable").get<bool>();
    if (j.contains("isWildcard") && !j.at("isWildcard").is_null())
        j.at("isWildcard").get_to(o.is_wildcard);
    if (j.contains("roleName") && !j.at("roleName").is_null())
        j.at("roleName").get_to(o.role_name);
}
inline void to_json(nlohmann::json& j, ModelRoleUpdateRequest const& o)
{
    j = nlohmann::json{
        {"isWildcard", o.is_wildcard},
        {"roleName", o.role_name}};
    if (o.deletable.has_value())
        j["deletable"] = o.deletable.value();
}
inline void from_json(nlohmann::json const& j, ModelRoleV4Request& o)
{
    if (j.contains("adminRole") && !j.at("adminRole").is_null())
        j.at("adminRole").get_to(o.admin_role);
    if (j.contains("deletable") && !j.at("deletable").is_null())
        o.deletable = j.at("deletable").get<bool>();
    if (j.contains("isWildcard") && !j.at("isWildcard").is_null())
        j.at("isWildcard").get_to(o.is_wildcard);
    if (j.contains("roleName") && !j.at("roleName").is_null())
        j.at("roleName").get_to(o.role_name);
}
inline void to_json(nlohmann::json& j, ModelRoleV4Request const& o)
{
    j = nlohmann::json{
        {"adminRole", o.admin_role},
        {"isWildcard", o.is_wildcard},
        {"roleName", o.role_name}};
    if (o.deletable.has_value())
        j["deletable"] = o.deletable.value();
}
inline void from_json(nlohmann::json const& j, ModelSSOPlatformCredentialRequest& o)
{
    if (j.contains("acsUrl") && !j.at("acsUrl").is_null())
        j.at("acsUrl").get_to(o.acs_url);
    if (j.contains("apiKey") && !j.at("apiKey").is_null())
        j.at("apiKey").get_to(o.api_key);
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("federationMetadataUrl") && !j.at("federationMetadataUrl").is_null())
        j.at("federationMetadataUrl").get_to(o.federation_metadata_url);
    if (j.contains("isActive") && !j.at("isActive").is_null())
        o.is_active = j.at("isActive").get<bool>();
    if (j.contains("redirectUri") && !j.at("redirectUri").is_null())
        j.at("redirectUri").get_to(o.redirect_uri);
    if (j.contains("secret") && !j.at("secret").is_null())
        j.at("secret").get_to(o.secret);
    if (j.contains("ssoUrl") && !j.at("ssoUrl").is_null())
        j.at("ssoUrl").get_to(o.sso_url);
}
inline void to_json(nlohmann::json& j, ModelSSOPlatformCredentialRequest const& o)
{
    j = nlohmann::json{
        {"acsUrl", o.acs_url},
        {"apiKey", o.api_key},
        {"appId", o.app_id},
        {"federationMetadataUrl", o.federation_metadata_url},
        {"redirectUri", o.redirect_uri},
        {"secret", o.secret},
        {"ssoUrl", o.sso_url}};
    if (o.is_active.has_value())
        j["isActive"] = o.is_active.value();
}
inline void from_json(nlohmann::json const& j, ModelSSOPlatformCredentialResponse& o)
{
    if (j.contains("acsUrl") && !j.at("acsUrl").is_null())
        j.at("acsUrl").get_to(o.acs_url);
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("federationMetadataUrl") && !j.at("federationMetadataUrl").is_null())
        j.at("federationMetadataUrl").get_to(o.federation_metadata_url);
    if (j.contains("isActive") && !j.at("isActive").is_null())
        j.at("isActive").get_to(o.is_active);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("redirectUri") && !j.at("redirectUri").is_null())
        j.at("redirectUri").get_to(o.redirect_uri);
    if (j.contains("secret") && !j.at("secret").is_null())
        j.at("secret").get_to(o.secret);
    if (j.contains("ssoUrl") && !j.at("ssoUrl").is_null())
        j.at("ssoUrl").get_to(o.sso_url);
    if (j.contains("truncatedApiKey") && !j.at("truncatedApiKey").is_null())
        j.at("truncatedApiKey").get_to(o.truncated_api_key);
}
inline void to_json(nlohmann::json& j, ModelSSOPlatformCredentialResponse const& o)
{
    j = nlohmann::json{
        {"acsUrl", o.acs_url},
        {"appId", o.app_id},
        {"federationMetadataUrl", o.federation_metadata_url},
        {"isActive", o.is_active},
        {"namespace", o.namespace_},
        {"platformId", o.platform_id},
        {"redirectUri", o.redirect_uri},
        {"secret", o.secret},
        {"ssoUrl", o.sso_url},
        {"truncatedApiKey", o.truncated_api_key}};
}
inline void from_json(nlohmann::json const& j, ModelSendRegisterVerificationCodeRequest& o)
{
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelSendRegisterVerificationCodeRequest const& o)
{
    j = nlohmann::json{
        {"emailAddress", o.email_address}};
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
}
inline void from_json(nlohmann::json const& j, ModelSendVerificationCodeRequest& o)
{
    if (j.contains("clientId") && !j.at("clientId").is_null())
        o.client_id = j.at("clientId").get<std::string>();
    if (j.contains("context") && !j.at("context").is_null())
        o.context = j.at("context").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
    if (j.contains("upgradeToken") && !j.at("upgradeToken").is_null())
        o.upgrade_token = j.at("upgradeToken").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelSendVerificationCodeRequest const& o)
{
    j = nlohmann::json{
        {"emailAddress", o.email_address}};
    if (o.client_id.has_value())
        j["clientId"] = o.client_id.value();
    if (o.context.has_value())
        j["context"] = o.context.value();
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
    if (o.upgrade_token.has_value())
        j["upgradeToken"] = o.upgrade_token.value();
}
inline void from_json(nlohmann::json const& j, ModelSendVerificationLinkRequest& o)
{
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelSendVerificationLinkRequest const& o)
{
    j = nlohmann::json{};
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
}
inline void from_json(nlohmann::json const& j, ModelSimpleUserBan& o)
{
    if (j.contains("ban") && !j.at("ban").is_null())
        j.at("ban").get_to(o.ban);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
}
inline void to_json(nlohmann::json& j, ModelSimpleUserBan const& o)
{
    j = nlohmann::json{
        {"ban", o.ban},
        {"endDate", o.end_date}};
}
inline void from_json(nlohmann::json const& j, ModelStudioDomainCreateRequest& o)
{
    if (j.contains("domain") && !j.at("domain").is_null())
        j.at("domain").get_to(o.domain);
}
inline void to_json(nlohmann::json& j, ModelStudioDomainCreateRequest const& o)
{
    j = nlohmann::json{
        {"domain", o.domain}};
}
inline void from_json(nlohmann::json const& j, ModelStudioSSODomainCreateRequest& o)
{
    if (j.contains("domain") && !j.at("domain").is_null())
        j.at("domain").get_to(o.domain);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("roleNamespaces") && !j.at("roleNamespaces").is_null())
        j.at("roleNamespaces").get_to(o.role_namespaces);
}
inline void to_json(nlohmann::json& j, ModelStudioSSODomainCreateRequest const& o)
{
    j = nlohmann::json{
        {"domain", o.domain},
        {"platformId", o.platform_id},
        {"roleId", o.role_id},
        {"roleNamespaces", o.role_namespaces}};
}
inline void from_json(nlohmann::json const& j, ModelStudioSSODomainUpdateRequest& o)
{
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("roleNamespaces") && !j.at("roleNamespaces").is_null())
        j.at("roleNamespaces").get_to(o.role_namespaces);
}
inline void to_json(nlohmann::json& j, ModelStudioSSODomainUpdateRequest const& o)
{
    j = nlohmann::json{
        {"roleId", o.role_id},
        {"roleNamespaces", o.role_namespaces}};
}
inline void from_json(nlohmann::json const& j, ModelTagCreateRequest& o)
{
    if (j.contains("tagName") && !j.at("tagName").is_null())
        j.at("tagName").get_to(o.tag_name);
}
inline void to_json(nlohmann::json& j, ModelTagCreateRequest const& o)
{
    j = nlohmann::json{
        {"tagName", o.tag_name}};
}
inline void from_json(nlohmann::json const& j, ModelTagDetail& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("tagName") && !j.at("tagName").is_null())
        o.tag_name = j.at("tagName").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelTagDetail const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.tag_name.has_value())
        j["tagName"] = o.tag_name.value();
}
inline void from_json(nlohmann::json const& j, ModelTagUpdateRequest& o)
{
    if (j.contains("tagName") && !j.at("tagName").is_null())
        j.at("tagName").get_to(o.tag_name);
}
inline void to_json(nlohmann::json& j, ModelTagUpdateRequest const& o)
{
    j = nlohmann::json{
        {"tagName", o.tag_name}};
}
inline void from_json(nlohmann::json const& j, ModelTokenThirdPartyLinkStatusResponse& o)
{
    if (j.contains("linked") && !j.at("linked").is_null())
        j.at("linked").get_to(o.linked);
    if (j.contains("platformToken") && !j.at("platformToken").is_null())
        o.platform_token = j.at("platformToken").get<std::string>();
    if (j.contains("sandboxId") && !j.at("sandboxId").is_null())
        o.sandbox_id = j.at("sandboxId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelTokenThirdPartyLinkStatusResponse const& o)
{
    j = nlohmann::json{
        {"linked", o.linked}};
    if (o.platform_token.has_value())
        j["platformToken"] = o.platform_token.value();
    if (o.sandbox_id.has_value())
        j["sandboxId"] = o.sandbox_id.value();
}
inline void from_json(nlohmann::json const& j, ModelUpdateUserDeletionStatusRequest& o)
{
    if (j.contains("deletionDate") && !j.at("deletionDate").is_null())
        o.deletion_date = j.at("deletionDate").get<int64_t>();
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
}
inline void to_json(nlohmann::json& j, ModelUpdateUserDeletionStatusRequest const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled}};
    if (o.deletion_date.has_value())
        j["deletionDate"] = o.deletion_date.value();
}
inline void from_json(nlohmann::json const& j, ModelUpdateUserStatusRequest& o)
{
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("reason") && !j.at("reason").is_null())
        o.reason = j.at("reason").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUpdateUserStatusRequest const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled}};
    if (o.reason.has_value())
        j["reason"] = o.reason.value();
}
inline void from_json(nlohmann::json const& j, ModelUpgradeHeadlessAccountV3Request& o)
{
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
}
inline void to_json(nlohmann::json& j, ModelUpgradeHeadlessAccountV3Request const& o)
{
    j = nlohmann::json{
        {"emailAddress", o.email_address},
        {"password", o.password}};
}
inline void from_json(nlohmann::json const& j, ModelUpgradeHeadlessAccountWithVerificationCodeRequest& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("country") && !j.at("country").is_null())
        o.country = j.at("country").get<std::string>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("validateOnly") && !j.at("validateOnly").is_null())
        o.validate_only = j.at("validateOnly").get<bool>();
}
inline void to_json(nlohmann::json& j, ModelUpgradeHeadlessAccountWithVerificationCodeRequest const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"emailAddress", o.email_address},
        {"password", o.password}};
    if (o.country.has_value())
        j["country"] = o.country.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.validate_only.has_value())
        j["validateOnly"] = o.validate_only.value();
}
inline void from_json(nlohmann::json const& j, ModelUserActiveBanResponse& o)
{
    if (j.contains("ban") && !j.at("ban").is_null())
        j.at("ban").get_to(o.ban);
    if (j.contains("banId") && !j.at("banId").is_null())
        j.at("banId").get_to(o.ban_id);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
    if (j.contains("targetedNamespace") && !j.at("targetedNamespace").is_null())
        j.at("targetedNamespace").get_to(o.targeted_namespace);
}
inline void to_json(nlohmann::json& j, ModelUserActiveBanResponse const& o)
{
    j = nlohmann::json{
        {"ban", o.ban},
        {"banId", o.ban_id},
        {"endDate", o.end_date},
        {"targetedNamespace", o.targeted_namespace}};
}
inline void from_json(nlohmann::json const& j, ModelUserBulkUpdateRequest& o)
{
    if (j.contains("skipLoginQueue") && !j.at("skipLoginQueue").is_null())
        j.at("skipLoginQueue").get_to(o.skip_login_queue);
}
inline void to_json(nlohmann::json& j, ModelUserBulkUpdateRequest const& o)
{
    j = nlohmann::json{
        {"skipLoginQueue", o.skip_login_queue}};
}
inline void from_json(nlohmann::json const& j, ModelUserCreateResponse& o)
{
    if (j.contains("authType") && !j.at("authType").is_null())
        j.at("authType").get_to(o.auth_type);
    if (j.contains("country") && !j.at("country").is_null())
        j.at("country").get_to(o.country);
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        j.at("dateOfBirth").get_to(o.date_of_birth);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserCreateResponse const& o)
{
    j = nlohmann::json{
        {"authType", o.auth_type},
        {"country", o.country},
        {"dateOfBirth", o.date_of_birth},
        {"displayName", o.display_name},
        {"emailAddress", o.email_address},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, ModelUserDeletionStatusResponse& o)
{
    if (j.contains("deletionStatus") && !j.at("deletionStatus").is_null())
        j.at("deletionStatus").get_to(o.deletion_status);
}
inline void to_json(nlohmann::json& j, ModelUserDeletionStatusResponse const& o)
{
    j = nlohmann::json{
        {"deletionStatus", o.deletion_status}};
}
inline void from_json(nlohmann::json const& j, ModelUserIDsRequest& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelUserIDsRequest const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelUserIdentityUpdateRequest& o)
{
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("password") && !j.at("password").is_null())
        o.password = j.at("password").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUserIdentityUpdateRequest const& o)
{
    j = nlohmann::json{};
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.password.has_value())
        j["password"] = o.password.value();
}
inline void from_json(nlohmann::json const& j, ModelUserInfoResponse& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserInfoResponse const& o)
{
    j = nlohmann::json{
        {"displayName", o.display_name},
        {"emailAddress", o.email_address},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, ModelUserInputValidationRequest& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("password") && !j.at("password").is_null())
        o.password = j.at("password").get<std::string>();
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("username") && !j.at("username").is_null())
        o.username = j.at("username").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUserInputValidationRequest const& o)
{
    j = nlohmann::json{};
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.password.has_value())
        j["password"] = o.password.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.username.has_value())
        j["username"] = o.username.value();
}
inline void from_json(nlohmann::json const& j, ModelUserInputValidationResponse& o)
{
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("valid") && !j.at("valid").is_null())
        j.at("valid").get_to(o.valid);
}
inline void to_json(nlohmann::json& j, ModelUserInputValidationResponse const& o)
{
    j = nlohmann::json{
        {"valid", o.valid}};
    if (o.message.has_value())
        j["message"] = o.message.value();
}
inline void from_json(nlohmann::json const& j, ModelUserInvitationHistory& o)
{
    if (j.contains("accepted") && !j.at("accepted").is_null())
        j.at("accepted").get_to(o.accepted);
    if (j.contains("invitee") && !j.at("invitee").is_null())
        j.at("invitee").get_to(o.invitee);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelUserInvitationHistory const& o)
{
    j = nlohmann::json{
        {"accepted", o.accepted},
        {"invitee", o.invitee},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ModelUserLoginHistoryResponse& o)
{
    if (j.contains("ApplicationName") && !j.at("ApplicationName").is_null())
        j.at("ApplicationName").get_to(o.application_name);
    if (j.contains("City") && !j.at("City").is_null())
        j.at("City").get_to(o.city);
    if (j.contains("Country") && !j.at("Country").is_null())
        j.at("Country").get_to(o.country);
    if (j.contains("DeviceId") && !j.at("DeviceId").is_null())
        j.at("DeviceId").get_to(o.device_id);
    if (j.contains("State") && !j.at("State").is_null())
        j.at("State").get_to(o.state);
    if (j.contains("Timestamp") && !j.at("Timestamp").is_null())
        j.at("Timestamp").get_to(o.timestamp);
    if (j.contains("deviceName") && !j.at("deviceName").is_null())
        j.at("deviceName").get_to(o.device_name);
}
inline void to_json(nlohmann::json& j, ModelUserLoginHistoryResponse const& o)
{
    j = nlohmann::json{
        {"ApplicationName", o.application_name},
        {"City", o.city},
        {"Country", o.country},
        {"DeviceId", o.device_id},
        {"State", o.state},
        {"Timestamp", o.timestamp},
        {"deviceName", o.device_name}};
}
inline void from_json(nlohmann::json const& j, ModelUserMFAStatusResponse& o)
{
    if (j.contains("defaultFactor") && !j.at("defaultFactor").is_null())
        o.default_factor = j.at("defaultFactor").get<std::string>();
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("enabledFactors") && !j.at("enabledFactors").is_null())
        o.enabled_factors = j.at("enabledFactors").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelUserMFAStatusResponse const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled}};
    if (o.default_factor.has_value())
        j["defaultFactor"] = o.default_factor.value();
    if (o.enabled_factors.has_value())
        j["enabledFactors"] = o.enabled_factors.value();
}
inline void from_json(nlohmann::json const& j, ModelUserMFATokenResponse& o)
{
    if (j.contains("mfaToken") && !j.at("mfaToken").is_null())
        j.at("mfaToken").get_to(o.mfa_token);
}
inline void to_json(nlohmann::json& j, ModelUserMFATokenResponse const& o)
{
    j = nlohmann::json{
        {"mfaToken", o.mfa_token}};
}
inline void from_json(nlohmann::json const& j, ModelUserPasswordUpdateV3Request& o)
{
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        j.at("languageTag").get_to(o.language_tag);
    if (j.contains("mfaToken") && !j.at("mfaToken").is_null())
        o.mfa_token = j.at("mfaToken").get<std::string>();
    if (j.contains("newPassword") && !j.at("newPassword").is_null())
        j.at("newPassword").get_to(o.new_password);
    if (j.contains("oldPassword") && !j.at("oldPassword").is_null())
        j.at("oldPassword").get_to(o.old_password);
}
inline void to_json(nlohmann::json& j, ModelUserPasswordUpdateV3Request const& o)
{
    j = nlohmann::json{
        {"languageTag", o.language_tag},
        {"newPassword", o.new_password},
        {"oldPassword", o.old_password}};
    if (o.mfa_token.has_value())
        j["mfaToken"] = o.mfa_token.value();
}
inline void from_json(nlohmann::json const& j, ModelUserPermissionsResponse& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
    if (j.contains("schedAction") && !j.at("schedAction").is_null())
        o.sched_action = j.at("schedAction").get<int32_t>();
    if (j.contains("schedCron") && !j.at("schedCron").is_null())
        o.sched_cron = j.at("schedCron").get<std::string>();
    if (j.contains("schedRange") && !j.at("schedRange").is_null())
        o.sched_range = j.at("schedRange").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelUserPermissionsResponse const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resource", o.resource}};
    if (o.sched_action.has_value())
        j["schedAction"] = o.sched_action.value();
    if (o.sched_cron.has_value())
        j["schedCron"] = o.sched_cron.value();
    if (o.sched_range.has_value())
        j["schedRange"] = o.sched_range.value();
}
inline void from_json(nlohmann::json const& j, ModelUserPlatformInfo& o)
{
    if (j.contains("platformAvatarUrl") && !j.at("platformAvatarUrl").is_null())
        o.platform_avatar_url = j.at("platformAvatarUrl").get<std::string>();
    if (j.contains("platformDisplayName") && !j.at("platformDisplayName").is_null())
        o.platform_display_name = j.at("platformDisplayName").get<std::string>();
    if (j.contains("platformGroup") && !j.at("platformGroup").is_null())
        o.platform_group = j.at("platformGroup").get<std::string>();
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        o.platform_user_id = j.at("platformUserId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUserPlatformInfo const& o)
{
    j = nlohmann::json{
        {"platformId", o.platform_id}};
    if (o.platform_avatar_url.has_value())
        j["platformAvatarUrl"] = o.platform_avatar_url.value();
    if (o.platform_display_name.has_value())
        j["platformDisplayName"] = o.platform_display_name.value();
    if (o.platform_group.has_value())
        j["platformGroup"] = o.platform_group.value();
    if (o.platform_user_id.has_value())
        j["platformUserId"] = o.platform_user_id.value();
}
inline void from_json(nlohmann::json const& j, ModelUserPlatformLinkHistory& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("actor") && !j.at("actor").is_null())
        j.at("actor").get_to(o.actor);
    if (j.contains("actorType") && !j.at("actorType").is_null())
        j.at("actorType").get_to(o.actor_type);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platform") && !j.at("platform").is_null())
        j.at("platform").get_to(o.platform);
    if (j.contains("platformDisplayName") && !j.at("platformDisplayName").is_null())
        j.at("platformDisplayName").get_to(o.platform_display_name);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        j.at("platformUserId").get_to(o.platform_user_id);
    if (j.contains("publisherUserId") && !j.at("publisherUserId").is_null())
        j.at("publisherUserId").get_to(o.publisher_user_id);
}
inline void to_json(nlohmann::json& j, ModelUserPlatformLinkHistory const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"actor", o.actor},
        {"actorType", o.actor_type},
        {"createdAt", o.created_at},
        {"namespace", o.namespace_},
        {"platform", o.platform},
        {"platformDisplayName", o.platform_display_name},
        {"platformId", o.platform_id},
        {"platformUserId", o.platform_user_id},
        {"publisherUserId", o.publisher_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelUserPlatformMetadata& o)
{
    if (j.contains("metadata") && !j.at("metadata").is_null())
        j.at("metadata").get_to(o.metadata);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        j.at("platformUserId").get_to(o.platform_user_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserPlatformMetadata const& o)
{
    j = nlohmann::json{
        {"metadata", o.metadata},
        {"namespace", o.namespace_},
        {"platformUserId", o.platform_user_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelUserPublicInfoResponse& o)
{
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserPublicInfoResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"displayName", o.display_name},
        {"userId", o.user_id}};
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, ModelUserRolesV4Response& o)
{
    if (j.contains("assignedNamespaces") && !j.at("assignedNamespaces").is_null())
        j.at("assignedNamespaces").get_to(o.assigned_namespaces);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("roleName") && !j.at("roleName").is_null())
        j.at("roleName").get_to(o.role_name);
}
inline void to_json(nlohmann::json& j, ModelUserRolesV4Response const& o)
{
    j = nlohmann::json{
        {"assignedNamespaces", o.assigned_namespaces},
        {"roleId", o.role_id},
        {"roleName", o.role_name}};
}
inline void from_json(nlohmann::json const& j, ModelUserStateResponse& o)
{
    if (j.contains("emailVerified") && !j.at("emailVerified").is_null())
        j.at("emailVerified").get_to(o.email_verified);
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("fullAccount") && !j.at("fullAccount").is_null())
        j.at("fullAccount").get_to(o.full_account);
    if (j.contains("testAccount") && !j.at("testAccount").is_null())
        j.at("testAccount").get_to(o.test_account);
}
inline void to_json(nlohmann::json& j, ModelUserStateResponse const& o)
{
    j = nlohmann::json{
        {"emailVerified", o.email_verified},
        {"enabled", o.enabled},
        {"fullAccount", o.full_account},
        {"testAccount", o.test_account}};
}
inline void from_json(nlohmann::json const& j, ModelUserUpdateRequest& o)
{
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("country") && !j.at("country").is_null())
        o.country = j.at("country").get<std::string>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
    if (j.contains("skipLoginQueue") && !j.at("skipLoginQueue").is_null())
        o.skip_login_queue = j.at("skipLoginQueue").get<bool>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userName") && !j.at("userName").is_null())
        o.user_name = j.at("userName").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUserUpdateRequest const& o)
{
    j = nlohmann::json{};
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.country.has_value())
        j["country"] = o.country.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
    if (o.skip_login_queue.has_value())
        j["skipLoginQueue"] = o.skip_login_queue.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.user_name.has_value())
        j["userName"] = o.user_name.value();
}
inline void from_json(nlohmann::json const& j, ModelUserVerificationRequest& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("contactType") && !j.at("contactType").is_null())
        j.at("contactType").get_to(o.contact_type);
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
    if (j.contains("validateOnly") && !j.at("validateOnly").is_null())
        o.validate_only = j.at("validateOnly").get<bool>();
}
inline void to_json(nlohmann::json& j, ModelUserVerificationRequest const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"contactType", o.contact_type}};
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
    if (o.validate_only.has_value())
        j["validateOnly"] = o.validate_only.value();
}
inline void from_json(nlohmann::json const& j, ModelUserVerificationRequestV1& o)
{
    if (j.contains("Code") && !j.at("Code").is_null())
        j.at("Code").get_to(o.code);
    if (j.contains("ContactType") && !j.at("ContactType").is_null())
        j.at("ContactType").get_to(o.contact_type);
    if (j.contains("LanguageTag") && !j.at("LanguageTag").is_null())
        j.at("LanguageTag").get_to(o.language_tag);
    if (j.contains("validateOnly") && !j.at("validateOnly").is_null())
        j.at("validateOnly").get_to(o.validate_only);
}
inline void to_json(nlohmann::json& j, ModelUserVerificationRequestV1 const& o)
{
    j = nlohmann::json{
        {"Code", o.code},
        {"ContactType", o.contact_type},
        {"LanguageTag", o.language_tag},
        {"validateOnly", o.validate_only}};
}
inline void from_json(nlohmann::json const& j, ModelUsersPlatformInfosRequest& o)
{
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelUsersPlatformInfosRequest const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
}
inline void from_json(nlohmann::json const& j, ModelValidUserIDResponse& o)
{
    if (j.contains("exists") && !j.at("exists").is_null())
        j.at("exists").get_to(o.exists);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelValidUserIDResponse const& o)
{
    j = nlohmann::json{
        {"exists", o.exists},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelVerificationCodeResponse& o)
{
    if (j.contains("accountRegistration") && !j.at("accountRegistration").is_null())
        j.at("accountRegistration").get_to(o.account_registration);
    if (j.contains("accountUpgrade") && !j.at("accountUpgrade").is_null())
        j.at("accountUpgrade").get_to(o.account_upgrade);
    if (j.contains("passwordReset") && !j.at("passwordReset").is_null())
        j.at("passwordReset").get_to(o.password_reset);
    if (j.contains("updateEmail") && !j.at("updateEmail").is_null())
        j.at("updateEmail").get_to(o.update_email);
}
inline void to_json(nlohmann::json& j, ModelVerificationCodeResponse const& o)
{
    j = nlohmann::json{
        {"accountRegistration", o.account_registration},
        {"accountUpgrade", o.account_upgrade},
        {"passwordReset", o.password_reset},
        {"updateEmail", o.update_email}};
}
inline void from_json(nlohmann::json const& j, ModelVerifyRegistrationCode& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelVerifyRegistrationCode const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"emailAddress", o.email_address}};
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
}
inline void from_json(nlohmann::json const& j, ModelVerifyRegistrationCodeResponse& o)
{
    if (j.contains("invitationId") && !j.at("invitationId").is_null())
        j.at("invitationId").get_to(o.invitation_id);
}
inline void to_json(nlohmann::json& j, ModelVerifyRegistrationCodeResponse const& o)
{
    j = nlohmann::json{
        {"invitationId", o.invitation_id}};
}
inline void from_json(nlohmann::json const& j, ModelWebLinkingResponse& o)
{
    if (j.contains("state") && !j.at("state").is_null())
        j.at("state").get_to(o.state);
    if (j.contains("third_party_url") && !j.at("third_party_url").is_null())
        j.at("third_party_url").get_to(o.third_party_url);
}
inline void to_json(nlohmann::json& j, ModelWebLinkingResponse const& o)
{
    j = nlohmann::json{
        {"state", o.state},
        {"third_party_url", o.third_party_url}};
}
inline void from_json(nlohmann::json const& j, ModelUserUnbanCreateRequest& o)
{
    if (j.contains("banId") && !j.at("banId").is_null())
        j.at("banId").get_to(o.ban_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserUnbanCreateRequest const& o)
{
    j = nlohmann::json{
        {"banId", o.ban_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, OauthcommonASMetadataResponse& o)
{
    if (j.contains("authorization_endpoint") && !j.at("authorization_endpoint").is_null())
        j.at("authorization_endpoint").get_to(o.authorization_endpoint);
    if (j.contains("authorization_response_iss_parameter_supported") && !j.at("authorization_response_iss_parameter_supported").is_null())
        o.authorization_response_iss_parameter_supported = j.at("authorization_response_iss_parameter_supported").get<bool>();
    if (j.contains("client_id_metadata_document_supported") && !j.at("client_id_metadata_document_supported").is_null())
        o.client_id_metadata_document_supported = j.at("client_id_metadata_document_supported").get<bool>();
    if (j.contains("code_challenge_methods_supported") && !j.at("code_challenge_methods_supported").is_null())
        j.at("code_challenge_methods_supported").get_to(o.code_challenge_methods_supported);
    if (j.contains("grant_types_supported") && !j.at("grant_types_supported").is_null())
        j.at("grant_types_supported").get_to(o.grant_types_supported);
    if (j.contains("issuer") && !j.at("issuer").is_null())
        j.at("issuer").get_to(o.issuer);
    if (j.contains("jwks_uri") && !j.at("jwks_uri").is_null())
        j.at("jwks_uri").get_to(o.jwks_uri);
    if (j.contains("registration_endpoint") && !j.at("registration_endpoint").is_null())
        o.registration_endpoint = j.at("registration_endpoint").get<std::string>();
    if (j.contains("response_types_supported") && !j.at("response_types_supported").is_null())
        j.at("response_types_supported").get_to(o.response_types_supported);
    if (j.contains("scopes_supported") && !j.at("scopes_supported").is_null())
        j.at("scopes_supported").get_to(o.scopes_supported);
    if (j.contains("token_endpoint") && !j.at("token_endpoint").is_null())
        j.at("token_endpoint").get_to(o.token_endpoint);
    if (j.contains("token_endpoint_auth_methods_supported") && !j.at("token_endpoint_auth_methods_supported").is_null())
        j.at("token_endpoint_auth_methods_supported").get_to(o.token_endpoint_auth_methods_supported);
}
inline void to_json(nlohmann::json& j, OauthcommonASMetadataResponse const& o)
{
    j = nlohmann::json{
        {"authorization_endpoint", o.authorization_endpoint},
        {"code_challenge_methods_supported", o.code_challenge_methods_supported},
        {"grant_types_supported", o.grant_types_supported},
        {"issuer", o.issuer},
        {"jwks_uri", o.jwks_uri},
        {"response_types_supported", o.response_types_supported},
        {"scopes_supported", o.scopes_supported},
        {"token_endpoint", o.token_endpoint},
        {"token_endpoint_auth_methods_supported", o.token_endpoint_auth_methods_supported}};
    if (o.authorization_response_iss_parameter_supported.has_value())
        j["authorization_response_iss_parameter_supported"] = o.authorization_response_iss_parameter_supported.value();
    if (o.client_id_metadata_document_supported.has_value())
        j["client_id_metadata_document_supported"] = o.client_id_metadata_document_supported.value();
    if (o.registration_endpoint.has_value())
        j["registration_endpoint"] = o.registration_endpoint.value();
}
inline void from_json(nlohmann::json const& j, OauthcommonJWKKey& o)
{
    if (j.contains("alg") && !j.at("alg").is_null())
        o.alg = j.at("alg").get<std::string>();
    if (j.contains("e") && !j.at("e").is_null())
        o.e = j.at("e").get<std::string>();
    if (j.contains("kid") && !j.at("kid").is_null())
        o.kid = j.at("kid").get<std::string>();
    if (j.contains("kty") && !j.at("kty").is_null())
        j.at("kty").get_to(o.kty);
    if (j.contains("n") && !j.at("n").is_null())
        o.n = j.at("n").get<std::string>();
    if (j.contains("use") && !j.at("use").is_null())
        o.use = j.at("use").get<std::string>();
}
inline void to_json(nlohmann::json& j, OauthcommonJWKKey const& o)
{
    j = nlohmann::json{
        {"kty", o.kty}};
    if (o.alg.has_value())
        j["alg"] = o.alg.value();
    if (o.e.has_value())
        j["e"] = o.e.value();
    if (o.kid.has_value())
        j["kid"] = o.kid.value();
    if (o.n.has_value())
        j["n"] = o.n.value();
    if (o.use.has_value())
        j["use"] = o.use.value();
}
inline void from_json(nlohmann::json const& j, OauthcommonUserRevocationListRecord& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("revoked_at") && !j.at("revoked_at").is_null())
        j.at("revoked_at").get_to(o.revoked_at);
}
inline void to_json(nlohmann::json& j, OauthcommonUserRevocationListRecord const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"revoked_at", o.revoked_at}};
}
inline void from_json(nlohmann::json const& j, OauthmodelClientRegisterResponse& o)
{
    if (j.contains("application_type") && !j.at("application_type").is_null())
        o.application_type = j.at("application_type").get<std::string>();
    if (j.contains("client_id") && !j.at("client_id").is_null())
        j.at("client_id").get_to(o.client_id);
    if (j.contains("client_id_issued_at") && !j.at("client_id_issued_at").is_null())
        j.at("client_id_issued_at").get_to(o.client_id_issued_at);
    if (j.contains("client_name") && !j.at("client_name").is_null())
        j.at("client_name").get_to(o.client_name);
    if (j.contains("client_uri") && !j.at("client_uri").is_null())
        o.client_uri = j.at("client_uri").get<std::string>();
    if (j.contains("grant_types") && !j.at("grant_types").is_null())
        o.grant_types = j.at("grant_types").get<std::vector<std::string>>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("redirect_uris") && !j.at("redirect_uris").is_null())
        j.at("redirect_uris").get_to(o.redirect_uris);
    if (j.contains("response_types") && !j.at("response_types").is_null())
        o.response_types = j.at("response_types").get<std::vector<std::string>>();
    if (j.contains("scopes") && !j.at("scopes").is_null())
        o.scopes = j.at("scopes").get<std::vector<std::string>>();
    if (j.contains("token_endpoint_auth_method") && !j.at("token_endpoint_auth_method").is_null())
        o.token_endpoint_auth_method = j.at("token_endpoint_auth_method").get<std::string>();
}
inline void to_json(nlohmann::json& j, OauthmodelClientRegisterResponse const& o)
{
    j = nlohmann::json{
        {"client_id", o.client_id},
        {"client_id_issued_at", o.client_id_issued_at},
        {"client_name", o.client_name},
        {"namespace", o.namespace_},
        {"redirect_uris", o.redirect_uris}};
    if (o.application_type.has_value())
        j["application_type"] = o.application_type.value();
    if (o.client_uri.has_value())
        j["client_uri"] = o.client_uri.value();
    if (o.grant_types.has_value())
        j["grant_types"] = o.grant_types.value();
    if (o.response_types.has_value())
        j["response_types"] = o.response_types.value();
    if (o.scopes.has_value())
        j["scopes"] = o.scopes.value();
    if (o.token_endpoint_auth_method.has_value())
        j["token_endpoint_auth_method"] = o.token_endpoint_auth_method.value();
}
inline void from_json(nlohmann::json const& j, OauthmodelClientRegistrationRequest& o)
{
    if (j.contains("application_type") && !j.at("application_type").is_null())
        o.application_type = j.at("application_type").get<std::string>();
    if (j.contains("client_name") && !j.at("client_name").is_null())
        j.at("client_name").get_to(o.client_name);
    if (j.contains("client_uri") && !j.at("client_uri").is_null())
        o.client_uri = j.at("client_uri").get<std::string>();
    if (j.contains("grant_types") && !j.at("grant_types").is_null())
        o.grant_types = j.at("grant_types").get<std::vector<std::string>>();
    if (j.contains("redirect_uris") && !j.at("redirect_uris").is_null())
        j.at("redirect_uris").get_to(o.redirect_uris);
    if (j.contains("response_types") && !j.at("response_types").is_null())
        o.response_types = j.at("response_types").get<std::vector<std::string>>();
    if (j.contains("scopes") && !j.at("scopes").is_null())
        o.scopes = j.at("scopes").get<std::vector<std::string>>();
    if (j.contains("token_endpoint_auth_method") && !j.at("token_endpoint_auth_method").is_null())
        o.token_endpoint_auth_method = j.at("token_endpoint_auth_method").get<std::string>();
}
inline void to_json(nlohmann::json& j, OauthmodelClientRegistrationRequest const& o)
{
    j = nlohmann::json{
        {"client_name", o.client_name},
        {"redirect_uris", o.redirect_uris}};
    if (o.application_type.has_value())
        j["application_type"] = o.application_type.value();
    if (o.client_uri.has_value())
        j["client_uri"] = o.client_uri.value();
    if (o.grant_types.has_value())
        j["grant_types"] = o.grant_types.value();
    if (o.response_types.has_value())
        j["response_types"] = o.response_types.value();
    if (o.scopes.has_value())
        j["scopes"] = o.scopes.value();
    if (o.token_endpoint_auth_method.has_value())
        j["token_endpoint_auth_method"] = o.token_endpoint_auth_method.value();
}
inline void from_json(nlohmann::json const& j, OauthmodelConsentDetailsResponse& o)
{
    if (j.contains("clientHost") && !j.at("clientHost").is_null())
        j.at("clientHost").get_to(o.client_host);
    if (j.contains("clientId") && !j.at("clientId").is_null())
        j.at("clientId").get_to(o.client_id);
    if (j.contains("clientName") && !j.at("clientName").is_null())
        j.at("clientName").get_to(o.client_name);
    if (j.contains("redirectUri") && !j.at("redirectUri").is_null())
        j.at("redirectUri").get_to(o.redirect_uri);
    if (j.contains("redirectUriHost") && !j.at("redirectUriHost").is_null())
        j.at("redirectUriHost").get_to(o.redirect_uri_host);
    if (j.contains("redirectUriIsLoopback") && !j.at("redirectUriIsLoopback").is_null())
        j.at("redirectUriIsLoopback").get_to(o.redirect_uri_is_loopback);
    if (j.contains("registrationType") && !j.at("registrationType").is_null())
        j.at("registrationType").get_to(o.registration_type);
    if (j.contains("requestId") && !j.at("requestId").is_null())
        j.at("requestId").get_to(o.request_id);
    if (j.contains("requestedScopes") && !j.at("requestedScopes").is_null())
        j.at("requestedScopes").get_to(o.requested_scopes);
}
inline void to_json(nlohmann::json& j, OauthmodelConsentDetailsResponse const& o)
{
    j = nlohmann::json{
        {"clientHost", o.client_host},
        {"clientId", o.client_id},
        {"clientName", o.client_name},
        {"redirectUri", o.redirect_uri},
        {"redirectUriHost", o.redirect_uri_host},
        {"redirectUriIsLoopback", o.redirect_uri_is_loopback},
        {"registrationType", o.registration_type},
        {"requestId", o.request_id},
        {"requestedScopes", o.requested_scopes}};
}
inline void from_json(nlohmann::json const& j, OauthmodelCountryLocationResponse& o)
{
    if (j.contains("city") && !j.at("city").is_null())
        j.at("city").get_to(o.city);
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        j.at("countryCode").get_to(o.country_code);
    if (j.contains("countryName") && !j.at("countryName").is_null())
        j.at("countryName").get_to(o.country_name);
    if (j.contains("state") && !j.at("state").is_null())
        j.at("state").get_to(o.state);
}
inline void to_json(nlohmann::json& j, OauthmodelCountryLocationResponse const& o)
{
    j = nlohmann::json{
        {"city", o.city},
        {"countryCode", o.country_code},
        {"countryName", o.country_name},
        {"state", o.state}};
}
inline void from_json(nlohmann::json const& j, OauthmodelOneTimeLinkingCodeResponse& o)
{
    if (j.contains("exp") && !j.at("exp").is_null())
        j.at("exp").get_to(o.exp);
    if (j.contains("oneTimeLinkCode") && !j.at("oneTimeLinkCode").is_null())
        j.at("oneTimeLinkCode").get_to(o.one_time_link_code);
    if (j.contains("oneTimeLinkUrl") && !j.at("oneTimeLinkUrl").is_null())
        j.at("oneTimeLinkUrl").get_to(o.one_time_link_url);
}
inline void to_json(nlohmann::json& j, OauthmodelOneTimeLinkingCodeResponse const& o)
{
    j = nlohmann::json{
        {"exp", o.exp},
        {"oneTimeLinkCode", o.one_time_link_code},
        {"oneTimeLinkUrl", o.one_time_link_url}};
}
inline void from_json(nlohmann::json const& j, OauthmodelOneTimeLinkingCodeValidationResponse& o)
{
    if (j.contains("expired") && !j.at("expired").is_null())
        j.at("expired").get_to(o.expired);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("valid") && !j.at("valid").is_null())
        j.at("valid").get_to(o.valid);
}
inline void to_json(nlohmann::json& j, OauthmodelOneTimeLinkingCodeValidationResponse const& o)
{
    j = nlohmann::json{
        {"expired", o.expired},
        {"valid", o.valid}};
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
}
inline void from_json(nlohmann::json const& j, OauthmodelPlatformTokenRefreshResponse& o)
{
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("country") && !j.at("country").is_null())
        o.country = j.at("country").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("platformTokenExpiresAt") && !j.at("platformTokenExpiresAt").is_null())
        o.platform_token_expires_at = j.at("platformTokenExpiresAt").get<int64_t>();
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        o.platform_user_id = j.at("platformUserId").get<std::string>();
}
inline void to_json(nlohmann::json& j, OauthmodelPlatformTokenRefreshResponse const& o)
{
    j = nlohmann::json{};
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.country.has_value())
        j["country"] = o.country.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.platform_token_expires_at.has_value())
        j["platformTokenExpiresAt"] = o.platform_token_expires_at.value();
    if (o.platform_user_id.has_value())
        j["platformUserId"] = o.platform_user_id.value();
}
inline void from_json(nlohmann::json const& j, OauthmodelTargetTokenCodeResponse& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
}
inline void to_json(nlohmann::json& j, OauthmodelTargetTokenCodeResponse const& o)
{
    j = nlohmann::json{
        {"code", o.code}};
}
inline void from_json(nlohmann::json const& j, OauthmodelTicketEndpointAction& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("href") && !j.at("href").is_null())
        j.at("href").get_to(o.href);
}
inline void to_json(nlohmann::json& j, OauthmodelTicketEndpointAction const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"href", o.href}};
}
inline void from_json(nlohmann::json const& j, OauthmodelTokenIntrospectResponse& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("aud") && !j.at("aud").is_null())
        o.aud = j.at("aud").get<std::string>();
    if (j.contains("client_id") && !j.at("client_id").is_null())
        o.client_id = j.at("client_id").get<std::string>();
    if (j.contains("exp") && !j.at("exp").is_null())
        o.exp = j.at("exp").get<int64_t>();
    if (j.contains("iat") && !j.at("iat").is_null())
        o.iat = j.at("iat").get<int64_t>();
    if (j.contains("scope") && !j.at("scope").is_null())
        o.scope = j.at("scope").get<std::string>();
    if (j.contains("sub") && !j.at("sub").is_null())
        o.sub = j.at("sub").get<std::string>();
}
inline void to_json(nlohmann::json& j, OauthmodelTokenIntrospectResponse const& o)
{
    j = nlohmann::json{
        {"active", o.active}};
    if (o.aud.has_value())
        j["aud"] = o.aud.value();
    if (o.client_id.has_value())
        j["client_id"] = o.client_id.value();
    if (o.exp.has_value())
        j["exp"] = o.exp.value();
    if (o.iat.has_value())
        j["iat"] = o.iat.value();
    if (o.scope.has_value())
        j["scope"] = o.scope.value();
    if (o.sub.has_value())
        j["sub"] = o.sub.value();
}
inline void from_json(nlohmann::json const& j, OauthmodelTokenThirdPartyResponse& o)
{
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        o.platform_user_id = j.at("platformUserId").get<std::string>();
    if (j.contains("platform_token") && !j.at("platform_token").is_null())
        j.at("platform_token").get_to(o.platform_token);
    if (j.contains("platform_token_expires_at") && !j.at("platform_token_expires_at").is_null())
        o.platform_token_expires_at = j.at("platform_token_expires_at").get<int64_t>();
    if (j.contains("sand_box_id") && !j.at("sand_box_id").is_null())
        o.sand_box_id = j.at("sand_box_id").get<std::string>();
}
inline void to_json(nlohmann::json& j, OauthmodelTokenThirdPartyResponse const& o)
{
    j = nlohmann::json{
        {"platform_token", o.platform_token}};
    if (o.platform_user_id.has_value())
        j["platformUserId"] = o.platform_user_id.value();
    if (o.platform_token_expires_at.has_value())
        j["platform_token_expires_at"] = o.platform_token_expires_at.value();
    if (o.sand_box_id.has_value())
        j["sand_box_id"] = o.sand_box_id.value();
}
inline void from_json(nlohmann::json const& j, OauthmodelUserBan& o)
{
    if (j.contains("comment") && !j.at("comment").is_null())
        j.at("comment").get_to(o.comment);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
}
inline void to_json(nlohmann::json& j, OauthmodelUserBan const& o)
{
    j = nlohmann::json{
        {"comment", o.comment},
        {"endDate", o.end_date},
        {"reason", o.reason}};
}
inline void from_json(nlohmann::json const& j, PlatformDLCAggResponse& o)
{
    if (j.contains("totalCount") && !j.at("totalCount").is_null())
        j.at("totalCount").get_to(o.total_count);
}
inline void to_json(nlohmann::json& j, PlatformDLCAggResponse const& o)
{
    j = nlohmann::json{
        {"totalCount", o.total_count}};
}
inline void from_json(nlohmann::json const& j, PlatformWalletAggResponse& o)
{
    if (j.contains("balance") && !j.at("balance").is_null())
        j.at("balance").get_to(o.balance);
    if (j.contains("currencyCode") && !j.at("currencyCode").is_null())
        j.at("currencyCode").get_to(o.currency_code);
    if (j.contains("currencySymbol") && !j.at("currencySymbol").is_null())
        j.at("currencySymbol").get_to(o.currency_symbol);
}
inline void to_json(nlohmann::json& j, PlatformWalletAggResponse const& o)
{
    j = nlohmann::json{
        {"balance", o.balance},
        {"currencyCode", o.currency_code},
        {"currencySymbol", o.currency_symbol}};
}
inline void from_json(nlohmann::json const& j, RestPermission& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
}
inline void to_json(nlohmann::json& j, RestPermission const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resource", o.resource}};
}
inline void from_json(nlohmann::json const& j, AccountUserResponse& o)
{
    if (j.contains("authType") && !j.at("authType").is_null())
        j.at("authType").get_to(o.auth_type);
    if (j.contains("bans") && !j.at("bans").is_null())
        j.at("bans").get_to(o.bans);
    if (j.contains("country") && !j.at("country").is_null())
        j.at("country").get_to(o.country);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        j.at("dateOfBirth").get_to(o.date_of_birth);
    if (j.contains("deletionStatus") && !j.at("deletionStatus").is_null())
        j.at("deletionStatus").get_to(o.deletion_status);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("emailVerified") && !j.at("emailVerified").is_null())
        j.at("emailVerified").get_to(o.email_verified);
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("lastDateOfBirthChangedTime") && !j.at("lastDateOfBirthChangedTime").is_null())
        j.at("lastDateOfBirthChangedTime").get_to(o.last_date_of_birth_changed_time);
    if (j.contains("lastEnabledChangedTime") && !j.at("lastEnabledChangedTime").is_null())
        j.at("lastEnabledChangedTime").get_to(o.last_enabled_changed_time);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("newEmailAddress") && !j.at("newEmailAddress").is_null())
        o.new_email_address = j.at("newEmailAddress").get<std::string>();
    if (j.contains("oldEmailAddress") && !j.at("oldEmailAddress").is_null())
        j.at("oldEmailAddress").get_to(o.old_email_address);
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("phoneNumber") && !j.at("phoneNumber").is_null())
        o.phone_number = j.at("phoneNumber").get<std::string>();
    if (j.contains("phoneVerified") && !j.at("phoneVerified").is_null())
        j.at("phoneVerified").get_to(o.phone_verified);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        o.platform_user_id = j.at("platformUserId").get<std::string>();
    if (j.contains("roles") && !j.at("roles").is_null())
        j.at("roles").get_to(o.roles);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("username") && !j.at("username").is_null())
        o.username = j.at("username").get<std::string>();
}
inline void to_json(nlohmann::json& j, AccountUserResponse const& o)
{
    j = nlohmann::json{
        {"authType", o.auth_type},
        {"bans", o.bans},
        {"country", o.country},
        {"createdAt", o.created_at},
        {"dateOfBirth", o.date_of_birth},
        {"deletionStatus", o.deletion_status},
        {"displayName", o.display_name},
        {"emailAddress", o.email_address},
        {"emailVerified", o.email_verified},
        {"enabled", o.enabled},
        {"lastDateOfBirthChangedTime", o.last_date_of_birth_changed_time},
        {"lastEnabledChangedTime", o.last_enabled_changed_time},
        {"namespace", o.namespace_},
        {"oldEmailAddress", o.old_email_address},
        {"permissions", o.permissions},
        {"phoneVerified", o.phone_verified},
        {"roles", o.roles},
        {"userId", o.user_id}};
    if (o.new_email_address.has_value())
        j["newEmailAddress"] = o.new_email_address.value();
    if (o.phone_number.has_value())
        j["phoneNumber"] = o.phone_number.value();
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
    if (o.platform_user_id.has_value())
        j["platformUserId"] = o.platform_user_id.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.username.has_value())
        j["username"] = o.username.value();
}
inline void from_json(nlohmann::json const& j, AccountCreateTestUsersResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, AccountCreateTestUsersResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, AccountcommonPermissionGroup& o)
{
    if (j.contains("group") && !j.at("group").is_null())
        j.at("group").get_to(o.group);
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
}
inline void to_json(nlohmann::json& j, AccountcommonPermissionGroup const& o)
{
    j = nlohmann::json{
        {"group", o.group},
        {"groupId", o.group_id},
        {"permissions", o.permissions}};
}
inline void from_json(nlohmann::json const& j, Validation& o)
{
    if (j.contains("allowAllSpecialCharacters") && !j.at("allowAllSpecialCharacters").is_null())
        j.at("allowAllSpecialCharacters").get_to(o.allow_all_special_characters);
    if (j.contains("allowDigit") && !j.at("allowDigit").is_null())
        j.at("allowDigit").get_to(o.allow_digit);
    if (j.contains("allowLetter") && !j.at("allowLetter").is_null())
        j.at("allowLetter").get_to(o.allow_letter);
    if (j.contains("allowSpace") && !j.at("allowSpace").is_null())
        j.at("allowSpace").get_to(o.allow_space);
    if (j.contains("allowUnicode") && !j.at("allowUnicode").is_null())
        j.at("allowUnicode").get_to(o.allow_unicode);
    if (j.contains("avatarConfig") && !j.at("avatarConfig").is_null())
        o.avatar_config = j.at("avatarConfig").get<models::AccountcommonAvatarConfig>();
    if (j.contains("blockedWord") && !j.at("blockedWord").is_null())
        j.at("blockedWord").get_to(o.blocked_word);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("isCustomRegex") && !j.at("isCustomRegex").is_null())
        j.at("isCustomRegex").get_to(o.is_custom_regex);
    if (j.contains("letterCase") && !j.at("letterCase").is_null())
        j.at("letterCase").get_to(o.letter_case);
    if (j.contains("maxLength") && !j.at("maxLength").is_null())
        j.at("maxLength").get_to(o.max_length);
    if (j.contains("maxRepeatingAlphaNum") && !j.at("maxRepeatingAlphaNum").is_null())
        j.at("maxRepeatingAlphaNum").get_to(o.max_repeating_alpha_num);
    if (j.contains("maxRepeatingSpecialCharacter") && !j.at("maxRepeatingSpecialCharacter").is_null())
        j.at("maxRepeatingSpecialCharacter").get_to(o.max_repeating_special_character);
    if (j.contains("minCharType") && !j.at("minCharType").is_null())
        j.at("minCharType").get_to(o.min_char_type);
    if (j.contains("minLength") && !j.at("minLength").is_null())
        j.at("minLength").get_to(o.min_length);
    if (j.contains("profanityFilter") && !j.at("profanityFilter").is_null())
        j.at("profanityFilter").get_to(o.profanity_filter);
    if (j.contains("regex") && !j.at("regex").is_null())
        j.at("regex").get_to(o.regex);
    if (j.contains("specialCharacterLocation") && !j.at("specialCharacterLocation").is_null())
        j.at("specialCharacterLocation").get_to(o.special_character_location);
    if (j.contains("specialCharacters") && !j.at("specialCharacters").is_null())
        j.at("specialCharacters").get_to(o.special_characters);
}
inline void to_json(nlohmann::json& j, Validation const& o)
{
    j = nlohmann::json{
        {"allowAllSpecialCharacters", o.allow_all_special_characters},
        {"allowDigit", o.allow_digit},
        {"allowLetter", o.allow_letter},
        {"allowSpace", o.allow_space},
        {"allowUnicode", o.allow_unicode},
        {"blockedWord", o.blocked_word},
        {"description", o.description},
        {"isCustomRegex", o.is_custom_regex},
        {"letterCase", o.letter_case},
        {"maxLength", o.max_length},
        {"maxRepeatingAlphaNum", o.max_repeating_alpha_num},
        {"maxRepeatingSpecialCharacter", o.max_repeating_special_character},
        {"minCharType", o.min_char_type},
        {"minLength", o.min_length},
        {"profanityFilter", o.profanity_filter},
        {"regex", o.regex},
        {"specialCharacterLocation", o.special_character_location},
        {"specialCharacters", o.special_characters}};
    if (o.avatar_config.has_value())
        j["avatarConfig"] = o.avatar_config.value();
}
inline void from_json(nlohmann::json const& j, ModelInputValidationConfigVersion& o)
{
    if (j.contains("allowAllSpecialCharacters") && !j.at("allowAllSpecialCharacters").is_null())
        j.at("allowAllSpecialCharacters").get_to(o.allow_all_special_characters);
    if (j.contains("allowDigit") && !j.at("allowDigit").is_null())
        j.at("allowDigit").get_to(o.allow_digit);
    if (j.contains("allowLetter") && !j.at("allowLetter").is_null())
        j.at("allowLetter").get_to(o.allow_letter);
    if (j.contains("allowSpace") && !j.at("allowSpace").is_null())
        j.at("allowSpace").get_to(o.allow_space);
    if (j.contains("allowUnicode") && !j.at("allowUnicode").is_null())
        j.at("allowUnicode").get_to(o.allow_unicode);
    if (j.contains("avatarConfig") && !j.at("avatarConfig").is_null())
        o.avatar_config = j.at("avatarConfig").get<models::AccountcommonAvatarConfig>();
    if (j.contains("blockedWord") && !j.at("blockedWord").is_null())
        j.at("blockedWord").get_to(o.blocked_word);
    if (j.contains("isCustomRegex") && !j.at("isCustomRegex").is_null())
        j.at("isCustomRegex").get_to(o.is_custom_regex);
    if (j.contains("letterCase") && !j.at("letterCase").is_null())
        j.at("letterCase").get_to(o.letter_case);
    if (j.contains("maxLength") && !j.at("maxLength").is_null())
        j.at("maxLength").get_to(o.max_length);
    if (j.contains("maxRepeatingAlphaNum") && !j.at("maxRepeatingAlphaNum").is_null())
        j.at("maxRepeatingAlphaNum").get_to(o.max_repeating_alpha_num);
    if (j.contains("maxRepeatingSpecialCharacter") && !j.at("maxRepeatingSpecialCharacter").is_null())
        j.at("maxRepeatingSpecialCharacter").get_to(o.max_repeating_special_character);
    if (j.contains("minCharType") && !j.at("minCharType").is_null())
        j.at("minCharType").get_to(o.min_char_type);
    if (j.contains("minLength") && !j.at("minLength").is_null())
        j.at("minLength").get_to(o.min_length);
    if (j.contains("profanityFilter") && !j.at("profanityFilter").is_null())
        o.profanity_filter = j.at("profanityFilter").get<std::string>();
    if (j.contains("regex") && !j.at("regex").is_null())
        j.at("regex").get_to(o.regex);
    if (j.contains("specialCharacterLocation") && !j.at("specialCharacterLocation").is_null())
        j.at("specialCharacterLocation").get_to(o.special_character_location);
    if (j.contains("specialCharacters") && !j.at("specialCharacters").is_null())
        j.at("specialCharacters").get_to(o.special_characters);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ModelInputValidationConfigVersion const& o)
{
    j = nlohmann::json{
        {"allowAllSpecialCharacters", o.allow_all_special_characters},
        {"allowDigit", o.allow_digit},
        {"allowLetter", o.allow_letter},
        {"allowSpace", o.allow_space},
        {"allowUnicode", o.allow_unicode},
        {"blockedWord", o.blocked_word},
        {"isCustomRegex", o.is_custom_regex},
        {"letterCase", o.letter_case},
        {"maxLength", o.max_length},
        {"maxRepeatingAlphaNum", o.max_repeating_alpha_num},
        {"maxRepeatingSpecialCharacter", o.max_repeating_special_character},
        {"minCharType", o.min_char_type},
        {"minLength", o.min_length},
        {"regex", o.regex},
        {"specialCharacterLocation", o.special_character_location},
        {"specialCharacters", o.special_characters},
        {"version", o.version}};
    if (o.avatar_config.has_value())
        j["avatarConfig"] = o.avatar_config.value();
    if (o.profanity_filter.has_value())
        j["profanityFilter"] = o.profanity_filter.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonBanReasons& o)
{
    if (j.contains("reasons") && !j.at("reasons").is_null())
        j.at("reasons").get_to(o.reasons);
}
inline void to_json(nlohmann::json& j, AccountcommonBanReasons const& o)
{
    j = nlohmann::json{
        {"reasons", o.reasons}};
}
inline void from_json(nlohmann::json const& j, ModelUserBanResponse& o)
{
    if (j.contains("ban") && !j.at("ban").is_null())
        j.at("ban").get_to(o.ban);
    if (j.contains("banId") && !j.at("banId").is_null())
        j.at("banId").get_to(o.ban_id);
    if (j.contains("bannedBy") && !j.at("bannedBy").is_null())
        j.at("bannedBy").get_to(o.banned_by);
    if (j.contains("comment") && !j.at("comment").is_null())
        j.at("comment").get_to(o.comment);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("disabledDate") && !j.at("disabledDate").is_null())
        j.at("disabledDate").get_to(o.disabled_date);
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserBanResponse const& o)
{
    j = nlohmann::json{
        {"ban", o.ban},
        {"banId", o.ban_id},
        {"bannedBy", o.banned_by},
        {"comment", o.comment},
        {"createdAt", o.created_at},
        {"disabledDate", o.disabled_date},
        {"enabled", o.enabled},
        {"endDate", o.end_date},
        {"namespace", o.namespace_},
        {"reason", o.reason},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelUserBanWithStatus& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("ban") && !j.at("ban").is_null())
        j.at("ban").get_to(o.ban);
    if (j.contains("banId") && !j.at("banId").is_null())
        j.at("banId").get_to(o.ban_id);
    if (j.contains("bannedBy") && !j.at("bannedBy").is_null())
        j.at("bannedBy").get_to(o.banned_by);
    if (j.contains("comment") && !j.at("comment").is_null())
        j.at("comment").get_to(o.comment);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("disabledDate") && !j.at("disabledDate").is_null())
        j.at("disabledDate").get_to(o.disabled_date);
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("endDate") && !j.at("endDate").is_null())
        j.at("endDate").get_to(o.end_date);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserBanWithStatus const& o)
{
    j = nlohmann::json{
        {"active", o.active},
        {"ban", o.ban},
        {"banId", o.ban_id},
        {"bannedBy", o.banned_by},
        {"comment", o.comment},
        {"createdAt", o.created_at},
        {"disabledDate", o.disabled_date},
        {"enabled", o.enabled},
        {"endDate", o.end_date},
        {"namespace", o.namespace_},
        {"reason", o.reason},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, AccountcommonClientPermissions& o)
{
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
}
inline void to_json(nlohmann::json& j, AccountcommonClientPermissions const& o)
{
    j = nlohmann::json{
        {"permissions", o.permissions}};
}
inline void from_json(nlohmann::json const& j, AccountcommonClientModulePermission& o)
{
    if (j.contains("moduleId") && !j.at("moduleId").is_null())
        j.at("moduleId").get_to(o.module_id);
    if (j.contains("selectedGroups") && !j.at("selectedGroups").is_null())
        j.at("selectedGroups").get_to(o.selected_groups);
}
inline void to_json(nlohmann::json& j, AccountcommonClientModulePermission const& o)
{
    j = nlohmann::json{
        {"moduleId", o.module_id},
        {"selectedGroups", o.selected_groups}};
}
inline void from_json(nlohmann::json const& j, AccountcommonBan& o)
{
    if (j.contains("ban") && !j.at("ban").is_null())
        j.at("ban").get_to(o.ban);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("descriptions") && !j.at("descriptions").is_null())
        o.descriptions = j.at("descriptions").get<models::AccountcommonDescription>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, AccountcommonBan const& o)
{
    j = nlohmann::json{
        {"ban", o.ban},
        {"type", o.type}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.descriptions.has_value())
        j["descriptions"] = o.descriptions.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonSsoConfigPatchReq& o)
{
    if (j.contains("googleKey") && !j.at("googleKey").is_null())
        o.google_key = j.at("googleKey").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("groupConfigs") && !j.at("groupConfigs").is_null())
        o.group_configs = j.at("groupConfigs").get<std::vector<models::AccountcommonGroupAndRoleMappingForPatch>>();
}
inline void to_json(nlohmann::json& j, AccountcommonSsoConfigPatchReq const& o)
{
    j = nlohmann::json{};
    if (o.google_key.has_value())
        j["googleKey"] = o.google_key.value();
    if (o.group_configs.has_value())
        j["groupConfigs"] = o.group_configs.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonSsoConfig& o)
{
    if (j.contains("googleKey") && !j.at("googleKey").is_null())
        j.at("googleKey").get_to(o.google_key);
    if (j.contains("groupConfigs") && !j.at("groupConfigs").is_null())
        j.at("groupConfigs").get_to(o.group_configs);
}
inline void to_json(nlohmann::json& j, AccountcommonSsoConfig const& o)
{
    j = nlohmann::json{
        {"googleKey", o.google_key},
        {"groupConfigs", o.group_configs}};
}
inline void from_json(nlohmann::json const& j, ModelValidationDetail& o)
{
    if (j.contains("allowAllSpecialCharacters") && !j.at("allowAllSpecialCharacters").is_null())
        j.at("allowAllSpecialCharacters").get_to(o.allow_all_special_characters);
    if (j.contains("allowDigit") && !j.at("allowDigit").is_null())
        j.at("allowDigit").get_to(o.allow_digit);
    if (j.contains("allowLetter") && !j.at("allowLetter").is_null())
        j.at("allowLetter").get_to(o.allow_letter);
    if (j.contains("allowSpace") && !j.at("allowSpace").is_null())
        j.at("allowSpace").get_to(o.allow_space);
    if (j.contains("allowUnicode") && !j.at("allowUnicode").is_null())
        j.at("allowUnicode").get_to(o.allow_unicode);
    if (j.contains("avatarConfig") && !j.at("avatarConfig").is_null())
        o.avatar_config = j.at("avatarConfig").get<models::AccountcommonAvatarConfig>();
    if (j.contains("blockedWord") && !j.at("blockedWord").is_null())
        j.at("blockedWord").get_to(o.blocked_word);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("isCustomRegex") && !j.at("isCustomRegex").is_null())
        j.at("isCustomRegex").get_to(o.is_custom_regex);
    if (j.contains("letterCase") && !j.at("letterCase").is_null())
        j.at("letterCase").get_to(o.letter_case);
    if (j.contains("maxLength") && !j.at("maxLength").is_null())
        j.at("maxLength").get_to(o.max_length);
    if (j.contains("maxRepeatingAlphaNum") && !j.at("maxRepeatingAlphaNum").is_null())
        j.at("maxRepeatingAlphaNum").get_to(o.max_repeating_alpha_num);
    if (j.contains("maxRepeatingSpecialCharacter") && !j.at("maxRepeatingSpecialCharacter").is_null())
        j.at("maxRepeatingSpecialCharacter").get_to(o.max_repeating_special_character);
    if (j.contains("minCharType") && !j.at("minCharType").is_null())
        j.at("minCharType").get_to(o.min_char_type);
    if (j.contains("minLength") && !j.at("minLength").is_null())
        j.at("minLength").get_to(o.min_length);
    if (j.contains("profanityFilter") && !j.at("profanityFilter").is_null())
        o.profanity_filter = j.at("profanityFilter").get<std::string>();
    if (j.contains("regex") && !j.at("regex").is_null())
        j.at("regex").get_to(o.regex);
    if (j.contains("specialCharacterLocation") && !j.at("specialCharacterLocation").is_null())
        j.at("specialCharacterLocation").get_to(o.special_character_location);
    if (j.contains("specialCharacters") && !j.at("specialCharacters").is_null())
        j.at("specialCharacters").get_to(o.special_characters);
}
inline void to_json(nlohmann::json& j, ModelValidationDetail const& o)
{
    j = nlohmann::json{
        {"allowAllSpecialCharacters", o.allow_all_special_characters},
        {"allowDigit", o.allow_digit},
        {"allowLetter", o.allow_letter},
        {"allowSpace", o.allow_space},
        {"allowUnicode", o.allow_unicode},
        {"blockedWord", o.blocked_word},
        {"description", o.description},
        {"isCustomRegex", o.is_custom_regex},
        {"letterCase", o.letter_case},
        {"maxLength", o.max_length},
        {"maxRepeatingAlphaNum", o.max_repeating_alpha_num},
        {"maxRepeatingSpecialCharacter", o.max_repeating_special_character},
        {"minCharType", o.min_char_type},
        {"minLength", o.min_length},
        {"regex", o.regex},
        {"specialCharacterLocation", o.special_character_location},
        {"specialCharacters", o.special_characters}};
    if (o.avatar_config.has_value())
        j["avatarConfig"] = o.avatar_config.value();
    if (o.profanity_filter.has_value())
        j["profanityFilter"] = o.profanity_filter.value();
}
inline void from_json(nlohmann::json const& j, ModelValidationDetailPublic& o)
{
    if (j.contains("allowAllSpecialCharacters") && !j.at("allowAllSpecialCharacters").is_null())
        j.at("allowAllSpecialCharacters").get_to(o.allow_all_special_characters);
    if (j.contains("allowDigit") && !j.at("allowDigit").is_null())
        j.at("allowDigit").get_to(o.allow_digit);
    if (j.contains("allowLetter") && !j.at("allowLetter").is_null())
        j.at("allowLetter").get_to(o.allow_letter);
    if (j.contains("allowSpace") && !j.at("allowSpace").is_null())
        j.at("allowSpace").get_to(o.allow_space);
    if (j.contains("allowUnicode") && !j.at("allowUnicode").is_null())
        j.at("allowUnicode").get_to(o.allow_unicode);
    if (j.contains("avatarConfig") && !j.at("avatarConfig").is_null())
        o.avatar_config = j.at("avatarConfig").get<models::AccountcommonAvatarConfig>();
    if (j.contains("blockedWord") && !j.at("blockedWord").is_null())
        j.at("blockedWord").get_to(o.blocked_word);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("isCustomRegex") && !j.at("isCustomRegex").is_null())
        j.at("isCustomRegex").get_to(o.is_custom_regex);
    if (j.contains("letterCase") && !j.at("letterCase").is_null())
        j.at("letterCase").get_to(o.letter_case);
    if (j.contains("maxLength") && !j.at("maxLength").is_null())
        j.at("maxLength").get_to(o.max_length);
    if (j.contains("maxRepeatingAlphaNum") && !j.at("maxRepeatingAlphaNum").is_null())
        j.at("maxRepeatingAlphaNum").get_to(o.max_repeating_alpha_num);
    if (j.contains("maxRepeatingSpecialCharacter") && !j.at("maxRepeatingSpecialCharacter").is_null())
        j.at("maxRepeatingSpecialCharacter").get_to(o.max_repeating_special_character);
    if (j.contains("minCharType") && !j.at("minCharType").is_null())
        j.at("minCharType").get_to(o.min_char_type);
    if (j.contains("minLength") && !j.at("minLength").is_null())
        j.at("minLength").get_to(o.min_length);
    if (j.contains("profanityFilter") && !j.at("profanityFilter").is_null())
        o.profanity_filter = j.at("profanityFilter").get<std::string>();
    if (j.contains("regex") && !j.at("regex").is_null())
        j.at("regex").get_to(o.regex);
    if (j.contains("specialCharacterLocation") && !j.at("specialCharacterLocation").is_null())
        j.at("specialCharacterLocation").get_to(o.special_character_location);
    if (j.contains("specialCharacters") && !j.at("specialCharacters").is_null())
        j.at("specialCharacters").get_to(o.special_characters);
}
inline void to_json(nlohmann::json& j, ModelValidationDetailPublic const& o)
{
    j = nlohmann::json{
        {"allowAllSpecialCharacters", o.allow_all_special_characters},
        {"allowDigit", o.allow_digit},
        {"allowLetter", o.allow_letter},
        {"allowSpace", o.allow_space},
        {"allowUnicode", o.allow_unicode},
        {"blockedWord", o.blocked_word},
        {"description", o.description},
        {"isCustomRegex", o.is_custom_regex},
        {"letterCase", o.letter_case},
        {"maxLength", o.max_length},
        {"maxRepeatingAlphaNum", o.max_repeating_alpha_num},
        {"maxRepeatingSpecialCharacter", o.max_repeating_special_character},
        {"minCharType", o.min_char_type},
        {"minLength", o.min_length},
        {"regex", o.regex},
        {"specialCharacterLocation", o.special_character_location},
        {"specialCharacters", o.special_characters}};
    if (o.avatar_config.has_value())
        j["avatarConfig"] = o.avatar_config.value();
    if (o.profanity_filter.has_value())
        j["profanityFilter"] = o.profanity_filter.value();
}
inline void from_json(nlohmann::json const& j, ModelUserInvitation& o)
{
    if (j.contains("acceptanceLink") && !j.at("acceptanceLink").is_null())
        o.acceptance_link = j.at("acceptanceLink").get<std::string>();
    if (j.contains("additionalData") && !j.at("additionalData").is_null())
        o.additional_data = j.at("additionalData").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("email") && !j.at("email").is_null())
        j.at("email").get_to(o.email);
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        j.at("expiredAt").get_to(o.expired_at);
    if (j.contains("id") && !j.at("id").is_null())
        o.id = j.at("id").get<std::string>();
    if (j.contains("isNewStudio") && !j.at("isNewStudio").is_null())
        o.is_new_studio = j.at("isNewStudio").get<bool>();
    if (j.contains("languageTag") && !j.at("languageTag").is_null())
        o.language_tag = j.at("languageTag").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("namespaceDisplayName") && !j.at("namespaceDisplayName").is_null())
        o.namespace_display_name = j.at("namespaceDisplayName").get<std::string>();
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        o.platform_user_id = j.at("platformUserId").get<std::string>();
    if (j.contains("roles") && !j.at("roles").is_null())
        j.at("roles").get_to(o.roles);
    if (j.contains("studioNamespace") && !j.at("studioNamespace").is_null())
        o.studio_namespace = j.at("studioNamespace").get<std::string>();
    if (j.contains("verificationMethod") && !j.at("verificationMethod").is_null())
        o.verification_method = j.at("verificationMethod").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUserInvitation const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"email", o.email},
        {"expiredAt", o.expired_at},
        {"roles", o.roles}};
    if (o.acceptance_link.has_value())
        j["acceptanceLink"] = o.acceptance_link.value();
    if (o.additional_data.has_value())
        j["additionalData"] = o.additional_data.value();
    if (o.id.has_value())
        j["id"] = o.id.value();
    if (o.is_new_studio.has_value())
        j["isNewStudio"] = o.is_new_studio.value();
    if (o.language_tag.has_value())
        j["languageTag"] = o.language_tag.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.namespace_display_name.has_value())
        j["namespaceDisplayName"] = o.namespace_display_name.value();
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
    if (o.platform_user_id.has_value())
        j["platformUserId"] = o.platform_user_id.value();
    if (o.studio_namespace.has_value())
        j["studioNamespace"] = o.studio_namespace.value();
    if (o.verification_method.has_value())
        j["verificationMethod"] = o.verification_method.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonReplaceRolePermission& o)
{
    if (j.contains("replacement") && !j.at("replacement").is_null())
        j.at("replacement").get_to(o.replacement);
    if (j.contains("target") && !j.at("target").is_null())
        j.at("target").get_to(o.target);
}
inline void to_json(nlohmann::json& j, AccountcommonReplaceRolePermission const& o)
{
    j = nlohmann::json{
        {"replacement", o.replacement},
        {"target", o.target}};
}
inline void from_json(nlohmann::json const& j, ModelRoleOverrideSourceResponse& o)
{
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
}
inline void to_json(nlohmann::json& j, ModelRoleOverrideSourceResponse const& o)
{
    j = nlohmann::json{
        {"permissions", o.permissions}};
}
inline void from_json(nlohmann::json const& j, ModelLinkingHistoryResponseWithPagination& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, ModelLinkingHistoryResponseWithPagination const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging},
        {"totalData", o.total_data}};
}
inline void from_json(nlohmann::json const& j, ModelRoleNamesResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelRoleNamesResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, AccountcommonPermissions& o)
{
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
}
inline void to_json(nlohmann::json& j, AccountcommonPermissions const& o)
{
    j = nlohmann::json{
        {"permissions", o.permissions}};
}
inline void from_json(nlohmann::json const& j, ModelRoleResponse& o)
{
    if (j.contains("adminRole") && !j.at("adminRole").is_null())
        j.at("adminRole").get_to(o.admin_role);
    if (j.contains("isWildcard") && !j.at("isWildcard").is_null())
        j.at("isWildcard").get_to(o.is_wildcard);
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("roleName") && !j.at("roleName").is_null())
        j.at("roleName").get_to(o.role_name);
}
inline void to_json(nlohmann::json& j, ModelRoleResponse const& o)
{
    j = nlohmann::json{
        {"adminRole", o.admin_role},
        {"isWildcard", o.is_wildcard},
        {"permissions", o.permissions},
        {"roleId", o.role_id},
        {"roleName", o.role_name}};
}
inline void from_json(nlohmann::json const& j, ModelRoleV4Response& o)
{
    if (j.contains("adminRole") && !j.at("adminRole").is_null())
        j.at("adminRole").get_to(o.admin_role);
    if (j.contains("isWildcard") && !j.at("isWildcard").is_null())
        j.at("isWildcard").get_to(o.is_wildcard);
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("roleName") && !j.at("roleName").is_null())
        j.at("roleName").get_to(o.role_name);
}
inline void to_json(nlohmann::json& j, ModelRoleV4Response const& o)
{
    j = nlohmann::json{
        {"adminRole", o.admin_role},
        {"isWildcard", o.is_wildcard},
        {"permissions", o.permissions},
        {"roleId", o.role_id},
        {"roleName", o.role_name}};
}
inline void from_json(nlohmann::json const& j, OauthmodelTokenResponse& o)
{
    if (j.contains("access_token") && !j.at("access_token").is_null())
        j.at("access_token").get_to(o.access_token);
    if (j.contains("bans") && !j.at("bans").is_null())
        o.bans = j.at("bans").get<std::vector<models::AccountcommonJWTBan>>();
    if (j.contains("display_name") && !j.at("display_name").is_null())
        o.display_name = j.at("display_name").get<std::string>();
    if (j.contains("expires_in") && !j.at("expires_in").is_null())
        j.at("expires_in").get_to(o.expires_in);
    if (j.contains("is_comply") && !j.at("is_comply").is_null())
        o.is_comply = j.at("is_comply").get<bool>();
    if (j.contains("jflgs") && !j.at("jflgs").is_null())
        o.jflgs = j.at("jflgs").get<int32_t>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("namespace_roles") && !j.at("namespace_roles").is_null())
        o.namespace_roles = j.at("namespace_roles").get<std::vector<models::AccountcommonNamespaceRole>>();
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("platform_id") && !j.at("platform_id").is_null())
        o.platform_id = j.at("platform_id").get<std::string>();
    if (j.contains("platform_user_id") && !j.at("platform_user_id").is_null())
        o.platform_user_id = j.at("platform_user_id").get<std::string>();
    if (j.contains("refresh_expires_in") && !j.at("refresh_expires_in").is_null())
        o.refresh_expires_in = j.at("refresh_expires_in").get<int32_t>();
    if (j.contains("refresh_token") && !j.at("refresh_token").is_null())
        o.refresh_token = j.at("refresh_token").get<std::string>();
    if (j.contains("roles") && !j.at("roles").is_null())
        o.roles = j.at("roles").get<std::vector<std::string>>();
    if (j.contains("scope") && !j.at("scope").is_null())
        j.at("scope").get_to(o.scope);
    if (j.contains("simultaneous_platform_id") && !j.at("simultaneous_platform_id").is_null())
        o.simultaneous_platform_id = j.at("simultaneous_platform_id").get<std::string>();
    if (j.contains("simultaneous_platform_user_id") && !j.at("simultaneous_platform_user_id").is_null())
        o.simultaneous_platform_user_id = j.at("simultaneous_platform_user_id").get<std::string>();
    if (j.contains("token_type") && !j.at("token_type").is_null())
        j.at("token_type").get_to(o.token_type);
    if (j.contains("unique_display_name") && !j.at("unique_display_name").is_null())
        o.unique_display_name = j.at("unique_display_name").get<std::string>();
    if (j.contains("user_id") && !j.at("user_id").is_null())
        o.user_id = j.at("user_id").get<std::string>();
    if (j.contains("xuid") && !j.at("xuid").is_null())
        o.xuid = j.at("xuid").get<std::string>();
}
inline void to_json(nlohmann::json& j, OauthmodelTokenResponse const& o)
{
    j = nlohmann::json{
        {"access_token", o.access_token},
        {"expires_in", o.expires_in},
        {"namespace", o.namespace_},
        {"permissions", o.permissions},
        {"scope", o.scope},
        {"token_type", o.token_type}};
    if (o.bans.has_value())
        j["bans"] = o.bans.value();
    if (o.display_name.has_value())
        j["display_name"] = o.display_name.value();
    if (o.is_comply.has_value())
        j["is_comply"] = o.is_comply.value();
    if (o.jflgs.has_value())
        j["jflgs"] = o.jflgs.value();
    if (o.namespace_roles.has_value())
        j["namespace_roles"] = o.namespace_roles.value();
    if (o.platform_id.has_value())
        j["platform_id"] = o.platform_id.value();
    if (o.platform_user_id.has_value())
        j["platform_user_id"] = o.platform_user_id.value();
    if (o.refresh_expires_in.has_value())
        j["refresh_expires_in"] = o.refresh_expires_in.value();
    if (o.refresh_token.has_value())
        j["refresh_token"] = o.refresh_token.value();
    if (o.roles.has_value())
        j["roles"] = o.roles.value();
    if (o.simultaneous_platform_id.has_value())
        j["simultaneous_platform_id"] = o.simultaneous_platform_id.value();
    if (o.simultaneous_platform_user_id.has_value())
        j["simultaneous_platform_user_id"] = o.simultaneous_platform_user_id.value();
    if (o.unique_display_name.has_value())
        j["unique_display_name"] = o.unique_display_name.value();
    if (o.user_id.has_value())
        j["user_id"] = o.user_id.value();
    if (o.xuid.has_value())
        j["xuid"] = o.xuid.value();
}
inline void from_json(nlohmann::json const& j, OauthmodelTokenWithDeviceCookieResponse& o)
{
    if (j.contains("access_token") && !j.at("access_token").is_null())
        j.at("access_token").get_to(o.access_token);
    if (j.contains("auth_trust_id") && !j.at("auth_trust_id").is_null())
        o.auth_trust_id = j.at("auth_trust_id").get<std::string>();
    if (j.contains("bans") && !j.at("bans").is_null())
        o.bans = j.at("bans").get<std::vector<models::AccountcommonJWTBan>>();
    if (j.contains("display_name") && !j.at("display_name").is_null())
        o.display_name = j.at("display_name").get<std::string>();
    if (j.contains("expires_in") && !j.at("expires_in").is_null())
        j.at("expires_in").get_to(o.expires_in);
    if (j.contains("is_comply") && !j.at("is_comply").is_null())
        o.is_comply = j.at("is_comply").get<bool>();
    if (j.contains("jflgs") && !j.at("jflgs").is_null())
        o.jflgs = j.at("jflgs").get<int32_t>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("namespace_roles") && !j.at("namespace_roles").is_null())
        o.namespace_roles = j.at("namespace_roles").get<std::vector<models::AccountcommonNamespaceRole>>();
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("platform_id") && !j.at("platform_id").is_null())
        o.platform_id = j.at("platform_id").get<std::string>();
    if (j.contains("platform_user_id") && !j.at("platform_user_id").is_null())
        o.platform_user_id = j.at("platform_user_id").get<std::string>();
    if (j.contains("refresh_expires_in") && !j.at("refresh_expires_in").is_null())
        o.refresh_expires_in = j.at("refresh_expires_in").get<int32_t>();
    if (j.contains("refresh_token") && !j.at("refresh_token").is_null())
        o.refresh_token = j.at("refresh_token").get<std::string>();
    if (j.contains("roles") && !j.at("roles").is_null())
        o.roles = j.at("roles").get<std::vector<std::string>>();
    if (j.contains("scope") && !j.at("scope").is_null())
        j.at("scope").get_to(o.scope);
    if (j.contains("simultaneous_platform_id") && !j.at("simultaneous_platform_id").is_null())
        o.simultaneous_platform_id = j.at("simultaneous_platform_id").get<std::string>();
    if (j.contains("simultaneous_platform_user_id") && !j.at("simultaneous_platform_user_id").is_null())
        o.simultaneous_platform_user_id = j.at("simultaneous_platform_user_id").get<std::string>();
    if (j.contains("token_type") && !j.at("token_type").is_null())
        j.at("token_type").get_to(o.token_type);
    if (j.contains("unique_display_name") && !j.at("unique_display_name").is_null())
        o.unique_display_name = j.at("unique_display_name").get<std::string>();
    if (j.contains("user_id") && !j.at("user_id").is_null())
        o.user_id = j.at("user_id").get<std::string>();
    if (j.contains("xuid") && !j.at("xuid").is_null())
        o.xuid = j.at("xuid").get<std::string>();
}
inline void to_json(nlohmann::json& j, OauthmodelTokenWithDeviceCookieResponse const& o)
{
    j = nlohmann::json{
        {"access_token", o.access_token},
        {"expires_in", o.expires_in},
        {"namespace", o.namespace_},
        {"permissions", o.permissions},
        {"scope", o.scope},
        {"token_type", o.token_type}};
    if (o.auth_trust_id.has_value())
        j["auth_trust_id"] = o.auth_trust_id.value();
    if (o.bans.has_value())
        j["bans"] = o.bans.value();
    if (o.display_name.has_value())
        j["display_name"] = o.display_name.value();
    if (o.is_comply.has_value())
        j["is_comply"] = o.is_comply.value();
    if (o.jflgs.has_value())
        j["jflgs"] = o.jflgs.value();
    if (o.namespace_roles.has_value())
        j["namespace_roles"] = o.namespace_roles.value();
    if (o.platform_id.has_value())
        j["platform_id"] = o.platform_id.value();
    if (o.platform_user_id.has_value())
        j["platform_user_id"] = o.platform_user_id.value();
    if (o.refresh_expires_in.has_value())
        j["refresh_expires_in"] = o.refresh_expires_in.value();
    if (o.refresh_token.has_value())
        j["refresh_token"] = o.refresh_token.value();
    if (o.roles.has_value())
        j["roles"] = o.roles.value();
    if (o.simultaneous_platform_id.has_value())
        j["simultaneous_platform_id"] = o.simultaneous_platform_id.value();
    if (o.simultaneous_platform_user_id.has_value())
        j["simultaneous_platform_user_id"] = o.simultaneous_platform_user_id.value();
    if (o.unique_display_name.has_value())
        j["unique_display_name"] = o.unique_display_name.value();
    if (o.user_id.has_value())
        j["user_id"] = o.user_id.value();
    if (o.xuid.has_value())
        j["xuid"] = o.xuid.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonPermissionsV1& o)
{
    if (j.contains("Permissions") && !j.at("Permissions").is_null())
        j.at("Permissions").get_to(o.permissions);
}
inline void to_json(nlohmann::json& j, AccountcommonPermissionsV1 const& o)
{
    j = nlohmann::json{
        {"Permissions", o.permissions}};
}
inline void from_json(nlohmann::json const& j, ModelRolePermissionResponse& o)
{
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
}
inline void to_json(nlohmann::json& j, ModelRolePermissionResponse const& o)
{
    j = nlohmann::json{
        {"permissions", o.permissions}};
}
inline void from_json(nlohmann::json const& j, ModelRoleResponseV1& o)
{
    if (j.contains("IsWildcard") && !j.at("IsWildcard").is_null())
        j.at("IsWildcard").get_to(o.is_wildcard);
    if (j.contains("Permissions") && !j.at("Permissions").is_null())
        j.at("Permissions").get_to(o.permissions);
    if (j.contains("RoleId") && !j.at("RoleId").is_null())
        j.at("RoleId").get_to(o.role_id);
    if (j.contains("RoleName") && !j.at("RoleName").is_null())
        j.at("RoleName").get_to(o.role_name);
}
inline void to_json(nlohmann::json& j, ModelRoleResponseV1 const& o)
{
    j = nlohmann::json{
        {"IsWildcard", o.is_wildcard},
        {"Permissions", o.permissions},
        {"RoleId", o.role_id},
        {"RoleName", o.role_name}};
}
inline void from_json(nlohmann::json const& j, OauthmodelTokenResponseV1& o)
{
    if (j.contains("access_token") && !j.at("access_token").is_null())
        j.at("access_token").get_to(o.access_token);
    if (j.contains("bans") && !j.at("bans").is_null())
        j.at("bans").get_to(o.bans);
    if (j.contains("device_id") && !j.at("device_id").is_null())
        o.device_id = j.at("device_id").get<std::string>();
    if (j.contains("display_name") && !j.at("display_name").is_null())
        j.at("display_name").get_to(o.display_name);
    if (j.contains("expires_in") && !j.at("expires_in").is_null())
        j.at("expires_in").get_to(o.expires_in);
    if (j.contains("is_comply") && !j.at("is_comply").is_null())
        o.is_comply = j.at("is_comply").get<bool>();
    if (j.contains("jflgs") && !j.at("jflgs").is_null())
        o.jflgs = j.at("jflgs").get<int32_t>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("namespace_roles") && !j.at("namespace_roles").is_null())
        j.at("namespace_roles").get_to(o.namespace_roles);
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("platform_id") && !j.at("platform_id").is_null())
        o.platform_id = j.at("platform_id").get<std::string>();
    if (j.contains("platform_user_id") && !j.at("platform_user_id").is_null())
        o.platform_user_id = j.at("platform_user_id").get<std::string>();
    if (j.contains("refresh_expires_in") && !j.at("refresh_expires_in").is_null())
        o.refresh_expires_in = j.at("refresh_expires_in").get<int32_t>();
    if (j.contains("refresh_token") && !j.at("refresh_token").is_null())
        j.at("refresh_token").get_to(o.refresh_token);
    if (j.contains("roles") && !j.at("roles").is_null())
        j.at("roles").get_to(o.roles);
    if (j.contains("token_type") && !j.at("token_type").is_null())
        j.at("token_type").get_to(o.token_type);
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, OauthmodelTokenResponseV1 const& o)
{
    j = nlohmann::json{
        {"access_token", o.access_token},
        {"bans", o.bans},
        {"display_name", o.display_name},
        {"expires_in", o.expires_in},
        {"namespace", o.namespace_},
        {"namespace_roles", o.namespace_roles},
        {"permissions", o.permissions},
        {"refresh_token", o.refresh_token},
        {"roles", o.roles},
        {"token_type", o.token_type},
        {"user_id", o.user_id}};
    if (o.device_id.has_value())
        j["device_id"] = o.device_id.value();
    if (o.is_comply.has_value())
        j["is_comply"] = o.is_comply.value();
    if (o.jflgs.has_value())
        j["jflgs"] = o.jflgs.value();
    if (o.platform_id.has_value())
        j["platform_id"] = o.platform_id.value();
    if (o.platform_user_id.has_value())
        j["platform_user_id"] = o.platform_user_id.value();
    if (o.refresh_expires_in.has_value())
        j["refresh_expires_in"] = o.refresh_expires_in.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonUserWithLinkedPlatformAccounts& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("linkedPlatforms") && !j.at("linkedPlatforms").is_null())
        j.at("linkedPlatforms").get_to(o.linked_platforms);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        j.at("uniqueDisplayName").get_to(o.unique_display_name);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, AccountcommonUserWithLinkedPlatformAccounts const& o)
{
    j = nlohmann::json{
        {"displayName", o.display_name},
        {"emailAddress", o.email_address},
        {"linkedPlatforms", o.linked_platforms},
        {"namespace", o.namespace_},
        {"uniqueDisplayName", o.unique_display_name},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, AccountcommonUserWithPlatformAccounts& o)
{
    if (j.contains("linkedPlatforms") && !j.at("linkedPlatforms").is_null())
        j.at("linkedPlatforms").get_to(o.linked_platforms);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, AccountcommonUserWithPlatformAccounts const& o)
{
    j = nlohmann::json{
        {"linkedPlatforms", o.linked_platforms},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, AccountcommonUserInformation& o)
{
    if (j.contains("country") && !j.at("country").is_null())
        o.country = j.at("country").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddresses") && !j.at("emailAddresses").is_null())
        j.at("emailAddresses").get_to(o.email_addresses);
    if (j.contains("phoneNumber") && !j.at("phoneNumber").is_null())
        o.phone_number = j.at("phoneNumber").get<std::string>();
    if (j.contains("platformUsers") && !j.at("platformUsers").is_null())
        j.at("platformUsers").get_to(o.platform_users);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("username") && !j.at("username").is_null())
        o.username = j.at("username").get<std::string>();
    if (j.contains("xboxUserId") && !j.at("xboxUserId").is_null())
        o.xbox_user_id = j.at("xboxUserId").get<std::string>();
}
inline void to_json(nlohmann::json& j, AccountcommonUserInformation const& o)
{
    j = nlohmann::json{
        {"emailAddresses", o.email_addresses},
        {"platformUsers", o.platform_users}};
    if (o.country.has_value())
        j["country"] = o.country.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.phone_number.has_value())
        j["phoneNumber"] = o.phone_number.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.username.has_value())
        j["username"] = o.username.value();
    if (o.xbox_user_id.has_value())
        j["xboxUserId"] = o.xbox_user_id.value();
}
inline void from_json(nlohmann::json const& j, ModelSimpleProfileUpdateStrategyConfigs& o)
{
    if (j.contains("config") && !j.at("config").is_null())
        o.config = j.at("config").get<models::AccountcommonProfileUpdateConfig>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("field") && !j.at("field").is_null())
        j.at("field").get_to(o.field);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelSimpleProfileUpdateStrategyConfigs const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"field", o.field},
        {"type", o.type},
        {"updatedAt", o.updated_at}};
    if (o.config.has_value())
        j["config"] = o.config.value();
}
inline void from_json(nlohmann::json const& j, ModelUpdateProfileUpdateStrategyConfigRequest& o)
{
    if (j.contains("config") && !j.at("config").is_null())
        o.config = j.at("config").get<models::AccountcommonProfileUpdateConfig>();
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUpdateProfileUpdateStrategyConfigRequest const& o)
{
    j = nlohmann::json{};
    if (o.config.has_value())
        j["config"] = o.config.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ModelCursorGetUserRequest& o)
{
    if (j.contains("cursor") && !j.at("cursor").is_null())
        o.cursor = j.at("cursor").get<models::AccountcommonQueryCursor>();
    if (j.contains("fields") && !j.at("fields").is_null())
        o.fields = j.at("fields").get<std::vector<std::string>>();
    if (j.contains("limit") && !j.at("limit").is_null())
        j.at("limit").get_to(o.limit);
}
inline void to_json(nlohmann::json& j, ModelCursorGetUserRequest const& o)
{
    j = nlohmann::json{
        {"limit", o.limit}};
    if (o.cursor.has_value())
        j["cursor"] = o.cursor.value();
    if (o.fields.has_value())
        j["fields"] = o.fields.value();
}
inline void from_json(nlohmann::json const& j, ModelRoleManagersResponses& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelRoleManagersResponses const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelRoleResponseWithManagers& o)
{
    if (j.contains("adminRole") && !j.at("adminRole").is_null())
        j.at("adminRole").get_to(o.admin_role);
    if (j.contains("isWildcard") && !j.at("isWildcard").is_null())
        j.at("isWildcard").get_to(o.is_wildcard);
    if (j.contains("managers") && !j.at("managers").is_null())
        j.at("managers").get_to(o.managers);
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("roleName") && !j.at("roleName").is_null())
        j.at("roleName").get_to(o.role_name);
}
inline void to_json(nlohmann::json& j, ModelRoleResponseWithManagers const& o)
{
    j = nlohmann::json{
        {"adminRole", o.admin_role},
        {"isWildcard", o.is_wildcard},
        {"managers", o.managers},
        {"permissions", o.permissions},
        {"roleId", o.role_id},
        {"roleName", o.role_name}};
}
inline void from_json(nlohmann::json const& j, AccountcommonRole& o)
{
    if (j.contains("adminRole") && !j.at("adminRole").is_null())
        j.at("adminRole").get_to(o.admin_role);
    if (j.contains("isWildcard") && !j.at("isWildcard").is_null())
        j.at("isWildcard").get_to(o.is_wildcard);
    if (j.contains("managers") && !j.at("managers").is_null())
        j.at("managers").get_to(o.managers);
    if (j.contains("members") && !j.at("members").is_null())
        j.at("members").get_to(o.members);
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("roleName") && !j.at("roleName").is_null())
        j.at("roleName").get_to(o.role_name);
}
inline void to_json(nlohmann::json& j, AccountcommonRole const& o)
{
    j = nlohmann::json{
        {"adminRole", o.admin_role},
        {"isWildcard", o.is_wildcard},
        {"managers", o.managers},
        {"members", o.members},
        {"permissions", o.permissions},
        {"roleId", o.role_id},
        {"roleName", o.role_name}};
}
inline void from_json(nlohmann::json const& j, ModelRoleCreateV3Request& o)
{
    if (j.contains("adminRole") && !j.at("adminRole").is_null())
        j.at("adminRole").get_to(o.admin_role);
    if (j.contains("deletable") && !j.at("deletable").is_null())
        o.deletable = j.at("deletable").get<bool>();
    if (j.contains("isWildcard") && !j.at("isWildcard").is_null())
        j.at("isWildcard").get_to(o.is_wildcard);
    if (j.contains("managers") && !j.at("managers").is_null())
        j.at("managers").get_to(o.managers);
    if (j.contains("members") && !j.at("members").is_null())
        j.at("members").get_to(o.members);
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("roleName") && !j.at("roleName").is_null())
        j.at("roleName").get_to(o.role_name);
}
inline void to_json(nlohmann::json& j, ModelRoleCreateV3Request const& o)
{
    j = nlohmann::json{
        {"adminRole", o.admin_role},
        {"isWildcard", o.is_wildcard},
        {"managers", o.managers},
        {"members", o.members},
        {"permissions", o.permissions},
        {"roleName", o.role_name}};
    if (o.deletable.has_value())
        j["deletable"] = o.deletable.value();
}
inline void from_json(nlohmann::json const& j, ModelRoleMembersResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelRoleMembersResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, AccountcommonDistinctLinkedPlatform& o)
{
    if (j.contains("details") && !j.at("details").is_null())
        o.details = j.at("details").get<std::vector<models::AccountcommonSimpleUserPlatformInfo>>();
    if (j.contains("linkedAt") && !j.at("linkedAt").is_null())
        j.at("linkedAt").get_to(o.linked_at);
    if (j.contains("logoURL") && !j.at("logoURL").is_null())
        o.logo_url = j.at("logoURL").get<std::string>();
    if (j.contains("platformDisplayName") && !j.at("platformDisplayName").is_null())
        o.platform_display_name = j.at("platformDisplayName").get<std::string>();
    if (j.contains("platformGroup") && !j.at("platformGroup").is_null())
        j.at("platformGroup").get_to(o.platform_group);
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        o.platform_user_id = j.at("platformUserId").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, AccountcommonDistinctLinkedPlatform const& o)
{
    j = nlohmann::json{
        {"linkedAt", o.linked_at},
        {"platformGroup", o.platform_group},
        {"platformName", o.platform_name},
        {"status", o.status}};
    if (o.details.has_value())
        j["details"] = o.details.value();
    if (o.logo_url.has_value())
        j["logoURL"] = o.logo_url.value();
    if (o.platform_display_name.has_value())
        j["platformDisplayName"] = o.platform_display_name.value();
    if (o.platform_user_id.has_value())
        j["platformUserId"] = o.platform_user_id.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonStudioDomainResponse& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        o.code = j.at("code").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("domain") && !j.at("domain").is_null())
        j.at("domain").get_to(o.domain);
    if (j.contains("expiresAt") && !j.at("expiresAt").is_null())
        o.expires_at = j.at("expiresAt").get<std::string>();
    if (j.contains("lastCheckAt") && !j.at("lastCheckAt").is_null())
        o.last_check_at = j.at("lastCheckAt").get<std::string>();
    if (j.contains("lastCheckResult") && !j.at("lastCheckResult").is_null())
        o.last_check_result = j.at("lastCheckResult").get<std::string>();
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("ssoDomains") && !j.at("ssoDomains").is_null())
        j.at("ssoDomains").get_to(o.sso_domains);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("studioNamespace") && !j.at("studioNamespace").is_null())
        o.studio_namespace = j.at("studioNamespace").get<std::string>();
    if (j.contains("txtRecordName") && !j.at("txtRecordName").is_null())
        o.txt_record_name = j.at("txtRecordName").get<std::string>();
    if (j.contains("txtRecordValue") && !j.at("txtRecordValue").is_null())
        o.txt_record_value = j.at("txtRecordValue").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("verifiedAt") && !j.at("verifiedAt").is_null())
        o.verified_at = j.at("verifiedAt").get<std::string>();
    if (j.contains("verifiedBy") && !j.at("verifiedBy").is_null())
        o.verified_by = j.at("verifiedBy").get<std::string>();
}
inline void to_json(nlohmann::json& j, AccountcommonStudioDomainResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"domain", o.domain},
        {"ssoDomains", o.sso_domains},
        {"status", o.status},
        {"updatedAt", o.updated_at}};
    if (o.code.has_value())
        j["code"] = o.code.value();
    if (o.expires_at.has_value())
        j["expiresAt"] = o.expires_at.value();
    if (o.last_check_at.has_value())
        j["lastCheckAt"] = o.last_check_at.value();
    if (o.last_check_result.has_value())
        j["lastCheckResult"] = o.last_check_result.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.studio_namespace.has_value())
        j["studioNamespace"] = o.studio_namespace.value();
    if (o.txt_record_name.has_value())
        j["txtRecordName"] = o.txt_record_name.value();
    if (o.txt_record_value.has_value())
        j["txtRecordValue"] = o.txt_record_value.value();
    if (o.verified_at.has_value())
        j["verifiedAt"] = o.verified_at.value();
    if (o.verified_by.has_value())
        j["verifiedBy"] = o.verified_by.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonStudioSSODomainsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, AccountcommonStudioSSODomainsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, AccountcommonTagsGetResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, AccountcommonTagsGetResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, AccountcommonUserLinkedPlatformsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, AccountcommonUserLinkedPlatformsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, AccountcommonUserPlatforms& o)
{
    if (j.contains("userIdPlatforms") && !j.at("userIdPlatforms").is_null())
        j.at("userIdPlatforms").get_to(o.user_id_platforms);
}
inline void to_json(nlohmann::json& j, AccountcommonUserPlatforms const& o)
{
    j = nlohmann::json{
        {"userIdPlatforms", o.user_id_platforms}};
}
inline void from_json(nlohmann::json const& j, ClientmodelDefaultFieldValue& o)
{
    if (j.contains("field") && !j.at("field").is_null())
        j.at("field").get_to(o.field);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ClientmodelDefaultFieldValue const& o)
{
    j = nlohmann::json{
        {"field", o.field},
        {"value", o.value}};
}
inline void from_json(nlohmann::json const& j, ClientmodelUpsertPermissionModulePackageRequest& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ClientmodelUpsertPermissionModulePackageRequest const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, AccountCreateTestUserRequest& o)
{
    if (j.contains("acceptedPolicies") && !j.at("acceptedPolicies").is_null())
        o.accepted_policies = j.at("acceptedPolicies").get<std::vector<models::LegalAcceptedPoliciesRequest>>();
    if (j.contains("authType") && !j.at("authType").is_null())
        j.at("authType").get_to(o.auth_type);
    if (j.contains("country") && !j.at("country").is_null())
        j.at("country").get_to(o.country);
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        j.at("dateOfBirth").get_to(o.date_of_birth);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("passwordMD5Sum") && !j.at("passwordMD5Sum").is_null())
        j.at("passwordMD5Sum").get_to(o.password_md5_sum);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
    if (j.contains("verified") && !j.at("verified").is_null())
        j.at("verified").get_to(o.verified);
}
inline void to_json(nlohmann::json& j, AccountCreateTestUserRequest const& o)
{
    j = nlohmann::json{
        {"authType", o.auth_type},
        {"country", o.country},
        {"dateOfBirth", o.date_of_birth},
        {"displayName", o.display_name},
        {"emailAddress", o.email_address},
        {"password", o.password},
        {"passwordMD5Sum", o.password_md5_sum},
        {"username", o.username},
        {"verified", o.verified}};
    if (o.accepted_policies.has_value())
        j["acceptedPolicies"] = o.accepted_policies.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, AccountCreateTestUsersRequest& o)
{
    if (j.contains("acceptedPolicies") && !j.at("acceptedPolicies").is_null())
        o.accepted_policies = j.at("acceptedPolicies").get<std::vector<models::LegalAcceptedPoliciesRequest>>();
    if (j.contains("count") && !j.at("count").is_null())
        j.at("count").get_to(o.count);
    if (j.contains("userInfo") && !j.at("userInfo").is_null())
        j.at("userInfo").get_to(o.user_info);
}
inline void to_json(nlohmann::json& j, AccountCreateTestUsersRequest const& o)
{
    j = nlohmann::json{
        {"count", o.count},
        {"userInfo", o.user_info}};
    if (o.accepted_policies.has_value())
        j["acceptedPolicies"] = o.accepted_policies.value();
}
inline void from_json(nlohmann::json const& j, AccountCreateUserRequest& o)
{
    if (j.contains("acceptedPolicies") && !j.at("acceptedPolicies").is_null())
        o.accepted_policies = j.at("acceptedPolicies").get<std::vector<models::LegalAcceptedPoliciesRequest>>();
    if (j.contains("authType") && !j.at("authType").is_null())
        j.at("authType").get_to(o.auth_type);
    if (j.contains("code") && !j.at("code").is_null())
        o.code = j.at("code").get<std::string>();
    if (j.contains("country") && !j.at("country").is_null())
        j.at("country").get_to(o.country);
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("password") && !j.at("password").is_null())
        o.password = j.at("password").get<std::string>();
    if (j.contains("passwordMD5Sum") && !j.at("passwordMD5Sum").is_null())
        o.password_md5_sum = j.at("passwordMD5Sum").get<std::string>();
    if (j.contains("reachMinimumAge") && !j.at("reachMinimumAge").is_null())
        o.reach_minimum_age = j.at("reachMinimumAge").get<bool>();
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, AccountCreateUserRequest const& o)
{
    j = nlohmann::json{
        {"authType", o.auth_type},
        {"country", o.country},
        {"emailAddress", o.email_address},
        {"username", o.username}};
    if (o.accepted_policies.has_value())
        j["acceptedPolicies"] = o.accepted_policies.value();
    if (o.code.has_value())
        j["code"] = o.code.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.password.has_value())
        j["password"] = o.password.value();
    if (o.password_md5_sum.has_value())
        j["passwordMD5Sum"] = o.password_md5_sum.value();
    if (o.reach_minimum_age.has_value())
        j["reachMinimumAge"] = o.reach_minimum_age.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, AccountUpgradeHeadlessAccountWithVerificationCodeForwardRequest& o)
{
    if (j.contains("acceptedPolicies") && !j.at("acceptedPolicies").is_null())
        o.accepted_policies = j.at("acceptedPolicies").get<std::vector<models::LegalAcceptedPoliciesRequest>>();
    if (j.contains("clientId") && !j.at("clientId").is_null())
        o.client_id = j.at("clientId").get<std::string>();
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("country") && !j.at("country").is_null())
        o.country = j.at("country").get<std::string>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("reachMinimumAge") && !j.at("reachMinimumAge").is_null())
        o.reach_minimum_age = j.at("reachMinimumAge").get<bool>();
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
    if (j.contains("validateOnly") && !j.at("validateOnly").is_null())
        o.validate_only = j.at("validateOnly").get<bool>();
}
inline void to_json(nlohmann::json& j, AccountUpgradeHeadlessAccountWithVerificationCodeForwardRequest const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"emailAddress", o.email_address},
        {"password", o.password},
        {"username", o.username}};
    if (o.accepted_policies.has_value())
        j["acceptedPolicies"] = o.accepted_policies.value();
    if (o.client_id.has_value())
        j["clientId"] = o.client_id.value();
    if (o.country.has_value())
        j["country"] = o.country.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.reach_minimum_age.has_value())
        j["reachMinimumAge"] = o.reach_minimum_age.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.validate_only.has_value())
        j["validateOnly"] = o.validate_only.value();
}
inline void from_json(nlohmann::json const& j, ModelPlatformInviteAcceptRequest& o)
{
    if (j.contains("acceptedPolicies") && !j.at("acceptedPolicies").is_null())
        o.accepted_policies = j.at("acceptedPolicies").get<std::vector<models::LegalAcceptedPoliciesRequest>>();
    if (j.contains("country") && !j.at("country").is_null())
        j.at("country").get_to(o.country);
    if (j.contains("linkingToken") && !j.at("linkingToken").is_null())
        j.at("linkingToken").get_to(o.linking_token);
    if (j.contains("reachMinimumAge") && !j.at("reachMinimumAge").is_null())
        j.at("reachMinimumAge").get_to(o.reach_minimum_age);
}
inline void to_json(nlohmann::json& j, ModelPlatformInviteAcceptRequest const& o)
{
    j = nlohmann::json{
        {"country", o.country},
        {"linkingToken", o.linking_token},
        {"reachMinimumAge", o.reach_minimum_age}};
    if (o.accepted_policies.has_value())
        j["acceptedPolicies"] = o.accepted_policies.value();
}
inline void from_json(nlohmann::json const& j, ModelUserCreateRequest& o)
{
    if (j.contains("PasswordMD5Sum") && !j.at("PasswordMD5Sum").is_null())
        o.password_md5_sum = j.at("PasswordMD5Sum").get<std::string>();
    if (j.contains("acceptedPolicies") && !j.at("acceptedPolicies").is_null())
        o.accepted_policies = j.at("acceptedPolicies").get<std::vector<models::LegalAcceptedPoliciesRequest>>();
    if (j.contains("authType") && !j.at("authType").is_null())
        j.at("authType").get_to(o.auth_type);
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("country") && !j.at("country").is_null())
        j.at("country").get_to(o.country);
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("reachMinimumAge") && !j.at("reachMinimumAge").is_null())
        j.at("reachMinimumAge").get_to(o.reach_minimum_age);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUserCreateRequest const& o)
{
    j = nlohmann::json{
        {"authType", o.auth_type},
        {"code", o.code},
        {"country", o.country},
        {"displayName", o.display_name},
        {"emailAddress", o.email_address},
        {"password", o.password},
        {"reachMinimumAge", o.reach_minimum_age}};
    if (o.password_md5_sum.has_value())
        j["PasswordMD5Sum"] = o.password_md5_sum.value();
    if (o.accepted_policies.has_value())
        j["acceptedPolicies"] = o.accepted_policies.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, ModelListAssignedUsersV4Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListAssignedUsersV4Response const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelCursorGetUserResponse& o)
{
    if (j.contains("cursor") && !j.at("cursor").is_null())
        j.at("cursor").get_to(o.cursor);
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelCursorGetUserResponse const& o)
{
    j = nlohmann::json{
        {"cursor", o.cursor},
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelDeviceBannedResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelDeviceBannedResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelDeviceBansResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelDeviceBansResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelDeviceResponse& o)
{
    if (j.contains("ban") && !j.at("ban").is_null())
        o.ban = j.at("ban").get<models::ModelDeviceBanResponse>();
    if (j.contains("deviceId") && !j.at("deviceId").is_null())
        j.at("deviceId").get_to(o.device_id);
    if (j.contains("deviceType") && !j.at("deviceType").is_null())
        j.at("deviceType").get_to(o.device_type);
    if (j.contains("ext") && !j.at("ext").is_null())
        o.ext = j.at("ext").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("ip") && !j.at("ip").is_null())
        j.at("ip").get_to(o.ip);
    if (j.contains("lastLoginTime") && !j.at("lastLoginTime").is_null())
        j.at("lastLoginTime").get_to(o.last_login_time);
}
inline void to_json(nlohmann::json& j, ModelDeviceResponse const& o)
{
    j = nlohmann::json{
        {"deviceId", o.device_id},
        {"deviceType", o.device_type},
        {"ip", o.ip},
        {"lastLoginTime", o.last_login_time}};
    if (o.ban.has_value())
        j["ban"] = o.ban.value();
    if (o.ext.has_value())
        j["ext"] = o.ext.value();
}
inline void from_json(nlohmann::json const& j, ModelDeviceTypesResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelDeviceTypesResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelDeviceUsersResponse& o)
{
    if (j.contains("users") && !j.at("users").is_null())
        j.at("users").get_to(o.users);
}
inline void to_json(nlohmann::json& j, ModelDeviceUsersResponse const& o)
{
    j = nlohmann::json{
        {"users", o.users}};
}
inline void from_json(nlohmann::json const& j, ModelUserProfileUpdateAllowStatus& o)
{
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelUserProfileUpdateAllowStatus const& o)
{
    j = nlohmann::json{
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ModelListInvitationHistoriesV4Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListInvitationHistoriesV4Response const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelUsersUpdateRequest& o)
{
    if (j.contains("updateRequest") && !j.at("updateRequest").is_null())
        j.at("updateRequest").get_to(o.update_request);
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelUsersUpdateRequest const& o)
{
    j = nlohmann::json{
        {"updateRequest", o.update_request},
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelListUserInformationResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelListUserInformationResult const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelNamespaceInvitationHistoryUserV4Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelNamespaceInvitationHistoryUserV4Response const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelLoginHistoriesResponse& o)
{
    if (j.contains("Data") && !j.at("Data").is_null())
        j.at("Data").get_to(o.data);
    if (j.contains("Paging") && !j.at("Paging").is_null())
        j.at("Paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelLoginHistoriesResponse const& o)
{
    j = nlohmann::json{
        {"Data", o.data},
        {"Paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelPublicUserInformation& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("userName") && !j.at("userName").is_null())
        j.at("userName").get_to(o.user_name);
    if (j.contains("userPlatformInfos") && !j.at("userPlatformInfos").is_null())
        o.user_platform_infos = j.at("userPlatformInfos").get<std::vector<models::ModelUserPlatformInfo>>();
}
inline void to_json(nlohmann::json& j, ModelPublicUserInformation const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"displayName", o.display_name},
        {"namespace", o.namespace_},
        {"userId", o.user_id},
        {"userName", o.user_name}};
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.user_platform_infos.has_value())
        j["userPlatformInfos"] = o.user_platform_infos.value();
}
inline void from_json(nlohmann::json const& j, ModelUserPlatformInfos& o)
{
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("platformInfos") && !j.at("platformInfos").is_null())
        j.at("platformInfos").get_to(o.platform_infos);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelUserPlatformInfos const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"platformInfos", o.platform_infos},
        {"userId", o.user_id}};
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
}
inline void from_json(nlohmann::json const& j, ModelUserResponse& o)
{
    if (j.contains("authType") && !j.at("authType").is_null())
        j.at("authType").get_to(o.auth_type);
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("bans") && !j.at("bans").is_null())
        j.at("bans").get_to(o.bans);
    if (j.contains("country") && !j.at("country").is_null())
        j.at("country").get_to(o.country);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("deletionDate") && !j.at("deletionDate").is_null())
        o.deletion_date = j.at("deletionDate").get<std::string>();
    if (j.contains("deletionStatus") && !j.at("deletionStatus").is_null())
        j.at("deletionStatus").get_to(o.deletion_status);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        j.at("emailAddress").get_to(o.email_address);
    if (j.contains("emailVerified") && !j.at("emailVerified").is_null())
        j.at("emailVerified").get_to(o.email_verified);
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("lastDateOfBirthChangedTime") && !j.at("lastDateOfBirthChangedTime").is_null())
        j.at("lastDateOfBirthChangedTime").get_to(o.last_date_of_birth_changed_time);
    if (j.contains("lastEnabledChangedTime") && !j.at("lastEnabledChangedTime").is_null())
        j.at("lastEnabledChangedTime").get_to(o.last_enabled_changed_time);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("namespaceRoles") && !j.at("namespaceRoles").is_null())
        j.at("namespaceRoles").get_to(o.namespace_roles);
    if (j.contains("newEmailAddress") && !j.at("newEmailAddress").is_null())
        o.new_email_address = j.at("newEmailAddress").get<std::string>();
    if (j.contains("oldEmailAddress") && !j.at("oldEmailAddress").is_null())
        o.old_email_address = j.at("oldEmailAddress").get<std::string>();
    if (j.contains("permissions") && !j.at("permissions").is_null())
        j.at("permissions").get_to(o.permissions);
    if (j.contains("phoneNumber") && !j.at("phoneNumber").is_null())
        o.phone_number = j.at("phoneNumber").get<std::string>();
    if (j.contains("phoneVerified") && !j.at("phoneVerified").is_null())
        j.at("phoneVerified").get_to(o.phone_verified);
    if (j.contains("platformAvatarUrl") && !j.at("platformAvatarUrl").is_null())
        o.platform_avatar_url = j.at("platformAvatarUrl").get<std::string>();
    if (j.contains("platformDisplayName") && !j.at("platformDisplayName").is_null())
        o.platform_display_name = j.at("platformDisplayName").get<std::string>();
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("platformInfos") && !j.at("platformInfos").is_null())
        o.platform_infos = j.at("platformInfos").get<std::vector<models::ModelUserPlatformInfo>>();
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        o.platform_user_id = j.at("platformUserId").get<std::string>();
    if (j.contains("roles") && !j.at("roles").is_null())
        j.at("roles").get_to(o.roles);
    if (j.contains("skipLoginQueue") && !j.at("skipLoginQueue").is_null())
        o.skip_login_queue = j.at("skipLoginQueue").get<bool>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<models::ModelTagDetail>>();
    if (j.contains("testAccount") && !j.at("testAccount").is_null())
        o.test_account = j.at("testAccount").get<bool>();
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("userName") && !j.at("userName").is_null())
        o.user_name = j.at("userName").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUserResponse const& o)
{
    j = nlohmann::json{
        {"authType", o.auth_type},
        {"bans", o.bans},
        {"country", o.country},
        {"createdAt", o.created_at},
        {"deletionStatus", o.deletion_status},
        {"displayName", o.display_name},
        {"emailAddress", o.email_address},
        {"emailVerified", o.email_verified},
        {"enabled", o.enabled},
        {"lastDateOfBirthChangedTime", o.last_date_of_birth_changed_time},
        {"lastEnabledChangedTime", o.last_enabled_changed_time},
        {"namespace", o.namespace_},
        {"namespaceRoles", o.namespace_roles},
        {"permissions", o.permissions},
        {"phoneVerified", o.phone_verified},
        {"roles", o.roles},
        {"userId", o.user_id}};
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.deletion_date.has_value())
        j["deletionDate"] = o.deletion_date.value();
    if (o.new_email_address.has_value())
        j["newEmailAddress"] = o.new_email_address.value();
    if (o.old_email_address.has_value())
        j["oldEmailAddress"] = o.old_email_address.value();
    if (o.phone_number.has_value())
        j["phoneNumber"] = o.phone_number.value();
    if (o.platform_avatar_url.has_value())
        j["platformAvatarUrl"] = o.platform_avatar_url.value();
    if (o.platform_display_name.has_value())
        j["platformDisplayName"] = o.platform_display_name.value();
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
    if (o.platform_infos.has_value())
        j["platformInfos"] = o.platform_infos.value();
    if (o.platform_user_id.has_value())
        j["platformUserId"] = o.platform_user_id.value();
    if (o.skip_login_queue.has_value())
        j["skipLoginQueue"] = o.skip_login_queue.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.test_account.has_value())
        j["testAccount"] = o.test_account.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.user_name.has_value())
        j["userName"] = o.user_name.value();
}
inline void from_json(nlohmann::json const& j, ModelUserWithPlatformInfo& o)
{
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("platformInfos") && !j.at("platformInfos").is_null())
        j.at("platformInfos").get_to(o.platform_infos);
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("username") && !j.at("username").is_null())
        o.username = j.at("username").get<std::string>();
    if (j.contains("xuid") && !j.at("xuid").is_null())
        o.xuid = j.at("xuid").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUserWithPlatformInfo const& o)
{
    j = nlohmann::json{
        {"platformInfos", o.platform_infos},
        {"userId", o.user_id}};
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.username.has_value())
        j["username"] = o.username.value();
    if (o.xuid.has_value())
        j["xuid"] = o.xuid.value();
}
inline void from_json(nlohmann::json const& j, ModelUserPlatformLinkHistories& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelUserPlatformLinkHistories const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelListUserRolesV4Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListUserRolesV4Response const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelListValidUserIDResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelListValidUserIDResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelBulkUnbanCreateRequest& o)
{
    if (j.contains("bans") && !j.at("bans").is_null())
        o.bans = j.at("bans").get<std::vector<models::ModelUserUnbanCreateRequest>>();
}
inline void to_json(nlohmann::json& j, ModelBulkUnbanCreateRequest const& o)
{
    j = nlohmann::json{};
    if (o.bans.has_value())
        j["bans"] = o.bans.value();
}
inline void from_json(nlohmann::json const& j, OauthcommonJWKSet& o)
{
    if (j.contains("keys") && !j.at("keys").is_null())
        j.at("keys").get_to(o.keys);
}
inline void to_json(nlohmann::json& j, OauthcommonJWKSet const& o)
{
    j = nlohmann::json{
        {"keys", o.keys}};
}
inline void from_json(nlohmann::json const& j, OauthapiRevocationList& o)
{
    if (j.contains("revoked_tokens") && !j.at("revoked_tokens").is_null())
        j.at("revoked_tokens").get_to(o.revoked_tokens);
    if (j.contains("revoked_users") && !j.at("revoked_users").is_null())
        j.at("revoked_users").get_to(o.revoked_users);
}
inline void to_json(nlohmann::json& j, OauthapiRevocationList const& o)
{
    j = nlohmann::json{
        {"revoked_tokens", o.revoked_tokens},
        {"revoked_users", o.revoked_users}};
}
inline void from_json(nlohmann::json const& j, OauthmodelLoginQueueTicketResponse& o)
{
    if (j.contains("cancel") && !j.at("cancel").is_null())
        j.at("cancel").get_to(o.cancel);
    if (j.contains("estimatedWaitingTimeInSeconds") && !j.at("estimatedWaitingTimeInSeconds").is_null())
        j.at("estimatedWaitingTimeInSeconds").get_to(o.estimated_waiting_time_in_seconds);
    if (j.contains("playerPollingTimeInSeconds") && !j.at("playerPollingTimeInSeconds").is_null())
        j.at("playerPollingTimeInSeconds").get_to(o.player_polling_time_in_seconds);
    if (j.contains("position") && !j.at("position").is_null())
        j.at("position").get_to(o.position);
    if (j.contains("reconnectExpiredAt") && !j.at("reconnectExpiredAt").is_null())
        j.at("reconnectExpiredAt").get_to(o.reconnect_expired_at);
    if (j.contains("refresh") && !j.at("refresh").is_null())
        j.at("refresh").get_to(o.refresh);
    if (j.contains("ticket") && !j.at("ticket").is_null())
        j.at("ticket").get_to(o.ticket);
}
inline void to_json(nlohmann::json& j, OauthmodelLoginQueueTicketResponse const& o)
{
    j = nlohmann::json{
        {"cancel", o.cancel},
        {"estimatedWaitingTimeInSeconds", o.estimated_waiting_time_in_seconds},
        {"playerPollingTimeInSeconds", o.player_polling_time_in_seconds},
        {"position", o.position},
        {"reconnectExpiredAt", o.reconnect_expired_at},
        {"refresh", o.refresh},
        {"ticket", o.ticket}};
}
inline void from_json(nlohmann::json const& j, ModelProgressionInfo& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("dlcs") && !j.at("dlcs").is_null())
        o.dlcs = j.at("dlcs").get<models::PlatformDLCAggResponse>();
    if (j.contains("lastLoginTime") && !j.at("lastLoginTime").is_null())
        o.last_login_time = j.at("lastLoginTime").get<int64_t>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userBan") && !j.at("userBan").is_null())
        o.user_ban = j.at("userBan").get<models::ModelSimpleUserBan>();
    if (j.contains("wallets") && !j.at("wallets").is_null())
        o.wallets = j.at("wallets").get<std::vector<models::PlatformWalletAggResponse>>();
}
inline void to_json(nlohmann::json& j, ModelProgressionInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"namespace", o.namespace_}};
    if (o.dlcs.has_value())
        j["dlcs"] = o.dlcs.value();
    if (o.last_login_time.has_value())
        j["lastLoginTime"] = o.last_login_time.value();
    if (o.user_ban.has_value())
        j["userBan"] = o.user_ban.value();
    if (o.wallets.has_value())
        j["wallets"] = o.wallets.value();
}
inline void from_json(nlohmann::json const& j, RestErrorResponse& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("messageVariables") && !j.at("messageVariables").is_null())
        o.message_variables = j.at("messageVariables").get<std::map<std::string, std::string>>();
    if (j.contains("requiredPermission") && !j.at("requiredPermission").is_null())
        o.required_permission = j.at("requiredPermission").get<models::RestPermission>();
}
inline void to_json(nlohmann::json& j, RestErrorResponse const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
    if (o.message_variables.has_value())
        j["messageVariables"] = o.message_variables.value();
    if (o.required_permission.has_value())
        j["requiredPermission"] = o.required_permission.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonClientPermissionSet& o)
{
    if (j.contains("docLink") && !j.at("docLink").is_null())
        j.at("docLink").get_to(o.doc_link);
    if (j.contains("groups") && !j.at("groups").is_null())
        j.at("groups").get_to(o.groups);
    if (j.contains("module") && !j.at("module").is_null())
        j.at("module").get_to(o.module);
    if (j.contains("moduleId") && !j.at("moduleId").is_null())
        j.at("moduleId").get_to(o.module_id);
    if (j.contains("package") && !j.at("package").is_null())
        o.package = j.at("package").get<std::string>();
}
inline void to_json(nlohmann::json& j, AccountcommonClientPermissionSet const& o)
{
    j = nlohmann::json{
        {"docLink", o.doc_link},
        {"groups", o.groups},
        {"module", o.module},
        {"moduleId", o.module_id}};
    if (o.package.has_value())
        j["package"] = o.package.value();
}
inline void from_json(nlohmann::json const& j, ClientmodelPermissionSetUpsertRequest& o)
{
    if (j.contains("docLink") && !j.at("docLink").is_null())
        j.at("docLink").get_to(o.doc_link);
    if (j.contains("groups") && !j.at("groups").is_null())
        j.at("groups").get_to(o.groups);
    if (j.contains("module") && !j.at("module").is_null())
        j.at("module").get_to(o.module);
    if (j.contains("moduleId") && !j.at("moduleId").is_null())
        j.at("moduleId").get_to(o.module_id);
    if (j.contains("package") && !j.at("package").is_null())
        j.at("package").get_to(o.package);
}
inline void to_json(nlohmann::json& j, ClientmodelPermissionSetUpsertRequest const& o)
{
    j = nlohmann::json{
        {"docLink", o.doc_link},
        {"groups", o.groups},
        {"module", o.module},
        {"moduleId", o.module_id},
        {"package", o.package}};
}
inline void from_json(nlohmann::json const& j, ModelInputValidationUpdatePayload& o)
{
    if (j.contains("field") && !j.at("field").is_null())
        j.at("field").get_to(o.field);
    if (j.contains("validation") && !j.at("validation").is_null())
        j.at("validation").get_to(o.validation);
}
inline void to_json(nlohmann::json& j, ModelInputValidationUpdatePayload const& o)
{
    j = nlohmann::json{
        {"field", o.field},
        {"validation", o.validation}};
}
inline void from_json(nlohmann::json const& j, ModelGetUserBanV3Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelGetUserBanV3Response const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelListBulkUserBanResponse& o)
{
    if (j.contains("failedBans") && !j.at("failedBans").is_null())
        j.at("failedBans").get_to(o.failed_bans);
    if (j.contains("successBans") && !j.at("successBans").is_null())
        j.at("successBans").get_to(o.success_bans);
}
inline void to_json(nlohmann::json& j, ModelListBulkUserBanResponse const& o)
{
    j = nlohmann::json{
        {"failedBans", o.failed_bans},
        {"successBans", o.success_bans}};
}
inline void from_json(nlohmann::json const& j, ModelGetUserBanSummary& o)
{
    if (j.contains("activeCount") && !j.at("activeCount").is_null())
        j.at("activeCount").get_to(o.active_count);
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("inactiveCount") && !j.at("inactiveCount").is_null())
        j.at("inactiveCount").get_to(o.inactive_count);
    if (j.contains("totalCount") && !j.at("totalCount").is_null())
        j.at("totalCount").get_to(o.total_count);
}
inline void to_json(nlohmann::json& j, ModelGetUserBanSummary const& o)
{
    j = nlohmann::json{
        {"activeCount", o.active_count},
        {"data", o.data},
        {"inactiveCount", o.inactive_count},
        {"totalCount", o.total_count}};
}
inline void from_json(nlohmann::json const& j, ClientmodelClientCreationV3Request& o)
{
    if (j.contains("audiences") && !j.at("audiences").is_null())
        j.at("audiences").get_to(o.audiences);
    if (j.contains("baseUri") && !j.at("baseUri").is_null())
        j.at("baseUri").get_to(o.base_uri);
    if (j.contains("clientId") && !j.at("clientId").is_null())
        j.at("clientId").get_to(o.client_id);
    if (j.contains("clientName") && !j.at("clientName").is_null())
        j.at("clientName").get_to(o.client_name);
    if (j.contains("clientPermissions") && !j.at("clientPermissions").is_null())
        o.client_permissions = j.at("clientPermissions").get<std::vector<models::AccountcommonPermission>>();
    if (j.contains("clientPlatform") && !j.at("clientPlatform").is_null())
        j.at("clientPlatform").get_to(o.client_platform);
    if (j.contains("deletable") && !j.at("deletable").is_null())
        o.deletable = j.at("deletable").get<bool>();
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("modulePermissions") && !j.at("modulePermissions").is_null())
        o.module_permissions = j.at("modulePermissions").get<std::vector<models::AccountcommonClientModulePermission>>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("oauthAccessTokenExpiration") && !j.at("oauthAccessTokenExpiration").is_null())
        o.oauth_access_token_expiration = j.at("oauthAccessTokenExpiration").get<int32_t>();
    if (j.contains("oauthAccessTokenExpirationTimeUnit") && !j.at("oauthAccessTokenExpirationTimeUnit").is_null())
        o.oauth_access_token_expiration_time_unit = j.at("oauthAccessTokenExpirationTimeUnit").get<std::string>();
    if (j.contains("oauthClientType") && !j.at("oauthClientType").is_null())
        j.at("oauthClientType").get_to(o.oauth_client_type);
    if (j.contains("oauthRefreshTokenExpiration") && !j.at("oauthRefreshTokenExpiration").is_null())
        o.oauth_refresh_token_expiration = j.at("oauthRefreshTokenExpiration").get<int32_t>();
    if (j.contains("oauthRefreshTokenExpirationTimeUnit") && !j.at("oauthRefreshTokenExpirationTimeUnit").is_null())
        o.oauth_refresh_token_expiration_time_unit = j.at("oauthRefreshTokenExpirationTimeUnit").get<std::string>();
    if (j.contains("redirectUri") && !j.at("redirectUri").is_null())
        j.at("redirectUri").get_to(o.redirect_uri);
    if (j.contains("scopes") && !j.at("scopes").is_null())
        o.scopes = j.at("scopes").get<std::vector<std::string>>();
    if (j.contains("secret") && !j.at("secret").is_null())
        j.at("secret").get_to(o.secret);
    if (j.contains("skipLoginQueue") && !j.at("skipLoginQueue").is_null())
        j.at("skipLoginQueue").get_to(o.skip_login_queue);
    if (j.contains("twoFactorEnabled") && !j.at("twoFactorEnabled").is_null())
        o.two_factor_enabled = j.at("twoFactorEnabled").get<bool>();
}
inline void to_json(nlohmann::json& j, ClientmodelClientCreationV3Request const& o)
{
    j = nlohmann::json{
        {"audiences", o.audiences},
        {"baseUri", o.base_uri},
        {"clientId", o.client_id},
        {"clientName", o.client_name},
        {"clientPlatform", o.client_platform},
        {"description", o.description},
        {"namespace", o.namespace_},
        {"oauthClientType", o.oauth_client_type},
        {"redirectUri", o.redirect_uri},
        {"secret", o.secret},
        {"skipLoginQueue", o.skip_login_queue}};
    if (o.client_permissions.has_value())
        j["clientPermissions"] = o.client_permissions.value();
    if (o.deletable.has_value())
        j["deletable"] = o.deletable.value();
    if (o.module_permissions.has_value())
        j["modulePermissions"] = o.module_permissions.value();
    if (o.oauth_access_token_expiration.has_value())
        j["oauthAccessTokenExpiration"] = o.oauth_access_token_expiration.value();
    if (o.oauth_access_token_expiration_time_unit.has_value())
        j["oauthAccessTokenExpirationTimeUnit"] = o.oauth_access_token_expiration_time_unit.value();
    if (o.oauth_refresh_token_expiration.has_value())
        j["oauthRefreshTokenExpiration"] = o.oauth_refresh_token_expiration.value();
    if (o.oauth_refresh_token_expiration_time_unit.has_value())
        j["oauthRefreshTokenExpirationTimeUnit"] = o.oauth_refresh_token_expiration_time_unit.value();
    if (o.scopes.has_value())
        j["scopes"] = o.scopes.value();
    if (o.two_factor_enabled.has_value())
        j["twoFactorEnabled"] = o.two_factor_enabled.value();
}
inline void from_json(nlohmann::json const& j, ClientmodelClientUpdateV3Request& o)
{
    if (j.contains("audiences") && !j.at("audiences").is_null())
        o.audiences = j.at("audiences").get<std::vector<std::string>>();
    if (j.contains("baseUri") && !j.at("baseUri").is_null())
        o.base_uri = j.at("baseUri").get<std::string>();
    if (j.contains("clientName") && !j.at("clientName").is_null())
        o.client_name = j.at("clientName").get<std::string>();
    if (j.contains("clientPermissions") && !j.at("clientPermissions").is_null())
        o.client_permissions = j.at("clientPermissions").get<std::vector<models::AccountcommonPermission>>();
    if (j.contains("clientPlatform") && !j.at("clientPlatform").is_null())
        j.at("clientPlatform").get_to(o.client_platform);
    if (j.contains("deletable") && !j.at("deletable").is_null())
        o.deletable = j.at("deletable").get<bool>();
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("modulePermissions") && !j.at("modulePermissions").is_null())
        o.module_permissions = j.at("modulePermissions").get<std::vector<models::AccountcommonClientModulePermission>>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("oauthAccessTokenExpiration") && !j.at("oauthAccessTokenExpiration").is_null())
        o.oauth_access_token_expiration = j.at("oauthAccessTokenExpiration").get<int32_t>();
    if (j.contains("oauthAccessTokenExpirationTimeUnit") && !j.at("oauthAccessTokenExpirationTimeUnit").is_null())
        o.oauth_access_token_expiration_time_unit = j.at("oauthAccessTokenExpirationTimeUnit").get<std::string>();
    if (j.contains("oauthRefreshTokenExpiration") && !j.at("oauthRefreshTokenExpiration").is_null())
        o.oauth_refresh_token_expiration = j.at("oauthRefreshTokenExpiration").get<int32_t>();
    if (j.contains("oauthRefreshTokenExpirationTimeUnit") && !j.at("oauthRefreshTokenExpirationTimeUnit").is_null())
        o.oauth_refresh_token_expiration_time_unit = j.at("oauthRefreshTokenExpirationTimeUnit").get<std::string>();
    if (j.contains("redirectUri") && !j.at("redirectUri").is_null())
        o.redirect_uri = j.at("redirectUri").get<std::string>();
    if (j.contains("scopes") && !j.at("scopes").is_null())
        o.scopes = j.at("scopes").get<std::vector<std::string>>();
    if (j.contains("skipLoginQueue") && !j.at("skipLoginQueue").is_null())
        o.skip_login_queue = j.at("skipLoginQueue").get<bool>();
    if (j.contains("twoFactorEnabled") && !j.at("twoFactorEnabled").is_null())
        o.two_factor_enabled = j.at("twoFactorEnabled").get<bool>();
}
inline void to_json(nlohmann::json& j, ClientmodelClientUpdateV3Request const& o)
{
    j = nlohmann::json{
        {"clientPlatform", o.client_platform},
        {"description", o.description}};
    if (o.audiences.has_value())
        j["audiences"] = o.audiences.value();
    if (o.base_uri.has_value())
        j["baseUri"] = o.base_uri.value();
    if (o.client_name.has_value())
        j["clientName"] = o.client_name.value();
    if (o.client_permissions.has_value())
        j["clientPermissions"] = o.client_permissions.value();
    if (o.deletable.has_value())
        j["deletable"] = o.deletable.value();
    if (o.module_permissions.has_value())
        j["modulePermissions"] = o.module_permissions.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.oauth_access_token_expiration.has_value())
        j["oauthAccessTokenExpiration"] = o.oauth_access_token_expiration.value();
    if (o.oauth_access_token_expiration_time_unit.has_value())
        j["oauthAccessTokenExpirationTimeUnit"] = o.oauth_access_token_expiration_time_unit.value();
    if (o.oauth_refresh_token_expiration.has_value())
        j["oauthRefreshTokenExpiration"] = o.oauth_refresh_token_expiration.value();
    if (o.oauth_refresh_token_expiration_time_unit.has_value())
        j["oauthRefreshTokenExpirationTimeUnit"] = o.oauth_refresh_token_expiration_time_unit.value();
    if (o.redirect_uri.has_value())
        j["redirectUri"] = o.redirect_uri.value();
    if (o.scopes.has_value())
        j["scopes"] = o.scopes.value();
    if (o.skip_login_queue.has_value())
        j["skipLoginQueue"] = o.skip_login_queue.value();
    if (o.two_factor_enabled.has_value())
        j["twoFactorEnabled"] = o.two_factor_enabled.value();
}
inline void from_json(nlohmann::json const& j, ClientmodelClientV3Response& o)
{
    if (j.contains("audiences") && !j.at("audiences").is_null())
        j.at("audiences").get_to(o.audiences);
    if (j.contains("baseUri") && !j.at("baseUri").is_null())
        j.at("baseUri").get_to(o.base_uri);
    if (j.contains("cimdUrl") && !j.at("cimdUrl").is_null())
        o.cimd_url = j.at("cimdUrl").get<std::string>();
    if (j.contains("clientId") && !j.at("clientId").is_null())
        j.at("clientId").get_to(o.client_id);
    if (j.contains("clientName") && !j.at("clientName").is_null())
        j.at("clientName").get_to(o.client_name);
    if (j.contains("clientPermissions") && !j.at("clientPermissions").is_null())
        j.at("clientPermissions").get_to(o.client_permissions);
    if (j.contains("clientPlatform") && !j.at("clientPlatform").is_null())
        j.at("clientPlatform").get_to(o.client_platform);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("modifiedAt") && !j.at("modifiedAt").is_null())
        j.at("modifiedAt").get_to(o.modified_at);
    if (j.contains("modulePermissions") && !j.at("modulePermissions").is_null())
        o.module_permissions = j.at("modulePermissions").get<std::vector<models::AccountcommonClientModulePermission>>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("oauthAccessTokenExpiration") && !j.at("oauthAccessTokenExpiration").is_null())
        o.oauth_access_token_expiration = j.at("oauthAccessTokenExpiration").get<int32_t>();
    if (j.contains("oauthAccessTokenExpirationTimeUnit") && !j.at("oauthAccessTokenExpirationTimeUnit").is_null())
        o.oauth_access_token_expiration_time_unit = j.at("oauthAccessTokenExpirationTimeUnit").get<std::string>();
    if (j.contains("oauthClientType") && !j.at("oauthClientType").is_null())
        j.at("oauthClientType").get_to(o.oauth_client_type);
    if (j.contains("oauthRefreshTokenExpiration") && !j.at("oauthRefreshTokenExpiration").is_null())
        o.oauth_refresh_token_expiration = j.at("oauthRefreshTokenExpiration").get<int32_t>();
    if (j.contains("oauthRefreshTokenExpirationTimeUnit") && !j.at("oauthRefreshTokenExpirationTimeUnit").is_null())
        o.oauth_refresh_token_expiration_time_unit = j.at("oauthRefreshTokenExpirationTimeUnit").get<std::string>();
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        o.parent_namespace = j.at("parentNamespace").get<std::string>();
    if (j.contains("redirectUri") && !j.at("redirectUri").is_null())
        j.at("redirectUri").get_to(o.redirect_uri);
    if (j.contains("registrationType") && !j.at("registrationType").is_null())
        o.registration_type = j.at("registrationType").get<std::string>();
    if (j.contains("roles") && !j.at("roles").is_null())
        o.roles = j.at("roles").get<std::vector<std::string>>();
    if (j.contains("scopes") && !j.at("scopes").is_null())
        j.at("scopes").get_to(o.scopes);
    if (j.contains("skipLoginQueue") && !j.at("skipLoginQueue").is_null())
        j.at("skipLoginQueue").get_to(o.skip_login_queue);
    if (j.contains("twoFactorEnabled") && !j.at("twoFactorEnabled").is_null())
        j.at("twoFactorEnabled").get_to(o.two_factor_enabled);
}
inline void to_json(nlohmann::json& j, ClientmodelClientV3Response const& o)
{
    j = nlohmann::json{
        {"audiences", o.audiences},
        {"baseUri", o.base_uri},
        {"clientId", o.client_id},
        {"clientName", o.client_name},
        {"clientPermissions", o.client_permissions},
        {"clientPlatform", o.client_platform},
        {"createdAt", o.created_at},
        {"description", o.description},
        {"modifiedAt", o.modified_at},
        {"namespace", o.namespace_},
        {"oauthClientType", o.oauth_client_type},
        {"redirectUri", o.redirect_uri},
        {"scopes", o.scopes},
        {"skipLoginQueue", o.skip_login_queue},
        {"twoFactorEnabled", o.two_factor_enabled}};
    if (o.cimd_url.has_value())
        j["cimdUrl"] = o.cimd_url.value();
    if (o.module_permissions.has_value())
        j["modulePermissions"] = o.module_permissions.value();
    if (o.oauth_access_token_expiration.has_value())
        j["oauthAccessTokenExpiration"] = o.oauth_access_token_expiration.value();
    if (o.oauth_access_token_expiration_time_unit.has_value())
        j["oauthAccessTokenExpirationTimeUnit"] = o.oauth_access_token_expiration_time_unit.value();
    if (o.oauth_refresh_token_expiration.has_value())
        j["oauthRefreshTokenExpiration"] = o.oauth_refresh_token_expiration.value();
    if (o.oauth_refresh_token_expiration_time_unit.has_value())
        j["oauthRefreshTokenExpirationTimeUnit"] = o.oauth_refresh_token_expiration_time_unit.value();
    if (o.parent_namespace.has_value())
        j["parentNamespace"] = o.parent_namespace.value();
    if (o.registration_type.has_value())
        j["registrationType"] = o.registration_type.value();
    if (o.roles.has_value())
        j["roles"] = o.roles.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonBans& o)
{
    if (j.contains("bans") && !j.at("bans").is_null())
        j.at("bans").get_to(o.bans);
}
inline void to_json(nlohmann::json& j, AccountcommonBans const& o)
{
    j = nlohmann::json{
        {"bans", o.bans}};
}
inline void from_json(nlohmann::json const& j, ModelPlatformDomainPatchRequest& o)
{
    if (j.contains("affectedClientIDs") && !j.at("affectedClientIDs").is_null())
        o.affected_client_i_ds = j.at("affectedClientIDs").get<std::vector<std::string>>();
    if (j.contains("assignedNamespaces") && !j.at("assignedNamespaces").is_null())
        o.assigned_namespaces = j.at("assignedNamespaces").get<std::vector<std::string>>();
    if (j.contains("domain") && !j.at("domain").is_null())
        j.at("domain").get_to(o.domain);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        o.role_id = j.at("roleId").get<std::string>();
    if (j.contains("ssoCfg") && !j.at("ssoCfg").is_null())
        o.sso_cfg = j.at("ssoCfg").get<models::AccountcommonSsoConfigPatchReq>();
}
inline void to_json(nlohmann::json& j, ModelPlatformDomainPatchRequest const& o)
{
    j = nlohmann::json{
        {"domain", o.domain}};
    if (o.affected_client_i_ds.has_value())
        j["affectedClientIDs"] = o.affected_client_i_ds.value();
    if (o.assigned_namespaces.has_value())
        j["assignedNamespaces"] = o.assigned_namespaces.value();
    if (o.role_id.has_value())
        j["roleId"] = o.role_id.value();
    if (o.sso_cfg.has_value())
        j["ssoCfg"] = o.sso_cfg.value();
}
inline void from_json(nlohmann::json const& j, AccountcommonRegisteredDomain& o)
{
    if (j.contains("affectedClientIDs") && !j.at("affectedClientIDs").is_null())
        j.at("affectedClientIDs").get_to(o.affected_client_i_ds);
    if (j.contains("domain") && !j.at("domain").is_null())
        j.at("domain").get_to(o.domain);
    if (j.contains("namespaces") && !j.at("namespaces").is_null())
        j.at("namespaces").get_to(o.namespaces);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("ssoCfg") && !j.at("ssoCfg").is_null())
        o.sso_cfg = j.at("ssoCfg").get<models::AccountcommonSsoConfig>();
}
inline void to_json(nlohmann::json& j, AccountcommonRegisteredDomain const& o)
{
    j = nlohmann::json{
        {"affectedClientIDs", o.affected_client_i_ds},
        {"domain", o.domain},
        {"namespaces", o.namespaces},
        {"roleId", o.role_id}};
    if (o.sso_cfg.has_value())
        j["ssoCfg"] = o.sso_cfg.value();
}
inline void from_json(nlohmann::json const& j, ModelPlatformDomainUpdateRequest& o)
{
    if (j.contains("affectedClientIDs") && !j.at("affectedClientIDs").is_null())
        j.at("affectedClientIDs").get_to(o.affected_client_i_ds);
    if (j.contains("assignedNamespaces") && !j.at("assignedNamespaces").is_null())
        j.at("assignedNamespaces").get_to(o.assigned_namespaces);
    if (j.contains("domain") && !j.at("domain").is_null())
        j.at("domain").get_to(o.domain);
    if (j.contains("roleId") && !j.at("roleId").is_null())
        j.at("roleId").get_to(o.role_id);
    if (j.contains("ssoCfg") && !j.at("ssoCfg").is_null())
        o.sso_cfg = j.at("ssoCfg").get<models::AccountcommonSsoConfig>();
}
inline void to_json(nlohmann::json& j, ModelPlatformDomainUpdateRequest const& o)
{
    j = nlohmann::json{
        {"affectedClientIDs", o.affected_client_i_ds},
        {"assignedNamespaces", o.assigned_namespaces},
        {"domain", o.domain},
        {"roleId", o.role_id}};
    if (o.sso_cfg.has_value())
        j["ssoCfg"] = o.sso_cfg.value();
}
inline void from_json(nlohmann::json const& j, ModelInputValidationData& o)
{
    if (j.contains("field") && !j.at("field").is_null())
        j.at("field").get_to(o.field);
    if (j.contains("validation") && !j.at("validation").is_null())
        j.at("validation").get_to(o.validation);
}
inline void to_json(nlohmann::json& j, ModelInputValidationData const& o)
{
    j = nlohmann::json{
        {"field", o.field},
        {"validation", o.validation}};
}
inline void from_json(nlohmann::json const& j, ModelInputValidationDataPublic& o)
{
    if (j.contains("field") && !j.at("field").is_null())
        j.at("field").get_to(o.field);
    if (j.contains("validation") && !j.at("validation").is_null())
        j.at("validation").get_to(o.validation);
}
inline void to_json(nlohmann::json& j, ModelInputValidationDataPublic const& o)
{
    j = nlohmann::json{
        {"field", o.field},
        {"validation", o.validation}};
}
inline void from_json(nlohmann::json const& j, ModelInviteUserResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelInviteUserResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelRoleOverrideResponse& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("additions") && !j.at("additions").is_null())
        j.at("additions").get_to(o.additions);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("exclusions") && !j.at("exclusions").is_null())
        j.at("exclusions").get_to(o.exclusions);
    if (j.contains("identity") && !j.at("identity").is_null())
        j.at("identity").get_to(o.identity);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("overrides") && !j.at("overrides").is_null())
        j.at("overrides").get_to(o.overrides);
    if (j.contains("replacements") && !j.at("replacements").is_null())
        j.at("replacements").get_to(o.replacements);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelRoleOverrideResponse const& o)
{
    j = nlohmann::json{
        {"active", o.active},
        {"additions", o.additions},
        {"exclusions", o.exclusions},
        {"identity", o.identity},
        {"namespace", o.namespace_},
        {"overrides", o.overrides},
        {"replacements", o.replacements}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, ModelRoleOverrideUpdateRequest& o)
{
    if (j.contains("additions") && !j.at("additions").is_null())
        j.at("additions").get_to(o.additions);
    if (j.contains("exclusions") && !j.at("exclusions").is_null())
        j.at("exclusions").get_to(o.exclusions);
    if (j.contains("overrides") && !j.at("overrides").is_null())
        j.at("overrides").get_to(o.overrides);
    if (j.contains("replacements") && !j.at("replacements").is_null())
        j.at("replacements").get_to(o.replacements);
}
inline void to_json(nlohmann::json& j, ModelRoleOverrideUpdateRequest const& o)
{
    j = nlohmann::json{
        {"additions", o.additions},
        {"exclusions", o.exclusions},
        {"overrides", o.overrides},
        {"replacements", o.replacements}};
}
inline void from_json(nlohmann::json const& j, ModelListRoleV4Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelListRoleV4Response const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, AccountcommonConflictedUserPlatformAccounts& o)
{
    if (j.contains("platformUserID") && !j.at("platformUserID").is_null())
        j.at("platformUserID").get_to(o.platform_user_id);
    if (j.contains("publisherAccounts") && !j.at("publisherAccounts").is_null())
        j.at("publisherAccounts").get_to(o.publisher_accounts);
}
inline void to_json(nlohmann::json& j, AccountcommonConflictedUserPlatformAccounts const& o)
{
    j = nlohmann::json{
        {"platformUserID", o.platform_user_id},
        {"publisherAccounts", o.publisher_accounts}};
}
inline void from_json(nlohmann::json const& j, AccountcommonListUsersWithPlatformAccountsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, AccountcommonListUsersWithPlatformAccountsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging},
        {"totalData", o.total_data}};
}
inline void from_json(nlohmann::json const& j, ModelGetProfileUpdateStrategyConfigResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelGetProfileUpdateStrategyConfigResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelRoleResponseWithManagersAndPagination& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelRoleResponseWithManagersAndPagination const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, AccountcommonDistinctPlatformResponse& o)
{
    if (j.contains("platforms") && !j.at("platforms").is_null())
        j.at("platforms").get_to(o.platforms);
}
inline void to_json(nlohmann::json& j, AccountcommonDistinctPlatformResponse const& o)
{
    j = nlohmann::json{
        {"platforms", o.platforms}};
}
inline void from_json(nlohmann::json const& j, AccountcommonStudioDomainsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::AccountcommonPagination>();
}
inline void to_json(nlohmann::json& j, AccountcommonStudioDomainsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, ClientmodelClientTemplate& o)
{
    if (j.contains("basicRequiredPermissions") && !j.at("basicRequiredPermissions").is_null())
        j.at("basicRequiredPermissions").get_to(o.basic_required_permissions);
    if (j.contains("defaultValues") && !j.at("defaultValues").is_null())
        j.at("defaultValues").get_to(o.default_values);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("package") && !j.at("package").is_null())
        j.at("package").get_to(o.package);
    if (j.contains("requiredFields") && !j.at("requiredFields").is_null())
        j.at("requiredFields").get_to(o.required_fields);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ClientmodelClientTemplate const& o)
{
    j = nlohmann::json{
        {"basicRequiredPermissions", o.basic_required_permissions},
        {"defaultValues", o.default_values},
        {"description", o.description},
        {"id", o.id},
        {"package", o.package},
        {"requiredFields", o.required_fields},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ModelDevicesResponse& o)
{
    if (j.contains("devices") && !j.at("devices").is_null())
        j.at("devices").get_to(o.devices);
}
inline void to_json(nlohmann::json& j, ModelDevicesResponse const& o)
{
    j = nlohmann::json{
        {"devices", o.devices}};
}
inline void from_json(nlohmann::json const& j, ModelPublicUserInformationResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelPublicUserInformationResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelUsersPlatformInfosResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelUsersPlatformInfosResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelGetUsersResponseWithPagination& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelGetUsersResponseWithPagination const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelListUserResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelListUserResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelSearchUsersResponseWithPagination& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, ModelSearchUsersResponseWithPagination const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging},
        {"totalData", o.total_data}};
}
inline void from_json(nlohmann::json const& j, ModelListBulkUserPlatformsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelListBulkUserPlatformsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, OauthmodelErrorResponse& o)
{
    if (j.contains("clientId") && !j.at("clientId").is_null())
        o.client_id = j.at("clientId").get<std::string>();
    if (j.contains("default_factor") && !j.at("default_factor").is_null())
        o.default_factor = j.at("default_factor").get<std::string>();
    if (j.contains("email") && !j.at("email").is_null())
        o.email = j.at("email").get<std::string>();
    if (j.contains("error") && !j.at("error").is_null())
        j.at("error").get_to(o.error);
    if (j.contains("error_description") && !j.at("error_description").is_null())
        o.error_description = j.at("error_description").get<std::string>();
    if (j.contains("error_uri") && !j.at("error_uri").is_null())
        o.error_uri = j.at("error_uri").get<std::string>();
    if (j.contains("factors") && !j.at("factors").is_null())
        o.factors = j.at("factors").get<std::vector<std::string>>();
    if (j.contains("linkingToken") && !j.at("linkingToken").is_null())
        o.linking_token = j.at("linkingToken").get<std::string>();
    if (j.contains("login_queue_ticket") && !j.at("login_queue_ticket").is_null())
        o.login_queue_ticket = j.at("login_queue_ticket").get<models::OauthmodelLoginQueueTicketResponse>();
    if (j.contains("messageVariables") && !j.at("messageVariables").is_null())
        o.message_variables = j.at("messageVariables").get<std::map<std::string, std::string>>();
    if (j.contains("mfa_token") && !j.at("mfa_token").is_null())
        o.mfa_token = j.at("mfa_token").get<std::string>();
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("remainingBackupCodeCount") && !j.at("remainingBackupCodeCount").is_null())
        o.remaining_backup_code_count = j.at("remainingBackupCodeCount").get<int32_t>();
    if (j.contains("userBan") && !j.at("userBan").is_null())
        o.user_ban = j.at("userBan").get<models::OauthmodelUserBan>();
}
inline void to_json(nlohmann::json& j, OauthmodelErrorResponse const& o)
{
    j = nlohmann::json{
        {"error", o.error}};
    if (o.client_id.has_value())
        j["clientId"] = o.client_id.value();
    if (o.default_factor.has_value())
        j["default_factor"] = o.default_factor.value();
    if (o.email.has_value())
        j["email"] = o.email.value();
    if (o.error_description.has_value())
        j["error_description"] = o.error_description.value();
    if (o.error_uri.has_value())
        j["error_uri"] = o.error_uri.value();
    if (o.factors.has_value())
        j["factors"] = o.factors.value();
    if (o.linking_token.has_value())
        j["linkingToken"] = o.linking_token.value();
    if (o.login_queue_ticket.has_value())
        j["login_queue_ticket"] = o.login_queue_ticket.value();
    if (o.message_variables.has_value())
        j["messageVariables"] = o.message_variables.value();
    if (o.mfa_token.has_value())
        j["mfa_token"] = o.mfa_token.value();
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
    if (o.remaining_backup_code_count.has_value())
        j["remainingBackupCodeCount"] = o.remaining_backup_code_count.value();
    if (o.user_ban.has_value())
        j["userBan"] = o.user_ban.value();
}
inline void from_json(nlohmann::json const& j, ModelAccountProgressionInfo& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("email") && !j.at("email").is_null())
        o.email = j.at("email").get<std::string>();
    if (j.contains("linkedGames") && !j.at("linkedGames").is_null())
        j.at("linkedGames").get_to(o.linked_games);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("progressions") && !j.at("progressions").is_null())
        o.progressions = j.at("progressions").get<std::vector<models::ModelProgressionInfo>>();
    if (j.contains("uniqueDisplayName") && !j.at("uniqueDisplayName").is_null())
        o.unique_display_name = j.at("uniqueDisplayName").get<std::string>();
    if (j.contains("userName") && !j.at("userName").is_null())
        o.user_name = j.at("userName").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelAccountProgressionInfo const& o)
{
    j = nlohmann::json{
        {"linkedGames", o.linked_games}};
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.email.has_value())
        j["email"] = o.email.value();
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
    if (o.progressions.has_value())
        j["progressions"] = o.progressions.value();
    if (o.unique_display_name.has_value())
        j["uniqueDisplayName"] = o.unique_display_name.value();
    if (o.user_name.has_value())
        j["userName"] = o.user_name.value();
}
inline void from_json(nlohmann::json const& j, ClientmodelListClientPermissionSet& o)
{
    if (j.contains("clientPermissions") && !j.at("clientPermissions").is_null())
        j.at("clientPermissions").get_to(o.client_permissions);
}
inline void to_json(nlohmann::json& j, ClientmodelListClientPermissionSet const& o)
{
    j = nlohmann::json{
        {"clientPermissions", o.client_permissions}};
}
inline void from_json(nlohmann::json const& j, ClientmodelListUpsertModulesRequest& o)
{
    if (j.contains("modules") && !j.at("modules").is_null())
        j.at("modules").get_to(o.modules);
}
inline void to_json(nlohmann::json& j, ClientmodelListUpsertModulesRequest const& o)
{
    j = nlohmann::json{
        {"modules", o.modules}};
}
inline void from_json(nlohmann::json const& j, ClientmodelClientsUpdateRequest& o)
{
    if (j.contains("clientIds") && !j.at("clientIds").is_null())
        j.at("clientIds").get_to(o.client_ids);
    if (j.contains("clientUpdateRequest") && !j.at("clientUpdateRequest").is_null())
        j.at("clientUpdateRequest").get_to(o.client_update_request);
}
inline void to_json(nlohmann::json& j, ClientmodelClientsUpdateRequest const& o)
{
    j = nlohmann::json{
        {"clientIds", o.client_ids},
        {"clientUpdateRequest", o.client_update_request}};
}
inline void from_json(nlohmann::json const& j, ClientmodelClientsV3Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ClientmodelClientsV3Response const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelPlatformDomainResponse& o)
{
    if (j.contains("registeredDomains") && !j.at("registeredDomains").is_null())
        j.at("registeredDomains").get_to(o.registered_domains);
}
inline void to_json(nlohmann::json& j, ModelPlatformDomainResponse const& o)
{
    j = nlohmann::json{
        {"registeredDomains", o.registered_domains}};
}
inline void from_json(nlohmann::json const& j, ModelThirdPartyLoginPlatformCredentialRequest& o)
{
    if (j.contains("ACSURL") && !j.at("ACSURL").is_null())
        j.at("ACSURL").get_to(o.acsurl);
    if (j.contains("AWSCognitoRegion") && !j.at("AWSCognitoRegion").is_null())
        j.at("AWSCognitoRegion").get_to(o.aws_cognito_region);
    if (j.contains("AWSCognitoUserPool") && !j.at("AWSCognitoUserPool").is_null())
        j.at("AWSCognitoUserPool").get_to(o.aws_cognito_user_pool);
    if (j.contains("AllowedClients") && !j.at("AllowedClients").is_null())
        o.allowed_clients = j.at("AllowedClients").get<std::vector<std::string>>();
    if (j.contains("AppId") && !j.at("AppId").is_null())
        j.at("AppId").get_to(o.app_id);
    if (j.contains("AppIds") && !j.at("AppIds").is_null())
        o.app_ids = j.at("AppIds").get<std::vector<std::string>>();
    if (j.contains("AuthorizationEndpoint") && !j.at("AuthorizationEndpoint").is_null())
        j.at("AuthorizationEndpoint").get_to(o.authorization_endpoint);
    if (j.contains("ClientId") && !j.at("ClientId").is_null())
        j.at("ClientId").get_to(o.client_id);
    if (j.contains("EmptyStrFieldList") && !j.at("EmptyStrFieldList").is_null())
        o.empty_str_field_list = j.at("EmptyStrFieldList").get<std::vector<std::string>>();
    if (j.contains("EnableMultipleAppIds") && !j.at("EnableMultipleAppIds").is_null())
        o.enable_multiple_app_ids = j.at("EnableMultipleAppIds").get<bool>();
    if (j.contains("EnableServerLicenseValidation") && !j.at("EnableServerLicenseValidation").is_null())
        o.enable_server_license_validation = j.at("EnableServerLicenseValidation").get<bool>();
    if (j.contains("Environment") && !j.at("Environment").is_null())
        j.at("Environment").get_to(o.environment);
    if (j.contains("Ext") && !j.at("Ext").is_null())
        o.ext = j.at("Ext").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("FederationMetadataURL") && !j.at("FederationMetadataURL").is_null())
        j.at("FederationMetadataURL").get_to(o.federation_metadata_url);
    if (j.contains("GenericOauthFlow") && !j.at("GenericOauthFlow").is_null())
        j.at("GenericOauthFlow").get_to(o.generic_oauth_flow);
    if (j.contains("IncludePUID") && !j.at("IncludePUID").is_null())
        o.include_puid = j.at("IncludePUID").get<bool>();
    if (j.contains("IsActive") && !j.at("IsActive").is_null())
        o.is_active = j.at("IsActive").get<bool>();
    if (j.contains("Issuer") && !j.at("Issuer").is_null())
        j.at("Issuer").get_to(o.issuer);
    if (j.contains("JWKSEndpoint") && !j.at("JWKSEndpoint").is_null())
        j.at("JWKSEndpoint").get_to(o.jwks_endpoint);
    if (j.contains("KeyID") && !j.at("KeyID").is_null())
        j.at("KeyID").get_to(o.key_id);
    if (j.contains("LogoURL") && !j.at("LogoURL").is_null())
        o.logo_url = j.at("LogoURL").get<std::string>();
    if (j.contains("NetflixCertificates") && !j.at("NetflixCertificates").is_null())
        j.at("NetflixCertificates").get_to(o.netflix_certificates);
    if (j.contains("OrganizationId") && !j.at("OrganizationId").is_null())
        j.at("OrganizationId").get_to(o.organization_id);
    if (j.contains("PlatformName") && !j.at("PlatformName").is_null())
        j.at("PlatformName").get_to(o.platform_name);
    if (j.contains("PrivateKey") && !j.at("PrivateKey").is_null())
        o.private_key = j.at("PrivateKey").get<std::string>();
    if (j.contains("RedirectUri") && !j.at("RedirectUri").is_null())
        j.at("RedirectUri").get_to(o.redirect_uri);
    if (j.contains("RegisteredDomains") && !j.at("RegisteredDomains").is_null())
        j.at("RegisteredDomains").get_to(o.registered_domains);
    if (j.contains("RelyingParty") && !j.at("RelyingParty").is_null())
        o.relying_party = j.at("RelyingParty").get<std::string>();
    if (j.contains("SandboxId") && !j.at("SandboxId").is_null())
        o.sandbox_id = j.at("SandboxId").get<std::string>();
    if (j.contains("Secret") && !j.at("Secret").is_null())
        j.at("Secret").get_to(o.secret);
    if (j.contains("TeamID") && !j.at("TeamID").is_null())
        j.at("TeamID").get_to(o.team_id);
    if (j.contains("TokenAuthenticationType") && !j.at("TokenAuthenticationType").is_null())
        j.at("TokenAuthenticationType").get_to(o.token_authentication_type);
    if (j.contains("TokenClaimsMapping") && !j.at("TokenClaimsMapping").is_null())
        o.token_claims_mapping = j.at("TokenClaimsMapping").get<std::map<std::string, std::string>>();
    if (j.contains("TokenEndpoint") && !j.at("TokenEndpoint").is_null())
        j.at("TokenEndpoint").get_to(o.token_endpoint);
    if (j.contains("UserInfoEndpoint") && !j.at("UserInfoEndpoint").is_null())
        j.at("UserInfoEndpoint").get_to(o.user_info_endpoint);
    if (j.contains("UserInfoHTTPMethod") && !j.at("UserInfoHTTPMethod").is_null())
        j.at("UserInfoHTTPMethod").get_to(o.user_info_http_method);
    if (j.contains("googleAdminConsoleKey") && !j.at("googleAdminConsoleKey").is_null())
        o.google_admin_console_key = j.at("googleAdminConsoleKey").get<std::string>();
    if (j.contains("scopes") && !j.at("scopes").is_null())
        o.scopes = j.at("scopes").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelThirdPartyLoginPlatformCredentialRequest const& o)
{
    j = nlohmann::json{
        {"ACSURL", o.acsurl},
        {"AWSCognitoRegion", o.aws_cognito_region},
        {"AWSCognitoUserPool", o.aws_cognito_user_pool},
        {"AppId", o.app_id},
        {"AuthorizationEndpoint", o.authorization_endpoint},
        {"ClientId", o.client_id},
        {"Environment", o.environment},
        {"FederationMetadataURL", o.federation_metadata_url},
        {"GenericOauthFlow", o.generic_oauth_flow},
        {"Issuer", o.issuer},
        {"JWKSEndpoint", o.jwks_endpoint},
        {"KeyID", o.key_id},
        {"NetflixCertificates", o.netflix_certificates},
        {"OrganizationId", o.organization_id},
        {"PlatformName", o.platform_name},
        {"RedirectUri", o.redirect_uri},
        {"RegisteredDomains", o.registered_domains},
        {"Secret", o.secret},
        {"TeamID", o.team_id},
        {"TokenAuthenticationType", o.token_authentication_type},
        {"TokenEndpoint", o.token_endpoint},
        {"UserInfoEndpoint", o.user_info_endpoint},
        {"UserInfoHTTPMethod", o.user_info_http_method}};
    if (o.allowed_clients.has_value())
        j["AllowedClients"] = o.allowed_clients.value();
    if (o.app_ids.has_value())
        j["AppIds"] = o.app_ids.value();
    if (o.empty_str_field_list.has_value())
        j["EmptyStrFieldList"] = o.empty_str_field_list.value();
    if (o.enable_multiple_app_ids.has_value())
        j["EnableMultipleAppIds"] = o.enable_multiple_app_ids.value();
    if (o.enable_server_license_validation.has_value())
        j["EnableServerLicenseValidation"] = o.enable_server_license_validation.value();
    if (o.ext.has_value())
        j["Ext"] = o.ext.value();
    if (o.include_puid.has_value())
        j["IncludePUID"] = o.include_puid.value();
    if (o.is_active.has_value())
        j["IsActive"] = o.is_active.value();
    if (o.logo_url.has_value())
        j["LogoURL"] = o.logo_url.value();
    if (o.private_key.has_value())
        j["PrivateKey"] = o.private_key.value();
    if (o.relying_party.has_value())
        j["RelyingParty"] = o.relying_party.value();
    if (o.sandbox_id.has_value())
        j["SandboxId"] = o.sandbox_id.value();
    if (o.token_claims_mapping.has_value())
        j["TokenClaimsMapping"] = o.token_claims_mapping.value();
    if (o.google_admin_console_key.has_value())
        j["googleAdminConsoleKey"] = o.google_admin_console_key.value();
    if (o.scopes.has_value())
        j["scopes"] = o.scopes.value();
}
inline void from_json(nlohmann::json const& j, ModelThirdPartyLoginPlatformCredentialResponse& o)
{
    if (j.contains("ACSURL") && !j.at("ACSURL").is_null())
        j.at("ACSURL").get_to(o.acsurl);
    if (j.contains("AWSCognitoRegion") && !j.at("AWSCognitoRegion").is_null())
        j.at("AWSCognitoRegion").get_to(o.aws_cognito_region);
    if (j.contains("AWSCognitoUserPool") && !j.at("AWSCognitoUserPool").is_null())
        j.at("AWSCognitoUserPool").get_to(o.aws_cognito_user_pool);
    if (j.contains("AllowedClients") && !j.at("AllowedClients").is_null())
        o.allowed_clients = j.at("AllowedClients").get<std::vector<std::string>>();
    if (j.contains("AppId") && !j.at("AppId").is_null())
        j.at("AppId").get_to(o.app_id);
    if (j.contains("AppIds") && !j.at("AppIds").is_null())
        o.app_ids = j.at("AppIds").get<std::vector<std::string>>();
    if (j.contains("AuthorizationEndpoint") && !j.at("AuthorizationEndpoint").is_null())
        o.authorization_endpoint = j.at("AuthorizationEndpoint").get<std::string>();
    if (j.contains("ClientId") && !j.at("ClientId").is_null())
        j.at("ClientId").get_to(o.client_id);
    if (j.contains("EnableMultipleAppIds") && !j.at("EnableMultipleAppIds").is_null())
        j.at("EnableMultipleAppIds").get_to(o.enable_multiple_app_ids);
    if (j.contains("EnableServerLicenseValidation") && !j.at("EnableServerLicenseValidation").is_null())
        j.at("EnableServerLicenseValidation").get_to(o.enable_server_license_validation);
    if (j.contains("Environment") && !j.at("Environment").is_null())
        j.at("Environment").get_to(o.environment);
    if (j.contains("Ext") && !j.at("Ext").is_null())
        o.ext = j.at("Ext").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("FederationMetadataURL") && !j.at("FederationMetadataURL").is_null())
        j.at("FederationMetadataURL").get_to(o.federation_metadata_url);
    if (j.contains("GenericOauthFlow") && !j.at("GenericOauthFlow").is_null())
        j.at("GenericOauthFlow").get_to(o.generic_oauth_flow);
    if (j.contains("IncludePUID") && !j.at("IncludePUID").is_null())
        o.include_puid = j.at("IncludePUID").get<bool>();
    if (j.contains("IsActive") && !j.at("IsActive").is_null())
        j.at("IsActive").get_to(o.is_active);
    if (j.contains("Issuer") && !j.at("Issuer").is_null())
        j.at("Issuer").get_to(o.issuer);
    if (j.contains("JWKSEndpoint") && !j.at("JWKSEndpoint").is_null())
        j.at("JWKSEndpoint").get_to(o.jwks_endpoint);
    if (j.contains("KeyID") && !j.at("KeyID").is_null())
        j.at("KeyID").get_to(o.key_id);
    if (j.contains("LogoURL") && !j.at("LogoURL").is_null())
        o.logo_url = j.at("LogoURL").get<std::string>();
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        j.at("Namespace").get_to(o.namespace_);
    if (j.contains("NetflixCertificates") && !j.at("NetflixCertificates").is_null())
        o.netflix_certificates = j.at("NetflixCertificates").get<models::AccountcommonNetflixCertificates>();
    if (j.contains("OrganizationId") && !j.at("OrganizationId").is_null())
        j.at("OrganizationId").get_to(o.organization_id);
    if (j.contains("PlatformId") && !j.at("PlatformId").is_null())
        j.at("PlatformId").get_to(o.platform_id);
    if (j.contains("PlatformName") && !j.at("PlatformName").is_null())
        j.at("PlatformName").get_to(o.platform_name);
    if (j.contains("PrivateKey") && !j.at("PrivateKey").is_null())
        o.private_key = j.at("PrivateKey").get<std::string>();
    if (j.contains("RedirectUri") && !j.at("RedirectUri").is_null())
        j.at("RedirectUri").get_to(o.redirect_uri);
    if (j.contains("RelyingParty") && !j.at("RelyingParty").is_null())
        o.relying_party = j.at("RelyingParty").get<std::string>();
    if (j.contains("SandboxId") && !j.at("SandboxId").is_null())
        o.sandbox_id = j.at("SandboxId").get<std::string>();
    if (j.contains("Secret") && !j.at("Secret").is_null())
        j.at("Secret").get_to(o.secret);
    if (j.contains("TeamID") && !j.at("TeamID").is_null())
        j.at("TeamID").get_to(o.team_id);
    if (j.contains("TokenAuthenticationType") && !j.at("TokenAuthenticationType").is_null())
        j.at("TokenAuthenticationType").get_to(o.token_authentication_type);
    if (j.contains("TokenClaimsMapping") && !j.at("TokenClaimsMapping").is_null())
        o.token_claims_mapping = j.at("TokenClaimsMapping").get<std::map<std::string, std::string>>();
    if (j.contains("TokenEndpoint") && !j.at("TokenEndpoint").is_null())
        o.token_endpoint = j.at("TokenEndpoint").get<std::string>();
    if (j.contains("UserInfoEndpoint") && !j.at("UserInfoEndpoint").is_null())
        o.user_info_endpoint = j.at("UserInfoEndpoint").get<std::string>();
    if (j.contains("UserInfoHTTPMethod") && !j.at("UserInfoHTTPMethod").is_null())
        o.user_info_http_method = j.at("UserInfoHTTPMethod").get<std::string>();
    if (j.contains("registeredDomains") && !j.at("registeredDomains").is_null())
        o.registered_domains = j.at("registeredDomains").get<std::vector<models::AccountcommonRegisteredDomain>>();
    if (j.contains("scopes") && !j.at("scopes").is_null())
        o.scopes = j.at("scopes").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelThirdPartyLoginPlatformCredentialResponse const& o)
{
    j = nlohmann::json{
        {"ACSURL", o.acsurl},
        {"AWSCognitoRegion", o.aws_cognito_region},
        {"AWSCognitoUserPool", o.aws_cognito_user_pool},
        {"AppId", o.app_id},
        {"ClientId", o.client_id},
        {"EnableMultipleAppIds", o.enable_multiple_app_ids},
        {"EnableServerLicenseValidation", o.enable_server_license_validation},
        {"Environment", o.environment},
        {"FederationMetadataURL", o.federation_metadata_url},
        {"GenericOauthFlow", o.generic_oauth_flow},
        {"IsActive", o.is_active},
        {"Issuer", o.issuer},
        {"JWKSEndpoint", o.jwks_endpoint},
        {"KeyID", o.key_id},
        {"Namespace", o.namespace_},
        {"OrganizationId", o.organization_id},
        {"PlatformId", o.platform_id},
        {"PlatformName", o.platform_name},
        {"RedirectUri", o.redirect_uri},
        {"Secret", o.secret},
        {"TeamID", o.team_id},
        {"TokenAuthenticationType", o.token_authentication_type}};
    if (o.allowed_clients.has_value())
        j["AllowedClients"] = o.allowed_clients.value();
    if (o.app_ids.has_value())
        j["AppIds"] = o.app_ids.value();
    if (o.authorization_endpoint.has_value())
        j["AuthorizationEndpoint"] = o.authorization_endpoint.value();
    if (o.ext.has_value())
        j["Ext"] = o.ext.value();
    if (o.include_puid.has_value())
        j["IncludePUID"] = o.include_puid.value();
    if (o.logo_url.has_value())
        j["LogoURL"] = o.logo_url.value();
    if (o.netflix_certificates.has_value())
        j["NetflixCertificates"] = o.netflix_certificates.value();
    if (o.private_key.has_value())
        j["PrivateKey"] = o.private_key.value();
    if (o.relying_party.has_value())
        j["RelyingParty"] = o.relying_party.value();
    if (o.sandbox_id.has_value())
        j["SandboxId"] = o.sandbox_id.value();
    if (o.token_claims_mapping.has_value())
        j["TokenClaimsMapping"] = o.token_claims_mapping.value();
    if (o.token_endpoint.has_value())
        j["TokenEndpoint"] = o.token_endpoint.value();
    if (o.user_info_endpoint.has_value())
        j["UserInfoEndpoint"] = o.user_info_endpoint.value();
    if (o.user_info_http_method.has_value())
        j["UserInfoHTTPMethod"] = o.user_info_http_method.value();
    if (o.registered_domains.has_value())
        j["registeredDomains"] = o.registered_domains.value();
    if (o.scopes.has_value())
        j["scopes"] = o.scopes.value();
}
inline void from_json(nlohmann::json const& j, ModelInputValidationsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("fromDefault") && !j.at("fromDefault").is_null())
        j.at("fromDefault").get_to(o.from_default);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ModelInputValidationsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"fromDefault", o.from_default},
        {"version", o.version}};
}
inline void from_json(nlohmann::json const& j, ModelInputValidationsPublicResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ModelInputValidationsPublicResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"version", o.version}};
}
inline void from_json(nlohmann::json const& j, RestErrorResponseWithConflictedUserPlatformAccounts& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("messageVariables") && !j.at("messageVariables").is_null())
        o.message_variables = j.at("messageVariables").get<models::AccountcommonConflictedUserPlatformAccounts>();
    if (j.contains("previousLinkedPlatformAccount") && !j.at("previousLinkedPlatformAccount").is_null())
        o.previous_linked_platform_account = j.at("previousLinkedPlatformAccount").get<models::AccountcommonPlatformLinkingHistory>();
}
inline void to_json(nlohmann::json& j, RestErrorResponseWithConflictedUserPlatformAccounts const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
    if (o.message_variables.has_value())
        j["messageVariables"] = o.message_variables.value();
    if (o.previous_linked_platform_account.has_value())
        j["previousLinkedPlatformAccount"] = o.previous_linked_platform_account.value();
}
inline void from_json(nlohmann::json const& j, ClientmodelListTemplatesResponse& o)
{
    if (j.contains("clientTemplates") && !j.at("clientTemplates").is_null())
        j.at("clientTemplates").get_to(o.client_templates);
}
inline void to_json(nlohmann::json& j, ClientmodelListTemplatesResponse const& o)
{
    j = nlohmann::json{
        {"clientTemplates", o.client_templates}};
}
inline void from_json(nlohmann::json const& j, ModelGetLinkHeadlessAccountConflictResponse& o)
{
    if (j.contains("currentAccount") && !j.at("currentAccount").is_null())
        o.current_account = j.at("currentAccount").get<models::ModelAccountProgressionInfo>();
    if (j.contains("headlessAccount") && !j.at("headlessAccount").is_null())
        o.headless_account = j.at("headlessAccount").get<models::ModelAccountProgressionInfo>();
    if (j.contains("platformAlreadyLinked") && !j.at("platformAlreadyLinked").is_null())
        j.at("platformAlreadyLinked").get_to(o.platform_already_linked);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("platformLinkConflict") && !j.at("platformLinkConflict").is_null())
        j.at("platformLinkConflict").get_to(o.platform_link_conflict);
}
inline void to_json(nlohmann::json& j, ModelGetLinkHeadlessAccountConflictResponse const& o)
{
    j = nlohmann::json{
        {"platformAlreadyLinked", o.platform_already_linked},
        {"platformId", o.platform_id},
        {"platformLinkConflict", o.platform_link_conflict}};
    if (o.current_account.has_value())
        j["currentAccount"] = o.current_account.value();
    if (o.headless_account.has_value())
        j["headlessAccount"] = o.headless_account.value();
}
inline void from_json(nlohmann::json const& j, ModelLinkRequestResponse& o)
{
    if (j.contains("clientId") && !j.at("clientId").is_null())
        j.at("clientId").get_to(o.client_id);
    if (j.contains("conflictPublisherUserId") && !j.at("conflictPublisherUserId").is_null())
        o.conflict_publisher_user_id = j.at("conflictPublisherUserId").get<std::string>();
    if (j.contains("conflictUserLinkedGames") && !j.at("conflictUserLinkedGames").is_null())
        o.conflict_user_linked_games = j.at("conflictUserLinkedGames").get<std::vector<std::string>>();
    if (j.contains("currentUserLinkedGames") && !j.at("currentUserLinkedGames").is_null())
        o.current_user_linked_games = j.at("currentUserLinkedGames").get<std::vector<std::string>>();
    if (j.contains("error") && !j.at("error").is_null())
        o.error = j.at("error").get<models::RestErrorResponseWithConflictedUserPlatformAccounts>();
    if (j.contains("expiration") && !j.at("expiration").is_null())
        o.expiration = j.at("expiration").get<int32_t>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("payload") && !j.at("payload").is_null())
        j.at("payload").get_to(o.payload);
    if (j.contains("platformDisplayName") && !j.at("platformDisplayName").is_null())
        o.platform_display_name = j.at("platformDisplayName").get<std::string>();
    if (j.contains("platformId") && !j.at("platformId").is_null())
        o.platform_id = j.at("platformId").get<std::string>();
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        o.platform_user_id = j.at("platformUserId").get<std::string>();
    if (j.contains("redirectUri") && !j.at("redirectUri").is_null())
        j.at("redirectUri").get_to(o.redirect_uri);
    if (j.contains("requestId") && !j.at("requestId").is_null())
        j.at("requestId").get_to(o.request_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelLinkRequestResponse const& o)
{
    j = nlohmann::json{
        {"clientId", o.client_id},
        {"namespace", o.namespace_},
        {"payload", o.payload},
        {"redirectUri", o.redirect_uri},
        {"requestId", o.request_id},
        {"status", o.status}};
    if (o.conflict_publisher_user_id.has_value())
        j["conflictPublisherUserId"] = o.conflict_publisher_user_id.value();
    if (o.conflict_user_linked_games.has_value())
        j["conflictUserLinkedGames"] = o.conflict_user_linked_games.value();
    if (o.current_user_linked_games.has_value())
        j["currentUserLinkedGames"] = o.current_user_linked_games.value();
    if (o.error.has_value())
        j["error"] = o.error.value();
    if (o.expiration.has_value())
        j["expiration"] = o.expiration.value();
    if (o.platform_display_name.has_value())
        j["platformDisplayName"] = o.platform_display_name.value();
    if (o.platform_id.has_value())
        j["platformId"] = o.platform_id.value();
    if (o.platform_user_id.has_value())
        j["platformUserId"] = o.platform_user_id.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ModelReAuthRequest& o)
{
    if (j.contains("client_id") && !j.at("client_id").is_null())
        j.at("client_id").get_to(o.client_id);
    if (j.contains("conflict_publisher_user_id") && !j.at("conflict_publisher_user_id").is_null())
        o.conflict_publisher_user_id = j.at("conflict_publisher_user_id").get<std::string>();
    if (j.contains("conflict_user_linked_games") && !j.at("conflict_user_linked_games").is_null())
        o.conflict_user_linked_games = j.at("conflict_user_linked_games").get<std::vector<std::string>>();
    if (j.contains("current_user_linked_games") && !j.at("current_user_linked_games").is_null())
        o.current_user_linked_games = j.at("current_user_linked_games").get<std::vector<std::string>>();
    if (j.contains("error") && !j.at("error").is_null())
        o.error = j.at("error").get<models::RestErrorResponseWithConflictedUserPlatformAccounts>();
    if (j.contains("expiration") && !j.at("expiration").is_null())
        o.expiration = j.at("expiration").get<int32_t>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("operation_name") && !j.at("operation_name").is_null())
        j.at("operation_name").get_to(o.operation_name);
    if (j.contains("payload") && !j.at("payload").is_null())
        j.at("payload").get_to(o.payload);
    if (j.contains("platformDisplayName") && !j.at("platformDisplayName").is_null())
        o.platform_display_name = j.at("platformDisplayName").get<std::string>();
    if (j.contains("platformID") && !j.at("platformID").is_null())
        o.platform_id = j.at("platformID").get<std::string>();
    if (j.contains("platform_user_id") && !j.at("platform_user_id").is_null())
        o.platform_user_id = j.at("platform_user_id").get<std::string>();
    if (j.contains("redirect_uri") && !j.at("redirect_uri").is_null())
        j.at("redirect_uri").get_to(o.redirect_uri);
    if (j.contains("refreshToken") && !j.at("refreshToken").is_null())
        o.refresh_token = j.at("refreshToken").get<std::string>();
    if (j.contains("request_id") && !j.at("request_id").is_null())
        j.at("request_id").get_to(o.request_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("userID") && !j.at("userID").is_null())
        o.user_id = j.at("userID").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelReAuthRequest const& o)
{
    j = nlohmann::json{
        {"client_id", o.client_id},
        {"namespace", o.namespace_},
        {"operation_name", o.operation_name},
        {"payload", o.payload},
        {"redirect_uri", o.redirect_uri},
        {"request_id", o.request_id},
        {"status", o.status}};
    if (o.conflict_publisher_user_id.has_value())
        j["conflict_publisher_user_id"] = o.conflict_publisher_user_id.value();
    if (o.conflict_user_linked_games.has_value())
        j["conflict_user_linked_games"] = o.conflict_user_linked_games.value();
    if (o.current_user_linked_games.has_value())
        j["current_user_linked_games"] = o.current_user_linked_games.value();
    if (o.error.has_value())
        j["error"] = o.error.value();
    if (o.expiration.has_value())
        j["expiration"] = o.expiration.value();
    if (o.platform_display_name.has_value())
        j["platformDisplayName"] = o.platform_display_name.value();
    if (o.platform_id.has_value())
        j["platformID"] = o.platform_id.value();
    if (o.platform_user_id.has_value())
        j["platform_user_id"] = o.platform_user_id.value();
    if (o.refresh_token.has_value())
        j["refreshToken"] = o.refresh_token.value();
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ModelWebReauthProcessResponse& o)
{
    if (j.contains("gdprToken") && !j.at("gdprToken").is_null())
        o.gdpr_token = j.at("gdprToken").get<std::string>();
    if (j.contains("linkResponse") && !j.at("linkResponse").is_null())
        o.link_response = j.at("linkResponse").get<models::ModelLinkRequestResponse>();
    if (j.contains("operation") && !j.at("operation").is_null())
        j.at("operation").get_to(o.operation);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelWebReauthProcessResponse const& o)
{
    j = nlohmann::json{
        {"operation", o.operation},
        {"status", o.status}};
    if (o.gdpr_token.has_value())
        j["gdprToken"] = o.gdpr_token.value();
    if (o.link_response.has_value())
        j["linkResponse"] = o.link_response.value();
}

} // namespace accelbyte::iam::models

#endif // !ACCELBYTE_IAM_MODELS_H_