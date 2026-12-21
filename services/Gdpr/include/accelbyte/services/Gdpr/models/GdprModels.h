// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GDPR_MODELS_H_
#define ACCELBYTE_GDPR_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::gdpr::models {

/// Configuration for an Extend app, including its name and namespace.
struct DtoExtendConfigDTO {
    /// Extend app name
    std::string app_name;
    /// Extend app namespace
    std::string namespace_;
};
/// Completed or failed account deletion request with its status and timestamps.
struct DtoFinishedDataDeletion {
    /// Error message describing the cause of failure. Present only when the request has failed.
    std::optional<std::string> failed_message;
    /// Finished deletion date
    std::string finished_date;
    /// Request deletion date
    std::string request_date;
    /// Current status of the deletion request. Valid values: Completed, Failed.
    std::string status;
    /// AccelByte user ID of the deleted account. The system anonymizes this field automatically 7 days after successful deletion.
    std::string user_id;
};
/// Completed or failed personal data request with request metadata and status.
struct DtoFinishedDataRequest {
    /// Date when the generated data package expires, 28 days after the completion date. Present only when the request has completed. Format: ISO 8601.
    std::optional<std::string> data_expiration_date;
    /// Error message describing the cause of failure. Present only when the request has failed.
    std::optional<std::string> failed_message;
    /// Timestamp when the service completed processing the data request. Format: ISO 8601.
    std::string finished_date;
    /// Timestamp of the data request submission. Format: ISO 8601.
    std::string request_date;
    /// Unique identifier of the personal data request.
    std::string request_id;
    /// Current status of the data request. Valid values: Completed, Failed.
    std::string status;
    /// AccelByte user ID of the requesting user.
    std::string user_id;
};
/// Platform-specific credentials for configuring account closure. Required fields vary by platform.
struct DtoPlatformAccountClosureClientRequest {
    /// Required for xbox
    std::optional<std::string> bp_cert;
    /// Required for xbox
    std::optional<std::string> bp_cert_file_name;
    /// Required for psn
    std::optional<std::string> client_id;
    /// Required for xbox
    std::optional<std::string> password;
    /// Required for steam
    std::optional<std::string> publisher_key;
    /// Required for xbox
    std::optional<std::string> sandbox_id;
    /// Required for psn
    std::optional<std::string> secret;
};
/// Platform account closure client configuration, including platform-specific credentials and metadata.
struct DtoPlatformAccountClosureClientResponse {
    /// Xbox Business Partner certificate expiry timestamp, in Unix epoch milliseconds.
    std::optional<int64_t> bp_cert_expire_at;
    /// Name of the Xbox Business Partner certificate file.
    std::optional<std::string> bp_cert_file_name;
    /// PSN client ID used for account closure.
    std::optional<std::string> client_id;
    /// Namespace the account closure configuration belongs to.
    std::string namespace_;
    /// Platform identifier for this configuration, such as steamnetwork, xbox, or psn.
    std::string platform;
    /// Steam publisher key used for account closure.
    std::optional<std::string> publisher_key;
    /// Xbox sandbox ID used for account closure.
    std::optional<std::string> sandbox_id;
    /// PSN client secret used for account closure.
    std::optional<std::string> secret;
    /// Timestamp when this configuration was last updated (Unix epoch milliseconds).
    int64_t updated_at;
};
/// Mock closure request for testing the platform account closure flow.
struct DtoPlatformAccountClosureMockRequest {
    /// Platform user ID to simulate account closure for.
    std::string platform_user_id;
    /// Sandbox environment identifier for the platform.
    std::string sandbox;
    /// Start the account closure process immediately
    bool start_immediately;
};
/// Summary of a personal data request status and download URL for server-to-server use.
struct DtoS2SDataRequestSummary {
    /// Error message describing the cause of failure. Present only when the request has failed.
    std::optional<std::string> failed_message;
    /// Current status of the data request. Valid values: Canceled, Completed, Failed, In-Progress, Pending.
    std::string status;
    /// Download URL for the data package. Present only when the request has completed.
    std::optional<std::string> url;
};
/// Service configuration specifying the protocol and URL for GDPR data operations.
struct DtoServiceConfigDTO {
    /// Communication protocol for the service. Valid values: EVENT, GRPC.
    std::string protocol;
    /// Skip waiting for ack event from this service, used in "EVENT" protocol only.
    std::optional<bool> skip_ack;
    /// Url of the service with port number, required in "GRPC" protocol
    std::optional<std::string> url;
};
/// Record of a user's platform account closure event.
struct DtoUserPlatformAccountClosureHistory {
    /// Timestamp when the platform closed the account, in Unix epoch milliseconds.
    int64_t closed_date;
    /// AccelByte environment where the closure occurred.
    std::string environment;
    /// Namespace the account closure belongs to.
    std::string namespace_;
    /// Platform identifier of the closed account, such as steamnetwork, xbox, or psn.
    std::string platform;
    /// User identifier on the third-party platform for the closed account.
    std::string platform_user_id;
    /// AccelByte user ID of the closed account.
    std::string user_id;
};
/// Request body for validating an Xbox Business Partner certificate.
struct DtoXboxBPCertValidationRequest {
    /// Xbox Business Partner certificate file contents.
    std::string bp_cert;
    /// Password to decrypt the Xbox Business Partner certificate.
    std::string password;
};
/// Result of Xbox Business Partner certificate validation.
struct DtoXboxBPCertValidationResponse {
    /// Certificate expiry timestamp, in Unix epoch milliseconds.
    int64_t expiration_date;
    /// Whether the certificate has expired.
    bool expired;
};
/// Personal data retrieval request confirmation with namespace and user details.
struct ModelsDataRetrievalResponse {
    /// Namespace the request belongs to.
    std::string namespace_;
    /// Timestamp of the personal data request. Format: ISO 8601.
    std::string request_date;
    /// AccelByte user ID of the requesting user.
    std::string user_id;
};
/// Account deletion request record with user identity and request status.
struct ModelsDeletionData {
    /// User's display name at the time of the deletion request.
    std::string display_name;
    /// Timestamp of the deletion request submission. Format: ISO 8601.
    std::string request_date;
    /// Current status of the deletion request. Valid values: Completed, Failed, In-Progress, Pending, Request.
    std::string status;
    /// User's unique display name at the time of the deletion request.
    std::string unique_display_name;
    /// AccelByte user ID of the account submitted for deletion.
    std::string user_id;
};
/// Current deletion status for a user's account, including scheduled and execution dates.
struct ModelsDeletionStatus {
    /// Scheduled timestamp for account deletion. Format: ISO 8601.
    std::string deletion_date;
    /// Whether the account is currently scheduled for deletion.
    bool deletion_status;
    /// User's display name.
    std::string display_name;
    /// Timestamp when the system executed the account deletion. Format: ISO 8601.
    std::optional<std::string> execution_date;
    /// Current status of the deletion process. Valid values: Completed, Failed, In-Progress, Pending, Request.
    std::string status;
    /// AccelByte user ID of the account.
    std::string user_id;
};
/// Cursor links for navigating paginated result sets.
struct ModelsPagination {
    /// URL to the first page of results.
    std::string first;
    /// URL to the last page of results.
    std::string last;
    /// URL to the next page of results.
    std::string next;
    /// URL to the previous page of results.
    std::string previous;
};
/// Personal data request record for a user, including request status and per-service results.
struct ModelsPersonalData {
    /// Timestamp when the personal data download URL expires. Format: ISO 8601.
    std::string data_expiration_date;
    /// User's display name.
    std::string display_name;
    /// Timestamp of the personal data request submission. Format: ISO 8601.
    std::string request_date;
    /// Map of service names to error messages encountered during data retrieval.
    std::map<std::string, std::string> service_errors;
    /// Map of service names to their data retrieval status.
    std::map<std::string, std::string> service_statuses;
    /// Status of the personal data request. Valid values: Canceled, Completed, Failed, In-Progress, Pending.
    std::string status;
    /// AccelByte user ID of the account.
    std::string user_id;
};
/// Confirmation of a submitted account deletion request, identifying the affected user and namespace.
struct ModelsRequestDeleteResponse {
    /// Namespace the deletion request belongs to.
    std::string namespace_;
    /// AccelByte user ID of the account scheduled for deletion.
    std::string user_id;
};
/// Confirmation of a submitted S2S personal data retrieval request, including the assigned request ID.
struct ModelsS2SDataRetrievalResponse {
    /// Namespace the data retrieval request belongs to.
    std::string namespace_;
    /// Timestamp of the data retrieval request submission. Format: ISO 8601.
    std::string request_date;
    /// Unique identifier for the data retrieval request.
    std::string request_id;
    /// AccelByte user ID of the account.
    std::string user_id;
};
/// Confirmation of a submitted S2S account deletion request, identifying the affected user and namespace.
struct ModelsS2SRequestDeleteResponse {
    /// Namespace the deletion request belongs to.
    std::string namespace_;
    /// AccelByte user ID of the account scheduled for deletion.
    std::string user_id;
};
/// Download URL for a user's personal data package, available once the retrieval request completes.
struct ModelsS2SUserDataURL {
    /// Download URL for the user's personal data, available when the request has completed.
    std::string url;
};
/// Download URL for a user's personal data package.
struct ModelsUserDataURL {
    /// Download URL for the user's personal data.
    std::string url;
};
/// Personal data request record for the current user, including request status and download URL expiry date.
struct ModelsUserPersonalData {
    /// Timestamp when the personal data download URL expires. Format: ISO 8601.
    std::string data_expiration_date;
    /// Timestamp of the personal data request submission. Format: ISO 8601.
    std::string request_date;
    /// Status of the personal data request. Valid values: Canceled, Completed, Failed, In-Progress, Pending.
    std::string status;
};
/// Standard error response returned when an operation fails.
struct ResponseError {
    /// AccelByte error code identifying the specific error condition.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
    /// Key-value pairs providing context for the error message.
    std::optional<std::map<std::string, std::string>> message_variables;
};
/// Paginated list of finished account deletion requests.
struct DtoListFinishedDataDeletion {
    /// Array of finished account deletion records.
    std::vector<models::DtoFinishedDataDeletion> data;
};
/// Paginated list of finished personal data requests.
struct DtoListFinishedDataRequests {
    /// Array of finished personal data request records.
    std::vector<models::DtoFinishedDataRequest> data;
};
/// List of platform account closure client configurations.
struct DtoPlatformAccountClosureClientsResponse {
    /// Array of platform account closure client configurations.
    std::vector<models::DtoPlatformAccountClosureClientResponse> data;
};
/// Configuration for a registered service handling GDPR data retrieval or deletion operations.
struct DtoServiceConfigurationDTO {
    /// Extend configuration detail, required when "type" is "EXTEND"
    std::optional<models::DtoExtendConfigDTO> extend_config;
    /// Service id
    std::string id;
    /// Associated AccelByte package (e.g., foundations, online, multiplayer)
    std::optional<std::string> package;
    /// Service configuration detail, required when "type" is "SERVICE"
    std::optional<models::DtoServiceConfigDTO> service_config;
    /// Service type
    std::string type;
};
/// Paginated list of platform account closure histories for a user.
struct DtoUserPlatformAccountClosureHistoriesResponse {
    /// Array of platform account closure history records.
    std::vector<models::DtoUserPlatformAccountClosureHistory> data;
    models::ModelsPagination pagination;
};
/// Paginated list of account deletion data records.
struct ModelsListDeletionDataResponse {
    /// Deletion data records for the queried users.
    std::vector<models::ModelsDeletionData> data;
    models::ModelsPagination paging;
};
/// Paginated list of personal data records.
struct ModelsListPersonalDataResponse {
    /// Personal data records for the queried users.
    std::vector<models::ModelsPersonalData> data;
    models::ModelsPagination paging;
};
/// Paginated list of personal data request records for the current user.
struct ModelsUserPersonalDataResponse {
    /// Personal data request records for the current user.
    std::vector<models::ModelsUserPersonalData> data;
    models::ModelsPagination paging;
};
/// Request body for updating registered service configurations.
struct DtoServiceConfigurationUpdateRequest {
    /// List of service configurations to register or update.
    std::vector<models::DtoServiceConfigurationDTO> services;
};
/// Registered service configurations for the namespace.
struct DtoServicesConfigurationResponse {
    /// List of registered service configurations.
    std::vector<models::DtoServiceConfigurationDTO> services;
};

inline void from_json(nlohmann::json const& j, DtoExtendConfigDTO& o)
{
    if (j.contains("appName") && !j.at("appName").is_null())
        j.at("appName").get_to(o.app_name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, DtoExtendConfigDTO const& o)
{
    j = nlohmann::json{
        {"appName", o.app_name},
        {"namespace", o.namespace_}};
}
inline void from_json(nlohmann::json const& j, DtoFinishedDataDeletion& o)
{
    if (j.contains("failedMessage") && !j.at("failedMessage").is_null())
        o.failed_message = j.at("failedMessage").get<std::string>();
    if (j.contains("finishedDate") && !j.at("finishedDate").is_null())
        j.at("finishedDate").get_to(o.finished_date);
    if (j.contains("requestDate") && !j.at("requestDate").is_null())
        j.at("requestDate").get_to(o.request_date);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, DtoFinishedDataDeletion const& o)
{
    j = nlohmann::json{
        {"finishedDate", o.finished_date},
        {"requestDate", o.request_date},
        {"status", o.status},
        {"userId", o.user_id}};
    if (o.failed_message.has_value())
        j["failedMessage"] = o.failed_message.value();
}
inline void from_json(nlohmann::json const& j, DtoFinishedDataRequest& o)
{
    if (j.contains("dataExpirationDate") && !j.at("dataExpirationDate").is_null())
        o.data_expiration_date = j.at("dataExpirationDate").get<std::string>();
    if (j.contains("failedMessage") && !j.at("failedMessage").is_null())
        o.failed_message = j.at("failedMessage").get<std::string>();
    if (j.contains("finishedDate") && !j.at("finishedDate").is_null())
        j.at("finishedDate").get_to(o.finished_date);
    if (j.contains("requestDate") && !j.at("requestDate").is_null())
        j.at("requestDate").get_to(o.request_date);
    if (j.contains("requestId") && !j.at("requestId").is_null())
        j.at("requestId").get_to(o.request_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, DtoFinishedDataRequest const& o)
{
    j = nlohmann::json{
        {"finishedDate", o.finished_date},
        {"requestDate", o.request_date},
        {"requestId", o.request_id},
        {"status", o.status},
        {"userId", o.user_id}};
    if (o.data_expiration_date.has_value())
        j["dataExpirationDate"] = o.data_expiration_date.value();
    if (o.failed_message.has_value())
        j["failedMessage"] = o.failed_message.value();
}
inline void from_json(nlohmann::json const& j, DtoPlatformAccountClosureClientRequest& o)
{
    if (j.contains("bpCert") && !j.at("bpCert").is_null())
        o.bp_cert = j.at("bpCert").get<std::string>();
    if (j.contains("bpCertFileName") && !j.at("bpCertFileName").is_null())
        o.bp_cert_file_name = j.at("bpCertFileName").get<std::string>();
    if (j.contains("clientId") && !j.at("clientId").is_null())
        o.client_id = j.at("clientId").get<std::string>();
    if (j.contains("password") && !j.at("password").is_null())
        o.password = j.at("password").get<std::string>();
    if (j.contains("publisherKey") && !j.at("publisherKey").is_null())
        o.publisher_key = j.at("publisherKey").get<std::string>();
    if (j.contains("sandboxId") && !j.at("sandboxId").is_null())
        o.sandbox_id = j.at("sandboxId").get<std::string>();
    if (j.contains("secret") && !j.at("secret").is_null())
        o.secret = j.at("secret").get<std::string>();
}
inline void to_json(nlohmann::json& j, DtoPlatformAccountClosureClientRequest const& o)
{
    j = nlohmann::json{};
    if (o.bp_cert.has_value())
        j["bpCert"] = o.bp_cert.value();
    if (o.bp_cert_file_name.has_value())
        j["bpCertFileName"] = o.bp_cert_file_name.value();
    if (o.client_id.has_value())
        j["clientId"] = o.client_id.value();
    if (o.password.has_value())
        j["password"] = o.password.value();
    if (o.publisher_key.has_value())
        j["publisherKey"] = o.publisher_key.value();
    if (o.sandbox_id.has_value())
        j["sandboxId"] = o.sandbox_id.value();
    if (o.secret.has_value())
        j["secret"] = o.secret.value();
}
inline void from_json(nlohmann::json const& j, DtoPlatformAccountClosureClientResponse& o)
{
    if (j.contains("bpCertExpireAt") && !j.at("bpCertExpireAt").is_null())
        o.bp_cert_expire_at = j.at("bpCertExpireAt").get<int64_t>();
    if (j.contains("bpCertFileName") && !j.at("bpCertFileName").is_null())
        o.bp_cert_file_name = j.at("bpCertFileName").get<std::string>();
    if (j.contains("clientId") && !j.at("clientId").is_null())
        o.client_id = j.at("clientId").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platform") && !j.at("platform").is_null())
        j.at("platform").get_to(o.platform);
    if (j.contains("publisherKey") && !j.at("publisherKey").is_null())
        o.publisher_key = j.at("publisherKey").get<std::string>();
    if (j.contains("sandboxId") && !j.at("sandboxId").is_null())
        o.sandbox_id = j.at("sandboxId").get<std::string>();
    if (j.contains("secret") && !j.at("secret").is_null())
        o.secret = j.at("secret").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, DtoPlatformAccountClosureClientResponse const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"platform", o.platform},
        {"updatedAt", o.updated_at}};
    if (o.bp_cert_expire_at.has_value())
        j["bpCertExpireAt"] = o.bp_cert_expire_at.value();
    if (o.bp_cert_file_name.has_value())
        j["bpCertFileName"] = o.bp_cert_file_name.value();
    if (o.client_id.has_value())
        j["clientId"] = o.client_id.value();
    if (o.publisher_key.has_value())
        j["publisherKey"] = o.publisher_key.value();
    if (o.sandbox_id.has_value())
        j["sandboxId"] = o.sandbox_id.value();
    if (o.secret.has_value())
        j["secret"] = o.secret.value();
}
inline void from_json(nlohmann::json const& j, DtoPlatformAccountClosureMockRequest& o)
{
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        j.at("platformUserId").get_to(o.platform_user_id);
    if (j.contains("sandbox") && !j.at("sandbox").is_null())
        j.at("sandbox").get_to(o.sandbox);
    if (j.contains("startImmediately") && !j.at("startImmediately").is_null())
        j.at("startImmediately").get_to(o.start_immediately);
}
inline void to_json(nlohmann::json& j, DtoPlatformAccountClosureMockRequest const& o)
{
    j = nlohmann::json{
        {"platformUserId", o.platform_user_id},
        {"sandbox", o.sandbox},
        {"startImmediately", o.start_immediately}};
}
inline void from_json(nlohmann::json const& j, DtoS2SDataRequestSummary& o)
{
    if (j.contains("failedMessage") && !j.at("failedMessage").is_null())
        o.failed_message = j.at("failedMessage").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("url") && !j.at("url").is_null())
        o.url = j.at("url").get<std::string>();
}
inline void to_json(nlohmann::json& j, DtoS2SDataRequestSummary const& o)
{
    j = nlohmann::json{
        {"status", o.status}};
    if (o.failed_message.has_value())
        j["failedMessage"] = o.failed_message.value();
    if (o.url.has_value())
        j["url"] = o.url.value();
}
inline void from_json(nlohmann::json const& j, DtoServiceConfigDTO& o)
{
    if (j.contains("protocol") && !j.at("protocol").is_null())
        j.at("protocol").get_to(o.protocol);
    if (j.contains("skipAck") && !j.at("skipAck").is_null())
        o.skip_ack = j.at("skipAck").get<bool>();
    if (j.contains("url") && !j.at("url").is_null())
        o.url = j.at("url").get<std::string>();
}
inline void to_json(nlohmann::json& j, DtoServiceConfigDTO const& o)
{
    j = nlohmann::json{
        {"protocol", o.protocol}};
    if (o.skip_ack.has_value())
        j["skipAck"] = o.skip_ack.value();
    if (o.url.has_value())
        j["url"] = o.url.value();
}
inline void from_json(nlohmann::json const& j, DtoUserPlatformAccountClosureHistory& o)
{
    if (j.contains("closedDate") && !j.at("closedDate").is_null())
        j.at("closedDate").get_to(o.closed_date);
    if (j.contains("environment") && !j.at("environment").is_null())
        j.at("environment").get_to(o.environment);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platform") && !j.at("platform").is_null())
        j.at("platform").get_to(o.platform);
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        j.at("platformUserId").get_to(o.platform_user_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, DtoUserPlatformAccountClosureHistory const& o)
{
    j = nlohmann::json{
        {"closedDate", o.closed_date},
        {"environment", o.environment},
        {"namespace", o.namespace_},
        {"platform", o.platform},
        {"platformUserId", o.platform_user_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, DtoXboxBPCertValidationRequest& o)
{
    if (j.contains("bpCert") && !j.at("bpCert").is_null())
        j.at("bpCert").get_to(o.bp_cert);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
}
inline void to_json(nlohmann::json& j, DtoXboxBPCertValidationRequest const& o)
{
    j = nlohmann::json{
        {"bpCert", o.bp_cert},
        {"password", o.password}};
}
inline void from_json(nlohmann::json const& j, DtoXboxBPCertValidationResponse& o)
{
    if (j.contains("expirationDate") && !j.at("expirationDate").is_null())
        j.at("expirationDate").get_to(o.expiration_date);
    if (j.contains("expired") && !j.at("expired").is_null())
        j.at("expired").get_to(o.expired);
}
inline void to_json(nlohmann::json& j, DtoXboxBPCertValidationResponse const& o)
{
    j = nlohmann::json{
        {"expirationDate", o.expiration_date},
        {"expired", o.expired}};
}
inline void from_json(nlohmann::json const& j, ModelsDataRetrievalResponse& o)
{
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        j.at("Namespace").get_to(o.namespace_);
    if (j.contains("RequestDate") && !j.at("RequestDate").is_null())
        j.at("RequestDate").get_to(o.request_date);
    if (j.contains("UserID") && !j.at("UserID").is_null())
        j.at("UserID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsDataRetrievalResponse const& o)
{
    j = nlohmann::json{
        {"Namespace", o.namespace_},
        {"RequestDate", o.request_date},
        {"UserID", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsDeletionData& o)
{
    if (j.contains("DisplayName") && !j.at("DisplayName").is_null())
        j.at("DisplayName").get_to(o.display_name);
    if (j.contains("RequestDate") && !j.at("RequestDate").is_null())
        j.at("RequestDate").get_to(o.request_date);
    if (j.contains("Status") && !j.at("Status").is_null())
        j.at("Status").get_to(o.status);
    if (j.contains("UniqueDisplayName") && !j.at("UniqueDisplayName").is_null())
        j.at("UniqueDisplayName").get_to(o.unique_display_name);
    if (j.contains("UserID") && !j.at("UserID").is_null())
        j.at("UserID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsDeletionData const& o)
{
    j = nlohmann::json{
        {"DisplayName", o.display_name},
        {"RequestDate", o.request_date},
        {"Status", o.status},
        {"UniqueDisplayName", o.unique_display_name},
        {"UserID", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsDeletionStatus& o)
{
    if (j.contains("DeletionDate") && !j.at("DeletionDate").is_null())
        j.at("DeletionDate").get_to(o.deletion_date);
    if (j.contains("DeletionStatus") && !j.at("DeletionStatus").is_null())
        j.at("DeletionStatus").get_to(o.deletion_status);
    if (j.contains("DisplayName") && !j.at("DisplayName").is_null())
        j.at("DisplayName").get_to(o.display_name);
    if (j.contains("ExecutionDate") && !j.at("ExecutionDate").is_null())
        o.execution_date = j.at("ExecutionDate").get<std::string>();
    if (j.contains("Status") && !j.at("Status").is_null())
        j.at("Status").get_to(o.status);
    if (j.contains("UserID") && !j.at("UserID").is_null())
        j.at("UserID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsDeletionStatus const& o)
{
    j = nlohmann::json{
        {"DeletionDate", o.deletion_date},
        {"DeletionStatus", o.deletion_status},
        {"DisplayName", o.display_name},
        {"Status", o.status},
        {"UserID", o.user_id}};
    if (o.execution_date.has_value())
        j["ExecutionDate"] = o.execution_date.value();
}
inline void from_json(nlohmann::json const& j, ModelsPagination& o)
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
inline void to_json(nlohmann::json& j, ModelsPagination const& o)
{
    j = nlohmann::json{
        {"First", o.first},
        {"Last", o.last},
        {"Next", o.next},
        {"Previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsPersonalData& o)
{
    if (j.contains("DataExpirationDate") && !j.at("DataExpirationDate").is_null())
        j.at("DataExpirationDate").get_to(o.data_expiration_date);
    if (j.contains("DisplayName") && !j.at("DisplayName").is_null())
        j.at("DisplayName").get_to(o.display_name);
    if (j.contains("RequestDate") && !j.at("RequestDate").is_null())
        j.at("RequestDate").get_to(o.request_date);
    if (j.contains("ServiceErrors") && !j.at("ServiceErrors").is_null())
        j.at("ServiceErrors").get_to(o.service_errors);
    if (j.contains("ServiceStatuses") && !j.at("ServiceStatuses").is_null())
        j.at("ServiceStatuses").get_to(o.service_statuses);
    if (j.contains("Status") && !j.at("Status").is_null())
        j.at("Status").get_to(o.status);
    if (j.contains("UserID") && !j.at("UserID").is_null())
        j.at("UserID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsPersonalData const& o)
{
    j = nlohmann::json{
        {"DataExpirationDate", o.data_expiration_date},
        {"DisplayName", o.display_name},
        {"RequestDate", o.request_date},
        {"ServiceErrors", o.service_errors},
        {"ServiceStatuses", o.service_statuses},
        {"Status", o.status},
        {"UserID", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsRequestDeleteResponse& o)
{
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        j.at("Namespace").get_to(o.namespace_);
    if (j.contains("UserID") && !j.at("UserID").is_null())
        j.at("UserID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsRequestDeleteResponse const& o)
{
    j = nlohmann::json{
        {"Namespace", o.namespace_},
        {"UserID", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsS2SDataRetrievalResponse& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("requestDate") && !j.at("requestDate").is_null())
        j.at("requestDate").get_to(o.request_date);
    if (j.contains("requestId") && !j.at("requestId").is_null())
        j.at("requestId").get_to(o.request_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsS2SDataRetrievalResponse const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"requestDate", o.request_date},
        {"requestId", o.request_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsS2SRequestDeleteResponse& o)
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsS2SRequestDeleteResponse const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsS2SUserDataURL& o)
{
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ModelsS2SUserDataURL const& o)
{
    j = nlohmann::json{
        {"url", o.url}};
}
inline void from_json(nlohmann::json const& j, ModelsUserDataURL& o)
{
    if (j.contains("URL") && !j.at("URL").is_null())
        j.at("URL").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ModelsUserDataURL const& o)
{
    j = nlohmann::json{
        {"URL", o.url}};
}
inline void from_json(nlohmann::json const& j, ModelsUserPersonalData& o)
{
    if (j.contains("DataExpirationDate") && !j.at("DataExpirationDate").is_null())
        j.at("DataExpirationDate").get_to(o.data_expiration_date);
    if (j.contains("RequestDate") && !j.at("RequestDate").is_null())
        j.at("RequestDate").get_to(o.request_date);
    if (j.contains("Status") && !j.at("Status").is_null())
        j.at("Status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelsUserPersonalData const& o)
{
    j = nlohmann::json{
        {"DataExpirationDate", o.data_expiration_date},
        {"RequestDate", o.request_date},
        {"Status", o.status}};
}
inline void from_json(nlohmann::json const& j, ResponseError& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("messageVariables") && !j.at("messageVariables").is_null())
        o.message_variables = j.at("messageVariables").get<std::map<std::string, std::string>>();
}
inline void to_json(nlohmann::json& j, ResponseError const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
    if (o.message_variables.has_value())
        j["messageVariables"] = o.message_variables.value();
}
inline void from_json(nlohmann::json const& j, DtoListFinishedDataDeletion& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, DtoListFinishedDataDeletion const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, DtoListFinishedDataRequests& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, DtoListFinishedDataRequests const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, DtoPlatformAccountClosureClientsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, DtoPlatformAccountClosureClientsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, DtoServiceConfigurationDTO& o)
{
    if (j.contains("extendConfig") && !j.at("extendConfig").is_null())
        o.extend_config = j.at("extendConfig").get<models::DtoExtendConfigDTO>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("package") && !j.at("package").is_null())
        o.package = j.at("package").get<std::string>();
    if (j.contains("serviceConfig") && !j.at("serviceConfig").is_null())
        o.service_config = j.at("serviceConfig").get<models::DtoServiceConfigDTO>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, DtoServiceConfigurationDTO const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"type", o.type}};
    if (o.extend_config.has_value())
        j["extendConfig"] = o.extend_config.value();
    if (o.package.has_value())
        j["package"] = o.package.value();
    if (o.service_config.has_value())
        j["serviceConfig"] = o.service_config.value();
}
inline void from_json(nlohmann::json const& j, DtoUserPlatformAccountClosureHistoriesResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("pagination") && !j.at("pagination").is_null())
        j.at("pagination").get_to(o.pagination);
}
inline void to_json(nlohmann::json& j, DtoUserPlatformAccountClosureHistoriesResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"pagination", o.pagination}};
}
inline void from_json(nlohmann::json const& j, ModelsListDeletionDataResponse& o)
{
    if (j.contains("Data") && !j.at("Data").is_null())
        j.at("Data").get_to(o.data);
    if (j.contains("Paging") && !j.at("Paging").is_null())
        j.at("Paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListDeletionDataResponse const& o)
{
    j = nlohmann::json{
        {"Data", o.data},
        {"Paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsListPersonalDataResponse& o)
{
    if (j.contains("Data") && !j.at("Data").is_null())
        j.at("Data").get_to(o.data);
    if (j.contains("Paging") && !j.at("Paging").is_null())
        j.at("Paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListPersonalDataResponse const& o)
{
    j = nlohmann::json{
        {"Data", o.data},
        {"Paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsUserPersonalDataResponse& o)
{
    if (j.contains("Data") && !j.at("Data").is_null())
        j.at("Data").get_to(o.data);
    if (j.contains("Paging") && !j.at("Paging").is_null())
        j.at("Paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsUserPersonalDataResponse const& o)
{
    j = nlohmann::json{
        {"Data", o.data},
        {"Paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, DtoServiceConfigurationUpdateRequest& o)
{
    if (j.contains("services") && !j.at("services").is_null())
        j.at("services").get_to(o.services);
}
inline void to_json(nlohmann::json& j, DtoServiceConfigurationUpdateRequest const& o)
{
    j = nlohmann::json{
        {"services", o.services}};
}
inline void from_json(nlohmann::json const& j, DtoServicesConfigurationResponse& o)
{
    if (j.contains("services") && !j.at("services").is_null())
        j.at("services").get_to(o.services);
}
inline void to_json(nlohmann::json& j, DtoServicesConfigurationResponse const& o)
{
    j = nlohmann::json{
        {"services", o.services}};
}

} // namespace accelbyte::gdpr::models

#endif // !ACCELBYTE_GDPR_MODELS_H_