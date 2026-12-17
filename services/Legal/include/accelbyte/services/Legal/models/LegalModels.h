// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEGAL_MODELS_H_
#define ACCELBYTE_LEGAL_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::legal::models {

/// Policy version acceptance request submitted when accepting or revoking agreement terms.
struct AcceptAgreementRequest {
    /// Whether the user accepts the policy version.
    bool is_accepted;
    /// Whether to send a marketing event on acceptance.
    std::optional<bool> is_need_to_send_event_marketing;
    /// ID of the localized policy version the user is accepting.
    std::string localized_policy_version_id;
    /// ID of the policy associated with the accepted version.
    std::string policy_id;
    /// ID of the policy version the user is accepting.
    std::string policy_version_id;
};
/// Result of an agreement acceptance, indicating whether the user is now compliant with all required policies.
struct AcceptAgreementResponse {
    /// Eligibility Status after Accept Agreement
    bool comply;
    /// DEPRECATED the name is not clear, changed with comply
    bool proceed;
};
/// Request body for creating a new base policy (v2).
struct CreateBasePolicyRequest {
    /// List of OAuth client IDs this policy applies to.
    std::optional<std::vector<std::string>> affected_client_ids;
    /// List of country codes this policy applies to.
    std::optional<std::vector<std::string>> affected_countries;
    /// The name used to identify this base policy.
    std::optional<std::string> base_policy_name;
    /// Name of the country group, applicable when country type is COUNTRY_GROUP.
    std::optional<std::string> country_group_name;
    /// Country type, only accept COUNTRY or COUNTRY_GROUP
    std::optional<std::string> country_type;
    /// Human-readable description of the policy.
    std::optional<std::string> description;
    /// Active status of this policy, it will affect user's eligibility status check
    std::optional<bool> is_hidden;
    /// Hide the policy from public(e.g. legal website), it will NOT affect user's eligibility status check
    std::optional<bool> is_hidden_public;
    /// List of tags used to filter or categorize the policy.
    std::optional<std::vector<std::string>> tags;
    /// ID of the policy type.
    std::optional<std::string> type_id;
};
/// Newly created base policy details.
struct CreateBasePolicyResponse {
    /// List of OAuth client IDs this policy applies to.
    std::optional<std::vector<std::string>> affected_client_ids;
    /// List of country codes this policy applies to.
    std::optional<std::vector<std::string>> affected_countries;
    /// Name of the country group, when the policy targets a country group.
    std::optional<std::string> country_group_name;
    /// Whether the policy applies to an individual country or a country group. Valid values: COUNTRY, COUNTRY_GROUP.
    std::optional<std::string> country_type;
    /// Creation timestamp for the policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the policy.
    std::optional<std::string> description;
    /// Global name of the base policy.
    std::optional<std::string> global_policy_name;
    /// Unique identifier for the base policy.
    std::string id;
    /// Active status of this policy, it will affect user's eligibility status check
    std::optional<bool> is_hidden;
    /// Hide the policy from public(e.g. legal website), it will NOT affect user's eligibility status check
    std::optional<bool> is_hidden_public;
    /// Namespace the policy belongs to.
    std::optional<std::string> namespace_;
    /// Unique identifier for the policy.
    std::optional<std::string> policy_id;
    /// List of tags associated with the policy.
    std::optional<std::vector<std::string>> tags;
    /// ID of the policy type.
    std::optional<std::string> type_id;
    /// Timestamp when the policy was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Request body for creating a localized version of a policy.
struct CreateLocalizedPolicyVersionRequest {
    /// MIME content type for the policy.
    std::optional<std::string> content_type;
    /// Human-readable description of the localized version.
    std::optional<std::string> description;
    /// Locale code identifying the language and region of this version (e.g. en-US, id-ID).
    std::optional<std::string> locale_code;
};
/// Newly created localized policy version details.
struct CreateLocalizedPolicyVersionResponse {
    /// Creation timestamp for the localized version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the localized version.
    std::optional<std::string> description;
    /// Unique identifier for the localized policy version.
    std::string id;
    /// Locale code identifying the language and region of this version (e.g. en-US, id-ID).
    std::optional<std::string> locale_code;
    /// Timestamp when the localized version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Request body for creating a country-specific policy under a base policy.
struct CreatePolicyRequest {
    /// List of country codes included in this policy.
    std::optional<std::vector<std::string>> countries;
    /// ISO 3166-1 alpha-2 country code this policy applies to.
    std::optional<std::string> country_code;
    /// Name of the country group, applicable when country type is COUNTRY_GROUP.
    std::optional<std::string> country_group_name;
    /// Country type, only accept COUNTRY or COUNTRY_GROUP
    std::optional<std::string> country_type;
    /// Human-readable description of the policy.
    std::optional<std::string> description;
    /// Whether this policy defaults to selected when no country-specific policy matches.
    std::optional<bool> is_default_selection;
    /// Whether acceptance of this policy is mandatory for users.
    std::optional<bool> is_mandatory;
    /// The name used to identify this policy.
    std::optional<std::string> policy_name;
    /// Whether users receive notifications on policy updates.
    std::optional<bool> should_notify_on_update;
};
/// Request body for creating a new version of a policy.
struct CreatePolicyVersionRequest {
    /// Human-readable description of this policy version.
    std::optional<std::string> description;
    /// Display label for this version shown to users (e.g. 1.0, 2024-Q1).
    std::optional<std::string> display_version;
    /// Whether this version is in the committed state and no longer accepts edits.
    std::optional<bool> is_committed;
};
/// Newly created policy version details.
struct CreatePolicyVersionResponse {
    /// ID of the base policy this version belongs to.
    std::optional<std::string> base_policy_id;
    /// Creation timestamp for the policy version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of this policy version.
    std::optional<std::string> description;
    /// Display label for this version shown to users.
    std::optional<std::string> display_version;
    /// Unique identifier for the policy version.
    std::string id;
    /// Whether this version is in the committed state and no longer accepts edits.
    std::optional<bool> is_committed;
    /// Timestamp when the policy version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Status and download URL for an exported agreements CSV file.
struct DownloadExportedAgreementsInCSVResponse {
    /// Whether the export process has completed.
    bool done;
    /// Download URL for the CSV file. Available only after the export process has completed.
    std::optional<std::string> download_url;
};
/// Validation failure details for a named request field, including the field path and error code.
struct FieldValidationError {
    /// Error code identifying the validation failure.
    std::optional<std::string> error_code;
    /// Name of the field that failed validation.
    std::optional<std::string> error_field;
    /// Human-readable message describing the validation error.
    std::optional<std::string> error_message;
    /// Value submitted for the field that failed validation.
    std::optional<std::string> error_value;
    /// Map of template variable substitutions used in the error message.
    std::optional<std::map<std::string, std::string>> message_variables;
};
/// Response returned when initiating an export of user agreements to CSV.
struct InitiateExportAgreementsToCSVResponse {
    /// Export Id is a combination of request timestamp, start time and end time.
    std::string export_id;
    /// Processing the export
    bool processing;
};
/// Indicates whether the legal service data is ready to serve requests.
struct LegalReadinessStatusResponse {
    /// Whether the legal service data is fully loaded and ready.
    std::optional<bool> is_ready;
};
/// Localized version of a policy containing locale-specific content and metadata.
struct LocalizedPolicyVersionObject {
    /// Checksum of the attached policy document for integrity verification.
    std::optional<std::string> attachment_checksum;
    /// URL or path to the attached policy document.
    std::optional<std::string> attachment_location;
    /// Version identifier for the policy document attachment.
    std::optional<std::string> attachment_version_identifier;
    /// MIME content type for the policy.
    std::optional<std::string> content_type;
    /// Creation timestamp for this localized version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the localized version.
    std::optional<std::string> description;
    /// Unique identifier for the localized policy version.
    std::string id;
    /// Whether this is the default localized version for its locale.
    bool is_default_selection;
    /// Locale code identifying the language and region of this version (e.g. en-US, id-ID).
    std::string locale_code;
    /// Publication date for this localized version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_date;
    /// Publication status of this localized version.
    std::optional<std::string> status;
    /// Timestamp when this localized version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Cursor-based pagination links for navigating result sets.
struct Paging {
    /// Cursor for forward pagination. Pass as the after parameter to retrieve the next page.
    std::optional<std::string> next;
    /// Cursor for backward pagination. Pass as the before parameter to retrieve the previous page.
    std::optional<std::string> previous;
};
/// IAM permission required to perform an action on a resource.
struct Permission {
    /// Bitmask representing the allowed actions (e.g. CREATE, READ, UPDATE, DELETE).
    std::optional<int32_t> action;
    /// Resource identifier the permission applies to (e.g. NAMESPACE:{namespace}:LEGAL).
    std::optional<std::string> resource;
};
/// Country-specific policy with acceptance settings and version information.
struct PolicyObject {
    /// List of country codes included in this policy.
    std::optional<std::vector<std::string>> countries;
    /// ISO 3166-1 alpha-2 country code this policy applies to.
    std::string country_code;
    /// Code identifying the country group this policy belongs to.
    std::optional<std::string> country_group_code;
    /// Name of the country group, when the policy targets a country group.
    std::optional<std::string> country_group_name;
    /// Whether the policy applies to an individual country or a country group. Valid values: COUNTRY, COUNTRY_GROUP.
    std::optional<std::string> country_type;
    /// Creation timestamp for the policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the policy.
    std::optional<std::string> description;
    /// Unique identifier for the policy.
    std::string id;
    /// Whether the user has opted into this policy by default.
    bool is_default_opted;
    /// Whether this policy defaults to selected when no country-specific policy matches.
    bool is_default_selection;
    /// Whether acceptance of this policy is mandatory for users.
    bool is_mandatory;
    /// The name used to identify this policy.
    std::string policy_name;
    /// Human-readable unique identifier for the policy.
    std::optional<std::string> readable_id;
    /// Whether users receive notifications on policy updates.
    bool should_notify_on_update;
    /// Timestamp when the policy was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// A specific version of a policy, tracking commit status and publication state.
struct PolicyVersionObject {
    /// Creation timestamp for the policy version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of this policy version.
    std::optional<std::string> description;
    /// Display label for this version shown to users.
    std::string display_version;
    /// Unique identifier for the policy version.
    std::string id;
    /// Whether this version is in the committed state and no longer accepts edits.
    bool is_committed;
    /// Whether this version is currently in effect and presented to users.
    bool is_in_effect;
    /// Publication date for this version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_date;
    /// Publication status of this policy version.
    std::optional<std::string> status;
    /// Timestamp when the policy version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Policy type configuration defining whether a supporting document is mandatory.
struct RetrievePolicyTypeResponse {
    /// Creation timestamp for the policy type. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    std::optional<std::string> description;
    /// Unique identifier for the policy type.
    std::string id;
    /// Whether this policy type requires a supporting document.
    bool is_need_document;
    /// The name used to identify this policy type.
    std::string policy_type_name;
    /// Timestamp when the policy type was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Compliance status for a user checked indirectly via a third-party platform.
struct RetrieveUserEligibilitiesIndirectResponse {
    /// Whether the user has complied with all required policies.
    bool is_comply;
};
/// Simplified localized version of a policy, scoped to a specific locale.
struct SimpleLocalizedPolicyVersionObject {
    /// Creation timestamp for the localized policy version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    std::optional<std::string> description;
    /// Unique identifier for the localized policy version.
    std::string id;
    /// Whether this localized version is the default selection for its locale.
    bool is_default_selection;
    /// IETF BCP 47 locale code for this version.
    std::string locale_code;
    /// Publication date for this localized version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_date;
    /// Publication status of this localized policy version.
    std::optional<std::string> status;
    /// Timestamp when the localized policy version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Fields to update on a base policy, including its name, affected countries, and visibility settings.
struct UpdateBasePolicyRequest {
    /// List of OAuth client IDs affected by this policy.
    std::optional<std::vector<std::string>> affected_client_ids;
    /// List of country codes this policy applies to.
    std::optional<std::vector<std::string>> affected_countries;
    /// Updated name for the base policy.
    std::optional<std::string> base_policy_name;
    /// Updated name of the country group for this policy.
    std::optional<std::string> country_group_name;
    /// Country type, only accept COUNTRY or COUNTRY_GROUP
    std::optional<std::string> country_type;
    std::optional<std::string> description;
    /// Active status of this policy, it will affect user's eligibility status check
    std::optional<bool> is_hidden;
    /// Hide the policy from public(e.g. legal website), it will NOT affect user's eligibility status check
    std::optional<bool> is_hidden_public;
    /// Updated tags for the base policy.
    std::optional<std::vector<std::string>> tags;
};
/// Updated base policy details, including affected countries and policy type information.
struct UpdateBasePolicyResponse {
    /// List of OAuth client IDs affected by this policy.
    std::optional<std::vector<std::string>> affected_client_ids;
    /// List of country codes this policy applies to.
    std::optional<std::vector<std::string>> affected_countries;
    /// Creation timestamp for the base policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    std::optional<std::string> description;
    /// Global name of the base policy.
    std::optional<std::string> global_policy_name;
    /// Unique identifier for the base policy.
    std::string id;
    /// Active status of this policy, it will affect user's eligibility status check
    std::optional<bool> is_hidden;
    /// Hide the policy from public(e.g. legal website), it will NOT affect user's eligibility status check
    std::optional<bool> is_hidden_public;
    /// Namespace the base policy belongs to.
    std::optional<std::string> namespace_;
    /// Unique identifier for the associated country-specific policy.
    std::optional<std::string> policy_id;
    /// Tags associated with this base policy.
    std::optional<std::vector<std::string>> tags;
    /// Unique identifier for the policy type.
    std::optional<std::string> type_id;
    /// Timestamp when the base policy was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Fields to update on a localized policy version, including its content and attachment details.
struct UpdateLocalizedPolicyVersionRequest {
    /// Checksum of the policy attachment for integrity verification.
    std::optional<std::string> attachment_checksum;
    /// Storage location URL of the policy attachment.
    std::optional<std::string> attachment_location;
    /// Version identifier for the attachment, used to track specific attachment revisions.
    std::optional<std::string> attachment_version_identifier;
    /// MIME content type for the policy.
    std::optional<std::string> content_type;
    std::optional<std::string> description;
};
/// Updated localized policy version details, including content type, attachment information, and locale.
struct UpdateLocalizedPolicyVersionResponse {
    /// Checksum of the policy attachment for integrity verification.
    std::optional<std::string> attachment_checksum;
    /// Storage location URL of the policy attachment.
    std::optional<std::string> attachment_location;
    /// Version identifier for the attachment, used to track specific attachment revisions.
    std::optional<std::string> attachment_version_identifier;
    /// MIME content type for the policy.
    std::optional<std::string> content_type;
    /// Creation timestamp for the localized policy version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    std::optional<std::string> description;
    /// Unique identifier for the localized policy version.
    std::string id;
    /// IETF BCP 47 locale code for this version.
    std::optional<std::string> locale_code;
    /// Timestamp when the localized policy version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Fields to update on a country-specific policy, including name, compliance settings, and country assignments.
struct UpdatePolicyRequest {
    /// List of country codes this policy applies to.
    std::optional<std::vector<std::string>> countries;
    /// Updated name of the country group for this policy.
    std::optional<std::string> country_group_name;
    std::optional<std::string> description;
    /// Whether the user opts in to this policy by default.
    bool is_default_opted;
    /// Whether acceptance of this policy is mandatory.
    bool is_mandatory;
    /// Updated name of the policy.
    std::string policy_name;
    /// Updated human-readable unique identifier for the policy.
    std::optional<std::string> readable_id;
    /// Whether users receive notifications on policy updates.
    bool should_notify_on_update;
};
/// Fields to update on a policy version, including its description, display label, and commit status.
struct UpdatePolicyVersionRequest {
    std::string description;
    /// Updated human-readable version label displayed to users.
    std::string display_version;
    /// Whether to commit this policy version and prevent further edits.
    bool is_committed;
};
/// Updated policy version details including its commit and publication status.
struct UpdatePolicyVersionResponse {
    /// Unique identifier for the base policy this version belongs to.
    std::optional<std::string> base_policy_id;
    /// Creation timestamp for the policy version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    std::optional<std::string> description;
    /// Human-readable version label displayed to users.
    std::optional<std::string> display_version;
    /// Unique identifier for the policy version.
    std::string id;
    /// Whether this policy version is in the committed state and no longer accepts edits.
    std::optional<bool> is_committed;
    /// Publication date for this version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_date;
    /// Publication status of this policy version.
    std::optional<std::string> status;
    /// Timestamp when the policy version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Result of uploading a policy attachment, including the upload URL and storage location.
struct UploadLocalizedPolicyVersionAttachmentResponse {
    /// Checksum of the uploaded attachment for integrity verification.
    std::optional<std::string> attachment_checksum;
    /// Storage location URL of the uploaded attachment.
    std::optional<std::string> attachment_location;
    /// Pre-signed URL to upload the attachment directly to storage.
    std::optional<std::string> attachment_upload_url;
};
/// Request to start a policy version attachment upload, specifying the content type and checksum.
struct UploadPolicyVersionAttachmentRequest {
    /// Base64-encoded MD5 checksum of the attachment content for integrity verification.
    std::optional<std::string> content_md5;
    /// MIME content type for the attachment.
    std::optional<std::string> content_type;
};
/// A DTO object for retrieving agreements of multi users
struct UsersAgreementsRequest {
    /// If true, the result will only include the status of current published policies, default: false
    std::optional<bool> current_published_only;
    /// User ids, min size: 1, max size: 100
    std::vector<std::string> user_ids;
};
/// Error response returned when request validation fails, including field-level validation errors.
struct ValidationErrorEntity {
    /// Numeric error code
    int32_t error_code;
    /// Human-readable description of the validation error.
    std::string error_message;
    /// List of field-level validation errors with details about which fields failed and why.
    std::optional<std::vector<models::FieldValidationError>> errors;
};
/// Policy version with its associated localized versions.
struct PolicyVersionWithLocalizedVersionObject {
    /// Creation timestamp for the policy version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of this policy version.
    std::optional<std::string> description;
    /// Display label for this version shown to users.
    std::string display_version;
    /// Unique identifier for the policy version.
    std::string id;
    /// Whether this version is in the committed state and no longer accepts edits.
    bool is_committed;
    /// Whether this version is currently in effect and presented to users.
    bool is_in_effect;
    /// List of localized versions of this policy version.
    std::optional<std::vector<models::LocalizedPolicyVersionObject>> localized_policy_versions;
    /// Publication date for this version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_date;
    /// Publication status of this policy version.
    std::optional<std::string> status;
    /// Timestamp when the policy version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Record of a user's accepted agreement, including the policy version and acceptance metadata.
struct RetrieveAcceptedAgreementResponse {
    /// ISO 3166-1 alpha-2 country code associated with the accepted policy.
    std::optional<std::string> country_code;
    /// Name of the country group associated with the accepted policy.
    std::optional<std::string> country_group_name;
    /// Whether the policy applies to an individual country or a country group. Valid values: COUNTRY, COUNTRY_GROUP.
    std::optional<std::string> country_type;
    /// Creation timestamp for this acceptance record. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the accepted policy.
    std::optional<std::string> description;
    /// Display label of the accepted policy version.
    std::optional<std::string> display_version;
    /// Unique identifier for this acceptance record.
    std::string id;
    /// Whether the user has accepted the policy version.
    std::optional<bool> is_accepted;
    std::optional<models::LocalizedPolicyVersionObject> localized_policy_version;
    /// Namespace where the user accepted the policy.
    std::optional<std::string> namespace_;
    /// ID of the accepted policy.
    std::optional<std::string> policy_id;
    /// Name of the accepted policy.
    std::optional<std::string> policy_name;
    /// Category for the accepted policy.
    std::optional<std::string> policy_type;
    /// Date when the user signed or accepted the policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> signing_date;
    /// Tags associated with the accepted policy.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when this acceptance record was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
    /// AccelByte user ID of the user who accepted the policy.
    std::optional<std::string> user_id;
};
/// A specific version of a policy, including its publication status, localized content, and effect dates.
struct RetrievePolicyVersionResponse {
    /// Unique identifier for the base policy this version belongs to.
    std::optional<std::string> base_policy_id;
    /// Creation timestamp for the policy version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    std::optional<std::string> description;
    /// Human-readable version label displayed to users.
    std::string display_version;
    /// Unique identifier for the policy version.
    std::string id;
    /// Whether this policy version is in the committed state and no longer accepts edits.
    bool is_committed;
    /// Whether this policy version is currently in effect.
    bool is_in_effect;
    /// List of localized versions of this policy version.
    std::optional<std::vector<models::LocalizedPolicyVersionObject>> localized_policy_versions;
    /// Unique identifier for the policy this version belongs to.
    std::optional<std::string> policy_id;
    /// Publication date for this version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_date;
    /// Publication status of this policy version.
    std::optional<std::string> status;
    /// Timestamp when the policy version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// A record of a user's acceptance of a specific policy, including user details and acceptance metadata.
struct RetrieveUserAcceptedAgreementResponse {
    /// Creation timestamp for the acceptance record. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Display name of the user who accepted the policy.
    std::optional<std::string> display_name;
    /// Email address of the user who accepted the policy.
    std::optional<std::string> email;
    /// Unique identifier for the acceptance record.
    std::string id;
    /// Whether the user has accepted this policy.
    std::optional<bool> is_accepted;
    std::optional<models::LocalizedPolicyVersionObject> localized_policy_version;
    /// Namespace the policy belongs to.
    std::optional<std::string> namespace_;
    /// Name of the accepted policy.
    std::optional<std::string> policy_name;
    /// Type classification of the accepted policy.
    std::optional<std::string> policy_type;
    /// User ID of the user in the publisher namespace.
    std::optional<std::string> publisher_user_id;
    /// Timestamp when the user accepted the policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> signing_date;
    /// Timestamp when the acceptance record was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
    /// AccelByte user ID.
    std::optional<std::string> user_id;
    /// Username of the user who accepted the policy.
    std::optional<std::string> username;
};
/// Standard error response returned by the API.
struct ErrorEntity {
    /// Internal server error stack trace in configured environment
    std::optional<std::string> dev_stack_trace;
    /// Numeric error code
    int32_t error_code;
    /// Human-readable message describing the error.
    std::string error_message;
    /// Map of template variable substitutions used in the error message.
    std::optional<std::map<std::string, std::string>> message_variables;
    std::optional<models::Permission> required_permission;
};
/// Base policy details including its country-specific policies and type information.
struct RetrieveBasePolicyResponse {
    /// List of OAuth client IDs this policy applies to.
    std::optional<std::vector<std::string>> affected_client_ids;
    /// The name used to identify this base policy.
    std::string base_policy_name;
    /// Creation timestamp for the base policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the base policy.
    std::optional<std::string> description;
    /// Unique identifier for the base policy.
    std::string id;
    /// Active status of this policy, it will affect user's eligibility status check
    std::optional<bool> is_hidden;
    /// Hide the policy from public(e.g. legal website), it will NOT affect user's eligibility status check
    std::optional<bool> is_hidden_public;
    /// Namespace the base policy belongs to.
    std::string namespace_;
    /// List of country-specific policies under this base policy.
    std::optional<std::vector<models::PolicyObject>> policies;
    /// Unique identifier for the policy type.
    std::optional<std::string> policy_type_id;
    /// The name used to identify the policy type.
    std::optional<std::string> policy_type_name;
    /// List of tags associated with the base policy.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the base policy was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Newly created country-specific policy details.
struct CreatePolicyResponse {
    /// List of country codes included in this policy.
    std::optional<std::vector<std::string>> countries;
    /// ISO 3166-1 alpha-2 country code this policy applies to.
    std::string country_code;
    /// Name of the country group, when the policy targets a country group.
    std::optional<std::string> country_group_name;
    /// Whether the policy applies to an individual country or a country group. Valid values: COUNTRY, COUNTRY_GROUP.
    std::optional<std::string> country_type;
    /// Creation timestamp for the policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the policy.
    std::optional<std::string> description;
    /// Unique identifier for the policy.
    std::string id;
    /// Whether this policy defaults to selected when no country-specific policy matches.
    bool is_default_selection;
    /// Whether acceptance of this policy is mandatory for users.
    bool is_mandatory;
    /// The name used to identify this policy.
    std::string policy_name;
    /// List of policy versions associated with this policy.
    std::optional<std::vector<models::PolicyVersionObject>> policy_versions;
    /// Human-readable unique identifier for the policy.
    std::optional<std::string> readable_id;
    /// Whether users receive notifications on policy updates.
    bool should_notify_on_update;
    /// Timestamp when the policy was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Publicly accessible localized policy version with content and attachment details.
struct RetrieveLocalizedPolicyVersionPublicResponse {
    /// Checksum of the attached policy document for integrity verification.
    std::optional<std::string> attachment_checksum;
    /// URL or path to the attached policy document.
    std::optional<std::string> attachment_location;
    /// Version identifier for the policy document attachment.
    std::optional<std::string> attachment_version_identifier;
    /// ID of the base policy this localized version belongs to.
    std::optional<std::string> base_policy_id;
    /// List of base URLs for content delivery.
    std::optional<std::vector<std::string>> base_urls;
    /// MIME content type for the policy.
    std::optional<std::string> content_type;
    /// Creation timestamp for this localized version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the localized version.
    std::optional<std::string> description;
    /// Unique identifier for the localized policy version.
    std::string id;
    /// Whether to hide this localized version from public display.
    std::optional<bool> is_hidden;
    /// Locale code identifying the language and region of this version (e.g. en-US, id-ID).
    std::string locale_code;
    /// Namespace the localized policy version belongs to.
    std::string namespace_;
    models::PolicyObject policy;
    models::PolicyVersionObject policy_version;
    /// Tags associated with this localized version.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when this localized version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Localized policy version details including content type and attachment information.
struct RetrieveLocalizedPolicyVersionResponse {
    /// Checksum of the attached policy document for integrity verification.
    std::optional<std::string> attachment_checksum;
    /// URL or path to the attached policy document.
    std::optional<std::string> attachment_location;
    /// Version identifier for the policy document attachment.
    std::optional<std::string> attachment_version_identifier;
    /// List of base URLs for content delivery.
    std::optional<std::vector<std::string>> base_urls;
    /// MIME content type for the policy.
    std::optional<std::string> content_type;
    /// Creation timestamp for this localized version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the localized version.
    std::optional<std::string> description;
    /// Unique identifier for the localized policy version.
    std::string id;
    /// Locale code identifying the language and region of this version (e.g. en-US, id-ID).
    std::string locale_code;
    std::optional<models::PolicyObject> policy;
    models::PolicyVersionObject policy_version;
    /// Timestamp when this localized version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Country-specific policy derived from a base policy, with version and publication status.
struct RetrievePoliciesFromBasePolicyResponse {
    /// The currently active version of this policy.
    std::optional<std::string> active_version;
    /// List of country codes included in this policy.
    std::optional<std::vector<std::string>> countries;
    /// ISO 3166-1 alpha-2 country code this policy applies to.
    std::string country_code;
    /// Name of the country group, when the policy targets a country group.
    std::optional<std::string> country_group_name;
    /// Whether the policy applies to an individual country or a country group. Valid values: COUNTRY, COUNTRY_GROUP.
    std::optional<std::string> country_type;
    /// Creation timestamp for the policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the policy.
    std::optional<std::string> description;
    /// Unique identifier for the policy.
    std::string id;
    /// Whether this policy is currently active.
    std::optional<std::vector<std::string>> is_active;
    /// Timestamp of the most recent version publication. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> last_published;
    /// The name used to identify this policy.
    std::string policy_name;
    /// List of policy versions associated with this policy.
    std::optional<std::vector<models::PolicyVersionObject>> policy_versions;
    /// Timestamp when the policy was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Policy details including country assignments, versions, and compliance settings.
struct RetrievePolicyResponse {
    /// List of country codes included in this policy.
    std::optional<std::vector<std::string>> countries;
    /// ISO 3166-1 alpha-2 country code this policy applies to.
    std::string country_code;
    /// Code identifying the country group this policy belongs to.
    std::optional<std::string> country_group_code;
    /// Name of the country group, when the policy targets a country group.
    std::optional<std::string> country_group_name;
    /// Whether the policy applies to an individual country or a country group. Valid values: COUNTRY, COUNTRY_GROUP.
    std::optional<std::string> country_type;
    /// Creation timestamp for the policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    std::optional<std::string> description;
    /// Unique identifier for the policy.
    std::string id;
    /// Whether the user opts in to this policy by default.
    bool is_default_opted;
    /// Whether this policy defaults to selected when many policies are available.
    bool is_default_selection;
    /// Whether acceptance of this policy is mandatory.
    bool is_mandatory;
    /// The name used to identify this policy.
    std::string policy_name;
    /// List of policy versions associated with this policy.
    std::optional<std::vector<models::PolicyVersionObject>> policy_versions;
    /// Human-readable unique identifier for the policy.
    std::optional<std::string> readable_id;
    /// Whether users receive notifications on policy updates.
    bool should_notify_on_update;
    /// Timestamp when the policy was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Simplified policy version with its associated localized versions.
struct SimplePolicyVersionWithLocalizedVersionObject {
    /// Creation timestamp for the policy version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    std::optional<std::string> description;
    /// Unique identifier for the policy version.
    std::string id;
    /// List of localized versions of this policy version.
    std::optional<std::vector<models::SimpleLocalizedPolicyVersionObject>> localized_policy_versions;
    /// Publication date for this version. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> published_date;
    /// Publication status of this policy version.
    std::optional<std::string> status;
    /// Timestamp when the policy version was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// Publicly accessible policy details including compliance settings and version information.
struct RetrievePolicyPublicResponse {
    /// Unique identifier for the base policy from which this policy derives.
    std::string base_policy_id;
    /// List of base URLs used for content delivery for this policy.
    std::optional<std::vector<std::string>> base_urls;
    /// ISO 3166-1 alpha-2 country code this policy applies to.
    std::string country_code;
    /// Code identifying the country group this policy belongs to.
    std::optional<std::string> country_group_code;
    /// Creation timestamp for the policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Human-readable description of the policy.
    std::optional<std::string> description;
    /// Unique identifier for the policy.
    std::string id;
    /// Whether the user opts in to this policy by default.
    bool is_default_opted;
    /// Whether this policy defaults to selected when many policies are available.
    bool is_default_selection;
    /// Whether acceptance of this policy is mandatory.
    bool is_mandatory;
    /// Namespace the policy belongs to.
    std::string namespace_;
    /// The name used to identify this policy.
    std::string policy_name;
    /// Type classification of the policy.
    std::string policy_type;
    /// List of policy versions associated with this policy.
    std::optional<std::vector<models::PolicyVersionWithLocalizedVersionObject>> policy_versions;
    /// Human-readable unique identifier for the policy.
    std::optional<std::string> readable_id;
    /// Whether users receive notifications on policy updates.
    bool should_notify_on_update;
    /// Tags associated with this policy.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the policy was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};
/// User eligibility status for a policy, including acceptance state and available policy versions.
struct RetrieveUserEligibilitiesResponse {
    /// List of base URLs used for content delivery for this policy.
    std::optional<std::vector<std::string>> base_urls;
    /// ISO 3166-1 alpha-2 country code this policy applies to.
    std::string country_code;
    /// Code identifying the country group this policy belongs to.
    std::optional<std::string> country_group_code;
    std::optional<std::string> description;
    /// Whether the user has accepted this policy.
    bool is_accepted;
    /// Hide the policy from public(e.g. legal website), it will NOT affect user's eligibility status check
    std::optional<bool> is_hidden_public;
    /// Whether acceptance of this policy is mandatory.
    bool is_mandatory;
    /// Namespace the policy belongs to.
    std::string namespace_;
    /// Unique identifier for the policy.
    std::string policy_id;
    /// The name used to identify this policy.
    std::string policy_name;
    /// Type classification of the policy.
    std::string policy_type;
    /// List of policy versions associated with this policy.
    std::optional<std::vector<models::PolicyVersionWithLocalizedVersionObject>> policy_versions;
    /// Human-readable unique identifier for the policy.
    std::optional<std::string> readable_id;
};
/// A DTO object for user agreements response
struct UserAgreementsResponse {
    /// Agreement records
    std::optional<std::vector<models::RetrieveAcceptedAgreementResponse>> agreements;
    /// AccelByte user ID.
    std::optional<std::string> user_id;
};
/// Paginated list of user-accepted agreement records.
struct PagedRetrieveUserAcceptedAgreementResponse {
    /// List of accepted agreement records for the current page.
    std::optional<std::vector<models::RetrieveUserAcceptedAgreementResponse>> data;
    std::optional<models::Paging> paging;
};
/// Simplified publicly accessible policy details including compliance settings and version information.
struct RetrieveSimplePolicyPublicResponse {
    /// Unique identifier for the base policy from which this policy derives.
    std::string base_policy_id;
    /// ISO 3166-1 alpha-2 country code this policy applies to.
    std::string country_code;
    /// Code identifying the country group this policy belongs to.
    std::optional<std::string> country_group_code;
    /// Creation timestamp for the policy. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    std::optional<std::string> description;
    /// Unique identifier for the policy.
    std::string id;
    /// Whether this policy defaults to selected when many policies are available.
    bool is_default_selection;
    /// Whether acceptance of this policy is mandatory.
    bool is_mandatory;
    /// Namespace the policy belongs to.
    std::string namespace_;
    /// The name used to identify this policy.
    std::string policy_name;
    /// Type classification of the policy.
    std::string policy_type;
    /// List of policy versions associated with this policy.
    std::optional<std::vector<models::SimplePolicyVersionWithLocalizedVersionObject>> policy_versions;
    /// Tags associated with this policy.
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the policy was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_at;
};

inline void from_json(nlohmann::json const& j, AcceptAgreementRequest& o)
{
    if (j.contains("isAccepted") && !j.at("isAccepted").is_null())
        j.at("isAccepted").get_to(o.is_accepted);
    if (j.contains("isNeedToSendEventMarketing") && !j.at("isNeedToSendEventMarketing").is_null())
        o.is_need_to_send_event_marketing = j.at("isNeedToSendEventMarketing").get<bool>();
    if (j.contains("localizedPolicyVersionId") && !j.at("localizedPolicyVersionId").is_null())
        j.at("localizedPolicyVersionId").get_to(o.localized_policy_version_id);
    if (j.contains("policyId") && !j.at("policyId").is_null())
        j.at("policyId").get_to(o.policy_id);
    if (j.contains("policyVersionId") && !j.at("policyVersionId").is_null())
        j.at("policyVersionId").get_to(o.policy_version_id);
}
inline void to_json(nlohmann::json& j, AcceptAgreementRequest const& o)
{
    j = nlohmann::json{
        {"isAccepted", o.is_accepted},
        {"localizedPolicyVersionId", o.localized_policy_version_id},
        {"policyId", o.policy_id},
        {"policyVersionId", o.policy_version_id}};
    if (o.is_need_to_send_event_marketing.has_value())
        j["isNeedToSendEventMarketing"] = o.is_need_to_send_event_marketing.value();
}
inline void from_json(nlohmann::json const& j, AcceptAgreementResponse& o)
{
    if (j.contains("comply") && !j.at("comply").is_null())
        j.at("comply").get_to(o.comply);
    if (j.contains("proceed") && !j.at("proceed").is_null())
        j.at("proceed").get_to(o.proceed);
}
inline void to_json(nlohmann::json& j, AcceptAgreementResponse const& o)
{
    j = nlohmann::json{
        {"comply", o.comply},
        {"proceed", o.proceed}};
}
inline void from_json(nlohmann::json const& j, CreateBasePolicyRequest& o)
{
    if (j.contains("affectedClientIds") && !j.at("affectedClientIds").is_null())
        o.affected_client_ids = j.at("affectedClientIds").get<std::vector<std::string>>();
    if (j.contains("affectedCountries") && !j.at("affectedCountries").is_null())
        o.affected_countries = j.at("affectedCountries").get<std::vector<std::string>>();
    if (j.contains("basePolicyName") && !j.at("basePolicyName").is_null())
        o.base_policy_name = j.at("basePolicyName").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("countryType") && !j.at("countryType").is_null())
        o.country_type = j.at("countryType").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        o.is_hidden = j.at("isHidden").get<bool>();
    if (j.contains("isHiddenPublic") && !j.at("isHiddenPublic").is_null())
        o.is_hidden_public = j.at("isHiddenPublic").get<bool>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("typeId") && !j.at("typeId").is_null())
        o.type_id = j.at("typeId").get<std::string>();
}
inline void to_json(nlohmann::json& j, CreateBasePolicyRequest const& o)
{
    j = nlohmann::json{};
    if (o.affected_client_ids.has_value())
        j["affectedClientIds"] = o.affected_client_ids.value();
    if (o.affected_countries.has_value())
        j["affectedCountries"] = o.affected_countries.value();
    if (o.base_policy_name.has_value())
        j["basePolicyName"] = o.base_policy_name.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.country_type.has_value())
        j["countryType"] = o.country_type.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.is_hidden.has_value())
        j["isHidden"] = o.is_hidden.value();
    if (o.is_hidden_public.has_value())
        j["isHiddenPublic"] = o.is_hidden_public.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.type_id.has_value())
        j["typeId"] = o.type_id.value();
}
inline void from_json(nlohmann::json const& j, CreateBasePolicyResponse& o)
{
    if (j.contains("affectedClientIds") && !j.at("affectedClientIds").is_null())
        o.affected_client_ids = j.at("affectedClientIds").get<std::vector<std::string>>();
    if (j.contains("affectedCountries") && !j.at("affectedCountries").is_null())
        o.affected_countries = j.at("affectedCountries").get<std::vector<std::string>>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("countryType") && !j.at("countryType").is_null())
        o.country_type = j.at("countryType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("globalPolicyName") && !j.at("globalPolicyName").is_null())
        o.global_policy_name = j.at("globalPolicyName").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        o.is_hidden = j.at("isHidden").get<bool>();
    if (j.contains("isHiddenPublic") && !j.at("isHiddenPublic").is_null())
        o.is_hidden_public = j.at("isHiddenPublic").get<bool>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("policyId") && !j.at("policyId").is_null())
        o.policy_id = j.at("policyId").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("typeId") && !j.at("typeId").is_null())
        o.type_id = j.at("typeId").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, CreateBasePolicyResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.affected_client_ids.has_value())
        j["affectedClientIds"] = o.affected_client_ids.value();
    if (o.affected_countries.has_value())
        j["affectedCountries"] = o.affected_countries.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.country_type.has_value())
        j["countryType"] = o.country_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.global_policy_name.has_value())
        j["globalPolicyName"] = o.global_policy_name.value();
    if (o.is_hidden.has_value())
        j["isHidden"] = o.is_hidden.value();
    if (o.is_hidden_public.has_value())
        j["isHiddenPublic"] = o.is_hidden_public.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.policy_id.has_value())
        j["policyId"] = o.policy_id.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.type_id.has_value())
        j["typeId"] = o.type_id.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, CreateLocalizedPolicyVersionRequest& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("localeCode") && !j.at("localeCode").is_null())
        o.locale_code = j.at("localeCode").get<std::string>();
}
inline void to_json(nlohmann::json& j, CreateLocalizedPolicyVersionRequest const& o)
{
    j = nlohmann::json{};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.locale_code.has_value())
        j["localeCode"] = o.locale_code.value();
}
inline void from_json(nlohmann::json const& j, CreateLocalizedPolicyVersionResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("localeCode") && !j.at("localeCode").is_null())
        o.locale_code = j.at("localeCode").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, CreateLocalizedPolicyVersionResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.locale_code.has_value())
        j["localeCode"] = o.locale_code.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, CreatePolicyRequest& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<std::string>>();
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        o.country_code = j.at("countryCode").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("countryType") && !j.at("countryType").is_null())
        o.country_type = j.at("countryType").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("isDefaultSelection") && !j.at("isDefaultSelection").is_null())
        o.is_default_selection = j.at("isDefaultSelection").get<bool>();
    if (j.contains("isMandatory") && !j.at("isMandatory").is_null())
        o.is_mandatory = j.at("isMandatory").get<bool>();
    if (j.contains("policyName") && !j.at("policyName").is_null())
        o.policy_name = j.at("policyName").get<std::string>();
    if (j.contains("shouldNotifyOnUpdate") && !j.at("shouldNotifyOnUpdate").is_null())
        o.should_notify_on_update = j.at("shouldNotifyOnUpdate").get<bool>();
}
inline void to_json(nlohmann::json& j, CreatePolicyRequest const& o)
{
    j = nlohmann::json{};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_code.has_value())
        j["countryCode"] = o.country_code.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.country_type.has_value())
        j["countryType"] = o.country_type.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.is_default_selection.has_value())
        j["isDefaultSelection"] = o.is_default_selection.value();
    if (o.is_mandatory.has_value())
        j["isMandatory"] = o.is_mandatory.value();
    if (o.policy_name.has_value())
        j["policyName"] = o.policy_name.value();
    if (o.should_notify_on_update.has_value())
        j["shouldNotifyOnUpdate"] = o.should_notify_on_update.value();
}
inline void from_json(nlohmann::json const& j, CreatePolicyVersionRequest& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("displayVersion") && !j.at("displayVersion").is_null())
        o.display_version = j.at("displayVersion").get<std::string>();
    if (j.contains("isCommitted") && !j.at("isCommitted").is_null())
        o.is_committed = j.at("isCommitted").get<bool>();
}
inline void to_json(nlohmann::json& j, CreatePolicyVersionRequest const& o)
{
    j = nlohmann::json{};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.display_version.has_value())
        j["displayVersion"] = o.display_version.value();
    if (o.is_committed.has_value())
        j["isCommitted"] = o.is_committed.value();
}
inline void from_json(nlohmann::json const& j, CreatePolicyVersionResponse& o)
{
    if (j.contains("basePolicyId") && !j.at("basePolicyId").is_null())
        o.base_policy_id = j.at("basePolicyId").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("displayVersion") && !j.at("displayVersion").is_null())
        o.display_version = j.at("displayVersion").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isCommitted") && !j.at("isCommitted").is_null())
        o.is_committed = j.at("isCommitted").get<bool>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, CreatePolicyVersionResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.base_policy_id.has_value())
        j["basePolicyId"] = o.base_policy_id.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.display_version.has_value())
        j["displayVersion"] = o.display_version.value();
    if (o.is_committed.has_value())
        j["isCommitted"] = o.is_committed.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, DownloadExportedAgreementsInCSVResponse& o)
{
    if (j.contains("done") && !j.at("done").is_null())
        j.at("done").get_to(o.done);
    if (j.contains("downloadUrl") && !j.at("downloadUrl").is_null())
        o.download_url = j.at("downloadUrl").get<std::string>();
}
inline void to_json(nlohmann::json& j, DownloadExportedAgreementsInCSVResponse const& o)
{
    j = nlohmann::json{
        {"done", o.done}};
    if (o.download_url.has_value())
        j["downloadUrl"] = o.download_url.value();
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
inline void from_json(nlohmann::json const& j, InitiateExportAgreementsToCSVResponse& o)
{
    if (j.contains("exportId") && !j.at("exportId").is_null())
        j.at("exportId").get_to(o.export_id);
    if (j.contains("processing") && !j.at("processing").is_null())
        j.at("processing").get_to(o.processing);
}
inline void to_json(nlohmann::json& j, InitiateExportAgreementsToCSVResponse const& o)
{
    j = nlohmann::json{
        {"exportId", o.export_id},
        {"processing", o.processing}};
}
inline void from_json(nlohmann::json const& j, LegalReadinessStatusResponse& o)
{
    if (j.contains("isReady") && !j.at("isReady").is_null())
        o.is_ready = j.at("isReady").get<bool>();
}
inline void to_json(nlohmann::json& j, LegalReadinessStatusResponse const& o)
{
    j = nlohmann::json{};
    if (o.is_ready.has_value())
        j["isReady"] = o.is_ready.value();
}
inline void from_json(nlohmann::json const& j, LocalizedPolicyVersionObject& o)
{
    if (j.contains("attachmentChecksum") && !j.at("attachmentChecksum").is_null())
        o.attachment_checksum = j.at("attachmentChecksum").get<std::string>();
    if (j.contains("attachmentLocation") && !j.at("attachmentLocation").is_null())
        o.attachment_location = j.at("attachmentLocation").get<std::string>();
    if (j.contains("attachmentVersionIdentifier") && !j.at("attachmentVersionIdentifier").is_null())
        o.attachment_version_identifier = j.at("attachmentVersionIdentifier").get<std::string>();
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isDefaultSelection") && !j.at("isDefaultSelection").is_null())
        j.at("isDefaultSelection").get_to(o.is_default_selection);
    if (j.contains("localeCode") && !j.at("localeCode").is_null())
        j.at("localeCode").get_to(o.locale_code);
    if (j.contains("publishedDate") && !j.at("publishedDate").is_null())
        o.published_date = j.at("publishedDate").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, LocalizedPolicyVersionObject const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"isDefaultSelection", o.is_default_selection},
        {"localeCode", o.locale_code}};
    if (o.attachment_checksum.has_value())
        j["attachmentChecksum"] = o.attachment_checksum.value();
    if (o.attachment_location.has_value())
        j["attachmentLocation"] = o.attachment_location.value();
    if (o.attachment_version_identifier.has_value())
        j["attachmentVersionIdentifier"] = o.attachment_version_identifier.value();
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.published_date.has_value())
        j["publishedDate"] = o.published_date.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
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
inline void from_json(nlohmann::json const& j, PolicyObject& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<std::string>>();
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        j.at("countryCode").get_to(o.country_code);
    if (j.contains("countryGroupCode") && !j.at("countryGroupCode").is_null())
        o.country_group_code = j.at("countryGroupCode").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("countryType") && !j.at("countryType").is_null())
        o.country_type = j.at("countryType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isDefaultOpted") && !j.at("isDefaultOpted").is_null())
        j.at("isDefaultOpted").get_to(o.is_default_opted);
    if (j.contains("isDefaultSelection") && !j.at("isDefaultSelection").is_null())
        j.at("isDefaultSelection").get_to(o.is_default_selection);
    if (j.contains("isMandatory") && !j.at("isMandatory").is_null())
        j.at("isMandatory").get_to(o.is_mandatory);
    if (j.contains("policyName") && !j.at("policyName").is_null())
        j.at("policyName").get_to(o.policy_name);
    if (j.contains("readableId") && !j.at("readableId").is_null())
        o.readable_id = j.at("readableId").get<std::string>();
    if (j.contains("shouldNotifyOnUpdate") && !j.at("shouldNotifyOnUpdate").is_null())
        j.at("shouldNotifyOnUpdate").get_to(o.should_notify_on_update);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, PolicyObject const& o)
{
    j = nlohmann::json{
        {"countryCode", o.country_code},
        {"id", o.id},
        {"isDefaultOpted", o.is_default_opted},
        {"isDefaultSelection", o.is_default_selection},
        {"isMandatory", o.is_mandatory},
        {"policyName", o.policy_name},
        {"shouldNotifyOnUpdate", o.should_notify_on_update}};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_code.has_value())
        j["countryGroupCode"] = o.country_group_code.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.country_type.has_value())
        j["countryType"] = o.country_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.readable_id.has_value())
        j["readableId"] = o.readable_id.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, PolicyVersionObject& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("displayVersion") && !j.at("displayVersion").is_null())
        j.at("displayVersion").get_to(o.display_version);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isCommitted") && !j.at("isCommitted").is_null())
        j.at("isCommitted").get_to(o.is_committed);
    if (j.contains("isInEffect") && !j.at("isInEffect").is_null())
        j.at("isInEffect").get_to(o.is_in_effect);
    if (j.contains("publishedDate") && !j.at("publishedDate").is_null())
        o.published_date = j.at("publishedDate").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, PolicyVersionObject const& o)
{
    j = nlohmann::json{
        {"displayVersion", o.display_version},
        {"id", o.id},
        {"isCommitted", o.is_committed},
        {"isInEffect", o.is_in_effect}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.published_date.has_value())
        j["publishedDate"] = o.published_date.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrievePolicyTypeResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isNeedDocument") && !j.at("isNeedDocument").is_null())
        j.at("isNeedDocument").get_to(o.is_need_document);
    if (j.contains("policyTypeName") && !j.at("policyTypeName").is_null())
        j.at("policyTypeName").get_to(o.policy_type_name);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrievePolicyTypeResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"isNeedDocument", o.is_need_document},
        {"policyTypeName", o.policy_type_name}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrieveUserEligibilitiesIndirectResponse& o)
{
    if (j.contains("isComply") && !j.at("isComply").is_null())
        j.at("isComply").get_to(o.is_comply);
}
inline void to_json(nlohmann::json& j, RetrieveUserEligibilitiesIndirectResponse const& o)
{
    j = nlohmann::json{
        {"isComply", o.is_comply}};
}
inline void from_json(nlohmann::json const& j, SimpleLocalizedPolicyVersionObject& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isDefaultSelection") && !j.at("isDefaultSelection").is_null())
        j.at("isDefaultSelection").get_to(o.is_default_selection);
    if (j.contains("localeCode") && !j.at("localeCode").is_null())
        j.at("localeCode").get_to(o.locale_code);
    if (j.contains("publishedDate") && !j.at("publishedDate").is_null())
        o.published_date = j.at("publishedDate").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, SimpleLocalizedPolicyVersionObject const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"isDefaultSelection", o.is_default_selection},
        {"localeCode", o.locale_code}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.published_date.has_value())
        j["publishedDate"] = o.published_date.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, UpdateBasePolicyRequest& o)
{
    if (j.contains("affectedClientIds") && !j.at("affectedClientIds").is_null())
        o.affected_client_ids = j.at("affectedClientIds").get<std::vector<std::string>>();
    if (j.contains("affectedCountries") && !j.at("affectedCountries").is_null())
        o.affected_countries = j.at("affectedCountries").get<std::vector<std::string>>();
    if (j.contains("basePolicyName") && !j.at("basePolicyName").is_null())
        o.base_policy_name = j.at("basePolicyName").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("countryType") && !j.at("countryType").is_null())
        o.country_type = j.at("countryType").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        o.is_hidden = j.at("isHidden").get<bool>();
    if (j.contains("isHiddenPublic") && !j.at("isHiddenPublic").is_null())
        o.is_hidden_public = j.at("isHiddenPublic").get<bool>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, UpdateBasePolicyRequest const& o)
{
    j = nlohmann::json{};
    if (o.affected_client_ids.has_value())
        j["affectedClientIds"] = o.affected_client_ids.value();
    if (o.affected_countries.has_value())
        j["affectedCountries"] = o.affected_countries.value();
    if (o.base_policy_name.has_value())
        j["basePolicyName"] = o.base_policy_name.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.country_type.has_value())
        j["countryType"] = o.country_type.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.is_hidden.has_value())
        j["isHidden"] = o.is_hidden.value();
    if (o.is_hidden_public.has_value())
        j["isHiddenPublic"] = o.is_hidden_public.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, UpdateBasePolicyResponse& o)
{
    if (j.contains("affectedClientIds") && !j.at("affectedClientIds").is_null())
        o.affected_client_ids = j.at("affectedClientIds").get<std::vector<std::string>>();
    if (j.contains("affectedCountries") && !j.at("affectedCountries").is_null())
        o.affected_countries = j.at("affectedCountries").get<std::vector<std::string>>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("globalPolicyName") && !j.at("globalPolicyName").is_null())
        o.global_policy_name = j.at("globalPolicyName").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        o.is_hidden = j.at("isHidden").get<bool>();
    if (j.contains("isHiddenPublic") && !j.at("isHiddenPublic").is_null())
        o.is_hidden_public = j.at("isHiddenPublic").get<bool>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("policyId") && !j.at("policyId").is_null())
        o.policy_id = j.at("policyId").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("typeId") && !j.at("typeId").is_null())
        o.type_id = j.at("typeId").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, UpdateBasePolicyResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.affected_client_ids.has_value())
        j["affectedClientIds"] = o.affected_client_ids.value();
    if (o.affected_countries.has_value())
        j["affectedCountries"] = o.affected_countries.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.global_policy_name.has_value())
        j["globalPolicyName"] = o.global_policy_name.value();
    if (o.is_hidden.has_value())
        j["isHidden"] = o.is_hidden.value();
    if (o.is_hidden_public.has_value())
        j["isHiddenPublic"] = o.is_hidden_public.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.policy_id.has_value())
        j["policyId"] = o.policy_id.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.type_id.has_value())
        j["typeId"] = o.type_id.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, UpdateLocalizedPolicyVersionRequest& o)
{
    if (j.contains("attachmentChecksum") && !j.at("attachmentChecksum").is_null())
        o.attachment_checksum = j.at("attachmentChecksum").get<std::string>();
    if (j.contains("attachmentLocation") && !j.at("attachmentLocation").is_null())
        o.attachment_location = j.at("attachmentLocation").get<std::string>();
    if (j.contains("attachmentVersionIdentifier") && !j.at("attachmentVersionIdentifier").is_null())
        o.attachment_version_identifier = j.at("attachmentVersionIdentifier").get<std::string>();
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
}
inline void to_json(nlohmann::json& j, UpdateLocalizedPolicyVersionRequest const& o)
{
    j = nlohmann::json{};
    if (o.attachment_checksum.has_value())
        j["attachmentChecksum"] = o.attachment_checksum.value();
    if (o.attachment_location.has_value())
        j["attachmentLocation"] = o.attachment_location.value();
    if (o.attachment_version_identifier.has_value())
        j["attachmentVersionIdentifier"] = o.attachment_version_identifier.value();
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, UpdateLocalizedPolicyVersionResponse& o)
{
    if (j.contains("attachmentChecksum") && !j.at("attachmentChecksum").is_null())
        o.attachment_checksum = j.at("attachmentChecksum").get<std::string>();
    if (j.contains("attachmentLocation") && !j.at("attachmentLocation").is_null())
        o.attachment_location = j.at("attachmentLocation").get<std::string>();
    if (j.contains("attachmentVersionIdentifier") && !j.at("attachmentVersionIdentifier").is_null())
        o.attachment_version_identifier = j.at("attachmentVersionIdentifier").get<std::string>();
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("localeCode") && !j.at("localeCode").is_null())
        o.locale_code = j.at("localeCode").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, UpdateLocalizedPolicyVersionResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.attachment_checksum.has_value())
        j["attachmentChecksum"] = o.attachment_checksum.value();
    if (o.attachment_location.has_value())
        j["attachmentLocation"] = o.attachment_location.value();
    if (o.attachment_version_identifier.has_value())
        j["attachmentVersionIdentifier"] = o.attachment_version_identifier.value();
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.locale_code.has_value())
        j["localeCode"] = o.locale_code.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, UpdatePolicyRequest& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<std::string>>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("isDefaultOpted") && !j.at("isDefaultOpted").is_null())
        j.at("isDefaultOpted").get_to(o.is_default_opted);
    if (j.contains("isMandatory") && !j.at("isMandatory").is_null())
        j.at("isMandatory").get_to(o.is_mandatory);
    if (j.contains("policyName") && !j.at("policyName").is_null())
        j.at("policyName").get_to(o.policy_name);
    if (j.contains("readableId") && !j.at("readableId").is_null())
        o.readable_id = j.at("readableId").get<std::string>();
    if (j.contains("shouldNotifyOnUpdate") && !j.at("shouldNotifyOnUpdate").is_null())
        j.at("shouldNotifyOnUpdate").get_to(o.should_notify_on_update);
}
inline void to_json(nlohmann::json& j, UpdatePolicyRequest const& o)
{
    j = nlohmann::json{
        {"isDefaultOpted", o.is_default_opted},
        {"isMandatory", o.is_mandatory},
        {"policyName", o.policy_name},
        {"shouldNotifyOnUpdate", o.should_notify_on_update}};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.readable_id.has_value())
        j["readableId"] = o.readable_id.value();
}
inline void from_json(nlohmann::json const& j, UpdatePolicyVersionRequest& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("displayVersion") && !j.at("displayVersion").is_null())
        j.at("displayVersion").get_to(o.display_version);
    if (j.contains("isCommitted") && !j.at("isCommitted").is_null())
        j.at("isCommitted").get_to(o.is_committed);
}
inline void to_json(nlohmann::json& j, UpdatePolicyVersionRequest const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"displayVersion", o.display_version},
        {"isCommitted", o.is_committed}};
}
inline void from_json(nlohmann::json const& j, UpdatePolicyVersionResponse& o)
{
    if (j.contains("basePolicyId") && !j.at("basePolicyId").is_null())
        o.base_policy_id = j.at("basePolicyId").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("displayVersion") && !j.at("displayVersion").is_null())
        o.display_version = j.at("displayVersion").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isCommitted") && !j.at("isCommitted").is_null())
        o.is_committed = j.at("isCommitted").get<bool>();
    if (j.contains("publishedDate") && !j.at("publishedDate").is_null())
        o.published_date = j.at("publishedDate").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, UpdatePolicyVersionResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.base_policy_id.has_value())
        j["basePolicyId"] = o.base_policy_id.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.display_version.has_value())
        j["displayVersion"] = o.display_version.value();
    if (o.is_committed.has_value())
        j["isCommitted"] = o.is_committed.value();
    if (o.published_date.has_value())
        j["publishedDate"] = o.published_date.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, UploadLocalizedPolicyVersionAttachmentResponse& o)
{
    if (j.contains("attachmentChecksum") && !j.at("attachmentChecksum").is_null())
        o.attachment_checksum = j.at("attachmentChecksum").get<std::string>();
    if (j.contains("attachmentLocation") && !j.at("attachmentLocation").is_null())
        o.attachment_location = j.at("attachmentLocation").get<std::string>();
    if (j.contains("attachmentUploadUrl") && !j.at("attachmentUploadUrl").is_null())
        o.attachment_upload_url = j.at("attachmentUploadUrl").get<std::string>();
}
inline void to_json(nlohmann::json& j, UploadLocalizedPolicyVersionAttachmentResponse const& o)
{
    j = nlohmann::json{};
    if (o.attachment_checksum.has_value())
        j["attachmentChecksum"] = o.attachment_checksum.value();
    if (o.attachment_location.has_value())
        j["attachmentLocation"] = o.attachment_location.value();
    if (o.attachment_upload_url.has_value())
        j["attachmentUploadUrl"] = o.attachment_upload_url.value();
}
inline void from_json(nlohmann::json const& j, UploadPolicyVersionAttachmentRequest& o)
{
    if (j.contains("contentMD5") && !j.at("contentMD5").is_null())
        o.content_md5 = j.at("contentMD5").get<std::string>();
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
}
inline void to_json(nlohmann::json& j, UploadPolicyVersionAttachmentRequest const& o)
{
    j = nlohmann::json{};
    if (o.content_md5.has_value())
        j["contentMD5"] = o.content_md5.value();
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
}
inline void from_json(nlohmann::json const& j, UsersAgreementsRequest& o)
{
    if (j.contains("currentPublishedOnly") && !j.at("currentPublishedOnly").is_null())
        o.current_published_only = j.at("currentPublishedOnly").get<bool>();
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, UsersAgreementsRequest const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
    if (o.current_published_only.has_value())
        j["currentPublishedOnly"] = o.current_published_only.value();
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
inline void from_json(nlohmann::json const& j, PolicyVersionWithLocalizedVersionObject& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("displayVersion") && !j.at("displayVersion").is_null())
        j.at("displayVersion").get_to(o.display_version);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isCommitted") && !j.at("isCommitted").is_null())
        j.at("isCommitted").get_to(o.is_committed);
    if (j.contains("isInEffect") && !j.at("isInEffect").is_null())
        j.at("isInEffect").get_to(o.is_in_effect);
    if (j.contains("localizedPolicyVersions") && !j.at("localizedPolicyVersions").is_null())
        o.localized_policy_versions = j.at("localizedPolicyVersions").get<std::vector<models::LocalizedPolicyVersionObject>>();
    if (j.contains("publishedDate") && !j.at("publishedDate").is_null())
        o.published_date = j.at("publishedDate").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, PolicyVersionWithLocalizedVersionObject const& o)
{
    j = nlohmann::json{
        {"displayVersion", o.display_version},
        {"id", o.id},
        {"isCommitted", o.is_committed},
        {"isInEffect", o.is_in_effect}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.localized_policy_versions.has_value())
        j["localizedPolicyVersions"] = o.localized_policy_versions.value();
    if (o.published_date.has_value())
        j["publishedDate"] = o.published_date.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrieveAcceptedAgreementResponse& o)
{
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        o.country_code = j.at("countryCode").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("countryType") && !j.at("countryType").is_null())
        o.country_type = j.at("countryType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("displayVersion") && !j.at("displayVersion").is_null())
        o.display_version = j.at("displayVersion").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isAccepted") && !j.at("isAccepted").is_null())
        o.is_accepted = j.at("isAccepted").get<bool>();
    if (j.contains("localizedPolicyVersion") && !j.at("localizedPolicyVersion").is_null())
        o.localized_policy_version = j.at("localizedPolicyVersion").get<models::LocalizedPolicyVersionObject>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("policyId") && !j.at("policyId").is_null())
        o.policy_id = j.at("policyId").get<std::string>();
    if (j.contains("policyName") && !j.at("policyName").is_null())
        o.policy_name = j.at("policyName").get<std::string>();
    if (j.contains("policyType") && !j.at("policyType").is_null())
        o.policy_type = j.at("policyType").get<std::string>();
    if (j.contains("signingDate") && !j.at("signingDate").is_null())
        o.signing_date = j.at("signingDate").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrieveAcceptedAgreementResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.country_code.has_value())
        j["countryCode"] = o.country_code.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.country_type.has_value())
        j["countryType"] = o.country_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.display_version.has_value())
        j["displayVersion"] = o.display_version.value();
    if (o.is_accepted.has_value())
        j["isAccepted"] = o.is_accepted.value();
    if (o.localized_policy_version.has_value())
        j["localizedPolicyVersion"] = o.localized_policy_version.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.policy_id.has_value())
        j["policyId"] = o.policy_id.value();
    if (o.policy_name.has_value())
        j["policyName"] = o.policy_name.value();
    if (o.policy_type.has_value())
        j["policyType"] = o.policy_type.value();
    if (o.signing_date.has_value())
        j["signingDate"] = o.signing_date.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, RetrievePolicyVersionResponse& o)
{
    if (j.contains("basePolicyId") && !j.at("basePolicyId").is_null())
        o.base_policy_id = j.at("basePolicyId").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("displayVersion") && !j.at("displayVersion").is_null())
        j.at("displayVersion").get_to(o.display_version);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isCommitted") && !j.at("isCommitted").is_null())
        j.at("isCommitted").get_to(o.is_committed);
    if (j.contains("isInEffect") && !j.at("isInEffect").is_null())
        j.at("isInEffect").get_to(o.is_in_effect);
    if (j.contains("localizedPolicyVersions") && !j.at("localizedPolicyVersions").is_null())
        o.localized_policy_versions = j.at("localizedPolicyVersions").get<std::vector<models::LocalizedPolicyVersionObject>>();
    if (j.contains("policyId") && !j.at("policyId").is_null())
        o.policy_id = j.at("policyId").get<std::string>();
    if (j.contains("publishedDate") && !j.at("publishedDate").is_null())
        o.published_date = j.at("publishedDate").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrievePolicyVersionResponse const& o)
{
    j = nlohmann::json{
        {"displayVersion", o.display_version},
        {"id", o.id},
        {"isCommitted", o.is_committed},
        {"isInEffect", o.is_in_effect}};
    if (o.base_policy_id.has_value())
        j["basePolicyId"] = o.base_policy_id.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.localized_policy_versions.has_value())
        j["localizedPolicyVersions"] = o.localized_policy_versions.value();
    if (o.policy_id.has_value())
        j["policyId"] = o.policy_id.value();
    if (o.published_date.has_value())
        j["publishedDate"] = o.published_date.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrieveUserAcceptedAgreementResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("email") && !j.at("email").is_null())
        o.email = j.at("email").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isAccepted") && !j.at("isAccepted").is_null())
        o.is_accepted = j.at("isAccepted").get<bool>();
    if (j.contains("localizedPolicyVersion") && !j.at("localizedPolicyVersion").is_null())
        o.localized_policy_version = j.at("localizedPolicyVersion").get<models::LocalizedPolicyVersionObject>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("policyName") && !j.at("policyName").is_null())
        o.policy_name = j.at("policyName").get<std::string>();
    if (j.contains("policyType") && !j.at("policyType").is_null())
        o.policy_type = j.at("policyType").get<std::string>();
    if (j.contains("publisherUserId") && !j.at("publisherUserId").is_null())
        o.publisher_user_id = j.at("publisherUserId").get<std::string>();
    if (j.contains("signingDate") && !j.at("signingDate").is_null())
        o.signing_date = j.at("signingDate").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("username") && !j.at("username").is_null())
        o.username = j.at("username").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrieveUserAcceptedAgreementResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.email.has_value())
        j["email"] = o.email.value();
    if (o.is_accepted.has_value())
        j["isAccepted"] = o.is_accepted.value();
    if (o.localized_policy_version.has_value())
        j["localizedPolicyVersion"] = o.localized_policy_version.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.policy_name.has_value())
        j["policyName"] = o.policy_name.value();
    if (o.policy_type.has_value())
        j["policyType"] = o.policy_type.value();
    if (o.publisher_user_id.has_value())
        j["publisherUserId"] = o.publisher_user_id.value();
    if (o.signing_date.has_value())
        j["signingDate"] = o.signing_date.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.username.has_value())
        j["username"] = o.username.value();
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
inline void from_json(nlohmann::json const& j, RetrieveBasePolicyResponse& o)
{
    if (j.contains("affectedClientIds") && !j.at("affectedClientIds").is_null())
        o.affected_client_ids = j.at("affectedClientIds").get<std::vector<std::string>>();
    if (j.contains("basePolicyName") && !j.at("basePolicyName").is_null())
        j.at("basePolicyName").get_to(o.base_policy_name);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        o.is_hidden = j.at("isHidden").get<bool>();
    if (j.contains("isHiddenPublic") && !j.at("isHiddenPublic").is_null())
        o.is_hidden_public = j.at("isHiddenPublic").get<bool>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("policies") && !j.at("policies").is_null())
        o.policies = j.at("policies").get<std::vector<models::PolicyObject>>();
    if (j.contains("policyTypeId") && !j.at("policyTypeId").is_null())
        o.policy_type_id = j.at("policyTypeId").get<std::string>();
    if (j.contains("policyTypeName") && !j.at("policyTypeName").is_null())
        o.policy_type_name = j.at("policyTypeName").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrieveBasePolicyResponse const& o)
{
    j = nlohmann::json{
        {"basePolicyName", o.base_policy_name},
        {"id", o.id},
        {"namespace", o.namespace_}};
    if (o.affected_client_ids.has_value())
        j["affectedClientIds"] = o.affected_client_ids.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.is_hidden.has_value())
        j["isHidden"] = o.is_hidden.value();
    if (o.is_hidden_public.has_value())
        j["isHiddenPublic"] = o.is_hidden_public.value();
    if (o.policies.has_value())
        j["policies"] = o.policies.value();
    if (o.policy_type_id.has_value())
        j["policyTypeId"] = o.policy_type_id.value();
    if (o.policy_type_name.has_value())
        j["policyTypeName"] = o.policy_type_name.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, CreatePolicyResponse& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<std::string>>();
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        j.at("countryCode").get_to(o.country_code);
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("countryType") && !j.at("countryType").is_null())
        o.country_type = j.at("countryType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isDefaultSelection") && !j.at("isDefaultSelection").is_null())
        j.at("isDefaultSelection").get_to(o.is_default_selection);
    if (j.contains("isMandatory") && !j.at("isMandatory").is_null())
        j.at("isMandatory").get_to(o.is_mandatory);
    if (j.contains("policyName") && !j.at("policyName").is_null())
        j.at("policyName").get_to(o.policy_name);
    if (j.contains("policyVersions") && !j.at("policyVersions").is_null())
        o.policy_versions = j.at("policyVersions").get<std::vector<models::PolicyVersionObject>>();
    if (j.contains("readableId") && !j.at("readableId").is_null())
        o.readable_id = j.at("readableId").get<std::string>();
    if (j.contains("shouldNotifyOnUpdate") && !j.at("shouldNotifyOnUpdate").is_null())
        j.at("shouldNotifyOnUpdate").get_to(o.should_notify_on_update);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, CreatePolicyResponse const& o)
{
    j = nlohmann::json{
        {"countryCode", o.country_code},
        {"id", o.id},
        {"isDefaultSelection", o.is_default_selection},
        {"isMandatory", o.is_mandatory},
        {"policyName", o.policy_name},
        {"shouldNotifyOnUpdate", o.should_notify_on_update}};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.country_type.has_value())
        j["countryType"] = o.country_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.policy_versions.has_value())
        j["policyVersions"] = o.policy_versions.value();
    if (o.readable_id.has_value())
        j["readableId"] = o.readable_id.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrieveLocalizedPolicyVersionPublicResponse& o)
{
    if (j.contains("attachmentChecksum") && !j.at("attachmentChecksum").is_null())
        o.attachment_checksum = j.at("attachmentChecksum").get<std::string>();
    if (j.contains("attachmentLocation") && !j.at("attachmentLocation").is_null())
        o.attachment_location = j.at("attachmentLocation").get<std::string>();
    if (j.contains("attachmentVersionIdentifier") && !j.at("attachmentVersionIdentifier").is_null())
        o.attachment_version_identifier = j.at("attachmentVersionIdentifier").get<std::string>();
    if (j.contains("basePolicyId") && !j.at("basePolicyId").is_null())
        o.base_policy_id = j.at("basePolicyId").get<std::string>();
    if (j.contains("baseUrls") && !j.at("baseUrls").is_null())
        o.base_urls = j.at("baseUrls").get<std::vector<std::string>>();
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        o.is_hidden = j.at("isHidden").get<bool>();
    if (j.contains("localeCode") && !j.at("localeCode").is_null())
        j.at("localeCode").get_to(o.locale_code);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("policy") && !j.at("policy").is_null())
        j.at("policy").get_to(o.policy);
    if (j.contains("policyVersion") && !j.at("policyVersion").is_null())
        j.at("policyVersion").get_to(o.policy_version);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrieveLocalizedPolicyVersionPublicResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"localeCode", o.locale_code},
        {"namespace", o.namespace_},
        {"policy", o.policy},
        {"policyVersion", o.policy_version}};
    if (o.attachment_checksum.has_value())
        j["attachmentChecksum"] = o.attachment_checksum.value();
    if (o.attachment_location.has_value())
        j["attachmentLocation"] = o.attachment_location.value();
    if (o.attachment_version_identifier.has_value())
        j["attachmentVersionIdentifier"] = o.attachment_version_identifier.value();
    if (o.base_policy_id.has_value())
        j["basePolicyId"] = o.base_policy_id.value();
    if (o.base_urls.has_value())
        j["baseUrls"] = o.base_urls.value();
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.is_hidden.has_value())
        j["isHidden"] = o.is_hidden.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrieveLocalizedPolicyVersionResponse& o)
{
    if (j.contains("attachmentChecksum") && !j.at("attachmentChecksum").is_null())
        o.attachment_checksum = j.at("attachmentChecksum").get<std::string>();
    if (j.contains("attachmentLocation") && !j.at("attachmentLocation").is_null())
        o.attachment_location = j.at("attachmentLocation").get<std::string>();
    if (j.contains("attachmentVersionIdentifier") && !j.at("attachmentVersionIdentifier").is_null())
        o.attachment_version_identifier = j.at("attachmentVersionIdentifier").get<std::string>();
    if (j.contains("baseUrls") && !j.at("baseUrls").is_null())
        o.base_urls = j.at("baseUrls").get<std::vector<std::string>>();
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("localeCode") && !j.at("localeCode").is_null())
        j.at("localeCode").get_to(o.locale_code);
    if (j.contains("policy") && !j.at("policy").is_null())
        o.policy = j.at("policy").get<models::PolicyObject>();
    if (j.contains("policyVersion") && !j.at("policyVersion").is_null())
        j.at("policyVersion").get_to(o.policy_version);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrieveLocalizedPolicyVersionResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"localeCode", o.locale_code},
        {"policyVersion", o.policy_version}};
    if (o.attachment_checksum.has_value())
        j["attachmentChecksum"] = o.attachment_checksum.value();
    if (o.attachment_location.has_value())
        j["attachmentLocation"] = o.attachment_location.value();
    if (o.attachment_version_identifier.has_value())
        j["attachmentVersionIdentifier"] = o.attachment_version_identifier.value();
    if (o.base_urls.has_value())
        j["baseUrls"] = o.base_urls.value();
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.policy.has_value())
        j["policy"] = o.policy.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrievePoliciesFromBasePolicyResponse& o)
{
    if (j.contains("activeVersion") && !j.at("activeVersion").is_null())
        o.active_version = j.at("activeVersion").get<std::string>();
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<std::string>>();
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        j.at("countryCode").get_to(o.country_code);
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("countryType") && !j.at("countryType").is_null())
        o.country_type = j.at("countryType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isActive") && !j.at("isActive").is_null())
        o.is_active = j.at("isActive").get<std::vector<std::string>>();
    if (j.contains("lastPublished") && !j.at("lastPublished").is_null())
        o.last_published = j.at("lastPublished").get<std::string>();
    if (j.contains("policyName") && !j.at("policyName").is_null())
        j.at("policyName").get_to(o.policy_name);
    if (j.contains("policyVersions") && !j.at("policyVersions").is_null())
        o.policy_versions = j.at("policyVersions").get<std::vector<models::PolicyVersionObject>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrievePoliciesFromBasePolicyResponse const& o)
{
    j = nlohmann::json{
        {"countryCode", o.country_code},
        {"id", o.id},
        {"policyName", o.policy_name}};
    if (o.active_version.has_value())
        j["activeVersion"] = o.active_version.value();
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.country_type.has_value())
        j["countryType"] = o.country_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.is_active.has_value())
        j["isActive"] = o.is_active.value();
    if (o.last_published.has_value())
        j["lastPublished"] = o.last_published.value();
    if (o.policy_versions.has_value())
        j["policyVersions"] = o.policy_versions.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrievePolicyResponse& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<std::string>>();
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        j.at("countryCode").get_to(o.country_code);
    if (j.contains("countryGroupCode") && !j.at("countryGroupCode").is_null())
        o.country_group_code = j.at("countryGroupCode").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
    if (j.contains("countryType") && !j.at("countryType").is_null())
        o.country_type = j.at("countryType").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isDefaultOpted") && !j.at("isDefaultOpted").is_null())
        j.at("isDefaultOpted").get_to(o.is_default_opted);
    if (j.contains("isDefaultSelection") && !j.at("isDefaultSelection").is_null())
        j.at("isDefaultSelection").get_to(o.is_default_selection);
    if (j.contains("isMandatory") && !j.at("isMandatory").is_null())
        j.at("isMandatory").get_to(o.is_mandatory);
    if (j.contains("policyName") && !j.at("policyName").is_null())
        j.at("policyName").get_to(o.policy_name);
    if (j.contains("policyVersions") && !j.at("policyVersions").is_null())
        o.policy_versions = j.at("policyVersions").get<std::vector<models::PolicyVersionObject>>();
    if (j.contains("readableId") && !j.at("readableId").is_null())
        o.readable_id = j.at("readableId").get<std::string>();
    if (j.contains("shouldNotifyOnUpdate") && !j.at("shouldNotifyOnUpdate").is_null())
        j.at("shouldNotifyOnUpdate").get_to(o.should_notify_on_update);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrievePolicyResponse const& o)
{
    j = nlohmann::json{
        {"countryCode", o.country_code},
        {"id", o.id},
        {"isDefaultOpted", o.is_default_opted},
        {"isDefaultSelection", o.is_default_selection},
        {"isMandatory", o.is_mandatory},
        {"policyName", o.policy_name},
        {"shouldNotifyOnUpdate", o.should_notify_on_update}};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_code.has_value())
        j["countryGroupCode"] = o.country_group_code.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
    if (o.country_type.has_value())
        j["countryType"] = o.country_type.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.policy_versions.has_value())
        j["policyVersions"] = o.policy_versions.value();
    if (o.readable_id.has_value())
        j["readableId"] = o.readable_id.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, SimplePolicyVersionWithLocalizedVersionObject& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("localizedPolicyVersions") && !j.at("localizedPolicyVersions").is_null())
        o.localized_policy_versions = j.at("localizedPolicyVersions").get<std::vector<models::SimpleLocalizedPolicyVersionObject>>();
    if (j.contains("publishedDate") && !j.at("publishedDate").is_null())
        o.published_date = j.at("publishedDate").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, SimplePolicyVersionWithLocalizedVersionObject const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.localized_policy_versions.has_value())
        j["localizedPolicyVersions"] = o.localized_policy_versions.value();
    if (o.published_date.has_value())
        j["publishedDate"] = o.published_date.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrievePolicyPublicResponse& o)
{
    if (j.contains("basePolicyId") && !j.at("basePolicyId").is_null())
        j.at("basePolicyId").get_to(o.base_policy_id);
    if (j.contains("baseUrls") && !j.at("baseUrls").is_null())
        o.base_urls = j.at("baseUrls").get<std::vector<std::string>>();
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        j.at("countryCode").get_to(o.country_code);
    if (j.contains("countryGroupCode") && !j.at("countryGroupCode").is_null())
        o.country_group_code = j.at("countryGroupCode").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isDefaultOpted") && !j.at("isDefaultOpted").is_null())
        j.at("isDefaultOpted").get_to(o.is_default_opted);
    if (j.contains("isDefaultSelection") && !j.at("isDefaultSelection").is_null())
        j.at("isDefaultSelection").get_to(o.is_default_selection);
    if (j.contains("isMandatory") && !j.at("isMandatory").is_null())
        j.at("isMandatory").get_to(o.is_mandatory);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("policyName") && !j.at("policyName").is_null())
        j.at("policyName").get_to(o.policy_name);
    if (j.contains("policyType") && !j.at("policyType").is_null())
        j.at("policyType").get_to(o.policy_type);
    if (j.contains("policyVersions") && !j.at("policyVersions").is_null())
        o.policy_versions = j.at("policyVersions").get<std::vector<models::PolicyVersionWithLocalizedVersionObject>>();
    if (j.contains("readableId") && !j.at("readableId").is_null())
        o.readable_id = j.at("readableId").get<std::string>();
    if (j.contains("shouldNotifyOnUpdate") && !j.at("shouldNotifyOnUpdate").is_null())
        j.at("shouldNotifyOnUpdate").get_to(o.should_notify_on_update);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrievePolicyPublicResponse const& o)
{
    j = nlohmann::json{
        {"basePolicyId", o.base_policy_id},
        {"countryCode", o.country_code},
        {"id", o.id},
        {"isDefaultOpted", o.is_default_opted},
        {"isDefaultSelection", o.is_default_selection},
        {"isMandatory", o.is_mandatory},
        {"namespace", o.namespace_},
        {"policyName", o.policy_name},
        {"policyType", o.policy_type},
        {"shouldNotifyOnUpdate", o.should_notify_on_update}};
    if (o.base_urls.has_value())
        j["baseUrls"] = o.base_urls.value();
    if (o.country_group_code.has_value())
        j["countryGroupCode"] = o.country_group_code.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.policy_versions.has_value())
        j["policyVersions"] = o.policy_versions.value();
    if (o.readable_id.has_value())
        j["readableId"] = o.readable_id.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, RetrieveUserEligibilitiesResponse& o)
{
    if (j.contains("baseUrls") && !j.at("baseUrls").is_null())
        o.base_urls = j.at("baseUrls").get<std::vector<std::string>>();
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        j.at("countryCode").get_to(o.country_code);
    if (j.contains("countryGroupCode") && !j.at("countryGroupCode").is_null())
        o.country_group_code = j.at("countryGroupCode").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("isAccepted") && !j.at("isAccepted").is_null())
        j.at("isAccepted").get_to(o.is_accepted);
    if (j.contains("isHiddenPublic") && !j.at("isHiddenPublic").is_null())
        o.is_hidden_public = j.at("isHiddenPublic").get<bool>();
    if (j.contains("isMandatory") && !j.at("isMandatory").is_null())
        j.at("isMandatory").get_to(o.is_mandatory);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("policyId") && !j.at("policyId").is_null())
        j.at("policyId").get_to(o.policy_id);
    if (j.contains("policyName") && !j.at("policyName").is_null())
        j.at("policyName").get_to(o.policy_name);
    if (j.contains("policyType") && !j.at("policyType").is_null())
        j.at("policyType").get_to(o.policy_type);
    if (j.contains("policyVersions") && !j.at("policyVersions").is_null())
        o.policy_versions = j.at("policyVersions").get<std::vector<models::PolicyVersionWithLocalizedVersionObject>>();
    if (j.contains("readableId") && !j.at("readableId").is_null())
        o.readable_id = j.at("readableId").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrieveUserEligibilitiesResponse const& o)
{
    j = nlohmann::json{
        {"countryCode", o.country_code},
        {"isAccepted", o.is_accepted},
        {"isMandatory", o.is_mandatory},
        {"namespace", o.namespace_},
        {"policyId", o.policy_id},
        {"policyName", o.policy_name},
        {"policyType", o.policy_type}};
    if (o.base_urls.has_value())
        j["baseUrls"] = o.base_urls.value();
    if (o.country_group_code.has_value())
        j["countryGroupCode"] = o.country_group_code.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.is_hidden_public.has_value())
        j["isHiddenPublic"] = o.is_hidden_public.value();
    if (o.policy_versions.has_value())
        j["policyVersions"] = o.policy_versions.value();
    if (o.readable_id.has_value())
        j["readableId"] = o.readable_id.value();
}
inline void from_json(nlohmann::json const& j, UserAgreementsResponse& o)
{
    if (j.contains("agreements") && !j.at("agreements").is_null())
        o.agreements = j.at("agreements").get<std::vector<models::RetrieveAcceptedAgreementResponse>>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserAgreementsResponse const& o)
{
    j = nlohmann::json{};
    if (o.agreements.has_value())
        j["agreements"] = o.agreements.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, PagedRetrieveUserAcceptedAgreementResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<models::RetrieveUserAcceptedAgreementResponse>>();
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::Paging>();
}
inline void to_json(nlohmann::json& j, PagedRetrieveUserAcceptedAgreementResponse const& o)
{
    j = nlohmann::json{};
    if (o.data.has_value())
        j["data"] = o.data.value();
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, RetrieveSimplePolicyPublicResponse& o)
{
    if (j.contains("basePolicyId") && !j.at("basePolicyId").is_null())
        j.at("basePolicyId").get_to(o.base_policy_id);
    if (j.contains("countryCode") && !j.at("countryCode").is_null())
        j.at("countryCode").get_to(o.country_code);
    if (j.contains("countryGroupCode") && !j.at("countryGroupCode").is_null())
        o.country_group_code = j.at("countryGroupCode").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isDefaultSelection") && !j.at("isDefaultSelection").is_null())
        j.at("isDefaultSelection").get_to(o.is_default_selection);
    if (j.contains("isMandatory") && !j.at("isMandatory").is_null())
        j.at("isMandatory").get_to(o.is_mandatory);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("policyName") && !j.at("policyName").is_null())
        j.at("policyName").get_to(o.policy_name);
    if (j.contains("policyType") && !j.at("policyType").is_null())
        j.at("policyType").get_to(o.policy_type);
    if (j.contains("policyVersions") && !j.at("policyVersions").is_null())
        o.policy_versions = j.at("policyVersions").get<std::vector<models::SimplePolicyVersionWithLocalizedVersionObject>>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrieveSimplePolicyPublicResponse const& o)
{
    j = nlohmann::json{
        {"basePolicyId", o.base_policy_id},
        {"countryCode", o.country_code},
        {"id", o.id},
        {"isDefaultSelection", o.is_default_selection},
        {"isMandatory", o.is_mandatory},
        {"namespace", o.namespace_},
        {"policyName", o.policy_name},
        {"policyType", o.policy_type}};
    if (o.country_group_code.has_value())
        j["countryGroupCode"] = o.country_group_code.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.policy_versions.has_value())
        j["policyVersions"] = o.policy_versions.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}

} // namespace accelbyte::legal::models

#endif // !ACCELBYTE_LEGAL_MODELS_H_