// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_BASIC_MODELS_H_
#define ACCELBYTE_BASIC_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::basic::models {

/// Configuration entry for creation, with a key-value pair.
struct ConfigCreate {
    /// Key, only accept alphabet and numeric
    std::string key;
    /// Configuration value to assign to the key.
    std::string value;
};
/// Configuration entry details, including the key, value, namespace, and timestamps.
struct ConfigInfo {
    /// Creation timestamp for the configuration entry. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Configuration key. Only alphanumeric characters allowed.
    std::optional<std::string> key;
    /// Namespace the configuration belongs to.
    std::optional<std::string> namespace_;
    /// Timestamp when the configuration entry was last updated. Format: ISO 8601.
    std::optional<std::string> updated_at;
    /// Configuration value assigned to the key.
    std::optional<std::string> value;
};
/// Configuration update with a new value.
struct ConfigUpdate {
    /// New configuration value to assign to the key.
    std::string value;
};
/// Country entry with an ISO 3166-1 alpha-2 code and display name.
struct CountryObject {
    /// ISO 3166-1 alpha-2 country code.
    std::optional<std::string> code;
    /// Full display name of the country.
    std::optional<std::string> name;
};
/// Validation error for a specific field, including the field name, rejected value, and error details.
struct FieldValidationError {
    /// Error code identifying the validation rule that failed.
    std::optional<std::string> error_code;
    /// Name of the field that failed validation.
    std::optional<std::string> error_field;
    /// Human-readable description of the validation error.
    std::optional<std::string> error_message;
    /// The value that caused the validation failure.
    std::optional<std::string> error_value;
    /// Template variables substituted into the error message.
    std::optional<std::map<std::string, std::string>> message_variables;
};
/// Pre-signed upload URL with content type and HTTP method for uploading a file.
struct FileUploadUrlInfo {
    /// URL for accessing file
    std::optional<std::string> access_url;
    /// File content-type
    std::optional<std::string> content_type;
    /// HTTP method for uploading file
    std::optional<std::string> method;
    /// URL for uploading file (S3 presigned URL)
    std::optional<std::string> url;
};
/// Contextual metadata for a namespace, including its associated publisher and studio namespaces.
struct NamespaceContext {
    /// Target namespace which need to get its context
    std::optional<std::string> namespace_;
    /// Publisher namespace associated with this namespace.
    std::optional<std::string> publisher_namespace;
    /// Studio namespace, it will be empty when input namespace is publisher namespace
    std::optional<std::string> studio_namespace;
    /// Input namespace type
    std::optional<std::string> type;
};
/// Namespace creation details, including the namespace identifier and display name.
struct NamespaceCreate {
    /// User-facing name displayed in the console and documentation.
    std::string display_name;
    /// flag to indicate whether the namespace is for testing purposes. In multi-tenant mode, only applicable for studio namespaces
    std::optional<bool> is_testing;
    /// Namespace identifier. Only alphanumeric characters allowed. Converted to lowercase on creation.
    std::string namespace_;
};
/// Namespace details including display name, status, timestamps, and multi-tenant context.
struct NamespaceInfo {
    /// ClientId is only present on multi tenant mode with namespace is not publisher namespace
    std::optional<std::string> client_id;
    /// Creation timestamp for the namespace. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Namespace display name
    std::string display_name;
    /// isTesting flag to indicate whether the namespace is for testing purposes. In multi-tenant mode, only applicable for studio namespaces
    std::optional<bool> is_testing;
    /// Namespace identifier.
    std::string namespace_;
    /// ParentNamespace is only present in multi tenant mode
    std::optional<std::string> parent_namespace;
    /// Current status of the namespace. Valid values: `ACTIVE`, `INACTIVE`, `DELETED`.
    std::optional<std::string> status;
    /// Timestamp when the namespace was last updated. Format: ISO 8601.
    std::optional<std::string> updated_at;
};
/// Publisher namespace association info for a namespace.
struct NamespacePublisherInfo {
    /// Inform whether the specified namespace is publisher namespace or not
    std::optional<bool> publisher;
    /// Name of publisher namespace
    std::optional<std::string> publisher_namespace;
};
/// Minimal namespace information containing only the display name.
struct NamespaceSimpleInfo {
    /// Namespace display name
    std::string display_name;
};
/// A DTO object for updating namespace status API call.
struct NamespaceStatusUpdate {
    /// Namespace status
    std::string status;
};
/// A DTO object for updating namespace testing flag API call.
struct NamespaceTestingFlagUpdate {
    /// testing flag to indicate whether the namespace is for testing purposes
    bool is_testing;
};
/// Namespace update with a new display name.
struct NamespaceUpdate {
    /// New user-facing name for the namespace.
    std::string display_name;
};
/// Permission entry with a resource identifier and the allowed action bitmask.
struct Permission {
    /// Bitmask of allowed actions (1=CREATE, 2=READ, 4=UPDATE, 8=DELETE).
    std::optional<int32_t> action;
    /// Resource identifier string for the permission.
    std::optional<std::string> resource;
};
/// Server time response.
struct RetrieveTimeResponse {
    /// Current server time. Format: ISO 8601.
    std::optional<std::string> current_time;
};
/// A DTO object for updating user profile API call.
struct UserProfileAdmin {
    /// URL of the user's large avatar image. Must be a valid OWASP-compliant URL.
    std::optional<std::string> avatar_large_url;
    /// URL of the user's small avatar image. Must be a valid OWASP-compliant URL.
    std::optional<std::string> avatar_small_url;
    /// URL of the user's avatar image. Must be a valid OWASP-compliant URL.
    std::optional<std::string> avatar_url;
    /// Freeform custom attributes for the user profile as a JSON object.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Date of birth, allowed format: yyyy-MM-dd, valid date range from 1905-01-01 until present
    std::optional<std::string> date_of_birth;
    /// Deprecated
    std::optional<std::string> first_name;
    /// Preferred language in BCP 47 format, e.g. `en` or `en-US`. Supports RFC 5646 and IETF language tags.
    std::optional<std::string> language;
    /// Deprecated
    std::optional<std::string> last_name;
    /// Private custom attributes visible only to the user and admins, as a JSON object.
    std::optional<std::map<std::string, nlohmann::json>> private_custom_attributes;
    /// Profile status. Valid values: `ACTIVE`, `INACTIVE`.
    std::optional<std::string> status;
    /// Time zone, allowed IANA time zone, e.g.Asia/Shanghai
    std::optional<std::string> time_zone;
    /// User's postal zip code.
    std::optional<std::string> zip_code;
};
/// Bulk request containing a list of user IDs for profile retrieval.
struct UserProfileBulkRequest {
    /// User IDs, list of User ID with limit max to 100 User ID
    std::optional<std::vector<std::string>> user_ids;
};
/// A DTO object for creating user profile API call.
struct UserProfileCreate {
    /// URL of the user's large avatar image. Must be a valid OWASP-compliant URL.
    std::optional<std::string> avatar_large_url;
    /// URL of the user's small avatar image. Must be a valid OWASP-compliant URL.
    std::optional<std::string> avatar_small_url;
    /// URL of the user's avatar image. Must be a valid OWASP-compliant URL.
    std::optional<std::string> avatar_url;
    /// Freeform custom attributes for the user profile as a JSON object.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Date of birth, allowed format: yyyy-MM-dd, valid date range from 1905-01-01 until present
    std::optional<std::string> date_of_birth;
    /// Deprecated
    std::optional<std::string> first_name;
    /// Preferred language in BCP 47 format, e.g. `en` or `en-US`. Supports RFC 5646 and IETF language tags.
    std::optional<std::string> language;
    /// Deprecated
    std::optional<std::string> last_name;
    /// Time zone, allowed IANA time zone, e.g.Asia/Shanghai
    std::optional<std::string> time_zone;
};
/// User profile information including avatar URLs, personal details, custom attributes, and status.
struct UserProfileInfo {
    /// URL of the user's large avatar image.
    std::optional<std::string> avatar_large_url;
    /// URL of the user's small avatar image.
    std::optional<std::string> avatar_small_url;
    /// URL of the user's avatar image.
    std::optional<std::string> avatar_url;
    /// Freeform custom attributes for the user profile as a JSON object.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// User's date of birth in `YYYY-MM-DD` format.
    std::optional<std::string> date_of_birth;
    /// Deprecated
    std::optional<std::string> first_name;
    /// User's preferred language in BCP 47 format, e.g. `en` or `en-US`.
    std::optional<std::string> language;
    /// Deprecated
    std::optional<std::string> last_name;
    /// Namespace the user profile belongs to.
    std::optional<std::string> namespace_;
    /// Publicly shareable identifier for the user profile.
    std::optional<std::string> public_id;
    /// Profile status. Valid values: `ACTIVE`, `INACTIVE`.
    std::optional<std::string> status;
    /// User's preferred time zone in IANA format, e.g. `Asia/Shanghai`.
    std::optional<std::string> time_zone;
    /// AccelByte user ID.
    std::optional<std::string> user_id;
    /// User's postal zip code.
    std::optional<std::string> zip_code;
};
/// A DTO object for creating user profile API call.
struct UserProfilePrivateCreate {
    /// Must conform to the OWASP URL format.
    std::optional<std::string> avatar_large_url;
    /// Must conform to the OWASP URL format.
    std::optional<std::string> avatar_small_url;
    /// Must conform to the OWASP URL format.
    std::optional<std::string> avatar_url;
    /// Custom attributes for the user profile, stored as key-value pairs.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Date of birth, allowed format: yyyy-MM-dd, valid date range from 1905-01-01 until present
    std::optional<std::string> date_of_birth;
    /// Deprecated
    std::optional<std::string> first_name;
    /// Language value from language tag. Allowed format: en, en-US. Must conform to RFC 5646 and IETF language tag conventions.
    std::optional<std::string> language;
    /// Deprecated
    std::optional<std::string> last_name;
    /// Private custom attributes visible only to the user, stored as key-value pairs.
    std::optional<std::map<std::string, nlohmann::json>> private_custom_attributes;
    /// Time zone, allowed IANA time zone, e.g.Asia/Shanghai
    std::optional<std::string> time_zone;
};
/// Private user profile data including personal details, custom attributes, and account status.
struct UserProfilePrivateInfo {
    /// URL of the user's large avatar image. Must conform to the OWASP URL format.
    std::optional<std::string> avatar_large_url;
    /// URL of the user's small avatar image. Must conform to the OWASP URL format.
    std::optional<std::string> avatar_small_url;
    /// URL of the user's avatar image. Must conform to the OWASP URL format.
    std::optional<std::string> avatar_url;
    /// Custom attributes for the user profile, stored as key-value pairs.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// User's date of birth. Format: yyyy-MM-dd. Valid range: 1905-01-01 to the current date.
    std::optional<std::string> date_of_birth;
    /// Deprecated
    std::optional<std::string> first_name;
    /// User's preferred language. Allowed format: en, en-US. Must conform to RFC 5646 and IETF language tag conventions.
    std::optional<std::string> language;
    /// Deprecated
    std::optional<std::string> last_name;
    /// Namespace the user profile belongs to.
    std::optional<std::string> namespace_;
    /// Private custom attributes visible only to the user, stored as key-value pairs.
    std::optional<std::map<std::string, nlohmann::json>> private_custom_attributes;
    /// Public identifier for the user profile.
    std::optional<std::string> public_id;
    /// Account status of the user profile. Valid values: ACTIVE, INACTIVE.
    std::optional<std::string> status;
    /// User's time zone in IANA format, e.g. Asia/Shanghai.
    std::optional<std::string> time_zone;
    /// AccelByte user ID.
    std::optional<std::string> user_id;
    /// User's postal ZIP code.
    std::optional<std::string> zip_code;
};
/// Publicly visible user profile data including avatar URLs and custom attributes.
struct UserProfilePublicInfo {
    /// URL of the user's large avatar image. Must conform to the OWASP URL format.
    std::optional<std::string> avatar_large_url;
    /// URL of the user's small avatar image. Must conform to the OWASP URL format.
    std::optional<std::string> avatar_small_url;
    /// URL of the user's avatar image. Must conform to the OWASP URL format.
    std::optional<std::string> avatar_url;
    /// Custom attributes for the user profile, stored as key-value pairs.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Namespace the user profile belongs to.
    std::optional<std::string> namespace_;
    /// Public identifier for the user profile.
    std::optional<std::string> public_id;
    /// User's time zone in IANA format, e.g. Asia/Shanghai.
    std::optional<std::string> time_zone;
    /// AccelByte user ID.
    std::optional<std::string> user_id;
};
/// A DTO object for updating user profile status API call.
struct UserProfileStatusUpdate {
    /// Status, ACTIVE or INACTIVE
    std::string status;
};
/// A DTO object for updating user profile API call.
struct UserProfileUpdate {
    /// Must conform to the OWASP URL format.
    std::optional<std::string> avatar_large_url;
    /// Must conform to the OWASP URL format.
    std::optional<std::string> avatar_small_url;
    /// Must conform to the OWASP URL format.
    std::optional<std::string> avatar_url;
    /// Custom attributes for the user profile, stored as key-value pairs.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Date of birth, allowed format: yyyy-MM-dd, valid date range from 1905-01-01 until present
    std::optional<std::string> date_of_birth;
    /// Deprecated
    std::optional<std::string> first_name;
    /// Language value from language tag. Allowed format: en, en-US. Must conform to RFC 5646 and IETF language tag conventions.
    std::optional<std::string> language;
    /// Deprecated
    std::optional<std::string> last_name;
    /// Private custom attributes visible only to the user, stored as key-value pairs.
    std::optional<std::map<std::string, nlohmann::json>> private_custom_attributes;
    /// Time zone, allowed IANA time zone, e.g.Asia/Shanghai
    std::optional<std::string> time_zone;
    /// User's postal ZIP code.
    std::optional<std::string> zip_code;
};
/// User's postal ZIP code.
struct UserZipCode {
    /// User's postal ZIP code.
    std::optional<std::string> zip_code;
};
/// Request body for updating a user's postal ZIP code.
struct UserZipCodeUpdate {
    /// Zip code, accept alphabet and numeric string default
    std::string zip_code;
};
/// Request to add a new country group.
struct AddCountryGroupRequest {
    /// List of countries to include in the group.
    std::optional<std::vector<models::CountryObject>> countries;
    /// Unique code identifying the country group.
    std::optional<std::string> country_group_code;
    /// Display name of the country group.
    std::optional<std::string> country_group_name;
};
/// Newly created country group.
struct AddCountryGroupResponse {
    /// List of countries in the group.
    std::optional<std::vector<models::CountryObject>> countries;
    /// Unique code identifying the country group.
    std::optional<std::string> country_group_code;
    /// Display name of the country group.
    std::optional<std::string> country_group_name;
};
/// Country group with a code, name, and list of member countries.
struct CountryGroupObject {
    /// List of countries in the group.
    std::optional<std::vector<models::CountryObject>> countries;
    /// Unique code identifying the country group.
    std::optional<std::string> country_group_code;
    /// Display name of the country group.
    std::optional<std::string> country_group_name;
};
/// Country group details returned from a retrieval operation.
struct RetrieveCountryGroupResponse {
    /// List of countries in the group.
    std::optional<std::vector<models::CountryObject>> countries;
    /// Unique code identifying the country group.
    std::optional<std::string> country_group_code;
    /// Display name of the country group.
    std::optional<std::string> country_group_name;
};
/// Request to update an existing country group's name or member countries.
struct UpdateCountryGroupRequest {
    /// Updated list of member countries. Omit or pass an empty array to leave unchanged.
    std::optional<std::vector<models::CountryObject>> countries;
    /// New display name for the country group. Omit or pass a blank value to leave unchanged.
    std::optional<std::string> country_group_name;
};
/// Error response containing a numeric error code, a human-readable message, and field-level validation errors.
struct ValidationErrorEntity {
    /// Numeric error code
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
    /// List of field-level validation errors, each identifying the field and the reason it failed validation.
    std::optional<std::vector<models::FieldValidationError>> errors;
};
/// Error response with an error code, message, and optional template variables.
struct ErrorEntity {
    /// Internal server error stack trace in configured environment
    std::optional<std::string> dev_stack_trace;
    /// Numeric error code
    int32_t error_code;
    /// Human-readable error description.
    std::string error_message;
    /// Template variables substituted into the error message.
    std::optional<std::map<std::string, std::string>> message_variables;
    std::optional<models::Permission> required_permission;
};

inline void from_json(nlohmann::json const& j, ConfigCreate& o)
{
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ConfigCreate const& o)
{
    j = nlohmann::json{
        {"key", o.key},
        {"value", o.value}};
}
inline void from_json(nlohmann::json const& j, ConfigInfo& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("key") && !j.at("key").is_null())
        o.key = j.at("key").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<std::string>();
}
inline void to_json(nlohmann::json& j, ConfigInfo const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.key.has_value())
        j["key"] = o.key.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ConfigUpdate& o)
{
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ConfigUpdate const& o)
{
    j = nlohmann::json{
        {"value", o.value}};
}
inline void from_json(nlohmann::json const& j, CountryObject& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        o.code = j.at("code").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
}
inline void to_json(nlohmann::json& j, CountryObject const& o)
{
    j = nlohmann::json{};
    if (o.code.has_value())
        j["code"] = o.code.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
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
inline void from_json(nlohmann::json const& j, FileUploadUrlInfo& o)
{
    if (j.contains("accessUrl") && !j.at("accessUrl").is_null())
        o.access_url = j.at("accessUrl").get<std::string>();
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("method") && !j.at("method").is_null())
        o.method = j.at("method").get<std::string>();
    if (j.contains("url") && !j.at("url").is_null())
        o.url = j.at("url").get<std::string>();
}
inline void to_json(nlohmann::json& j, FileUploadUrlInfo const& o)
{
    j = nlohmann::json{};
    if (o.access_url.has_value())
        j["accessUrl"] = o.access_url.value();
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.method.has_value())
        j["method"] = o.method.value();
    if (o.url.has_value())
        j["url"] = o.url.value();
}
inline void from_json(nlohmann::json const& j, NamespaceContext& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("publisherNamespace") && !j.at("publisherNamespace").is_null())
        o.publisher_namespace = j.at("publisherNamespace").get<std::string>();
    if (j.contains("studioNamespace") && !j.at("studioNamespace").is_null())
        o.studio_namespace = j.at("studioNamespace").get<std::string>();
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, NamespaceContext const& o)
{
    j = nlohmann::json{};
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.publisher_namespace.has_value())
        j["publisherNamespace"] = o.publisher_namespace.value();
    if (o.studio_namespace.has_value())
        j["studioNamespace"] = o.studio_namespace.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, NamespaceCreate& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("isTesting") && !j.at("isTesting").is_null())
        o.is_testing = j.at("isTesting").get<bool>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, NamespaceCreate const& o)
{
    j = nlohmann::json{
        {"displayName", o.display_name},
        {"namespace", o.namespace_}};
    if (o.is_testing.has_value())
        j["isTesting"] = o.is_testing.value();
}
inline void from_json(nlohmann::json const& j, NamespaceInfo& o)
{
    if (j.contains("clientId") && !j.at("clientId").is_null())
        o.client_id = j.at("clientId").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("isTesting") && !j.at("isTesting").is_null())
        o.is_testing = j.at("isTesting").get<bool>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        o.parent_namespace = j.at("parentNamespace").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, NamespaceInfo const& o)
{
    j = nlohmann::json{
        {"displayName", o.display_name},
        {"namespace", o.namespace_}};
    if (o.client_id.has_value())
        j["clientId"] = o.client_id.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.is_testing.has_value())
        j["isTesting"] = o.is_testing.value();
    if (o.parent_namespace.has_value())
        j["parentNamespace"] = o.parent_namespace.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, NamespacePublisherInfo& o)
{
    if (j.contains("publisher") && !j.at("publisher").is_null())
        o.publisher = j.at("publisher").get<bool>();
    if (j.contains("publisherNamespace") && !j.at("publisherNamespace").is_null())
        o.publisher_namespace = j.at("publisherNamespace").get<std::string>();
}
inline void to_json(nlohmann::json& j, NamespacePublisherInfo const& o)
{
    j = nlohmann::json{};
    if (o.publisher.has_value())
        j["publisher"] = o.publisher.value();
    if (o.publisher_namespace.has_value())
        j["publisherNamespace"] = o.publisher_namespace.value();
}
inline void from_json(nlohmann::json const& j, NamespaceSimpleInfo& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
}
inline void to_json(nlohmann::json& j, NamespaceSimpleInfo const& o)
{
    j = nlohmann::json{
        {"displayName", o.display_name}};
}
inline void from_json(nlohmann::json const& j, NamespaceStatusUpdate& o)
{
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, NamespaceStatusUpdate const& o)
{
    j = nlohmann::json{
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, NamespaceTestingFlagUpdate& o)
{
    if (j.contains("isTesting") && !j.at("isTesting").is_null())
        j.at("isTesting").get_to(o.is_testing);
}
inline void to_json(nlohmann::json& j, NamespaceTestingFlagUpdate const& o)
{
    j = nlohmann::json{
        {"isTesting", o.is_testing}};
}
inline void from_json(nlohmann::json const& j, NamespaceUpdate& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
}
inline void to_json(nlohmann::json& j, NamespaceUpdate const& o)
{
    j = nlohmann::json{
        {"displayName", o.display_name}};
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
inline void from_json(nlohmann::json const& j, RetrieveTimeResponse& o)
{
    if (j.contains("currentTime") && !j.at("currentTime").is_null())
        o.current_time = j.at("currentTime").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrieveTimeResponse const& o)
{
    j = nlohmann::json{};
    if (o.current_time.has_value())
        j["currentTime"] = o.current_time.value();
}
inline void from_json(nlohmann::json const& j, UserProfileAdmin& o)
{
    if (j.contains("avatarLargeUrl") && !j.at("avatarLargeUrl").is_null())
        o.avatar_large_url = j.at("avatarLargeUrl").get<std::string>();
    if (j.contains("avatarSmallUrl") && !j.at("avatarSmallUrl").is_null())
        o.avatar_small_url = j.at("avatarSmallUrl").get<std::string>();
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("firstName") && !j.at("firstName").is_null())
        o.first_name = j.at("firstName").get<std::string>();
    if (j.contains("language") && !j.at("language").is_null())
        o.language = j.at("language").get<std::string>();
    if (j.contains("lastName") && !j.at("lastName").is_null())
        o.last_name = j.at("lastName").get<std::string>();
    if (j.contains("privateCustomAttributes") && !j.at("privateCustomAttributes").is_null())
        o.private_custom_attributes = j.at("privateCustomAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("timeZone") && !j.at("timeZone").is_null())
        o.time_zone = j.at("timeZone").get<std::string>();
    if (j.contains("zipCode") && !j.at("zipCode").is_null())
        o.zip_code = j.at("zipCode").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserProfileAdmin const& o)
{
    j = nlohmann::json{};
    if (o.avatar_large_url.has_value())
        j["avatarLargeUrl"] = o.avatar_large_url.value();
    if (o.avatar_small_url.has_value())
        j["avatarSmallUrl"] = o.avatar_small_url.value();
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.first_name.has_value())
        j["firstName"] = o.first_name.value();
    if (o.language.has_value())
        j["language"] = o.language.value();
    if (o.last_name.has_value())
        j["lastName"] = o.last_name.value();
    if (o.private_custom_attributes.has_value())
        j["privateCustomAttributes"] = o.private_custom_attributes.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.time_zone.has_value())
        j["timeZone"] = o.time_zone.value();
    if (o.zip_code.has_value())
        j["zipCode"] = o.zip_code.value();
}
inline void from_json(nlohmann::json const& j, UserProfileBulkRequest& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        o.user_ids = j.at("userIds").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, UserProfileBulkRequest const& o)
{
    j = nlohmann::json{};
    if (o.user_ids.has_value())
        j["userIds"] = o.user_ids.value();
}
inline void from_json(nlohmann::json const& j, UserProfileCreate& o)
{
    if (j.contains("avatarLargeUrl") && !j.at("avatarLargeUrl").is_null())
        o.avatar_large_url = j.at("avatarLargeUrl").get<std::string>();
    if (j.contains("avatarSmallUrl") && !j.at("avatarSmallUrl").is_null())
        o.avatar_small_url = j.at("avatarSmallUrl").get<std::string>();
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("firstName") && !j.at("firstName").is_null())
        o.first_name = j.at("firstName").get<std::string>();
    if (j.contains("language") && !j.at("language").is_null())
        o.language = j.at("language").get<std::string>();
    if (j.contains("lastName") && !j.at("lastName").is_null())
        o.last_name = j.at("lastName").get<std::string>();
    if (j.contains("timeZone") && !j.at("timeZone").is_null())
        o.time_zone = j.at("timeZone").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserProfileCreate const& o)
{
    j = nlohmann::json{};
    if (o.avatar_large_url.has_value())
        j["avatarLargeUrl"] = o.avatar_large_url.value();
    if (o.avatar_small_url.has_value())
        j["avatarSmallUrl"] = o.avatar_small_url.value();
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.first_name.has_value())
        j["firstName"] = o.first_name.value();
    if (o.language.has_value())
        j["language"] = o.language.value();
    if (o.last_name.has_value())
        j["lastName"] = o.last_name.value();
    if (o.time_zone.has_value())
        j["timeZone"] = o.time_zone.value();
}
inline void from_json(nlohmann::json const& j, UserProfileInfo& o)
{
    if (j.contains("avatarLargeUrl") && !j.at("avatarLargeUrl").is_null())
        o.avatar_large_url = j.at("avatarLargeUrl").get<std::string>();
    if (j.contains("avatarSmallUrl") && !j.at("avatarSmallUrl").is_null())
        o.avatar_small_url = j.at("avatarSmallUrl").get<std::string>();
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("firstName") && !j.at("firstName").is_null())
        o.first_name = j.at("firstName").get<std::string>();
    if (j.contains("language") && !j.at("language").is_null())
        o.language = j.at("language").get<std::string>();
    if (j.contains("lastName") && !j.at("lastName").is_null())
        o.last_name = j.at("lastName").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("publicId") && !j.at("publicId").is_null())
        o.public_id = j.at("publicId").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("timeZone") && !j.at("timeZone").is_null())
        o.time_zone = j.at("timeZone").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("zipCode") && !j.at("zipCode").is_null())
        o.zip_code = j.at("zipCode").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserProfileInfo const& o)
{
    j = nlohmann::json{};
    if (o.avatar_large_url.has_value())
        j["avatarLargeUrl"] = o.avatar_large_url.value();
    if (o.avatar_small_url.has_value())
        j["avatarSmallUrl"] = o.avatar_small_url.value();
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.first_name.has_value())
        j["firstName"] = o.first_name.value();
    if (o.language.has_value())
        j["language"] = o.language.value();
    if (o.last_name.has_value())
        j["lastName"] = o.last_name.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.public_id.has_value())
        j["publicId"] = o.public_id.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.time_zone.has_value())
        j["timeZone"] = o.time_zone.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.zip_code.has_value())
        j["zipCode"] = o.zip_code.value();
}
inline void from_json(nlohmann::json const& j, UserProfilePrivateCreate& o)
{
    if (j.contains("avatarLargeUrl") && !j.at("avatarLargeUrl").is_null())
        o.avatar_large_url = j.at("avatarLargeUrl").get<std::string>();
    if (j.contains("avatarSmallUrl") && !j.at("avatarSmallUrl").is_null())
        o.avatar_small_url = j.at("avatarSmallUrl").get<std::string>();
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("firstName") && !j.at("firstName").is_null())
        o.first_name = j.at("firstName").get<std::string>();
    if (j.contains("language") && !j.at("language").is_null())
        o.language = j.at("language").get<std::string>();
    if (j.contains("lastName") && !j.at("lastName").is_null())
        o.last_name = j.at("lastName").get<std::string>();
    if (j.contains("privateCustomAttributes") && !j.at("privateCustomAttributes").is_null())
        o.private_custom_attributes = j.at("privateCustomAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("timeZone") && !j.at("timeZone").is_null())
        o.time_zone = j.at("timeZone").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserProfilePrivateCreate const& o)
{
    j = nlohmann::json{};
    if (o.avatar_large_url.has_value())
        j["avatarLargeUrl"] = o.avatar_large_url.value();
    if (o.avatar_small_url.has_value())
        j["avatarSmallUrl"] = o.avatar_small_url.value();
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.first_name.has_value())
        j["firstName"] = o.first_name.value();
    if (o.language.has_value())
        j["language"] = o.language.value();
    if (o.last_name.has_value())
        j["lastName"] = o.last_name.value();
    if (o.private_custom_attributes.has_value())
        j["privateCustomAttributes"] = o.private_custom_attributes.value();
    if (o.time_zone.has_value())
        j["timeZone"] = o.time_zone.value();
}
inline void from_json(nlohmann::json const& j, UserProfilePrivateInfo& o)
{
    if (j.contains("avatarLargeUrl") && !j.at("avatarLargeUrl").is_null())
        o.avatar_large_url = j.at("avatarLargeUrl").get<std::string>();
    if (j.contains("avatarSmallUrl") && !j.at("avatarSmallUrl").is_null())
        o.avatar_small_url = j.at("avatarSmallUrl").get<std::string>();
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("firstName") && !j.at("firstName").is_null())
        o.first_name = j.at("firstName").get<std::string>();
    if (j.contains("language") && !j.at("language").is_null())
        o.language = j.at("language").get<std::string>();
    if (j.contains("lastName") && !j.at("lastName").is_null())
        o.last_name = j.at("lastName").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("privateCustomAttributes") && !j.at("privateCustomAttributes").is_null())
        o.private_custom_attributes = j.at("privateCustomAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("publicId") && !j.at("publicId").is_null())
        o.public_id = j.at("publicId").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("timeZone") && !j.at("timeZone").is_null())
        o.time_zone = j.at("timeZone").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("zipCode") && !j.at("zipCode").is_null())
        o.zip_code = j.at("zipCode").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserProfilePrivateInfo const& o)
{
    j = nlohmann::json{};
    if (o.avatar_large_url.has_value())
        j["avatarLargeUrl"] = o.avatar_large_url.value();
    if (o.avatar_small_url.has_value())
        j["avatarSmallUrl"] = o.avatar_small_url.value();
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.first_name.has_value())
        j["firstName"] = o.first_name.value();
    if (o.language.has_value())
        j["language"] = o.language.value();
    if (o.last_name.has_value())
        j["lastName"] = o.last_name.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.private_custom_attributes.has_value())
        j["privateCustomAttributes"] = o.private_custom_attributes.value();
    if (o.public_id.has_value())
        j["publicId"] = o.public_id.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.time_zone.has_value())
        j["timeZone"] = o.time_zone.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.zip_code.has_value())
        j["zipCode"] = o.zip_code.value();
}
inline void from_json(nlohmann::json const& j, UserProfilePublicInfo& o)
{
    if (j.contains("avatarLargeUrl") && !j.at("avatarLargeUrl").is_null())
        o.avatar_large_url = j.at("avatarLargeUrl").get<std::string>();
    if (j.contains("avatarSmallUrl") && !j.at("avatarSmallUrl").is_null())
        o.avatar_small_url = j.at("avatarSmallUrl").get<std::string>();
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("publicId") && !j.at("publicId").is_null())
        o.public_id = j.at("publicId").get<std::string>();
    if (j.contains("timeZone") && !j.at("timeZone").is_null())
        o.time_zone = j.at("timeZone").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserProfilePublicInfo const& o)
{
    j = nlohmann::json{};
    if (o.avatar_large_url.has_value())
        j["avatarLargeUrl"] = o.avatar_large_url.value();
    if (o.avatar_small_url.has_value())
        j["avatarSmallUrl"] = o.avatar_small_url.value();
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.public_id.has_value())
        j["publicId"] = o.public_id.value();
    if (o.time_zone.has_value())
        j["timeZone"] = o.time_zone.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, UserProfileStatusUpdate& o)
{
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, UserProfileStatusUpdate const& o)
{
    j = nlohmann::json{
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, UserProfileUpdate& o)
{
    if (j.contains("avatarLargeUrl") && !j.at("avatarLargeUrl").is_null())
        o.avatar_large_url = j.at("avatarLargeUrl").get<std::string>();
    if (j.contains("avatarSmallUrl") && !j.at("avatarSmallUrl").is_null())
        o.avatar_small_url = j.at("avatarSmallUrl").get<std::string>();
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        o.avatar_url = j.at("avatarUrl").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("dateOfBirth") && !j.at("dateOfBirth").is_null())
        o.date_of_birth = j.at("dateOfBirth").get<std::string>();
    if (j.contains("firstName") && !j.at("firstName").is_null())
        o.first_name = j.at("firstName").get<std::string>();
    if (j.contains("language") && !j.at("language").is_null())
        o.language = j.at("language").get<std::string>();
    if (j.contains("lastName") && !j.at("lastName").is_null())
        o.last_name = j.at("lastName").get<std::string>();
    if (j.contains("privateCustomAttributes") && !j.at("privateCustomAttributes").is_null())
        o.private_custom_attributes = j.at("privateCustomAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("timeZone") && !j.at("timeZone").is_null())
        o.time_zone = j.at("timeZone").get<std::string>();
    if (j.contains("zipCode") && !j.at("zipCode").is_null())
        o.zip_code = j.at("zipCode").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserProfileUpdate const& o)
{
    j = nlohmann::json{};
    if (o.avatar_large_url.has_value())
        j["avatarLargeUrl"] = o.avatar_large_url.value();
    if (o.avatar_small_url.has_value())
        j["avatarSmallUrl"] = o.avatar_small_url.value();
    if (o.avatar_url.has_value())
        j["avatarUrl"] = o.avatar_url.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.date_of_birth.has_value())
        j["dateOfBirth"] = o.date_of_birth.value();
    if (o.first_name.has_value())
        j["firstName"] = o.first_name.value();
    if (o.language.has_value())
        j["language"] = o.language.value();
    if (o.last_name.has_value())
        j["lastName"] = o.last_name.value();
    if (o.private_custom_attributes.has_value())
        j["privateCustomAttributes"] = o.private_custom_attributes.value();
    if (o.time_zone.has_value())
        j["timeZone"] = o.time_zone.value();
    if (o.zip_code.has_value())
        j["zipCode"] = o.zip_code.value();
}
inline void from_json(nlohmann::json const& j, UserZipCode& o)
{
    if (j.contains("zipCode") && !j.at("zipCode").is_null())
        o.zip_code = j.at("zipCode").get<std::string>();
}
inline void to_json(nlohmann::json& j, UserZipCode const& o)
{
    j = nlohmann::json{};
    if (o.zip_code.has_value())
        j["zipCode"] = o.zip_code.value();
}
inline void from_json(nlohmann::json const& j, UserZipCodeUpdate& o)
{
    if (j.contains("zipCode") && !j.at("zipCode").is_null())
        j.at("zipCode").get_to(o.zip_code);
}
inline void to_json(nlohmann::json& j, UserZipCodeUpdate const& o)
{
    j = nlohmann::json{
        {"zipCode", o.zip_code}};
}
inline void from_json(nlohmann::json const& j, AddCountryGroupRequest& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<models::CountryObject>>();
    if (j.contains("countryGroupCode") && !j.at("countryGroupCode").is_null())
        o.country_group_code = j.at("countryGroupCode").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
}
inline void to_json(nlohmann::json& j, AddCountryGroupRequest const& o)
{
    j = nlohmann::json{};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_code.has_value())
        j["countryGroupCode"] = o.country_group_code.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
}
inline void from_json(nlohmann::json const& j, AddCountryGroupResponse& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<models::CountryObject>>();
    if (j.contains("countryGroupCode") && !j.at("countryGroupCode").is_null())
        o.country_group_code = j.at("countryGroupCode").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
}
inline void to_json(nlohmann::json& j, AddCountryGroupResponse const& o)
{
    j = nlohmann::json{};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_code.has_value())
        j["countryGroupCode"] = o.country_group_code.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
}
inline void from_json(nlohmann::json const& j, CountryGroupObject& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<models::CountryObject>>();
    if (j.contains("countryGroupCode") && !j.at("countryGroupCode").is_null())
        o.country_group_code = j.at("countryGroupCode").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
}
inline void to_json(nlohmann::json& j, CountryGroupObject const& o)
{
    j = nlohmann::json{};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_code.has_value())
        j["countryGroupCode"] = o.country_group_code.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
}
inline void from_json(nlohmann::json const& j, RetrieveCountryGroupResponse& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<models::CountryObject>>();
    if (j.contains("countryGroupCode") && !j.at("countryGroupCode").is_null())
        o.country_group_code = j.at("countryGroupCode").get<std::string>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
}
inline void to_json(nlohmann::json& j, RetrieveCountryGroupResponse const& o)
{
    j = nlohmann::json{};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_code.has_value())
        j["countryGroupCode"] = o.country_group_code.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
}
inline void from_json(nlohmann::json const& j, UpdateCountryGroupRequest& o)
{
    if (j.contains("countries") && !j.at("countries").is_null())
        o.countries = j.at("countries").get<std::vector<models::CountryObject>>();
    if (j.contains("countryGroupName") && !j.at("countryGroupName").is_null())
        o.country_group_name = j.at("countryGroupName").get<std::string>();
}
inline void to_json(nlohmann::json& j, UpdateCountryGroupRequest const& o)
{
    j = nlohmann::json{};
    if (o.countries.has_value())
        j["countries"] = o.countries.value();
    if (o.country_group_name.has_value())
        j["countryGroupName"] = o.country_group_name.value();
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

} // namespace accelbyte::basic::models

#endif // !ACCELBYTE_BASIC_MODELS_H_