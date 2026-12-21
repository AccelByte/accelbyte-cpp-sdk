// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_MODELS_H_
#define ACCELBYTE_CSM_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::csm::models {

struct ApimodelAppConfigV5DataItem {
    std::optional<bool> apply_mask;
    std::string config_id;
    std::string config_name;
    std::string config_type;
    std::string deployment_status;
    std::optional<std::string> description;
    bool editable;
    bool is_hidden;
    std::optional<std::string> source;
    std::string value;
};
struct ApimodelAppLogExportListItem {
    std::string created_at;
    std::optional<std::string> downloaded_at;
    std::string end_time;
    std::optional<std::string> expires_at;
    std::string export_id;
    std::optional<std::string> message;
    std::string start_time;
    std::string status;
};
struct ApimodelAppStatusProgressStep {
    std::optional<std::string> finished_at;
    std::optional<std::string> started_at;
    std::string status;
    std::optional<std::string> status_message;
    std::string step;
    int64_t step_order;
};
struct ApimodelApplyConfigItem {
    std::string name;
    std::string value;
};
struct ApimodelApplyPermissionItem {
    int32_t action;
    std::string resource;
};
/// Auto-scaling configuration specifying the target CPU usage threshold.
struct ApimodelAutoscalingRequest {
    /// Target CPU usage percentage at which the app scales up.
    int32_t target_cpu_utilization_percent;
};
/// Autoscaling configuration for the extend app.
struct ApimodelAutoscalingResponse {
    /// Target CPU usage percentage at which the app scales up.
    int32_t target_cpu_utilization_percent;
};
struct ApimodelBulkSaveNotificationSubscriberV5Item {
    std::optional<std::string> display_name;
    std::optional<std::string> email_address;
    std::map<std::string, bool> notification_type;
    std::string subscription_id;
    std::optional<std::string> user_id;
};
struct ApimodelBulkSubscribeV5Item {
    std::optional<std::string> email_address;
    std::map<std::string, bool> notification_type;
    std::optional<std::string> user_id;
};
/// CPU resource request for the extend app.
struct ApimodelCPURequest {
    /// Requested CPU allocation in millicores.
    int32_t request_cpu;
};
/// CPU resource configuration for the extend app.
struct ApimodelCPUResponse {
    /// CPU allocation limit in millicores.
    std::optional<int32_t> cpu_limit;
    /// Requested CPU allocation in millicores.
    int32_t request_cpu;
};
struct ApimodelCreateAppUIRequest {
    /// Name for the new App UI instance.
    std::string name;
};
struct ApimodelCreateDeploymentV5Request {
    std::string image_tag;
};
struct ApimodelCreateDeploymentV5Response {
    std::string deployment_id;
};
struct ApimodelCreateKeyValueCredentialRequest {
    /// Password for the new credential.
    std::string password;
    /// Username for the new credential.
    std::string username;
};
struct ApimodelCreateKeyValueCredentialResponse {
    /// Timestamp when the credential was created. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Owner of the credential.
    std::string owner;
    /// Recommended maximum age of the credential, in days, before rotation.
    int32_t recommended_max_age_days;
    /// Username for the credential.
    std::string username;
};
struct ApimodelCreateSQLDatabaseCredentialRequest {
    /// Password for the new credential.
    std::string password;
    /// Username for the new credential.
    std::string username;
};
/// Request to subscribe an app to async messaging topics.
struct ApimodelCreateSubscriptionRequest {
    /// List of topic names to subscribe to.
    std::vector<std::string> topic_names;
};
/// Request to create a new async messaging topic.
struct ApimodelCreateTopicRequest {
    /// Human-readable description of the topic.
    std::optional<std::string> description;
    /// Name of the topic to create.
    std::string topic_name;
};
struct ApimodelDeleteAppImagesV5Request {
    std::vector<std::string> image_tags;
};
/// Response returned after deleting a NoSQL resource.
struct ApimodelDeleteNoSQLResourceResponse {
    /// Name of the cloud platform hosting the resource.
    std::string platform_name;
    /// Unique identifier of the deleted resource.
    std::string resource_id;
    /// Name of the deleted resource.
    std::string resource_name;
    /// Type of the deleted resource.
    std::string resource_type;
    /// Studio namespace the resource belonged to.
    std::string studio_name;
};
struct ApimodelDeleteSQLResourceResponse {
    /// Cloud platform hosting the resource, such as AWS.
    std::string platform_name;
    /// Unique identifier for the deleted SQL resource.
    std::string resource_id;
    /// Name of the deleted SQL resource.
    std::string resource_name;
    /// Type of the deleted managed resource.
    std::string resource_type;
    /// Studio namespace the resource belonged to.
    std::string studio_name;
};
struct ApimodelDeploymentV5DataItem {
    std::optional<std::string> deleted_at;
    std::string deployment_id;
    std::string image_tag;
    std::optional<std::string> message;
    std::string status;
    std::optional<std::string> updated_at;
};
struct ApimodelGetAppImageListV5DataItemImageScanStatus {
    std::optional<std::string> description;
    std::string status;
};
struct ApimodelGetAppLogExportResponse {
    std::optional<std::string> download_url;
    std::optional<std::string> downloaded_at;
    std::string end_time;
    std::optional<std::string> expires_at;
    std::string export_id;
    std::optional<std::string> message;
    std::string start_time;
    std::string status;
};
struct ApimodelGetNotificationSubscriberStatusV5Response {
    std::optional<std::string> display_name;
    std::optional<std::string> email_address;
    int32_t max_subscription;
    std::string notification_type;
    bool subscribed;
    int32_t subscriptions_count;
    std::optional<std::string> user_id;
};
struct ApimodelIncreaseLimitFormV5Request {
    std::string client_email;
    std::optional<int32_t> preferred_limit_replica;
    std::string request_reason;
};
struct ApimodelIntegrationCredentialInfo {
    /// Timestamp when the credential was created. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Owner of the credential.
    std::string owner;
    /// Recommended maximum age of the credential, in days, before rotation.
    int32_t recommended_max_age_days;
    /// Username for the credential.
    std::string username;
};
struct ApimodelIntegrationListItem {
    /// Unique identifier for the Extend app.
    std::string app_id;
    /// Name of the Extend app.
    std::string app_name;
    /// Timestamp when the integration was created. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Game namespace the integration belongs to.
    std::string game_namespace;
    /// Unique identifier for the integration.
    std::string integration_id;
    /// Unique identifier for the integrated cluster.
    std::string resource_id;
    /// Integration scenario for the app.
    std::string scenario;
    /// Current status of the integration.
    std::string status;
    /// Human-readable message describing the current status.
    std::string status_message;
    /// Studio namespace the integration belongs to.
    std::string studio_name;
};
struct ApimodelKeyValueCredentialAcknowledgements {
    /// Whether the app accepts secure credential handling for the Key-Value integration.
    bool accept_key_value_secure_credential_handling;
};
struct ApimodelListAppsV5Request {
    std::optional<std::vector<std::string>> app_names;
    std::optional<std::vector<std::string>> app_statuses;
    std::optional<std::string> fuzzy_app_name;
    std::optional<std::string> scenario;
};
struct ApimodelListDeploymentsV5Request {
    std::optional<std::vector<std::string>> app_ids;
    std::optional<std::vector<std::string>> deployment_ids;
    std::optional<std::vector<std::string>> statuses;
};
/// Memory resource request for the extend app.
struct ApimodelMemoryRequest {
    /// Requested memory allocation in MiB.
    std::optional<int32_t> request_memory;
};
/// Memory resource configuration for the extend app.
struct ApimodelMemoryResponse {
    /// Memory allocation limit in MiB.
    std::optional<int32_t> memory_limit;
    /// Requested memory allocation in MiB.
    std::optional<int32_t> request_memory;
};
/// Extend app associated with a NoSQL resource.
struct ApimodelNoSQLAppResponse {
    /// Unique identifier of the extend app.
    std::string app_id;
    /// Name of the extend app.
    std::string app_name;
    /// Game namespace the app belongs to.
    std::string game_name;
    /// Scenario type of the extend app.
    std::string scenario;
};
struct ApimodelNoSQLDatabaseAcknowledgements {
    /// Whether the app accepts secure credential handling for the NoSQL database.
    bool accept_nosql_secure_credential_handling;
};
/// Database credential record for a NoSQL database.
struct ApimodelNoSQLDatabaseCredentialResponse {
    /// Timestamp of credential creation. Format: ISO 8601.
    std::string created_at;
    /// Identifier of the credential owner.
    std::string owner;
    int32_t recommended_max_age_days;
    /// Username for the database connection.
    std::string username;
};
/// Response returned after deleting a NoSQL database.
struct ApimodelNoSQLDatabaseDeleteResponse {
    /// Unique identifier of the deleted database.
    std::string db_id;
    /// Name of the deleted database.
    std::string db_name;
};
struct ApimodelNotificationType {
    std::string subcription_id;
    std::string type;
};
/// Pagination cursor links for navigating result pages.
struct ApimodelPaginationResponse {
    /// Cursor for the first page.
    std::optional<std::string> first;
    /// Cursor for the last page.
    std::optional<std::string> last;
    /// Cursor for the next page.
    std::optional<std::string> next;
    /// Cursor for the previous page.
    std::optional<std::string> previous;
    /// Total number of items across all pages.
    int64_t total_data;
};
struct ApimodelPermission {
    std::string action;
    std::string resource;
};
struct ApimodelPublicIAMClientResponse {
    /// OAuth client ID.
    std::string client_id;
    /// Display name of the OAuth client.
    std::string client_name;
    /// Allowed OAuth redirect URIs for the client.
    std::vector<std::string> redirect_uri_list;
};
struct ApimodelRecommendationCurrentState {
    /// Currently configured CPU limit in millicores.
    std::optional<int32_t> cpu_limit;
    /// Currently configured memory limit in MiB.
    std::optional<int32_t> memory_limit;
    /// Currently running replica count.
    std::optional<int32_t> replicas;
    /// Currently requested CPU allocation in millicores.
    int32_t request_cpu;
    /// Currently requested memory allocation in MiB.
    int32_t request_memory;
    /// Currently deployed HPA target CPU utilization percent.
    std::optional<int32_t> target_hpacpu_utilization_percent;
};
struct ApimodelRecommendationFootprint {
    /// Estimated monthly USD cost.
    double estimated_monthly_cost_usd;
    /// Estimated number of nodes needed (max of CPU-bound and memory-bound).
    int32_t estimated_node_count;
    /// Per-replica CPU footprint including sidecar overhead, in millicores.
    int32_t per_replica_cpu_millicores;
    /// Per-replica memory footprint including sidecar overhead, in MiB.
    int32_t per_replica_memory_mi_b;
    /// Replica count used for this estimate (unchanged between current and recommended).
    int32_t replicas;
};
struct ApimodelRecommendationUsage {
    /// Windowed average observed CPU usage, in millicores.
    double cpu_usage_millicores;
    /// HPA target CPU utilization percent as reported live by the metrics backend, when available.
    std::optional<int32_t> deployed_hpacpu_target_percent;
    /// Observed working-set memory usage, in MiB.
    double memory_usage_mi_b;
};
struct ApimodelRecommendationValues {
    /// Recommended memory limit, in MiB (always equal to the recommended memory request).
    int32_t memory_limit_mi_b;
    /// Recommended CPU request, in millicores.
    int32_t request_cpu_millicores;
    /// Recommended memory request, in MiB.
    int32_t request_memory_mi_b;
    /// Target HPA CPU utilization percent the CPU recommendation was computed against.
    int32_t target_hpacpu_utilization_percent;
};
/// Replica count request for the extend app.
struct ApimodelReplicaRequest {
    /// Maximum number of replicas for the app.
    std::optional<int32_t> max_replica;
    /// Minimum number of replicas for the app.
    std::optional<int32_t> min_replica;
};
/// Replica count configuration for the extend app.
struct ApimodelReplicaResponse {
    /// Current number of running replicas.
    std::optional<int32_t> current_replica;
    /// Maximum number of replicas for the app.
    std::optional<int32_t> max_replica;
    /// Minimum number of replicas for the app.
    std::optional<int32_t> min_replica;
    /// Replica count limit for the app.
    std::optional<int32_t> replica_limit;
    std::optional<int32_t> rollout_ready_replicas;
};
struct ApimodelReportResponse {
    std::string url;
};
struct ApimodelSQLAppResponse {
    /// Unique identifier for the Extend app.
    std::string app_id;
    /// Name of the Extend app.
    std::string app_name;
    /// Game the app belongs to.
    std::string game_name;
    /// Integration scenario for the app.
    std::string scenario;
};
struct ApimodelSQLDatabaseAcknowledgements {
    /// Whether the app accepts secure credential handling for the SQL database.
    bool accept_sql_secure_credential_handling;
};
struct ApimodelSQLDatabaseCredentialResponse {
    /// Timestamp when the credential was created. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Owner of the credential.
    std::string owner;
    /// Recommended maximum age of the credential, in days, before rotation.
    int32_t recommended_max_age;
    /// Username for the credential.
    std::string username;
};
struct ApimodelSQLDatabaseDeleteResponse {
    /// Unique identifier for the deleted SQL database.
    std::string db_id;
    /// Name of the deleted SQL database.
    std::string db_name;
};
struct ApimodelSaveAppConfigV5Request {
    std::optional<bool> apply_mask;
    std::string config_name;
    std::optional<std::string> description;
    std::string source;
    std::string value;
};
struct ApimodelSaveAppConfigV5Response {
    std::string config_id;
    std::string config_name;
};
struct ApimodelSaveSecretV5Request {
    std::string config_name;
    std::optional<std::string> description;
    std::string source;
    std::string value;
};
struct ApimodelSelfSubscribeNotificationV5Request {
    std::string notification_type;
};
struct ApimodelStartAppLogExportRequest {
    std::string end_time;
    std::string start_time;
};
struct ApimodelStartAppLogExportResponse {
    std::string export_id;
    std::string status;
};
struct ApimodelSubscriberItemV5Request {
    std::optional<std::string> email_address;
    std::optional<std::string> user_id;
};
struct ApimodelSubscriberItemV5Response {
    std::optional<std::string> display_name;
    std::optional<std::string> email_address;
    std::string id;
    std::optional<std::string> notification_type;
    std::optional<std::string> user_id;
};
/// Async messaging topic details.
struct ApimodelTopicResponse {
    /// Human-readable description of the topic.
    std::optional<std::string> description;
    /// Game namespace the topic belongs to.
    std::string game_name;
    /// Unique identifier of the topic.
    std::string id;
    /// Cloud region where the topic is hosted.
    std::string region;
    /// Studio namespace the topic belongs to.
    std::string studio_name;
    /// Amazon Resource Name (ARN) of the topic.
    std::string topic_arn;
    /// Fully qualified name of the messaging topic.
    std::string topic_name;
};
/// App queue subscription to an async messaging topic.
struct ApimodelTopicSubscription {
    /// Unique identifier of the extend app.
    std::string app_id;
    /// Name of the extend app.
    std::string app_name;
    /// Unique identifier of the app queue.
    std::string queue_id;
    /// Amazon Resource Name (ARN) of the subscription.
    std::string subscription_arn;
    /// Unique identifier of the subscription.
    std::string subscription_id;
    /// Timestamp when the subscription was created. Format: ISO 8601.
    std::string subscription_time;
};
struct ApimodelUpdateAppConfigV5Request {
    std::optional<bool> apply_mask;
    std::optional<std::string> description;
    std::string value;
};
struct ApimodelUpdateAppConfigV5Response {
    std::optional<bool> apply_mask;
    std::string config_id;
    std::string config_name;
    std::optional<std::string> description;
    std::optional<std::string> source;
    std::string value;
};
struct ApimodelUpdateAppV5Request {
    std::optional<std::string> description;
    std::optional<bool> enable_debug_mode;
};
struct ApimodelUpdateDebugModeRequest {
    bool enable_debug_mode;
};
struct ApimodelUpdateSecretV5Request {
    std::optional<std::string> description;
    std::string value;
};
struct CreateappparamsAutoscalingRequest {
    int32_t target_cpu_utilization_percent;
};
struct CreateappparamsCPURequest {
    int32_t request_cpu;
};
struct CreateappparamsMemoryRequest {
    std::optional<int32_t> request_memory;
};
struct CreateappparamsReplicaRequest {
    std::optional<int32_t> max_replica;
    std::optional<int32_t> min_replica;
};
struct DomainAllowedInterceptedPort {
    int32_t port;
};
struct DomainAppRedeploymentDetail {
    std::optional<std::string> message;
    std::string reason_id;
};
struct DomainDebugPod {
    std::string pod_name;
    int32_t port;
};
struct DomainExposedService {
    std::string host;
    std::string name;
    int32_t port;
};
struct DomainFinding {
    std::string affected_endpoint;
    double cvss_score;
    std::string id;
    std::string severity;
    std::string title;
};
struct DomainImageScanFinding {
    std::optional<std::string> description;
    std::string name;
    std::string severity;
    std::string uri;
};
struct DomainKeyValueClusterConfig {
    /// Maximum number of clusters allowed per studio on private cloud.
    int32_t max_cluster_per_studio_private_cloud;
    /// Maximum number of clusters allowed per studio on shared cloud.
    int32_t max_cluster_per_studio_shared_cloud;
    /// Maximum number of app integrations allowed per cluster.
    int32_t max_integration_per_cluster;
};
struct DomainKeyValueResourceConfiguration {
    /// Name for the Key-Value cluster.
    std::string cluster_name;
    /// Maximum data storage for the cluster, in gigabytes.
    int32_t max_data_storage_gb;
    /// Maximum elastic compute units (ECPU) per second for the cluster.
    int32_t max_ecpu_per_second;
    /// Name of the configuration profile applied to the cluster.
    std::string profile_name;
};
struct DomainKeyValueUpdateConfiguration {
    /// Maximum data storage for the cluster, in gigabytes.
    int32_t max_data_storage_gb;
    /// Maximum elastic compute units (ECPU) per second for the cluster.
    int32_t max_ecpu_per_second;
    /// Name of the configuration profile applied to the cluster.
    std::string profile_name;
};
struct DomainPermission {
    std::string action;
    std::optional<std::string> defined_in;
    std::string resource;
};
/// Details of an app's current release.
struct GeneratedGetAppReleaseV1Response {
    /// Unique identifier of the deployment associated with this release.
    std::optional<std::string> deployment_id;
    /// Container image tag for this release.
    std::optional<std::string> image_tag;
    /// Timestamp when this release was created. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> release_date;
};
/// Pagination cursor links for navigating result sets.
struct GeneratedPagination {
    /// URL to the first page of results.
    std::optional<std::string> first;
    /// URL to the last page of results.
    std::optional<std::string> last;
    /// URL to the next page of results.
    std::optional<std::string> next;
    /// URL to the previous page of results.
    std::optional<std::string> previous;
};
/// A service message declaration including its code, code name, section, service, and attribute placeholders.
struct LogAppMessageDeclaration {
    /// List of attribute placeholder names used in the message text.
    std::vector<std::string> attributes;
    /// Numeric code identifying the message.
    std::string code;
    /// Human-readable name for the message code.
    std::string code_name;
    /// Section or category the message belongs to.
    std::string section;
    /// Name of the service that issued the message.
    std::string service;
    /// Message text template, with placeholders for attributes.
    std::string text;
};
/// Default CPU utilization thresholds used by the autoscaling policy.
struct ModelCSMAutoscalingDefaults {
    /// Default CPU utilization target percentage for autoscaling.
    int32_t cpu_utilization_default_percent;
    /// Maximum CPU utilization percentage before scaling up.
    int32_t cpu_utilization_max_percent;
    /// Minimum CPU utilization percentage before scaling down.
    int32_t cpu_utilization_min_percent;
};
/// Capacity configuration for a NoSQL cluster, specifying minimum and maximum DCU limits and the scaling profile.
struct NosqlresourceNoSQLResourceConfiguration {
    /// Maximum database capacity units (DCU) allowed for the cluster.
    double max_dcu;
    /// Minimum database capacity units (DCU) reserved for the cluster.
    double min_dcu;
    /// Name of the capacity profile used to configure the cluster.
    std::optional<std::string> profile_name;
};
/// Connection details for accessing a NoSQL resource through an access tunnel.
struct ResourceaccesstunnelTunnelInfo {
    /// Endpoint address for the tunnel connection.
    std::string endpoint;
    /// Name identifying the tunnel.
    std::string name;
    /// Authentication token for establishing the tunnel connection.
    std::string token;
};
/// Standard error response returned when a request fails.
struct ResponseErrorResponse {
    /// Short error code or type.
    std::string error;
    /// Numeric AccelByte error code.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
    /// Additional error details or nested error information.
    std::string errors;
    /// Key-value pairs used to interpolate dynamic values into the error message.
    std::map<std::string, std::string> message_variables;
    /// Name of the error.
    std::string name;
    /// Short phrase describing the reason for the error.
    std::string reason;
};
struct SqlresourceSQLResourceConfiguration {
    /// Maximum Aurora Capacity Units (ACU) for the cluster.
    double max_acu;
    /// Minimum Aurora Capacity Units (ACU) for the cluster.
    double min_acu;
    /// Whether the cluster is deployed across multiple availability zones.
    bool multi_az;
    /// Name of the configuration profile applied to the cluster.
    std::optional<std::string> profile_name;
};
struct ApimodelGetAppStatusProgressResponse {
    std::string app_id;
    std::string app_name;
    std::string operation_id;
    std::vector<models::ApimodelAppStatusProgressStep> steps;
};
struct ApimodelBulkSaveNotificationSubscriptionV5Response {
    int32_t max_subscriptions;
    std::vector<models::ApimodelBulkSaveNotificationSubscriberV5Item> subscriptions;
};
struct ApimodelBulkSubscribeV5Request {
    std::vector<models::ApimodelBulkSubscribeV5Item> subscribers;
};
struct ApimodelGetIntegrationAppKeyValueResponse {
    /// Whether the app accepts secure credential handling for the Key-Value integration.
    bool accept_key_value_secure_credential_handling;
    /// Unique identifier for the Extend app.
    std::string app_id;
    models::ApimodelIntegrationCredentialInfo credentials;
    /// Game namespace the integration belongs to.
    std::string game_namespace;
    /// Connection hostnames for the Key-Value cluster.
    std::string hostnames;
    /// Unique identifier for the integration.
    std::string integration_id;
    /// Cloud platform hosting the cluster, such as AWS.
    std::string platform_name;
    /// Unique identifier for the Key-Value cluster.
    std::string resource_id;
    /// Current provisioning status of the Key-Value cluster.
    std::string resource_status;
    /// Current status of the integration.
    std::string status;
    /// Human-readable message describing the current status.
    std::string status_message;
};
struct ApimodelIntegrateAppKeyValueResponse {
    /// Whether the app accepts secure credential handling for the Key-Value integration.
    bool accept_key_value_secure_credential_handling;
    /// Unique identifier for the Extend app.
    std::string app_id;
    models::ApimodelIntegrationCredentialInfo credentials;
    /// Game namespace the integration belongs to.
    std::string game_namespace;
    /// Connection hostnames for the Key-Value cluster.
    std::string hostnames;
    /// Unique identifier for the integration.
    std::string integration_id;
    /// Cloud platform hosting the cluster, such as AWS.
    std::string platform_name;
    /// Unique identifier for the Key-Value cluster.
    std::string resource_id;
    /// Current provisioning status of the Key-Value cluster.
    std::string resource_status;
    /// Integration scenario for the app.
    std::string scenario;
    /// Current status of the integration.
    std::string status;
    /// Human-readable message describing the current status.
    std::string status_message;
};
struct ApimodelListIntegratedAppsKeyValueResponse {
    /// List of integrated Extend apps.
    std::vector<models::ApimodelIntegrationListItem> data;
};
struct ApimodelIntegrateAppKeyValueRequest {
    models::ApimodelKeyValueCredentialAcknowledgements acknowledgements;
    /// Password for the integration credential.
    std::string password;
    /// Unique identifier for the Key-Value cluster to integrate with.
    std::string resource_id;
    /// Username for the integration credential.
    std::string username;
};
/// Request to create a NoSQL database for an extend app.
struct ApimodelCreateNoSQLAppDatabaseRequest {
    models::ApimodelNoSQLDatabaseAcknowledgements acknowledgements;
    /// Name for the new database.
    std::string db_name;
    /// Password for the database user.
    std::string password;
    /// Username for the database user.
    std::string username;
};
/// Request to create credentials for a NoSQL database.
struct ApimodelCreateNoSQLDatabaseCredentialRequest {
    models::ApimodelNoSQLDatabaseAcknowledgements acknowledgements;
    /// Password for the database user.
    std::string password;
    /// Username for the database user.
    std::string username;
};
/// NoSQL database details for an extend app.
struct ApimodelNoSQLDatabaseResponse {
    bool accept_nosql_secure_credential_handling;
    /// Unique identifier of the extend app.
    std::string app_id;
    models::ApimodelNoSQLDatabaseCredentialResponse credentials;
    /// Unique identifier of the database.
    std::string db_id;
    /// Name of the database.
    std::string db_name;
    /// Game namespace the database belongs to.
    std::string game_namespace;
    /// List of hostnames for connecting to the database.
    std::string hostnames;
    /// Name of the cloud platform hosting the database.
    std::string platform_name;
    /// Unique identifier of the NoSQL cluster resource.
    std::string resource_id;
    /// Current state of the NoSQL cluster. Valid values: `available`, `creating`, `updating`, `starting`, `stopping`, `stopped`, `deleting`, `maintenance`, `failed`, `unknown`.
    std::string resource_status;
};
struct ApimodelGetNotificationSubscriberV5Item {
    std::optional<std::string> display_name;
    std::optional<std::string> email_address;
    std::vector<models::ApimodelNotificationType> notification_types;
    std::optional<std::string> user_id;
};
/// Paginated list of extend apps using a NoSQL resource.
struct ApimodelNoSQLAppListResponse {
    /// List of NoSQL app items.
    std::vector<models::ApimodelNoSQLAppResponse> data;
    std::optional<models::ApimodelPaginationResponse> pagination;
};
struct ApimodelEndpoint {
    std::string operation_id;
    std::optional<models::ApimodelPermission> permission;
};
struct ApimodelAppUIResponse {
    /// Unique identifier for the App UI instance.
    std::string app_ui_id;
    /// Base path under which the App UI assets are served.
    std::string asset_base_path;
    /// Timestamp when the App UI instance was created. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Version label of the currently served App UI assets.
    std::string current_file_version;
    /// Game namespace the App UI instance belongs to.
    std::string game_namespace;
    /// Name of the App UI instance.
    std::string name;
    std::optional<models::ApimodelPublicIAMClientResponse> public_iam_client;
    /// Timestamp when the App UI instance was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
struct ApimodelRecommendationImpact {
    /// Estimated footprint/cost of the app's current resource configuration.
    models::ApimodelRecommendationFootprint current;
    /// Estimated monthly USD savings from adopting the recommendation (current cost minus recommended cost).
    double estimated_monthly_savings_usd;
    /// Estimated footprint/cost of the app's recommended resource configuration.
    models::ApimodelRecommendationFootprint recommended;
};
struct ApimodelUpdateAppResourcesV5Request {
    models::ApimodelAutoscalingRequest autoscaling;
    std::optional<models::ApimodelCPURequest> cpu;
    std::optional<models::ApimodelMemoryRequest> memory;
    std::optional<models::ApimodelReplicaRequest> replica;
    std::optional<std::string> vm_sharing_configuration;
};
struct ApimodelSQLAppListResponse {
    /// List of Extend apps using the SQL cluster.
    std::vector<models::ApimodelSQLAppResponse> data;
    std::optional<models::ApimodelPaginationResponse> pagination;
};
struct ApimodelCreateSQLAppDatabaseRequest {
    models::ApimodelSQLDatabaseAcknowledgements acknowledgements;
    /// Name for the new SQL database.
    std::string db_name;
    /// Password for the database credential.
    std::string password;
    /// Username for the database credential.
    std::string username;
};
struct ApimodelSQLDatabaseResponse {
    /// Whether the app accepts secure credential handling for the SQL database.
    bool accept_sql_secure_credential_handling;
    /// Unique identifier for the Extend app.
    std::string app_id;
    models::ApimodelSQLDatabaseCredentialResponse credentials;
    /// Unique identifier for the SQL database.
    std::string db_id;
    /// Name of the SQL database.
    std::string db_name;
    /// Game namespace the database belongs to.
    std::string game_namespace;
    /// Connection hostnames for the database.
    std::string hostnames;
    /// Cloud platform hosting the database, such as AWS.
    std::string platform_name;
    /// Unique identifier for the SQL cluster hosting the database.
    std::string resource_id;
    /// Current provisioning status of the SQL cluster.
    std::string resource_status;
};
struct ApimodelSubscribeNotificationV5Request {
    std::string notification_type;
    std::vector<models::ApimodelSubscriberItemV5Request> subscribers;
};
struct ApimodelSubscribeNotificationV5Response {
    std::string notification_type;
    std::vector<models::ApimodelSubscriberItemV5Response> subscriptions;
};
/// Response containing the created topic subscriptions.
struct ApimodelCreateSubscriptionResponse {
    /// List of created topic subscription records.
    std::optional<std::vector<models::ApimodelTopicSubscription>> data;
};
/// Detailed information about an async messaging topic.
struct ApimodelTopicDetailResponse {
    /// Human-readable description of the topic.
    std::optional<std::string> description;
    /// Game namespace the topic belongs to.
    std::string game_name;
    /// Unique identifier of the topic.
    std::string id;
    /// Cloud region where the topic is hosted.
    std::string region;
    /// Studio namespace the topic belongs to.
    std::string studio_name;
    /// List of app queues subscribed to this topic.
    std::optional<std::vector<models::ApimodelTopicSubscription>> subscribers;
    /// Amazon Resource Name (ARN) of the topic.
    std::string topic_arn;
    /// Fully qualified name of the messaging topic.
    std::string topic_name;
};
struct ApimodelApplyAppConfigV5Request {
    std::optional<models::CreateappparamsAutoscalingRequest> autoscaling;
    std::optional<models::CreateappparamsCPURequest> cpu;
    std::optional<std::string> description;
    std::optional<models::CreateappparamsMemoryRequest> memory;
    std::optional<std::vector<models::ApimodelApplyPermissionItem>> permissions;
    std::optional<models::CreateappparamsReplicaRequest> replica;
    std::string scenario;
    std::optional<std::vector<models::ApimodelApplyConfigItem>> secrets;
    std::optional<std::vector<models::ApimodelApplyConfigItem>> variables;
    std::optional<std::string> vm_sharing_configuration;
};
struct ApimodelCreateAppV5Request {
    std::optional<models::CreateappparamsAutoscalingRequest> autoscaling;
    std::optional<models::CreateappparamsCPURequest> cpu;
    std::optional<std::string> description;
    std::optional<models::CreateappparamsMemoryRequest> memory;
    std::optional<models::CreateappparamsReplicaRequest> replica;
    std::string scenario;
    std::optional<std::string> vm_sharing_configuration;
};
struct DomainAppRedeploymentInfo {
    std::optional<std::vector<models::DomainAppRedeploymentDetail>> details;
    bool should_redeploy;
};
struct ApimodelAppDebugInfoResponse {
    std::vector<models::DomainAllowedInterceptedPort> allowed_intercepted_ports;
    std::string app_status;
    std::vector<models::DomainDebugPod> debug_pods;
    std::vector<models::DomainExposedService> exposed_services;
    bool is_debug_mode_enabled;
    bool is_debug_session_connected;
};
struct ApimodelGetAppImageListV5DataItemImageScanResult {
    std::map<std::string, int64_t> finding_severity_counts;
    std::vector<models::DomainImageScanFinding> findings;
};
struct ApimodelKeyValueResourceResponse {
    /// Name of the Key-Value cluster.
    std::string cluster_name;
    models::DomainKeyValueResourceConfiguration configuration;
    /// Key-Value engine backing the cluster, such as Valkey.
    std::string engine;
    /// Connection hostnames for the cluster.
    std::string hostnames;
    /// Timestamp when the cluster credentials were last rotated. Format: ISO 8601 (RFC 3339).
    std::string last_rotated_at;
    /// Cloud platform hosting the cluster, such as AWS.
    std::string platform_name;
    /// Cloud region where the cluster is provisioned.
    std::string region;
    /// Unique identifier for the Key-Value cluster.
    std::string resource_id;
    /// Name of the provisioned resource.
    std::string resource_name;
    /// Type of managed resource.
    std::string resource_type;
    /// Current provisioning status of the cluster.
    std::string status;
    /// Human-readable message describing the current status.
    std::string status_message;
    /// Studio namespace the cluster belongs to.
    std::string studio_name;
};
struct DomainEndpoint {
    std::string method;
    std::string operation_id;
    std::string path;
    std::optional<models::DomainPermission> permission;
    std::optional<bool> require_authentication;
};
struct ApimodelGetListOfAppConfigsV5Response {
    std::vector<models::ApimodelAppConfigV5DataItem> data;
    std::optional<models::GeneratedPagination> paging;
};
struct ApimodelListAppLogExportResponse {
    std::vector<models::ApimodelAppLogExportListItem> exports;
    std::optional<models::GeneratedPagination> paging;
};
struct ApimodelListDeploymentsV5Response {
    std::vector<models::ApimodelDeploymentV5DataItem> data;
    std::optional<models::GeneratedPagination> paging;
};
struct ApimodelCSMAppLimitsV5Response {
    models::ModelCSMAutoscalingDefaults autoscaling;
    int32_t extend_app_cpu_limit;
    int32_t extend_app_event_handler_cpu_limit;
    int32_t extend_app_event_handler_memory_limit;
    int32_t extend_app_memory_limit;
    int32_t extend_app_replica_limit;
    int32_t extend_app_service_extension_cpu_limit;
    int32_t extend_app_service_extension_memory_limit;
    int32_t extend_appe_event_handler_memory_limit;
    int32_t max_subscriber_count;
};
/// Details of a NoSQL cluster resource.
struct ApimodelNoSQLResourceResponse {
    std::optional<models::NosqlresourceNoSQLResourceConfiguration> configuration;
    std::optional<std::string> engine_version;
    /// List of hostnames for connecting to the cluster.
    std::optional<std::string> hostnames;
    /// Timestamp of the last credential rotation. Format: ISO 8601.
    std::optional<std::string> last_rotated_at;
    /// Name of the cloud platform hosting the cluster.
    std::string platform_name;
    /// Cloud region where the cluster is deployed.
    std::optional<std::string> region;
    /// Unique identifier of the cluster resource.
    std::string resource_id;
    /// Name of the cluster resource.
    std::string resource_name;
    /// Type of NoSQL resource.
    std::string resource_type;
    /// Current state of the cluster. Valid values: `available`, `creating`, `updating`, `starting`, `stopping`, `stopped`, `deleting`, `maintenance`, `failed`, `unknown`.
    std::string status;
    /// Studio namespace that owns the cluster.
    std::string studio_name;
    std::optional<bool> tls_enabled;
};
/// Response containing tunnel connection details for a NoSQL resource.
struct ApimodelTunnelInfoResponse {
    models::ResourceaccesstunnelTunnelInfo tunnel;
};
struct ApimodelSQLResourceResponse {
    std::optional<models::SqlresourceSQLResourceConfiguration> configuration;
    /// Database engine version used by the cluster.
    std::optional<std::string> engine_version;
    /// Connection hostnames for the cluster.
    std::optional<std::string> hostnames;
    /// Timestamp when the cluster credentials were last rotated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> last_rotated_at;
    /// Cloud platform hosting the cluster, such as AWS.
    std::string platform_name;
    /// Cloud region where the cluster is provisioned.
    std::optional<std::string> region;
    /// Unique identifier for the SQL cluster.
    std::string resource_id;
    /// Name of the provisioned resource.
    std::string resource_name;
    /// Type of managed resource.
    std::string resource_type;
    /// Current provisioning status of the cluster.
    std::string status;
    /// Studio namespace the cluster belongs to.
    std::string studio_name;
};
struct ApimodelGetNotificationSubscriberListV5Response {
    int32_t max_subscriptions;
    std::vector<models::ApimodelGetNotificationSubscriberV5Item> subscriptions;
};
struct ApimodelCreatePentestRequestBody {
    std::string app_name;
    std::vector<models::ApimodelEndpoint> endpoints;
};
struct ApimodelListAppUIResponse {
    /// List of App UI instances.
    std::vector<models::ApimodelAppUIResponse> data;
    models::ApimodelPaginationResponse pagination;
};
struct ApimodelUploadFileResponse {
    models::ApimodelAppUIResponse app_ui;
};
struct ApimodelAppResourceRecommendationV5Response {
    /// Confidence tier of the recommendation.
    std::string confidence;
    /// The app's current, deployed resource configuration.
    models::ApimodelRecommendationCurrentState current;
    /// Single-app cost/footprint impact of adopting the recommendation.
    models::ApimodelRecommendationImpact impact;
    /// Human-readable explanation of how the recommendation was derived.
    std::vector<std::string> reasoning;
    /// The recommended CPU/memory sizing.
    models::ApimodelRecommendationValues recommendation;
    /// Observed CPU/memory usage this recommendation is based on.
    models::ApimodelRecommendationUsage usage;
    /// Human-readable warnings about data quality or clamped values, if any.
    std::vector<std::string> warnings;
};
/// Paginated list of async messaging topics.
struct ApimodelListTopicsResponse {
    /// List of topic detail items.
    std::vector<models::ApimodelTopicDetailResponse> data;
    std::optional<models::ApimodelPaginationResponse> pagination;
};
/// Extend app details, including deployment status, service URLs, and resource configuration.
struct ApimodelAppItem {
    /// Unique identifier for the app.
    std::string app_id;
    /// Name of the extend app.
    std::string app_name;
    /// ARN of the app's container image repository.
    std::optional<std::string> app_repo_arn;
    /// URL of the app's container image repository.
    std::optional<std::string> app_repo_url;
    /// Current deployment status of the app.
    std::string app_status;
    std::optional<models::ApimodelAutoscalingResponse> autoscaling;
    /// Base URL path for the app's service endpoints.
    std::optional<std::string> base_path;
    std::optional<models::ApimodelCPUResponse> cpu;
    /// Timestamp of app creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Timestamp of app deletion, if applicable. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> deleted_at;
    /// Timestamp of the most recent deployment. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> deployment_created_at;
    /// Unique identifier of the most recent deployment.
    std::optional<std::string> deployment_id;
    /// Image tag used in the most recent deployment.
    std::optional<std::string> deployment_image_tag;
    /// Optional description of the app.
    std::optional<std::string> description;
    bool enable_debug_mode;
    /// Name of the game namespace the app belongs to.
    std::string game_name;
    /// Whether the running deployment reflects the latest resource configuration.
    bool is_resource_applied;
    std::optional<models::ApimodelMemoryResponse> memory;
    /// Status message with details about the current app state.
    std::optional<std::string> message;
    std::optional<models::DomainAppRedeploymentInfo> redeployment_info;
    std::optional<models::ApimodelReplicaResponse> replica;
    /// Extension scenario type for the app. Valid values: `function-override`, `service-extension`, `event-handler`.
    std::string scenario;
    /// Publicly accessible URL of the app's service.
    std::optional<std::string> service_public_url;
    /// Internal service URL for the app.
    std::optional<std::string> service_url;
    /// Timestamp when the app was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// VM sharing configuration applied to the app.
    std::string vm_sharing_configuration;
};
struct ApimodelGetAppImageListV5DataItem {
    bool is_active;
    std::string image_digest;
    std::optional<models::ApimodelGetAppImageListV5DataItemImageScanResult> image_scan_result;
    std::optional<models::ApimodelGetAppImageListV5DataItemImageScanStatus> image_scan_status;
    std::string image_tag;
    int64_t size;
    std::optional<std::string> updated_at;
};
struct ApimodelKeyValueResourceListResponse {
    /// List of Key-Value clusters.
    std::vector<models::ApimodelKeyValueResourceResponse> data;
};
struct DomainEndpointInfoResult {
    std::vector<models::DomainEndpoint> endpoints;
    bool has_api_spec;
    bool has_grpc_reflection;
    bool is_app_running;
    int32_t maximum_selectable_endpoints;
};
struct DomainEngagement {
    std::optional<std::string> created_at;
    std::optional<std::vector<models::DomainEndpoint>> endpoints;
    int64_t engagement_id;
    std::optional<std::vector<std::string>> errors;
    std::optional<std::vector<models::DomainFinding>> findings;
    std::string original_status;
    std::string status;
    std::string target_app;
    std::string target_app_version;
    std::string target_namespace;
    std::optional<int32_t> test_case_count;
};
struct ApimodelListAppsV5Response {
    std::vector<models::ApimodelAppItem> data;
    std::optional<models::GeneratedPagination> paging;
};
struct ApimodelGetAppImageListV5Response {
    std::vector<models::ApimodelGetAppImageListV5DataItem> data;
    std::optional<models::GeneratedPagination> paging;
    std::string vulnerability_status;
};
struct ApimodelPentestingListResponse {
    std::vector<models::DomainEngagement> pentestings;
};

inline void from_json(nlohmann::json const& j, ApimodelAppConfigV5DataItem& o)
{
    if (j.contains("applyMask") && !j.at("applyMask").is_null())
        o.apply_mask = j.at("applyMask").get<bool>();
    if (j.contains("configId") && !j.at("configId").is_null())
        j.at("configId").get_to(o.config_id);
    if (j.contains("configName") && !j.at("configName").is_null())
        j.at("configName").get_to(o.config_name);
    if (j.contains("configType") && !j.at("configType").is_null())
        j.at("configType").get_to(o.config_type);
    if (j.contains("deploymentStatus") && !j.at("deploymentStatus").is_null())
        j.at("deploymentStatus").get_to(o.deployment_status);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("editable") && !j.at("editable").is_null())
        j.at("editable").get_to(o.editable);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        j.at("isHidden").get_to(o.is_hidden);
    if (j.contains("source") && !j.at("source").is_null())
        o.source = j.at("source").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ApimodelAppConfigV5DataItem const& o)
{
    j = nlohmann::json{
        {"configId", o.config_id},
        {"configName", o.config_name},
        {"configType", o.config_type},
        {"deploymentStatus", o.deployment_status},
        {"editable", o.editable},
        {"isHidden", o.is_hidden},
        {"value", o.value}};
    if (o.apply_mask.has_value())
        j["applyMask"] = o.apply_mask.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.source.has_value())
        j["source"] = o.source.value();
}
inline void from_json(nlohmann::json const& j, ApimodelAppLogExportListItem& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("downloadedAt") && !j.at("downloadedAt").is_null())
        o.downloaded_at = j.at("downloadedAt").get<std::string>();
    if (j.contains("endTime") && !j.at("endTime").is_null())
        j.at("endTime").get_to(o.end_time);
    if (j.contains("expiresAt") && !j.at("expiresAt").is_null())
        o.expires_at = j.at("expiresAt").get<std::string>();
    if (j.contains("exportId") && !j.at("exportId").is_null())
        j.at("exportId").get_to(o.export_id);
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApimodelAppLogExportListItem const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"endTime", o.end_time},
        {"exportId", o.export_id},
        {"startTime", o.start_time},
        {"status", o.status}};
    if (o.downloaded_at.has_value())
        j["downloadedAt"] = o.downloaded_at.value();
    if (o.expires_at.has_value())
        j["expiresAt"] = o.expires_at.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
}
inline void from_json(nlohmann::json const& j, ApimodelAppStatusProgressStep& o)
{
    if (j.contains("finished_at") && !j.at("finished_at").is_null())
        o.finished_at = j.at("finished_at").get<std::string>();
    if (j.contains("started_at") && !j.at("started_at").is_null())
        o.started_at = j.at("started_at").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("status_message") && !j.at("status_message").is_null())
        o.status_message = j.at("status_message").get<std::string>();
    if (j.contains("step") && !j.at("step").is_null())
        j.at("step").get_to(o.step);
    if (j.contains("step_order") && !j.at("step_order").is_null())
        j.at("step_order").get_to(o.step_order);
}
inline void to_json(nlohmann::json& j, ApimodelAppStatusProgressStep const& o)
{
    j = nlohmann::json{
        {"status", o.status},
        {"step", o.step},
        {"step_order", o.step_order}};
    if (o.finished_at.has_value())
        j["finished_at"] = o.finished_at.value();
    if (o.started_at.has_value())
        j["started_at"] = o.started_at.value();
    if (o.status_message.has_value())
        j["status_message"] = o.status_message.value();
}
inline void from_json(nlohmann::json const& j, ApimodelApplyConfigItem& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ApimodelApplyConfigItem const& o)
{
    j = nlohmann::json{
        {"name", o.name},
        {"value", o.value}};
}
inline void from_json(nlohmann::json const& j, ApimodelApplyPermissionItem& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
}
inline void to_json(nlohmann::json& j, ApimodelApplyPermissionItem const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resource", o.resource}};
}
inline void from_json(nlohmann::json const& j, ApimodelAutoscalingRequest& o)
{
    if (j.contains("targetCPUUtilizationPercent") && !j.at("targetCPUUtilizationPercent").is_null())
        j.at("targetCPUUtilizationPercent").get_to(o.target_cpu_utilization_percent);
}
inline void to_json(nlohmann::json& j, ApimodelAutoscalingRequest const& o)
{
    j = nlohmann::json{
        {"targetCPUUtilizationPercent", o.target_cpu_utilization_percent}};
}
inline void from_json(nlohmann::json const& j, ApimodelAutoscalingResponse& o)
{
    if (j.contains("targetCPUUtilizationPercent") && !j.at("targetCPUUtilizationPercent").is_null())
        j.at("targetCPUUtilizationPercent").get_to(o.target_cpu_utilization_percent);
}
inline void to_json(nlohmann::json& j, ApimodelAutoscalingResponse const& o)
{
    j = nlohmann::json{
        {"targetCPUUtilizationPercent", o.target_cpu_utilization_percent}};
}
inline void from_json(nlohmann::json const& j, ApimodelBulkSaveNotificationSubscriberV5Item& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("notificationType") && !j.at("notificationType").is_null())
        j.at("notificationType").get_to(o.notification_type);
    if (j.contains("subscriptionId") && !j.at("subscriptionId").is_null())
        j.at("subscriptionId").get_to(o.subscription_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelBulkSaveNotificationSubscriberV5Item const& o)
{
    j = nlohmann::json{
        {"notificationType", o.notification_type},
        {"subscriptionId", o.subscription_id}};
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelBulkSubscribeV5Item& o)
{
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("notificationType") && !j.at("notificationType").is_null())
        j.at("notificationType").get_to(o.notification_type);
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelBulkSubscribeV5Item const& o)
{
    j = nlohmann::json{
        {"notificationType", o.notification_type}};
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelCPURequest& o)
{
    if (j.contains("requestCPU") && !j.at("requestCPU").is_null())
        j.at("requestCPU").get_to(o.request_cpu);
}
inline void to_json(nlohmann::json& j, ApimodelCPURequest const& o)
{
    j = nlohmann::json{
        {"requestCPU", o.request_cpu}};
}
inline void from_json(nlohmann::json const& j, ApimodelCPUResponse& o)
{
    if (j.contains("cpuLimit") && !j.at("cpuLimit").is_null())
        o.cpu_limit = j.at("cpuLimit").get<int32_t>();
    if (j.contains("requestCPU") && !j.at("requestCPU").is_null())
        j.at("requestCPU").get_to(o.request_cpu);
}
inline void to_json(nlohmann::json& j, ApimodelCPUResponse const& o)
{
    j = nlohmann::json{
        {"requestCPU", o.request_cpu}};
    if (o.cpu_limit.has_value())
        j["cpuLimit"] = o.cpu_limit.value();
}
inline void from_json(nlohmann::json const& j, ApimodelCreateAppUIRequest& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApimodelCreateAppUIRequest const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateDeploymentV5Request& o)
{
    if (j.contains("imageTag") && !j.at("imageTag").is_null())
        j.at("imageTag").get_to(o.image_tag);
}
inline void to_json(nlohmann::json& j, ApimodelCreateDeploymentV5Request const& o)
{
    j = nlohmann::json{
        {"imageTag", o.image_tag}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateDeploymentV5Response& o)
{
    if (j.contains("deploymentId") && !j.at("deploymentId").is_null())
        j.at("deploymentId").get_to(o.deployment_id);
}
inline void to_json(nlohmann::json& j, ApimodelCreateDeploymentV5Response const& o)
{
    j = nlohmann::json{
        {"deploymentId", o.deployment_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateKeyValueCredentialRequest& o)
{
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelCreateKeyValueCredentialRequest const& o)
{
    j = nlohmann::json{
        {"password", o.password},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateKeyValueCredentialResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("owner") && !j.at("owner").is_null())
        j.at("owner").get_to(o.owner);
    if (j.contains("recommendedMaxAgeDays") && !j.at("recommendedMaxAgeDays").is_null())
        j.at("recommendedMaxAgeDays").get_to(o.recommended_max_age_days);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelCreateKeyValueCredentialResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"owner", o.owner},
        {"recommendedMaxAgeDays", o.recommended_max_age_days},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateSQLDatabaseCredentialRequest& o)
{
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelCreateSQLDatabaseCredentialRequest const& o)
{
    j = nlohmann::json{
        {"password", o.password},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateSubscriptionRequest& o)
{
    if (j.contains("topicNames") && !j.at("topicNames").is_null())
        j.at("topicNames").get_to(o.topic_names);
}
inline void to_json(nlohmann::json& j, ApimodelCreateSubscriptionRequest const& o)
{
    j = nlohmann::json{
        {"topicNames", o.topic_names}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateTopicRequest& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("topicName") && !j.at("topicName").is_null())
        j.at("topicName").get_to(o.topic_name);
}
inline void to_json(nlohmann::json& j, ApimodelCreateTopicRequest const& o)
{
    j = nlohmann::json{
        {"topicName", o.topic_name}};
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, ApimodelDeleteAppImagesV5Request& o)
{
    if (j.contains("imageTags") && !j.at("imageTags").is_null())
        j.at("imageTags").get_to(o.image_tags);
}
inline void to_json(nlohmann::json& j, ApimodelDeleteAppImagesV5Request const& o)
{
    j = nlohmann::json{
        {"imageTags", o.image_tags}};
}
inline void from_json(nlohmann::json const& j, ApimodelDeleteNoSQLResourceResponse& o)
{
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("resourceName") && !j.at("resourceName").is_null())
        j.at("resourceName").get_to(o.resource_name);
    if (j.contains("resourceType") && !j.at("resourceType").is_null())
        j.at("resourceType").get_to(o.resource_type);
    if (j.contains("studioName") && !j.at("studioName").is_null())
        j.at("studioName").get_to(o.studio_name);
}
inline void to_json(nlohmann::json& j, ApimodelDeleteNoSQLResourceResponse const& o)
{
    j = nlohmann::json{
        {"platformName", o.platform_name},
        {"resourceId", o.resource_id},
        {"resourceName", o.resource_name},
        {"resourceType", o.resource_type},
        {"studioName", o.studio_name}};
}
inline void from_json(nlohmann::json const& j, ApimodelDeleteSQLResourceResponse& o)
{
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("resourceName") && !j.at("resourceName").is_null())
        j.at("resourceName").get_to(o.resource_name);
    if (j.contains("resourceType") && !j.at("resourceType").is_null())
        j.at("resourceType").get_to(o.resource_type);
    if (j.contains("studioName") && !j.at("studioName").is_null())
        j.at("studioName").get_to(o.studio_name);
}
inline void to_json(nlohmann::json& j, ApimodelDeleteSQLResourceResponse const& o)
{
    j = nlohmann::json{
        {"platformName", o.platform_name},
        {"resourceId", o.resource_id},
        {"resourceName", o.resource_name},
        {"resourceType", o.resource_type},
        {"studioName", o.studio_name}};
}
inline void from_json(nlohmann::json const& j, ApimodelDeploymentV5DataItem& o)
{
    if (j.contains("deletedAt") && !j.at("deletedAt").is_null())
        o.deleted_at = j.at("deletedAt").get<std::string>();
    if (j.contains("deploymentId") && !j.at("deploymentId").is_null())
        j.at("deploymentId").get_to(o.deployment_id);
    if (j.contains("imageTag") && !j.at("imageTag").is_null())
        j.at("imageTag").get_to(o.image_tag);
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelDeploymentV5DataItem const& o)
{
    j = nlohmann::json{
        {"deploymentId", o.deployment_id},
        {"imageTag", o.image_tag},
        {"status", o.status}};
    if (o.deleted_at.has_value())
        j["deletedAt"] = o.deleted_at.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, ApimodelGetAppImageListV5DataItemImageScanStatus& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApimodelGetAppImageListV5DataItemImageScanStatus const& o)
{
    j = nlohmann::json{
        {"status", o.status}};
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, ApimodelGetAppLogExportResponse& o)
{
    if (j.contains("downloadUrl") && !j.at("downloadUrl").is_null())
        o.download_url = j.at("downloadUrl").get<std::string>();
    if (j.contains("downloadedAt") && !j.at("downloadedAt").is_null())
        o.downloaded_at = j.at("downloadedAt").get<std::string>();
    if (j.contains("endTime") && !j.at("endTime").is_null())
        j.at("endTime").get_to(o.end_time);
    if (j.contains("expiresAt") && !j.at("expiresAt").is_null())
        o.expires_at = j.at("expiresAt").get<std::string>();
    if (j.contains("exportId") && !j.at("exportId").is_null())
        j.at("exportId").get_to(o.export_id);
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApimodelGetAppLogExportResponse const& o)
{
    j = nlohmann::json{
        {"endTime", o.end_time},
        {"exportId", o.export_id},
        {"startTime", o.start_time},
        {"status", o.status}};
    if (o.download_url.has_value())
        j["downloadUrl"] = o.download_url.value();
    if (o.downloaded_at.has_value())
        j["downloadedAt"] = o.downloaded_at.value();
    if (o.expires_at.has_value())
        j["expiresAt"] = o.expires_at.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
}
inline void from_json(nlohmann::json const& j, ApimodelGetNotificationSubscriberStatusV5Response& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("maxSubscription") && !j.at("maxSubscription").is_null())
        j.at("maxSubscription").get_to(o.max_subscription);
    if (j.contains("notificationType") && !j.at("notificationType").is_null())
        j.at("notificationType").get_to(o.notification_type);
    if (j.contains("subscribed") && !j.at("subscribed").is_null())
        j.at("subscribed").get_to(o.subscribed);
    if (j.contains("subscriptionsCount") && !j.at("subscriptionsCount").is_null())
        j.at("subscriptionsCount").get_to(o.subscriptions_count);
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelGetNotificationSubscriberStatusV5Response const& o)
{
    j = nlohmann::json{
        {"maxSubscription", o.max_subscription},
        {"notificationType", o.notification_type},
        {"subscribed", o.subscribed},
        {"subscriptionsCount", o.subscriptions_count}};
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelIncreaseLimitFormV5Request& o)
{
    if (j.contains("clientEmail") && !j.at("clientEmail").is_null())
        j.at("clientEmail").get_to(o.client_email);
    if (j.contains("preferredLimitReplica") && !j.at("preferredLimitReplica").is_null())
        o.preferred_limit_replica = j.at("preferredLimitReplica").get<int32_t>();
    if (j.contains("requestReason") && !j.at("requestReason").is_null())
        j.at("requestReason").get_to(o.request_reason);
}
inline void to_json(nlohmann::json& j, ApimodelIncreaseLimitFormV5Request const& o)
{
    j = nlohmann::json{
        {"clientEmail", o.client_email},
        {"requestReason", o.request_reason}};
    if (o.preferred_limit_replica.has_value())
        j["preferredLimitReplica"] = o.preferred_limit_replica.value();
}
inline void from_json(nlohmann::json const& j, ApimodelIntegrationCredentialInfo& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("owner") && !j.at("owner").is_null())
        j.at("owner").get_to(o.owner);
    if (j.contains("recommendedMaxAgeDays") && !j.at("recommendedMaxAgeDays").is_null())
        j.at("recommendedMaxAgeDays").get_to(o.recommended_max_age_days);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelIntegrationCredentialInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"owner", o.owner},
        {"recommendedMaxAgeDays", o.recommended_max_age_days},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelIntegrationListItem& o)
{
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("appName") && !j.at("appName").is_null())
        j.at("appName").get_to(o.app_name);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("gameNamespace") && !j.at("gameNamespace").is_null())
        j.at("gameNamespace").get_to(o.game_namespace);
    if (j.contains("integrationId") && !j.at("integrationId").is_null())
        j.at("integrationId").get_to(o.integration_id);
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("scenario") && !j.at("scenario").is_null())
        j.at("scenario").get_to(o.scenario);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("statusMessage") && !j.at("statusMessage").is_null())
        j.at("statusMessage").get_to(o.status_message);
    if (j.contains("studioName") && !j.at("studioName").is_null())
        j.at("studioName").get_to(o.studio_name);
}
inline void to_json(nlohmann::json& j, ApimodelIntegrationListItem const& o)
{
    j = nlohmann::json{
        {"appId", o.app_id},
        {"appName", o.app_name},
        {"createdAt", o.created_at},
        {"gameNamespace", o.game_namespace},
        {"integrationId", o.integration_id},
        {"resourceId", o.resource_id},
        {"scenario", o.scenario},
        {"status", o.status},
        {"statusMessage", o.status_message},
        {"studioName", o.studio_name}};
}
inline void from_json(nlohmann::json const& j, ApimodelKeyValueCredentialAcknowledgements& o)
{
    if (j.contains("acceptKeyValueSecureCredentialHandling") && !j.at("acceptKeyValueSecureCredentialHandling").is_null())
        j.at("acceptKeyValueSecureCredentialHandling").get_to(o.accept_key_value_secure_credential_handling);
}
inline void to_json(nlohmann::json& j, ApimodelKeyValueCredentialAcknowledgements const& o)
{
    j = nlohmann::json{
        {"acceptKeyValueSecureCredentialHandling", o.accept_key_value_secure_credential_handling}};
}
inline void from_json(nlohmann::json const& j, ApimodelListAppsV5Request& o)
{
    if (j.contains("appNames") && !j.at("appNames").is_null())
        o.app_names = j.at("appNames").get<std::vector<std::string>>();
    if (j.contains("appStatuses") && !j.at("appStatuses").is_null())
        o.app_statuses = j.at("appStatuses").get<std::vector<std::string>>();
    if (j.contains("fuzzyAppName") && !j.at("fuzzyAppName").is_null())
        o.fuzzy_app_name = j.at("fuzzyAppName").get<std::string>();
    if (j.contains("scenario") && !j.at("scenario").is_null())
        o.scenario = j.at("scenario").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelListAppsV5Request const& o)
{
    j = nlohmann::json{};
    if (o.app_names.has_value())
        j["appNames"] = o.app_names.value();
    if (o.app_statuses.has_value())
        j["appStatuses"] = o.app_statuses.value();
    if (o.fuzzy_app_name.has_value())
        j["fuzzyAppName"] = o.fuzzy_app_name.value();
    if (o.scenario.has_value())
        j["scenario"] = o.scenario.value();
}
inline void from_json(nlohmann::json const& j, ApimodelListDeploymentsV5Request& o)
{
    if (j.contains("appIds") && !j.at("appIds").is_null())
        o.app_ids = j.at("appIds").get<std::vector<std::string>>();
    if (j.contains("deploymentIds") && !j.at("deploymentIds").is_null())
        o.deployment_ids = j.at("deploymentIds").get<std::vector<std::string>>();
    if (j.contains("statuses") && !j.at("statuses").is_null())
        o.statuses = j.at("statuses").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ApimodelListDeploymentsV5Request const& o)
{
    j = nlohmann::json{};
    if (o.app_ids.has_value())
        j["appIds"] = o.app_ids.value();
    if (o.deployment_ids.has_value())
        j["deploymentIds"] = o.deployment_ids.value();
    if (o.statuses.has_value())
        j["statuses"] = o.statuses.value();
}
inline void from_json(nlohmann::json const& j, ApimodelMemoryRequest& o)
{
    if (j.contains("requestMemory") && !j.at("requestMemory").is_null())
        o.request_memory = j.at("requestMemory").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApimodelMemoryRequest const& o)
{
    j = nlohmann::json{};
    if (o.request_memory.has_value())
        j["requestMemory"] = o.request_memory.value();
}
inline void from_json(nlohmann::json const& j, ApimodelMemoryResponse& o)
{
    if (j.contains("memoryLimit") && !j.at("memoryLimit").is_null())
        o.memory_limit = j.at("memoryLimit").get<int32_t>();
    if (j.contains("requestMemory") && !j.at("requestMemory").is_null())
        o.request_memory = j.at("requestMemory").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApimodelMemoryResponse const& o)
{
    j = nlohmann::json{};
    if (o.memory_limit.has_value())
        j["memoryLimit"] = o.memory_limit.value();
    if (o.request_memory.has_value())
        j["requestMemory"] = o.request_memory.value();
}
inline void from_json(nlohmann::json const& j, ApimodelNoSQLAppResponse& o)
{
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("appName") && !j.at("appName").is_null())
        j.at("appName").get_to(o.app_name);
    if (j.contains("gameName") && !j.at("gameName").is_null())
        j.at("gameName").get_to(o.game_name);
    if (j.contains("scenario") && !j.at("scenario").is_null())
        j.at("scenario").get_to(o.scenario);
}
inline void to_json(nlohmann::json& j, ApimodelNoSQLAppResponse const& o)
{
    j = nlohmann::json{
        {"appId", o.app_id},
        {"appName", o.app_name},
        {"gameName", o.game_name},
        {"scenario", o.scenario}};
}
inline void from_json(nlohmann::json const& j, ApimodelNoSQLDatabaseAcknowledgements& o)
{
    if (j.contains("acceptNosqlSecureCredentialHandling") && !j.at("acceptNosqlSecureCredentialHandling").is_null())
        j.at("acceptNosqlSecureCredentialHandling").get_to(o.accept_nosql_secure_credential_handling);
}
inline void to_json(nlohmann::json& j, ApimodelNoSQLDatabaseAcknowledgements const& o)
{
    j = nlohmann::json{
        {"acceptNosqlSecureCredentialHandling", o.accept_nosql_secure_credential_handling}};
}
inline void from_json(nlohmann::json const& j, ApimodelNoSQLDatabaseCredentialResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("owner") && !j.at("owner").is_null())
        j.at("owner").get_to(o.owner);
    if (j.contains("recommendedMaxAgeDays") && !j.at("recommendedMaxAgeDays").is_null())
        j.at("recommendedMaxAgeDays").get_to(o.recommended_max_age_days);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelNoSQLDatabaseCredentialResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"owner", o.owner},
        {"recommendedMaxAgeDays", o.recommended_max_age_days},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelNoSQLDatabaseDeleteResponse& o)
{
    if (j.contains("dbId") && !j.at("dbId").is_null())
        j.at("dbId").get_to(o.db_id);
    if (j.contains("dbName") && !j.at("dbName").is_null())
        j.at("dbName").get_to(o.db_name);
}
inline void to_json(nlohmann::json& j, ApimodelNoSQLDatabaseDeleteResponse const& o)
{
    j = nlohmann::json{
        {"dbId", o.db_id},
        {"dbName", o.db_name}};
}
inline void from_json(nlohmann::json const& j, ApimodelNotificationType& o)
{
    if (j.contains("subcriptionID") && !j.at("subcriptionID").is_null())
        j.at("subcriptionID").get_to(o.subcription_id);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApimodelNotificationType const& o)
{
    j = nlohmann::json{
        {"subcriptionID", o.subcription_id},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ApimodelPaginationResponse& o)
{
    if (j.contains("first") && !j.at("first").is_null())
        o.first = j.at("first").get<std::string>();
    if (j.contains("last") && !j.at("last").is_null())
        o.last = j.at("last").get<std::string>();
    if (j.contains("next") && !j.at("next").is_null())
        o.next = j.at("next").get<std::string>();
    if (j.contains("previous") && !j.at("previous").is_null())
        o.previous = j.at("previous").get<std::string>();
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, ApimodelPaginationResponse const& o)
{
    j = nlohmann::json{
        {"totalData", o.total_data}};
    if (o.first.has_value())
        j["first"] = o.first.value();
    if (o.last.has_value())
        j["last"] = o.last.value();
    if (o.next.has_value())
        j["next"] = o.next.value();
    if (o.previous.has_value())
        j["previous"] = o.previous.value();
}
inline void from_json(nlohmann::json const& j, ApimodelPermission& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
}
inline void to_json(nlohmann::json& j, ApimodelPermission const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resource", o.resource}};
}
inline void from_json(nlohmann::json const& j, ApimodelPublicIAMClientResponse& o)
{
    if (j.contains("clientId") && !j.at("clientId").is_null())
        j.at("clientId").get_to(o.client_id);
    if (j.contains("clientName") && !j.at("clientName").is_null())
        j.at("clientName").get_to(o.client_name);
    if (j.contains("redirectUriList") && !j.at("redirectUriList").is_null())
        j.at("redirectUriList").get_to(o.redirect_uri_list);
}
inline void to_json(nlohmann::json& j, ApimodelPublicIAMClientResponse const& o)
{
    j = nlohmann::json{
        {"clientId", o.client_id},
        {"clientName", o.client_name},
        {"redirectUriList", o.redirect_uri_list}};
}
inline void from_json(nlohmann::json const& j, ApimodelRecommendationCurrentState& o)
{
    if (j.contains("cpuLimit") && !j.at("cpuLimit").is_null())
        o.cpu_limit = j.at("cpuLimit").get<int32_t>();
    if (j.contains("memoryLimit") && !j.at("memoryLimit").is_null())
        o.memory_limit = j.at("memoryLimit").get<int32_t>();
    if (j.contains("replicas") && !j.at("replicas").is_null())
        o.replicas = j.at("replicas").get<int32_t>();
    if (j.contains("requestCPU") && !j.at("requestCPU").is_null())
        j.at("requestCPU").get_to(o.request_cpu);
    if (j.contains("requestMemory") && !j.at("requestMemory").is_null())
        j.at("requestMemory").get_to(o.request_memory);
    if (j.contains("targetHPACPUUtilizationPercent") && !j.at("targetHPACPUUtilizationPercent").is_null())
        o.target_hpacpu_utilization_percent = j.at("targetHPACPUUtilizationPercent").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApimodelRecommendationCurrentState const& o)
{
    j = nlohmann::json{
        {"requestCPU", o.request_cpu},
        {"requestMemory", o.request_memory}};
    if (o.cpu_limit.has_value())
        j["cpuLimit"] = o.cpu_limit.value();
    if (o.memory_limit.has_value())
        j["memoryLimit"] = o.memory_limit.value();
    if (o.replicas.has_value())
        j["replicas"] = o.replicas.value();
    if (o.target_hpacpu_utilization_percent.has_value())
        j["targetHPACPUUtilizationPercent"] = o.target_hpacpu_utilization_percent.value();
}
inline void from_json(nlohmann::json const& j, ApimodelRecommendationFootprint& o)
{
    if (j.contains("estimatedMonthlyCostUsd") && !j.at("estimatedMonthlyCostUsd").is_null())
        j.at("estimatedMonthlyCostUsd").get_to(o.estimated_monthly_cost_usd);
    if (j.contains("estimatedNodeCount") && !j.at("estimatedNodeCount").is_null())
        j.at("estimatedNodeCount").get_to(o.estimated_node_count);
    if (j.contains("perReplicaCPUMillicores") && !j.at("perReplicaCPUMillicores").is_null())
        j.at("perReplicaCPUMillicores").get_to(o.per_replica_cpu_millicores);
    if (j.contains("perReplicaMemoryMiB") && !j.at("perReplicaMemoryMiB").is_null())
        j.at("perReplicaMemoryMiB").get_to(o.per_replica_memory_mi_b);
    if (j.contains("replicas") && !j.at("replicas").is_null())
        j.at("replicas").get_to(o.replicas);
}
inline void to_json(nlohmann::json& j, ApimodelRecommendationFootprint const& o)
{
    j = nlohmann::json{
        {"estimatedMonthlyCostUsd", o.estimated_monthly_cost_usd},
        {"estimatedNodeCount", o.estimated_node_count},
        {"perReplicaCPUMillicores", o.per_replica_cpu_millicores},
        {"perReplicaMemoryMiB", o.per_replica_memory_mi_b},
        {"replicas", o.replicas}};
}
inline void from_json(nlohmann::json const& j, ApimodelRecommendationUsage& o)
{
    if (j.contains("cpuUsageMillicores") && !j.at("cpuUsageMillicores").is_null())
        j.at("cpuUsageMillicores").get_to(o.cpu_usage_millicores);
    if (j.contains("deployedHPACPUTargetPercent") && !j.at("deployedHPACPUTargetPercent").is_null())
        o.deployed_hpacpu_target_percent = j.at("deployedHPACPUTargetPercent").get<int32_t>();
    if (j.contains("memoryUsageMiB") && !j.at("memoryUsageMiB").is_null())
        j.at("memoryUsageMiB").get_to(o.memory_usage_mi_b);
}
inline void to_json(nlohmann::json& j, ApimodelRecommendationUsage const& o)
{
    j = nlohmann::json{
        {"cpuUsageMillicores", o.cpu_usage_millicores},
        {"memoryUsageMiB", o.memory_usage_mi_b}};
    if (o.deployed_hpacpu_target_percent.has_value())
        j["deployedHPACPUTargetPercent"] = o.deployed_hpacpu_target_percent.value();
}
inline void from_json(nlohmann::json const& j, ApimodelRecommendationValues& o)
{
    if (j.contains("memoryLimitMiB") && !j.at("memoryLimitMiB").is_null())
        j.at("memoryLimitMiB").get_to(o.memory_limit_mi_b);
    if (j.contains("requestCPUMillicores") && !j.at("requestCPUMillicores").is_null())
        j.at("requestCPUMillicores").get_to(o.request_cpu_millicores);
    if (j.contains("requestMemoryMiB") && !j.at("requestMemoryMiB").is_null())
        j.at("requestMemoryMiB").get_to(o.request_memory_mi_b);
    if (j.contains("targetHPACPUUtilizationPercent") && !j.at("targetHPACPUUtilizationPercent").is_null())
        j.at("targetHPACPUUtilizationPercent").get_to(o.target_hpacpu_utilization_percent);
}
inline void to_json(nlohmann::json& j, ApimodelRecommendationValues const& o)
{
    j = nlohmann::json{
        {"memoryLimitMiB", o.memory_limit_mi_b},
        {"requestCPUMillicores", o.request_cpu_millicores},
        {"requestMemoryMiB", o.request_memory_mi_b},
        {"targetHPACPUUtilizationPercent", o.target_hpacpu_utilization_percent}};
}
inline void from_json(nlohmann::json const& j, ApimodelReplicaRequest& o)
{
    if (j.contains("maxReplica") && !j.at("maxReplica").is_null())
        o.max_replica = j.at("maxReplica").get<int32_t>();
    if (j.contains("minReplica") && !j.at("minReplica").is_null())
        o.min_replica = j.at("minReplica").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApimodelReplicaRequest const& o)
{
    j = nlohmann::json{};
    if (o.max_replica.has_value())
        j["maxReplica"] = o.max_replica.value();
    if (o.min_replica.has_value())
        j["minReplica"] = o.min_replica.value();
}
inline void from_json(nlohmann::json const& j, ApimodelReplicaResponse& o)
{
    if (j.contains("currentReplica") && !j.at("currentReplica").is_null())
        o.current_replica = j.at("currentReplica").get<int32_t>();
    if (j.contains("maxReplica") && !j.at("maxReplica").is_null())
        o.max_replica = j.at("maxReplica").get<int32_t>();
    if (j.contains("minReplica") && !j.at("minReplica").is_null())
        o.min_replica = j.at("minReplica").get<int32_t>();
    if (j.contains("replicaLimit") && !j.at("replicaLimit").is_null())
        o.replica_limit = j.at("replicaLimit").get<int32_t>();
    if (j.contains("rolloutReadyReplicas") && !j.at("rolloutReadyReplicas").is_null())
        o.rollout_ready_replicas = j.at("rolloutReadyReplicas").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApimodelReplicaResponse const& o)
{
    j = nlohmann::json{};
    if (o.current_replica.has_value())
        j["currentReplica"] = o.current_replica.value();
    if (o.max_replica.has_value())
        j["maxReplica"] = o.max_replica.value();
    if (o.min_replica.has_value())
        j["minReplica"] = o.min_replica.value();
    if (o.replica_limit.has_value())
        j["replicaLimit"] = o.replica_limit.value();
    if (o.rollout_ready_replicas.has_value())
        j["rolloutReadyReplicas"] = o.rollout_ready_replicas.value();
}
inline void from_json(nlohmann::json const& j, ApimodelReportResponse& o)
{
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ApimodelReportResponse const& o)
{
    j = nlohmann::json{
        {"url", o.url}};
}
inline void from_json(nlohmann::json const& j, ApimodelSQLAppResponse& o)
{
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("appName") && !j.at("appName").is_null())
        j.at("appName").get_to(o.app_name);
    if (j.contains("gameName") && !j.at("gameName").is_null())
        j.at("gameName").get_to(o.game_name);
    if (j.contains("scenario") && !j.at("scenario").is_null())
        j.at("scenario").get_to(o.scenario);
}
inline void to_json(nlohmann::json& j, ApimodelSQLAppResponse const& o)
{
    j = nlohmann::json{
        {"appId", o.app_id},
        {"appName", o.app_name},
        {"gameName", o.game_name},
        {"scenario", o.scenario}};
}
inline void from_json(nlohmann::json const& j, ApimodelSQLDatabaseAcknowledgements& o)
{
    if (j.contains("acceptSQLSecureCredentialHandling") && !j.at("acceptSQLSecureCredentialHandling").is_null())
        j.at("acceptSQLSecureCredentialHandling").get_to(o.accept_sql_secure_credential_handling);
}
inline void to_json(nlohmann::json& j, ApimodelSQLDatabaseAcknowledgements const& o)
{
    j = nlohmann::json{
        {"acceptSQLSecureCredentialHandling", o.accept_sql_secure_credential_handling}};
}
inline void from_json(nlohmann::json const& j, ApimodelSQLDatabaseCredentialResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("owner") && !j.at("owner").is_null())
        j.at("owner").get_to(o.owner);
    if (j.contains("recommendedMaxAge") && !j.at("recommendedMaxAge").is_null())
        j.at("recommendedMaxAge").get_to(o.recommended_max_age);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelSQLDatabaseCredentialResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"owner", o.owner},
        {"recommendedMaxAge", o.recommended_max_age},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelSQLDatabaseDeleteResponse& o)
{
    if (j.contains("dbId") && !j.at("dbId").is_null())
        j.at("dbId").get_to(o.db_id);
    if (j.contains("dbName") && !j.at("dbName").is_null())
        j.at("dbName").get_to(o.db_name);
}
inline void to_json(nlohmann::json& j, ApimodelSQLDatabaseDeleteResponse const& o)
{
    j = nlohmann::json{
        {"dbId", o.db_id},
        {"dbName", o.db_name}};
}
inline void from_json(nlohmann::json const& j, ApimodelSaveAppConfigV5Request& o)
{
    if (j.contains("applyMask") && !j.at("applyMask").is_null())
        o.apply_mask = j.at("applyMask").get<bool>();
    if (j.contains("configName") && !j.at("configName").is_null())
        j.at("configName").get_to(o.config_name);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ApimodelSaveAppConfigV5Request const& o)
{
    j = nlohmann::json{
        {"configName", o.config_name},
        {"source", o.source},
        {"value", o.value}};
    if (o.apply_mask.has_value())
        j["applyMask"] = o.apply_mask.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, ApimodelSaveAppConfigV5Response& o)
{
    if (j.contains("configId") && !j.at("configId").is_null())
        j.at("configId").get_to(o.config_id);
    if (j.contains("configName") && !j.at("configName").is_null())
        j.at("configName").get_to(o.config_name);
}
inline void to_json(nlohmann::json& j, ApimodelSaveAppConfigV5Response const& o)
{
    j = nlohmann::json{
        {"configId", o.config_id},
        {"configName", o.config_name}};
}
inline void from_json(nlohmann::json const& j, ApimodelSaveSecretV5Request& o)
{
    if (j.contains("configName") && !j.at("configName").is_null())
        j.at("configName").get_to(o.config_name);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ApimodelSaveSecretV5Request const& o)
{
    j = nlohmann::json{
        {"configName", o.config_name},
        {"source", o.source},
        {"value", o.value}};
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, ApimodelSelfSubscribeNotificationV5Request& o)
{
    if (j.contains("notificationType") && !j.at("notificationType").is_null())
        j.at("notificationType").get_to(o.notification_type);
}
inline void to_json(nlohmann::json& j, ApimodelSelfSubscribeNotificationV5Request const& o)
{
    j = nlohmann::json{
        {"notificationType", o.notification_type}};
}
inline void from_json(nlohmann::json const& j, ApimodelStartAppLogExportRequest& o)
{
    if (j.contains("endTime") && !j.at("endTime").is_null())
        j.at("endTime").get_to(o.end_time);
    if (j.contains("startTime") && !j.at("startTime").is_null())
        j.at("startTime").get_to(o.start_time);
}
inline void to_json(nlohmann::json& j, ApimodelStartAppLogExportRequest const& o)
{
    j = nlohmann::json{
        {"endTime", o.end_time},
        {"startTime", o.start_time}};
}
inline void from_json(nlohmann::json const& j, ApimodelStartAppLogExportResponse& o)
{
    if (j.contains("exportId") && !j.at("exportId").is_null())
        j.at("exportId").get_to(o.export_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApimodelStartAppLogExportResponse const& o)
{
    j = nlohmann::json{
        {"exportId", o.export_id},
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ApimodelSubscriberItemV5Request& o)
{
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelSubscriberItemV5Request const& o)
{
    j = nlohmann::json{};
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelSubscriberItemV5Response& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("notificationType") && !j.at("notificationType").is_null())
        o.notification_type = j.at("notificationType").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelSubscriberItemV5Response const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.notification_type.has_value())
        j["notificationType"] = o.notification_type.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelTopicResponse& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("gameName") && !j.at("gameName").is_null())
        j.at("gameName").get_to(o.game_name);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("studioName") && !j.at("studioName").is_null())
        j.at("studioName").get_to(o.studio_name);
    if (j.contains("topicArn") && !j.at("topicArn").is_null())
        j.at("topicArn").get_to(o.topic_arn);
    if (j.contains("topicName") && !j.at("topicName").is_null())
        j.at("topicName").get_to(o.topic_name);
}
inline void to_json(nlohmann::json& j, ApimodelTopicResponse const& o)
{
    j = nlohmann::json{
        {"gameName", o.game_name},
        {"id", o.id},
        {"region", o.region},
        {"studioName", o.studio_name},
        {"topicArn", o.topic_arn},
        {"topicName", o.topic_name}};
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, ApimodelTopicSubscription& o)
{
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("appName") && !j.at("appName").is_null())
        j.at("appName").get_to(o.app_name);
    if (j.contains("queueId") && !j.at("queueId").is_null())
        j.at("queueId").get_to(o.queue_id);
    if (j.contains("subscriptionArn") && !j.at("subscriptionArn").is_null())
        j.at("subscriptionArn").get_to(o.subscription_arn);
    if (j.contains("subscriptionId") && !j.at("subscriptionId").is_null())
        j.at("subscriptionId").get_to(o.subscription_id);
    if (j.contains("subscriptionTime") && !j.at("subscriptionTime").is_null())
        j.at("subscriptionTime").get_to(o.subscription_time);
}
inline void to_json(nlohmann::json& j, ApimodelTopicSubscription const& o)
{
    j = nlohmann::json{
        {"appId", o.app_id},
        {"appName", o.app_name},
        {"queueId", o.queue_id},
        {"subscriptionArn", o.subscription_arn},
        {"subscriptionId", o.subscription_id},
        {"subscriptionTime", o.subscription_time}};
}
inline void from_json(nlohmann::json const& j, ApimodelUpdateAppConfigV5Request& o)
{
    if (j.contains("applyMask") && !j.at("applyMask").is_null())
        o.apply_mask = j.at("applyMask").get<bool>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ApimodelUpdateAppConfigV5Request const& o)
{
    j = nlohmann::json{
        {"value", o.value}};
    if (o.apply_mask.has_value())
        j["applyMask"] = o.apply_mask.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, ApimodelUpdateAppConfigV5Response& o)
{
    if (j.contains("applyMask") && !j.at("applyMask").is_null())
        o.apply_mask = j.at("applyMask").get<bool>();
    if (j.contains("configId") && !j.at("configId").is_null())
        j.at("configId").get_to(o.config_id);
    if (j.contains("configName") && !j.at("configName").is_null())
        j.at("configName").get_to(o.config_name);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("source") && !j.at("source").is_null())
        o.source = j.at("source").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ApimodelUpdateAppConfigV5Response const& o)
{
    j = nlohmann::json{
        {"configId", o.config_id},
        {"configName", o.config_name},
        {"value", o.value}};
    if (o.apply_mask.has_value())
        j["applyMask"] = o.apply_mask.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.source.has_value())
        j["source"] = o.source.value();
}
inline void from_json(nlohmann::json const& j, ApimodelUpdateAppV5Request& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("enableDebugMode") && !j.at("enableDebugMode").is_null())
        o.enable_debug_mode = j.at("enableDebugMode").get<bool>();
}
inline void to_json(nlohmann::json& j, ApimodelUpdateAppV5Request const& o)
{
    j = nlohmann::json{};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.enable_debug_mode.has_value())
        j["enableDebugMode"] = o.enable_debug_mode.value();
}
inline void from_json(nlohmann::json const& j, ApimodelUpdateDebugModeRequest& o)
{
    if (j.contains("enableDebugMode") && !j.at("enableDebugMode").is_null())
        j.at("enableDebugMode").get_to(o.enable_debug_mode);
}
inline void to_json(nlohmann::json& j, ApimodelUpdateDebugModeRequest const& o)
{
    j = nlohmann::json{
        {"enableDebugMode", o.enable_debug_mode}};
}
inline void from_json(nlohmann::json const& j, ApimodelUpdateSecretV5Request& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ApimodelUpdateSecretV5Request const& o)
{
    j = nlohmann::json{
        {"value", o.value}};
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, CreateappparamsAutoscalingRequest& o)
{
    if (j.contains("targetCPUUtilizationPercent") && !j.at("targetCPUUtilizationPercent").is_null())
        j.at("targetCPUUtilizationPercent").get_to(o.target_cpu_utilization_percent);
}
inline void to_json(nlohmann::json& j, CreateappparamsAutoscalingRequest const& o)
{
    j = nlohmann::json{
        {"targetCPUUtilizationPercent", o.target_cpu_utilization_percent}};
}
inline void from_json(nlohmann::json const& j, CreateappparamsCPURequest& o)
{
    if (j.contains("requestCPU") && !j.at("requestCPU").is_null())
        j.at("requestCPU").get_to(o.request_cpu);
}
inline void to_json(nlohmann::json& j, CreateappparamsCPURequest const& o)
{
    j = nlohmann::json{
        {"requestCPU", o.request_cpu}};
}
inline void from_json(nlohmann::json const& j, CreateappparamsMemoryRequest& o)
{
    if (j.contains("requestMemory") && !j.at("requestMemory").is_null())
        o.request_memory = j.at("requestMemory").get<int32_t>();
}
inline void to_json(nlohmann::json& j, CreateappparamsMemoryRequest const& o)
{
    j = nlohmann::json{};
    if (o.request_memory.has_value())
        j["requestMemory"] = o.request_memory.value();
}
inline void from_json(nlohmann::json const& j, CreateappparamsReplicaRequest& o)
{
    if (j.contains("maxReplica") && !j.at("maxReplica").is_null())
        o.max_replica = j.at("maxReplica").get<int32_t>();
    if (j.contains("minReplica") && !j.at("minReplica").is_null())
        o.min_replica = j.at("minReplica").get<int32_t>();
}
inline void to_json(nlohmann::json& j, CreateappparamsReplicaRequest const& o)
{
    j = nlohmann::json{};
    if (o.max_replica.has_value())
        j["maxReplica"] = o.max_replica.value();
    if (o.min_replica.has_value())
        j["minReplica"] = o.min_replica.value();
}
inline void from_json(nlohmann::json const& j, DomainAllowedInterceptedPort& o)
{
    if (j.contains("port") && !j.at("port").is_null())
        j.at("port").get_to(o.port);
}
inline void to_json(nlohmann::json& j, DomainAllowedInterceptedPort const& o)
{
    j = nlohmann::json{
        {"port", o.port}};
}
inline void from_json(nlohmann::json const& j, DomainAppRedeploymentDetail& o)
{
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("reasonId") && !j.at("reasonId").is_null())
        j.at("reasonId").get_to(o.reason_id);
}
inline void to_json(nlohmann::json& j, DomainAppRedeploymentDetail const& o)
{
    j = nlohmann::json{
        {"reasonId", o.reason_id}};
    if (o.message.has_value())
        j["message"] = o.message.value();
}
inline void from_json(nlohmann::json const& j, DomainDebugPod& o)
{
    if (j.contains("podName") && !j.at("podName").is_null())
        j.at("podName").get_to(o.pod_name);
    if (j.contains("port") && !j.at("port").is_null())
        j.at("port").get_to(o.port);
}
inline void to_json(nlohmann::json& j, DomainDebugPod const& o)
{
    j = nlohmann::json{
        {"podName", o.pod_name},
        {"port", o.port}};
}
inline void from_json(nlohmann::json const& j, DomainExposedService& o)
{
    if (j.contains("host") && !j.at("host").is_null())
        j.at("host").get_to(o.host);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("port") && !j.at("port").is_null())
        j.at("port").get_to(o.port);
}
inline void to_json(nlohmann::json& j, DomainExposedService const& o)
{
    j = nlohmann::json{
        {"host", o.host},
        {"name", o.name},
        {"port", o.port}};
}
inline void from_json(nlohmann::json const& j, DomainFinding& o)
{
    if (j.contains("affected_endpoint") && !j.at("affected_endpoint").is_null())
        j.at("affected_endpoint").get_to(o.affected_endpoint);
    if (j.contains("cvss_score") && !j.at("cvss_score").is_null())
        j.at("cvss_score").get_to(o.cvss_score);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("severity") && !j.at("severity").is_null())
        j.at("severity").get_to(o.severity);
    if (j.contains("title") && !j.at("title").is_null())
        j.at("title").get_to(o.title);
}
inline void to_json(nlohmann::json& j, DomainFinding const& o)
{
    j = nlohmann::json{
        {"affected_endpoint", o.affected_endpoint},
        {"cvss_score", o.cvss_score},
        {"id", o.id},
        {"severity", o.severity},
        {"title", o.title}};
}
inline void from_json(nlohmann::json const& j, DomainImageScanFinding& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("severity") && !j.at("severity").is_null())
        j.at("severity").get_to(o.severity);
    if (j.contains("uri") && !j.at("uri").is_null())
        j.at("uri").get_to(o.uri);
}
inline void to_json(nlohmann::json& j, DomainImageScanFinding const& o)
{
    j = nlohmann::json{
        {"name", o.name},
        {"severity", o.severity},
        {"uri", o.uri}};
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, DomainKeyValueClusterConfig& o)
{
    if (j.contains("max_cluster_per_studio_private_cloud") && !j.at("max_cluster_per_studio_private_cloud").is_null())
        j.at("max_cluster_per_studio_private_cloud").get_to(o.max_cluster_per_studio_private_cloud);
    if (j.contains("max_cluster_per_studio_shared_cloud") && !j.at("max_cluster_per_studio_shared_cloud").is_null())
        j.at("max_cluster_per_studio_shared_cloud").get_to(o.max_cluster_per_studio_shared_cloud);
    if (j.contains("max_integration_per_cluster") && !j.at("max_integration_per_cluster").is_null())
        j.at("max_integration_per_cluster").get_to(o.max_integration_per_cluster);
}
inline void to_json(nlohmann::json& j, DomainKeyValueClusterConfig const& o)
{
    j = nlohmann::json{
        {"max_cluster_per_studio_private_cloud", o.max_cluster_per_studio_private_cloud},
        {"max_cluster_per_studio_shared_cloud", o.max_cluster_per_studio_shared_cloud},
        {"max_integration_per_cluster", o.max_integration_per_cluster}};
}
inline void from_json(nlohmann::json const& j, DomainKeyValueResourceConfiguration& o)
{
    if (j.contains("clusterName") && !j.at("clusterName").is_null())
        j.at("clusterName").get_to(o.cluster_name);
    if (j.contains("maxDataStorageGB") && !j.at("maxDataStorageGB").is_null())
        j.at("maxDataStorageGB").get_to(o.max_data_storage_gb);
    if (j.contains("maxECPUPerSecond") && !j.at("maxECPUPerSecond").is_null())
        j.at("maxECPUPerSecond").get_to(o.max_ecpu_per_second);
    if (j.contains("profileName") && !j.at("profileName").is_null())
        j.at("profileName").get_to(o.profile_name);
}
inline void to_json(nlohmann::json& j, DomainKeyValueResourceConfiguration const& o)
{
    j = nlohmann::json{
        {"clusterName", o.cluster_name},
        {"maxDataStorageGB", o.max_data_storage_gb},
        {"maxECPUPerSecond", o.max_ecpu_per_second},
        {"profileName", o.profile_name}};
}
inline void from_json(nlohmann::json const& j, DomainKeyValueUpdateConfiguration& o)
{
    if (j.contains("maxDataStorageGB") && !j.at("maxDataStorageGB").is_null())
        j.at("maxDataStorageGB").get_to(o.max_data_storage_gb);
    if (j.contains("maxECPUPerSecond") && !j.at("maxECPUPerSecond").is_null())
        j.at("maxECPUPerSecond").get_to(o.max_ecpu_per_second);
    if (j.contains("profileName") && !j.at("profileName").is_null())
        j.at("profileName").get_to(o.profile_name);
}
inline void to_json(nlohmann::json& j, DomainKeyValueUpdateConfiguration const& o)
{
    j = nlohmann::json{
        {"maxDataStorageGB", o.max_data_storage_gb},
        {"maxECPUPerSecond", o.max_ecpu_per_second},
        {"profileName", o.profile_name}};
}
inline void from_json(nlohmann::json const& j, DomainPermission& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("definedIn") && !j.at("definedIn").is_null())
        o.defined_in = j.at("definedIn").get<std::string>();
    if (j.contains("resource") && !j.at("resource").is_null())
        j.at("resource").get_to(o.resource);
}
inline void to_json(nlohmann::json& j, DomainPermission const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resource", o.resource}};
    if (o.defined_in.has_value())
        j["definedIn"] = o.defined_in.value();
}
inline void from_json(nlohmann::json const& j, GeneratedGetAppReleaseV1Response& o)
{
    if (j.contains("deploymentId") && !j.at("deploymentId").is_null())
        o.deployment_id = j.at("deploymentId").get<std::string>();
    if (j.contains("imageTag") && !j.at("imageTag").is_null())
        o.image_tag = j.at("imageTag").get<std::string>();
    if (j.contains("releaseDate") && !j.at("releaseDate").is_null())
        o.release_date = j.at("releaseDate").get<std::string>();
}
inline void to_json(nlohmann::json& j, GeneratedGetAppReleaseV1Response const& o)
{
    j = nlohmann::json{};
    if (o.deployment_id.has_value())
        j["deploymentId"] = o.deployment_id.value();
    if (o.image_tag.has_value())
        j["imageTag"] = o.image_tag.value();
    if (o.release_date.has_value())
        j["releaseDate"] = o.release_date.value();
}
inline void from_json(nlohmann::json const& j, GeneratedPagination& o)
{
    if (j.contains("first") && !j.at("first").is_null())
        o.first = j.at("first").get<std::string>();
    if (j.contains("last") && !j.at("last").is_null())
        o.last = j.at("last").get<std::string>();
    if (j.contains("next") && !j.at("next").is_null())
        o.next = j.at("next").get<std::string>();
    if (j.contains("previous") && !j.at("previous").is_null())
        o.previous = j.at("previous").get<std::string>();
}
inline void to_json(nlohmann::json& j, GeneratedPagination const& o)
{
    j = nlohmann::json{};
    if (o.first.has_value())
        j["first"] = o.first.value();
    if (o.last.has_value())
        j["last"] = o.last.value();
    if (o.next.has_value())
        j["next"] = o.next.value();
    if (o.previous.has_value())
        j["previous"] = o.previous.value();
}
inline void from_json(nlohmann::json const& j, LogAppMessageDeclaration& o)
{
    if (j.contains("Attributes") && !j.at("Attributes").is_null())
        j.at("Attributes").get_to(o.attributes);
    if (j.contains("Code") && !j.at("Code").is_null())
        j.at("Code").get_to(o.code);
    if (j.contains("CodeName") && !j.at("CodeName").is_null())
        j.at("CodeName").get_to(o.code_name);
    if (j.contains("Section") && !j.at("Section").is_null())
        j.at("Section").get_to(o.section);
    if (j.contains("Service") && !j.at("Service").is_null())
        j.at("Service").get_to(o.service);
    if (j.contains("Text") && !j.at("Text").is_null())
        j.at("Text").get_to(o.text);
}
inline void to_json(nlohmann::json& j, LogAppMessageDeclaration const& o)
{
    j = nlohmann::json{
        {"Attributes", o.attributes},
        {"Code", o.code},
        {"CodeName", o.code_name},
        {"Section", o.section},
        {"Service", o.service},
        {"Text", o.text}};
}
inline void from_json(nlohmann::json const& j, ModelCSMAutoscalingDefaults& o)
{
    if (j.contains("cpuUtilizationDefaultPercent") && !j.at("cpuUtilizationDefaultPercent").is_null())
        j.at("cpuUtilizationDefaultPercent").get_to(o.cpu_utilization_default_percent);
    if (j.contains("cpuUtilizationMaxPercent") && !j.at("cpuUtilizationMaxPercent").is_null())
        j.at("cpuUtilizationMaxPercent").get_to(o.cpu_utilization_max_percent);
    if (j.contains("cpuUtilizationMinPercent") && !j.at("cpuUtilizationMinPercent").is_null())
        j.at("cpuUtilizationMinPercent").get_to(o.cpu_utilization_min_percent);
}
inline void to_json(nlohmann::json& j, ModelCSMAutoscalingDefaults const& o)
{
    j = nlohmann::json{
        {"cpuUtilizationDefaultPercent", o.cpu_utilization_default_percent},
        {"cpuUtilizationMaxPercent", o.cpu_utilization_max_percent},
        {"cpuUtilizationMinPercent", o.cpu_utilization_min_percent}};
}
inline void from_json(nlohmann::json const& j, NosqlresourceNoSQLResourceConfiguration& o)
{
    if (j.contains("maxDCU") && !j.at("maxDCU").is_null())
        j.at("maxDCU").get_to(o.max_dcu);
    if (j.contains("minDCU") && !j.at("minDCU").is_null())
        j.at("minDCU").get_to(o.min_dcu);
    if (j.contains("profileName") && !j.at("profileName").is_null())
        o.profile_name = j.at("profileName").get<std::string>();
}
inline void to_json(nlohmann::json& j, NosqlresourceNoSQLResourceConfiguration const& o)
{
    j = nlohmann::json{
        {"maxDCU", o.max_dcu},
        {"minDCU", o.min_dcu}};
    if (o.profile_name.has_value())
        j["profileName"] = o.profile_name.value();
}
inline void from_json(nlohmann::json const& j, ResourceaccesstunnelTunnelInfo& o)
{
    if (j.contains("endpoint") && !j.at("endpoint").is_null())
        j.at("endpoint").get_to(o.endpoint);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("token") && !j.at("token").is_null())
        j.at("token").get_to(o.token);
}
inline void to_json(nlohmann::json& j, ResourceaccesstunnelTunnelInfo const& o)
{
    j = nlohmann::json{
        {"endpoint", o.endpoint},
        {"name", o.name},
        {"token", o.token}};
}
inline void from_json(nlohmann::json const& j, ResponseErrorResponse& o)
{
    if (j.contains("error") && !j.at("error").is_null())
        j.at("error").get_to(o.error);
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("errors") && !j.at("errors").is_null())
        j.at("errors").get_to(o.errors);
    if (j.contains("messageVariables") && !j.at("messageVariables").is_null())
        j.at("messageVariables").get_to(o.message_variables);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
}
inline void to_json(nlohmann::json& j, ResponseErrorResponse const& o)
{
    j = nlohmann::json{
        {"error", o.error},
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message},
        {"errors", o.errors},
        {"messageVariables", o.message_variables},
        {"name", o.name},
        {"reason", o.reason}};
}
inline void from_json(nlohmann::json const& j, SqlresourceSQLResourceConfiguration& o)
{
    if (j.contains("maxACU") && !j.at("maxACU").is_null())
        j.at("maxACU").get_to(o.max_acu);
    if (j.contains("minACU") && !j.at("minACU").is_null())
        j.at("minACU").get_to(o.min_acu);
    if (j.contains("multiAZ") && !j.at("multiAZ").is_null())
        j.at("multiAZ").get_to(o.multi_az);
    if (j.contains("profileName") && !j.at("profileName").is_null())
        o.profile_name = j.at("profileName").get<std::string>();
}
inline void to_json(nlohmann::json& j, SqlresourceSQLResourceConfiguration const& o)
{
    j = nlohmann::json{
        {"maxACU", o.max_acu},
        {"minACU", o.min_acu},
        {"multiAZ", o.multi_az}};
    if (o.profile_name.has_value())
        j["profileName"] = o.profile_name.value();
}
inline void from_json(nlohmann::json const& j, ApimodelGetAppStatusProgressResponse& o)
{
    if (j.contains("app_id") && !j.at("app_id").is_null())
        j.at("app_id").get_to(o.app_id);
    if (j.contains("app_name") && !j.at("app_name").is_null())
        j.at("app_name").get_to(o.app_name);
    if (j.contains("operation_id") && !j.at("operation_id").is_null())
        j.at("operation_id").get_to(o.operation_id);
    if (j.contains("steps") && !j.at("steps").is_null())
        j.at("steps").get_to(o.steps);
}
inline void to_json(nlohmann::json& j, ApimodelGetAppStatusProgressResponse const& o)
{
    j = nlohmann::json{
        {"app_id", o.app_id},
        {"app_name", o.app_name},
        {"operation_id", o.operation_id},
        {"steps", o.steps}};
}
inline void from_json(nlohmann::json const& j, ApimodelBulkSaveNotificationSubscriptionV5Response& o)
{
    if (j.contains("maxSubscriptions") && !j.at("maxSubscriptions").is_null())
        j.at("maxSubscriptions").get_to(o.max_subscriptions);
    if (j.contains("subscriptions") && !j.at("subscriptions").is_null())
        j.at("subscriptions").get_to(o.subscriptions);
}
inline void to_json(nlohmann::json& j, ApimodelBulkSaveNotificationSubscriptionV5Response const& o)
{
    j = nlohmann::json{
        {"maxSubscriptions", o.max_subscriptions},
        {"subscriptions", o.subscriptions}};
}
inline void from_json(nlohmann::json const& j, ApimodelBulkSubscribeV5Request& o)
{
    if (j.contains("subscribers") && !j.at("subscribers").is_null())
        j.at("subscribers").get_to(o.subscribers);
}
inline void to_json(nlohmann::json& j, ApimodelBulkSubscribeV5Request const& o)
{
    j = nlohmann::json{
        {"subscribers", o.subscribers}};
}
inline void from_json(nlohmann::json const& j, ApimodelGetIntegrationAppKeyValueResponse& o)
{
    if (j.contains("acceptKeyValueSecureCredentialHandling") && !j.at("acceptKeyValueSecureCredentialHandling").is_null())
        j.at("acceptKeyValueSecureCredentialHandling").get_to(o.accept_key_value_secure_credential_handling);
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("credentials") && !j.at("credentials").is_null())
        j.at("credentials").get_to(o.credentials);
    if (j.contains("gameNamespace") && !j.at("gameNamespace").is_null())
        j.at("gameNamespace").get_to(o.game_namespace);
    if (j.contains("hostnames") && !j.at("hostnames").is_null())
        j.at("hostnames").get_to(o.hostnames);
    if (j.contains("integrationId") && !j.at("integrationId").is_null())
        j.at("integrationId").get_to(o.integration_id);
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("resourceStatus") && !j.at("resourceStatus").is_null())
        j.at("resourceStatus").get_to(o.resource_status);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("statusMessage") && !j.at("statusMessage").is_null())
        j.at("statusMessage").get_to(o.status_message);
}
inline void to_json(nlohmann::json& j, ApimodelGetIntegrationAppKeyValueResponse const& o)
{
    j = nlohmann::json{
        {"acceptKeyValueSecureCredentialHandling", o.accept_key_value_secure_credential_handling},
        {"appId", o.app_id},
        {"credentials", o.credentials},
        {"gameNamespace", o.game_namespace},
        {"hostnames", o.hostnames},
        {"integrationId", o.integration_id},
        {"platformName", o.platform_name},
        {"resourceId", o.resource_id},
        {"resourceStatus", o.resource_status},
        {"status", o.status},
        {"statusMessage", o.status_message}};
}
inline void from_json(nlohmann::json const& j, ApimodelIntegrateAppKeyValueResponse& o)
{
    if (j.contains("acceptKeyValueSecureCredentialHandling") && !j.at("acceptKeyValueSecureCredentialHandling").is_null())
        j.at("acceptKeyValueSecureCredentialHandling").get_to(o.accept_key_value_secure_credential_handling);
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("credentials") && !j.at("credentials").is_null())
        j.at("credentials").get_to(o.credentials);
    if (j.contains("gameNamespace") && !j.at("gameNamespace").is_null())
        j.at("gameNamespace").get_to(o.game_namespace);
    if (j.contains("hostnames") && !j.at("hostnames").is_null())
        j.at("hostnames").get_to(o.hostnames);
    if (j.contains("integrationId") && !j.at("integrationId").is_null())
        j.at("integrationId").get_to(o.integration_id);
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("resourceStatus") && !j.at("resourceStatus").is_null())
        j.at("resourceStatus").get_to(o.resource_status);
    if (j.contains("scenario") && !j.at("scenario").is_null())
        j.at("scenario").get_to(o.scenario);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("statusMessage") && !j.at("statusMessage").is_null())
        j.at("statusMessage").get_to(o.status_message);
}
inline void to_json(nlohmann::json& j, ApimodelIntegrateAppKeyValueResponse const& o)
{
    j = nlohmann::json{
        {"acceptKeyValueSecureCredentialHandling", o.accept_key_value_secure_credential_handling},
        {"appId", o.app_id},
        {"credentials", o.credentials},
        {"gameNamespace", o.game_namespace},
        {"hostnames", o.hostnames},
        {"integrationId", o.integration_id},
        {"platformName", o.platform_name},
        {"resourceId", o.resource_id},
        {"resourceStatus", o.resource_status},
        {"scenario", o.scenario},
        {"status", o.status},
        {"statusMessage", o.status_message}};
}
inline void from_json(nlohmann::json const& j, ApimodelListIntegratedAppsKeyValueResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelListIntegratedAppsKeyValueResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelIntegrateAppKeyValueRequest& o)
{
    if (j.contains("acknowledgements") && !j.at("acknowledgements").is_null())
        j.at("acknowledgements").get_to(o.acknowledgements);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelIntegrateAppKeyValueRequest const& o)
{
    j = nlohmann::json{
        {"acknowledgements", o.acknowledgements},
        {"password", o.password},
        {"resourceId", o.resource_id},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateNoSQLAppDatabaseRequest& o)
{
    if (j.contains("acknowledgements") && !j.at("acknowledgements").is_null())
        j.at("acknowledgements").get_to(o.acknowledgements);
    if (j.contains("dbName") && !j.at("dbName").is_null())
        j.at("dbName").get_to(o.db_name);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelCreateNoSQLAppDatabaseRequest const& o)
{
    j = nlohmann::json{
        {"acknowledgements", o.acknowledgements},
        {"dbName", o.db_name},
        {"password", o.password},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateNoSQLDatabaseCredentialRequest& o)
{
    if (j.contains("acknowledgements") && !j.at("acknowledgements").is_null())
        j.at("acknowledgements").get_to(o.acknowledgements);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelCreateNoSQLDatabaseCredentialRequest const& o)
{
    j = nlohmann::json{
        {"acknowledgements", o.acknowledgements},
        {"password", o.password},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelNoSQLDatabaseResponse& o)
{
    if (j.contains("acceptNosqlSecureCredentialHandling") && !j.at("acceptNosqlSecureCredentialHandling").is_null())
        j.at("acceptNosqlSecureCredentialHandling").get_to(o.accept_nosql_secure_credential_handling);
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("credentials") && !j.at("credentials").is_null())
        j.at("credentials").get_to(o.credentials);
    if (j.contains("dbId") && !j.at("dbId").is_null())
        j.at("dbId").get_to(o.db_id);
    if (j.contains("dbName") && !j.at("dbName").is_null())
        j.at("dbName").get_to(o.db_name);
    if (j.contains("gameNamespace") && !j.at("gameNamespace").is_null())
        j.at("gameNamespace").get_to(o.game_namespace);
    if (j.contains("hostnames") && !j.at("hostnames").is_null())
        j.at("hostnames").get_to(o.hostnames);
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("resourceStatus") && !j.at("resourceStatus").is_null())
        j.at("resourceStatus").get_to(o.resource_status);
}
inline void to_json(nlohmann::json& j, ApimodelNoSQLDatabaseResponse const& o)
{
    j = nlohmann::json{
        {"acceptNosqlSecureCredentialHandling", o.accept_nosql_secure_credential_handling},
        {"appId", o.app_id},
        {"credentials", o.credentials},
        {"dbId", o.db_id},
        {"dbName", o.db_name},
        {"gameNamespace", o.game_namespace},
        {"hostnames", o.hostnames},
        {"platformName", o.platform_name},
        {"resourceId", o.resource_id},
        {"resourceStatus", o.resource_status}};
}
inline void from_json(nlohmann::json const& j, ApimodelGetNotificationSubscriberV5Item& o)
{
    if (j.contains("displayName") && !j.at("displayName").is_null())
        o.display_name = j.at("displayName").get<std::string>();
    if (j.contains("emailAddress") && !j.at("emailAddress").is_null())
        o.email_address = j.at("emailAddress").get<std::string>();
    if (j.contains("notificationTypes") && !j.at("notificationTypes").is_null())
        j.at("notificationTypes").get_to(o.notification_types);
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelGetNotificationSubscriberV5Item const& o)
{
    j = nlohmann::json{
        {"notificationTypes", o.notification_types}};
    if (o.display_name.has_value())
        j["displayName"] = o.display_name.value();
    if (o.email_address.has_value())
        j["emailAddress"] = o.email_address.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelNoSQLAppListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("pagination") && !j.at("pagination").is_null())
        o.pagination = j.at("pagination").get<models::ApimodelPaginationResponse>();
}
inline void to_json(nlohmann::json& j, ApimodelNoSQLAppListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.pagination.has_value())
        j["pagination"] = o.pagination.value();
}
inline void from_json(nlohmann::json const& j, ApimodelEndpoint& o)
{
    if (j.contains("operationId") && !j.at("operationId").is_null())
        j.at("operationId").get_to(o.operation_id);
    if (j.contains("permission") && !j.at("permission").is_null())
        o.permission = j.at("permission").get<models::ApimodelPermission>();
}
inline void to_json(nlohmann::json& j, ApimodelEndpoint const& o)
{
    j = nlohmann::json{
        {"operationId", o.operation_id}};
    if (o.permission.has_value())
        j["permission"] = o.permission.value();
}
inline void from_json(nlohmann::json const& j, ApimodelAppUIResponse& o)
{
    if (j.contains("appUiId") && !j.at("appUiId").is_null())
        j.at("appUiId").get_to(o.app_ui_id);
    if (j.contains("assetBasePath") && !j.at("assetBasePath").is_null())
        j.at("assetBasePath").get_to(o.asset_base_path);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("currentFileVersion") && !j.at("currentFileVersion").is_null())
        j.at("currentFileVersion").get_to(o.current_file_version);
    if (j.contains("gameNamespace") && !j.at("gameNamespace").is_null())
        j.at("gameNamespace").get_to(o.game_namespace);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("publicIamClient") && !j.at("publicIamClient").is_null())
        o.public_iam_client = j.at("publicIamClient").get<models::ApimodelPublicIAMClientResponse>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelAppUIResponse const& o)
{
    j = nlohmann::json{
        {"appUiId", o.app_ui_id},
        {"assetBasePath", o.asset_base_path},
        {"createdAt", o.created_at},
        {"currentFileVersion", o.current_file_version},
        {"gameNamespace", o.game_namespace},
        {"name", o.name},
        {"updatedAt", o.updated_at}};
    if (o.public_iam_client.has_value())
        j["publicIamClient"] = o.public_iam_client.value();
}
inline void from_json(nlohmann::json const& j, ApimodelRecommendationImpact& o)
{
    if (j.contains("current") && !j.at("current").is_null())
        j.at("current").get_to(o.current);
    if (j.contains("estimatedMonthlySavingsUsd") && !j.at("estimatedMonthlySavingsUsd").is_null())
        j.at("estimatedMonthlySavingsUsd").get_to(o.estimated_monthly_savings_usd);
    if (j.contains("recommended") && !j.at("recommended").is_null())
        j.at("recommended").get_to(o.recommended);
}
inline void to_json(nlohmann::json& j, ApimodelRecommendationImpact const& o)
{
    j = nlohmann::json{
        {"current", o.current},
        {"estimatedMonthlySavingsUsd", o.estimated_monthly_savings_usd},
        {"recommended", o.recommended}};
}
inline void from_json(nlohmann::json const& j, ApimodelUpdateAppResourcesV5Request& o)
{
    if (j.contains("autoscaling") && !j.at("autoscaling").is_null())
        j.at("autoscaling").get_to(o.autoscaling);
    if (j.contains("cpu") && !j.at("cpu").is_null())
        o.cpu = j.at("cpu").get<models::ApimodelCPURequest>();
    if (j.contains("memory") && !j.at("memory").is_null())
        o.memory = j.at("memory").get<models::ApimodelMemoryRequest>();
    if (j.contains("replica") && !j.at("replica").is_null())
        o.replica = j.at("replica").get<models::ApimodelReplicaRequest>();
    if (j.contains("vmSharingConfiguration") && !j.at("vmSharingConfiguration").is_null())
        o.vm_sharing_configuration = j.at("vmSharingConfiguration").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelUpdateAppResourcesV5Request const& o)
{
    j = nlohmann::json{
        {"autoscaling", o.autoscaling}};
    if (o.cpu.has_value())
        j["cpu"] = o.cpu.value();
    if (o.memory.has_value())
        j["memory"] = o.memory.value();
    if (o.replica.has_value())
        j["replica"] = o.replica.value();
    if (o.vm_sharing_configuration.has_value())
        j["vmSharingConfiguration"] = o.vm_sharing_configuration.value();
}
inline void from_json(nlohmann::json const& j, ApimodelSQLAppListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("pagination") && !j.at("pagination").is_null())
        o.pagination = j.at("pagination").get<models::ApimodelPaginationResponse>();
}
inline void to_json(nlohmann::json& j, ApimodelSQLAppListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.pagination.has_value())
        j["pagination"] = o.pagination.value();
}
inline void from_json(nlohmann::json const& j, ApimodelCreateSQLAppDatabaseRequest& o)
{
    if (j.contains("acknowledgements") && !j.at("acknowledgements").is_null())
        j.at("acknowledgements").get_to(o.acknowledgements);
    if (j.contains("dbName") && !j.at("dbName").is_null())
        j.at("dbName").get_to(o.db_name);
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
    if (j.contains("username") && !j.at("username").is_null())
        j.at("username").get_to(o.username);
}
inline void to_json(nlohmann::json& j, ApimodelCreateSQLAppDatabaseRequest const& o)
{
    j = nlohmann::json{
        {"acknowledgements", o.acknowledgements},
        {"dbName", o.db_name},
        {"password", o.password},
        {"username", o.username}};
}
inline void from_json(nlohmann::json const& j, ApimodelSQLDatabaseResponse& o)
{
    if (j.contains("acceptSQLSecureCredentialHandling") && !j.at("acceptSQLSecureCredentialHandling").is_null())
        j.at("acceptSQLSecureCredentialHandling").get_to(o.accept_sql_secure_credential_handling);
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("credentials") && !j.at("credentials").is_null())
        j.at("credentials").get_to(o.credentials);
    if (j.contains("dbId") && !j.at("dbId").is_null())
        j.at("dbId").get_to(o.db_id);
    if (j.contains("dbName") && !j.at("dbName").is_null())
        j.at("dbName").get_to(o.db_name);
    if (j.contains("gameNamespace") && !j.at("gameNamespace").is_null())
        j.at("gameNamespace").get_to(o.game_namespace);
    if (j.contains("hostnames") && !j.at("hostnames").is_null())
        j.at("hostnames").get_to(o.hostnames);
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("resourceStatus") && !j.at("resourceStatus").is_null())
        j.at("resourceStatus").get_to(o.resource_status);
}
inline void to_json(nlohmann::json& j, ApimodelSQLDatabaseResponse const& o)
{
    j = nlohmann::json{
        {"acceptSQLSecureCredentialHandling", o.accept_sql_secure_credential_handling},
        {"appId", o.app_id},
        {"credentials", o.credentials},
        {"dbId", o.db_id},
        {"dbName", o.db_name},
        {"gameNamespace", o.game_namespace},
        {"hostnames", o.hostnames},
        {"platformName", o.platform_name},
        {"resourceId", o.resource_id},
        {"resourceStatus", o.resource_status}};
}
inline void from_json(nlohmann::json const& j, ApimodelSubscribeNotificationV5Request& o)
{
    if (j.contains("notificationType") && !j.at("notificationType").is_null())
        j.at("notificationType").get_to(o.notification_type);
    if (j.contains("subscribers") && !j.at("subscribers").is_null())
        j.at("subscribers").get_to(o.subscribers);
}
inline void to_json(nlohmann::json& j, ApimodelSubscribeNotificationV5Request const& o)
{
    j = nlohmann::json{
        {"notificationType", o.notification_type},
        {"subscribers", o.subscribers}};
}
inline void from_json(nlohmann::json const& j, ApimodelSubscribeNotificationV5Response& o)
{
    if (j.contains("notificationType") && !j.at("notificationType").is_null())
        j.at("notificationType").get_to(o.notification_type);
    if (j.contains("subscriptions") && !j.at("subscriptions").is_null())
        j.at("subscriptions").get_to(o.subscriptions);
}
inline void to_json(nlohmann::json& j, ApimodelSubscribeNotificationV5Response const& o)
{
    j = nlohmann::json{
        {"notificationType", o.notification_type},
        {"subscriptions", o.subscriptions}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreateSubscriptionResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<models::ApimodelTopicSubscription>>();
}
inline void to_json(nlohmann::json& j, ApimodelCreateSubscriptionResponse const& o)
{
    j = nlohmann::json{};
    if (o.data.has_value())
        j["data"] = o.data.value();
}
inline void from_json(nlohmann::json const& j, ApimodelTopicDetailResponse& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("gameName") && !j.at("gameName").is_null())
        j.at("gameName").get_to(o.game_name);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("studioName") && !j.at("studioName").is_null())
        j.at("studioName").get_to(o.studio_name);
    if (j.contains("subscribers") && !j.at("subscribers").is_null())
        o.subscribers = j.at("subscribers").get<std::vector<models::ApimodelTopicSubscription>>();
    if (j.contains("topicArn") && !j.at("topicArn").is_null())
        j.at("topicArn").get_to(o.topic_arn);
    if (j.contains("topicName") && !j.at("topicName").is_null())
        j.at("topicName").get_to(o.topic_name);
}
inline void to_json(nlohmann::json& j, ApimodelTopicDetailResponse const& o)
{
    j = nlohmann::json{
        {"gameName", o.game_name},
        {"id", o.id},
        {"region", o.region},
        {"studioName", o.studio_name},
        {"topicArn", o.topic_arn},
        {"topicName", o.topic_name}};
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.subscribers.has_value())
        j["subscribers"] = o.subscribers.value();
}
inline void from_json(nlohmann::json const& j, ApimodelApplyAppConfigV5Request& o)
{
    if (j.contains("autoscaling") && !j.at("autoscaling").is_null())
        o.autoscaling = j.at("autoscaling").get<models::CreateappparamsAutoscalingRequest>();
    if (j.contains("cpu") && !j.at("cpu").is_null())
        o.cpu = j.at("cpu").get<models::CreateappparamsCPURequest>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("memory") && !j.at("memory").is_null())
        o.memory = j.at("memory").get<models::CreateappparamsMemoryRequest>();
    if (j.contains("permissions") && !j.at("permissions").is_null())
        o.permissions = j.at("permissions").get<std::vector<models::ApimodelApplyPermissionItem>>();
    if (j.contains("replica") && !j.at("replica").is_null())
        o.replica = j.at("replica").get<models::CreateappparamsReplicaRequest>();
    if (j.contains("scenario") && !j.at("scenario").is_null())
        j.at("scenario").get_to(o.scenario);
    if (j.contains("secrets") && !j.at("secrets").is_null())
        o.secrets = j.at("secrets").get<std::vector<models::ApimodelApplyConfigItem>>();
    if (j.contains("variables") && !j.at("variables").is_null())
        o.variables = j.at("variables").get<std::vector<models::ApimodelApplyConfigItem>>();
    if (j.contains("vmSharingConfiguration") && !j.at("vmSharingConfiguration").is_null())
        o.vm_sharing_configuration = j.at("vmSharingConfiguration").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelApplyAppConfigV5Request const& o)
{
    j = nlohmann::json{
        {"scenario", o.scenario}};
    if (o.autoscaling.has_value())
        j["autoscaling"] = o.autoscaling.value();
    if (o.cpu.has_value())
        j["cpu"] = o.cpu.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.memory.has_value())
        j["memory"] = o.memory.value();
    if (o.permissions.has_value())
        j["permissions"] = o.permissions.value();
    if (o.replica.has_value())
        j["replica"] = o.replica.value();
    if (o.secrets.has_value())
        j["secrets"] = o.secrets.value();
    if (o.variables.has_value())
        j["variables"] = o.variables.value();
    if (o.vm_sharing_configuration.has_value())
        j["vmSharingConfiguration"] = o.vm_sharing_configuration.value();
}
inline void from_json(nlohmann::json const& j, ApimodelCreateAppV5Request& o)
{
    if (j.contains("autoscaling") && !j.at("autoscaling").is_null())
        o.autoscaling = j.at("autoscaling").get<models::CreateappparamsAutoscalingRequest>();
    if (j.contains("cpu") && !j.at("cpu").is_null())
        o.cpu = j.at("cpu").get<models::CreateappparamsCPURequest>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("memory") && !j.at("memory").is_null())
        o.memory = j.at("memory").get<models::CreateappparamsMemoryRequest>();
    if (j.contains("replica") && !j.at("replica").is_null())
        o.replica = j.at("replica").get<models::CreateappparamsReplicaRequest>();
    if (j.contains("scenario") && !j.at("scenario").is_null())
        j.at("scenario").get_to(o.scenario);
    if (j.contains("vmSharingConfiguration") && !j.at("vmSharingConfiguration").is_null())
        o.vm_sharing_configuration = j.at("vmSharingConfiguration").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelCreateAppV5Request const& o)
{
    j = nlohmann::json{
        {"scenario", o.scenario}};
    if (o.autoscaling.has_value())
        j["autoscaling"] = o.autoscaling.value();
    if (o.cpu.has_value())
        j["cpu"] = o.cpu.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.memory.has_value())
        j["memory"] = o.memory.value();
    if (o.replica.has_value())
        j["replica"] = o.replica.value();
    if (o.vm_sharing_configuration.has_value())
        j["vmSharingConfiguration"] = o.vm_sharing_configuration.value();
}
inline void from_json(nlohmann::json const& j, DomainAppRedeploymentInfo& o)
{
    if (j.contains("details") && !j.at("details").is_null())
        o.details = j.at("details").get<std::vector<models::DomainAppRedeploymentDetail>>();
    if (j.contains("shouldRedeploy") && !j.at("shouldRedeploy").is_null())
        j.at("shouldRedeploy").get_to(o.should_redeploy);
}
inline void to_json(nlohmann::json& j, DomainAppRedeploymentInfo const& o)
{
    j = nlohmann::json{
        {"shouldRedeploy", o.should_redeploy}};
    if (o.details.has_value())
        j["details"] = o.details.value();
}
inline void from_json(nlohmann::json const& j, ApimodelAppDebugInfoResponse& o)
{
    if (j.contains("allowedInterceptedPorts") && !j.at("allowedInterceptedPorts").is_null())
        j.at("allowedInterceptedPorts").get_to(o.allowed_intercepted_ports);
    if (j.contains("appStatus") && !j.at("appStatus").is_null())
        j.at("appStatus").get_to(o.app_status);
    if (j.contains("debugPods") && !j.at("debugPods").is_null())
        j.at("debugPods").get_to(o.debug_pods);
    if (j.contains("exposedServices") && !j.at("exposedServices").is_null())
        j.at("exposedServices").get_to(o.exposed_services);
    if (j.contains("isDebugModeEnabled") && !j.at("isDebugModeEnabled").is_null())
        j.at("isDebugModeEnabled").get_to(o.is_debug_mode_enabled);
    if (j.contains("isDebugSessionConnected") && !j.at("isDebugSessionConnected").is_null())
        j.at("isDebugSessionConnected").get_to(o.is_debug_session_connected);
}
inline void to_json(nlohmann::json& j, ApimodelAppDebugInfoResponse const& o)
{
    j = nlohmann::json{
        {"allowedInterceptedPorts", o.allowed_intercepted_ports},
        {"appStatus", o.app_status},
        {"debugPods", o.debug_pods},
        {"exposedServices", o.exposed_services},
        {"isDebugModeEnabled", o.is_debug_mode_enabled},
        {"isDebugSessionConnected", o.is_debug_session_connected}};
}
inline void from_json(nlohmann::json const& j, ApimodelGetAppImageListV5DataItemImageScanResult& o)
{
    if (j.contains("findingSeverityCounts") && !j.at("findingSeverityCounts").is_null())
        j.at("findingSeverityCounts").get_to(o.finding_severity_counts);
    if (j.contains("findings") && !j.at("findings").is_null())
        j.at("findings").get_to(o.findings);
}
inline void to_json(nlohmann::json& j, ApimodelGetAppImageListV5DataItemImageScanResult const& o)
{
    j = nlohmann::json{
        {"findingSeverityCounts", o.finding_severity_counts},
        {"findings", o.findings}};
}
inline void from_json(nlohmann::json const& j, ApimodelKeyValueResourceResponse& o)
{
    if (j.contains("clusterName") && !j.at("clusterName").is_null())
        j.at("clusterName").get_to(o.cluster_name);
    if (j.contains("configuration") && !j.at("configuration").is_null())
        j.at("configuration").get_to(o.configuration);
    if (j.contains("engine") && !j.at("engine").is_null())
        j.at("engine").get_to(o.engine);
    if (j.contains("hostnames") && !j.at("hostnames").is_null())
        j.at("hostnames").get_to(o.hostnames);
    if (j.contains("lastRotatedAt") && !j.at("lastRotatedAt").is_null())
        j.at("lastRotatedAt").get_to(o.last_rotated_at);
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("resourceName") && !j.at("resourceName").is_null())
        j.at("resourceName").get_to(o.resource_name);
    if (j.contains("resourceType") && !j.at("resourceType").is_null())
        j.at("resourceType").get_to(o.resource_type);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("statusMessage") && !j.at("statusMessage").is_null())
        j.at("statusMessage").get_to(o.status_message);
    if (j.contains("studioName") && !j.at("studioName").is_null())
        j.at("studioName").get_to(o.studio_name);
}
inline void to_json(nlohmann::json& j, ApimodelKeyValueResourceResponse const& o)
{
    j = nlohmann::json{
        {"clusterName", o.cluster_name},
        {"configuration", o.configuration},
        {"engine", o.engine},
        {"hostnames", o.hostnames},
        {"lastRotatedAt", o.last_rotated_at},
        {"platformName", o.platform_name},
        {"region", o.region},
        {"resourceId", o.resource_id},
        {"resourceName", o.resource_name},
        {"resourceType", o.resource_type},
        {"status", o.status},
        {"statusMessage", o.status_message},
        {"studioName", o.studio_name}};
}
inline void from_json(nlohmann::json const& j, DomainEndpoint& o)
{
    if (j.contains("method") && !j.at("method").is_null())
        j.at("method").get_to(o.method);
    if (j.contains("operationId") && !j.at("operationId").is_null())
        j.at("operationId").get_to(o.operation_id);
    if (j.contains("path") && !j.at("path").is_null())
        j.at("path").get_to(o.path);
    if (j.contains("permission") && !j.at("permission").is_null())
        o.permission = j.at("permission").get<models::DomainPermission>();
    if (j.contains("requireAuthentication") && !j.at("requireAuthentication").is_null())
        o.require_authentication = j.at("requireAuthentication").get<bool>();
}
inline void to_json(nlohmann::json& j, DomainEndpoint const& o)
{
    j = nlohmann::json{
        {"method", o.method},
        {"operationId", o.operation_id},
        {"path", o.path}};
    if (o.permission.has_value())
        j["permission"] = o.permission.value();
    if (o.require_authentication.has_value())
        j["requireAuthentication"] = o.require_authentication.value();
}
inline void from_json(nlohmann::json const& j, ApimodelGetListOfAppConfigsV5Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::GeneratedPagination>();
}
inline void to_json(nlohmann::json& j, ApimodelGetListOfAppConfigsV5Response const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, ApimodelListAppLogExportResponse& o)
{
    if (j.contains("exports") && !j.at("exports").is_null())
        j.at("exports").get_to(o.exports);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::GeneratedPagination>();
}
inline void to_json(nlohmann::json& j, ApimodelListAppLogExportResponse const& o)
{
    j = nlohmann::json{
        {"exports", o.exports}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, ApimodelListDeploymentsV5Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::GeneratedPagination>();
}
inline void to_json(nlohmann::json& j, ApimodelListDeploymentsV5Response const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, ApimodelCSMAppLimitsV5Response& o)
{
    if (j.contains("autoscaling") && !j.at("autoscaling").is_null())
        j.at("autoscaling").get_to(o.autoscaling);
    if (j.contains("extendAppCPULimit") && !j.at("extendAppCPULimit").is_null())
        j.at("extendAppCPULimit").get_to(o.extend_app_cpu_limit);
    if (j.contains("extendAppEventHandlerCPULimit") && !j.at("extendAppEventHandlerCPULimit").is_null())
        j.at("extendAppEventHandlerCPULimit").get_to(o.extend_app_event_handler_cpu_limit);
    if (j.contains("extendAppEventHandlerMemoryLimit") && !j.at("extendAppEventHandlerMemoryLimit").is_null())
        j.at("extendAppEventHandlerMemoryLimit").get_to(o.extend_app_event_handler_memory_limit);
    if (j.contains("extendAppMemoryLimit") && !j.at("extendAppMemoryLimit").is_null())
        j.at("extendAppMemoryLimit").get_to(o.extend_app_memory_limit);
    if (j.contains("extendAppReplicaLimit") && !j.at("extendAppReplicaLimit").is_null())
        j.at("extendAppReplicaLimit").get_to(o.extend_app_replica_limit);
    if (j.contains("extendAppServiceExtensionCPULimit") && !j.at("extendAppServiceExtensionCPULimit").is_null())
        j.at("extendAppServiceExtensionCPULimit").get_to(o.extend_app_service_extension_cpu_limit);
    if (j.contains("extendAppServiceExtensionMemoryLimit") && !j.at("extendAppServiceExtensionMemoryLimit").is_null())
        j.at("extendAppServiceExtensionMemoryLimit").get_to(o.extend_app_service_extension_memory_limit);
    if (j.contains("extendAppeEventHandlerMemoryLimit") && !j.at("extendAppeEventHandlerMemoryLimit").is_null())
        j.at("extendAppeEventHandlerMemoryLimit").get_to(o.extend_appe_event_handler_memory_limit);
    if (j.contains("maxSubscriberCount") && !j.at("maxSubscriberCount").is_null())
        j.at("maxSubscriberCount").get_to(o.max_subscriber_count);
}
inline void to_json(nlohmann::json& j, ApimodelCSMAppLimitsV5Response const& o)
{
    j = nlohmann::json{
        {"autoscaling", o.autoscaling},
        {"extendAppCPULimit", o.extend_app_cpu_limit},
        {"extendAppEventHandlerCPULimit", o.extend_app_event_handler_cpu_limit},
        {"extendAppEventHandlerMemoryLimit", o.extend_app_event_handler_memory_limit},
        {"extendAppMemoryLimit", o.extend_app_memory_limit},
        {"extendAppReplicaLimit", o.extend_app_replica_limit},
        {"extendAppServiceExtensionCPULimit", o.extend_app_service_extension_cpu_limit},
        {"extendAppServiceExtensionMemoryLimit", o.extend_app_service_extension_memory_limit},
        {"extendAppeEventHandlerMemoryLimit", o.extend_appe_event_handler_memory_limit},
        {"maxSubscriberCount", o.max_subscriber_count}};
}
inline void from_json(nlohmann::json const& j, ApimodelNoSQLResourceResponse& o)
{
    if (j.contains("configuration") && !j.at("configuration").is_null())
        o.configuration = j.at("configuration").get<models::NosqlresourceNoSQLResourceConfiguration>();
    if (j.contains("engineVersion") && !j.at("engineVersion").is_null())
        o.engine_version = j.at("engineVersion").get<std::string>();
    if (j.contains("hostnames") && !j.at("hostnames").is_null())
        o.hostnames = j.at("hostnames").get<std::string>();
    if (j.contains("lastRotatedAt") && !j.at("lastRotatedAt").is_null())
        o.last_rotated_at = j.at("lastRotatedAt").get<std::string>();
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("region") && !j.at("region").is_null())
        o.region = j.at("region").get<std::string>();
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("resourceName") && !j.at("resourceName").is_null())
        j.at("resourceName").get_to(o.resource_name);
    if (j.contains("resourceType") && !j.at("resourceType").is_null())
        j.at("resourceType").get_to(o.resource_type);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("studioName") && !j.at("studioName").is_null())
        j.at("studioName").get_to(o.studio_name);
    if (j.contains("tlsEnabled") && !j.at("tlsEnabled").is_null())
        o.tls_enabled = j.at("tlsEnabled").get<bool>();
}
inline void to_json(nlohmann::json& j, ApimodelNoSQLResourceResponse const& o)
{
    j = nlohmann::json{
        {"platformName", o.platform_name},
        {"resourceId", o.resource_id},
        {"resourceName", o.resource_name},
        {"resourceType", o.resource_type},
        {"status", o.status},
        {"studioName", o.studio_name}};
    if (o.configuration.has_value())
        j["configuration"] = o.configuration.value();
    if (o.engine_version.has_value())
        j["engineVersion"] = o.engine_version.value();
    if (o.hostnames.has_value())
        j["hostnames"] = o.hostnames.value();
    if (o.last_rotated_at.has_value())
        j["lastRotatedAt"] = o.last_rotated_at.value();
    if (o.region.has_value())
        j["region"] = o.region.value();
    if (o.tls_enabled.has_value())
        j["tlsEnabled"] = o.tls_enabled.value();
}
inline void from_json(nlohmann::json const& j, ApimodelTunnelInfoResponse& o)
{
    if (j.contains("tunnel") && !j.at("tunnel").is_null())
        j.at("tunnel").get_to(o.tunnel);
}
inline void to_json(nlohmann::json& j, ApimodelTunnelInfoResponse const& o)
{
    j = nlohmann::json{
        {"tunnel", o.tunnel}};
}
inline void from_json(nlohmann::json const& j, ApimodelSQLResourceResponse& o)
{
    if (j.contains("configuration") && !j.at("configuration").is_null())
        o.configuration = j.at("configuration").get<models::SqlresourceSQLResourceConfiguration>();
    if (j.contains("engineVersion") && !j.at("engineVersion").is_null())
        o.engine_version = j.at("engineVersion").get<std::string>();
    if (j.contains("hostnames") && !j.at("hostnames").is_null())
        o.hostnames = j.at("hostnames").get<std::string>();
    if (j.contains("lastRotatedAt") && !j.at("lastRotatedAt").is_null())
        o.last_rotated_at = j.at("lastRotatedAt").get<std::string>();
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("region") && !j.at("region").is_null())
        o.region = j.at("region").get<std::string>();
    if (j.contains("resourceId") && !j.at("resourceId").is_null())
        j.at("resourceId").get_to(o.resource_id);
    if (j.contains("resourceName") && !j.at("resourceName").is_null())
        j.at("resourceName").get_to(o.resource_name);
    if (j.contains("resourceType") && !j.at("resourceType").is_null())
        j.at("resourceType").get_to(o.resource_type);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("studioName") && !j.at("studioName").is_null())
        j.at("studioName").get_to(o.studio_name);
}
inline void to_json(nlohmann::json& j, ApimodelSQLResourceResponse const& o)
{
    j = nlohmann::json{
        {"platformName", o.platform_name},
        {"resourceId", o.resource_id},
        {"resourceName", o.resource_name},
        {"resourceType", o.resource_type},
        {"status", o.status},
        {"studioName", o.studio_name}};
    if (o.configuration.has_value())
        j["configuration"] = o.configuration.value();
    if (o.engine_version.has_value())
        j["engineVersion"] = o.engine_version.value();
    if (o.hostnames.has_value())
        j["hostnames"] = o.hostnames.value();
    if (o.last_rotated_at.has_value())
        j["lastRotatedAt"] = o.last_rotated_at.value();
    if (o.region.has_value())
        j["region"] = o.region.value();
}
inline void from_json(nlohmann::json const& j, ApimodelGetNotificationSubscriberListV5Response& o)
{
    if (j.contains("maxSubscriptions") && !j.at("maxSubscriptions").is_null())
        j.at("maxSubscriptions").get_to(o.max_subscriptions);
    if (j.contains("subscriptions") && !j.at("subscriptions").is_null())
        j.at("subscriptions").get_to(o.subscriptions);
}
inline void to_json(nlohmann::json& j, ApimodelGetNotificationSubscriberListV5Response const& o)
{
    j = nlohmann::json{
        {"maxSubscriptions", o.max_subscriptions},
        {"subscriptions", o.subscriptions}};
}
inline void from_json(nlohmann::json const& j, ApimodelCreatePentestRequestBody& o)
{
    if (j.contains("appName") && !j.at("appName").is_null())
        j.at("appName").get_to(o.app_name);
    if (j.contains("endpoints") && !j.at("endpoints").is_null())
        j.at("endpoints").get_to(o.endpoints);
}
inline void to_json(nlohmann::json& j, ApimodelCreatePentestRequestBody const& o)
{
    j = nlohmann::json{
        {"appName", o.app_name},
        {"endpoints", o.endpoints}};
}
inline void from_json(nlohmann::json const& j, ApimodelListAppUIResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("pagination") && !j.at("pagination").is_null())
        j.at("pagination").get_to(o.pagination);
}
inline void to_json(nlohmann::json& j, ApimodelListAppUIResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"pagination", o.pagination}};
}
inline void from_json(nlohmann::json const& j, ApimodelUploadFileResponse& o)
{
    if (j.contains("appUI") && !j.at("appUI").is_null())
        j.at("appUI").get_to(o.app_ui);
}
inline void to_json(nlohmann::json& j, ApimodelUploadFileResponse const& o)
{
    j = nlohmann::json{
        {"appUI", o.app_ui}};
}
inline void from_json(nlohmann::json const& j, ApimodelAppResourceRecommendationV5Response& o)
{
    if (j.contains("confidence") && !j.at("confidence").is_null())
        j.at("confidence").get_to(o.confidence);
    if (j.contains("current") && !j.at("current").is_null())
        j.at("current").get_to(o.current);
    if (j.contains("impact") && !j.at("impact").is_null())
        j.at("impact").get_to(o.impact);
    if (j.contains("reasoning") && !j.at("reasoning").is_null())
        j.at("reasoning").get_to(o.reasoning);
    if (j.contains("recommendation") && !j.at("recommendation").is_null())
        j.at("recommendation").get_to(o.recommendation);
    if (j.contains("usage") && !j.at("usage").is_null())
        j.at("usage").get_to(o.usage);
    if (j.contains("warnings") && !j.at("warnings").is_null())
        j.at("warnings").get_to(o.warnings);
}
inline void to_json(nlohmann::json& j, ApimodelAppResourceRecommendationV5Response const& o)
{
    j = nlohmann::json{
        {"confidence", o.confidence},
        {"current", o.current},
        {"impact", o.impact},
        {"reasoning", o.reasoning},
        {"recommendation", o.recommendation},
        {"usage", o.usage},
        {"warnings", o.warnings}};
}
inline void from_json(nlohmann::json const& j, ApimodelListTopicsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("pagination") && !j.at("pagination").is_null())
        o.pagination = j.at("pagination").get<models::ApimodelPaginationResponse>();
}
inline void to_json(nlohmann::json& j, ApimodelListTopicsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.pagination.has_value())
        j["pagination"] = o.pagination.value();
}
inline void from_json(nlohmann::json const& j, ApimodelAppItem& o)
{
    if (j.contains("appId") && !j.at("appId").is_null())
        j.at("appId").get_to(o.app_id);
    if (j.contains("appName") && !j.at("appName").is_null())
        j.at("appName").get_to(o.app_name);
    if (j.contains("appRepoArn") && !j.at("appRepoArn").is_null())
        o.app_repo_arn = j.at("appRepoArn").get<std::string>();
    if (j.contains("appRepoUrl") && !j.at("appRepoUrl").is_null())
        o.app_repo_url = j.at("appRepoUrl").get<std::string>();
    if (j.contains("appStatus") && !j.at("appStatus").is_null())
        j.at("appStatus").get_to(o.app_status);
    if (j.contains("autoscaling") && !j.at("autoscaling").is_null())
        o.autoscaling = j.at("autoscaling").get<models::ApimodelAutoscalingResponse>();
    if (j.contains("basePath") && !j.at("basePath").is_null())
        o.base_path = j.at("basePath").get<std::string>();
    if (j.contains("cpu") && !j.at("cpu").is_null())
        o.cpu = j.at("cpu").get<models::ApimodelCPUResponse>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("deletedAt") && !j.at("deletedAt").is_null())
        o.deleted_at = j.at("deletedAt").get<std::string>();
    if (j.contains("deploymentCreatedAt") && !j.at("deploymentCreatedAt").is_null())
        o.deployment_created_at = j.at("deploymentCreatedAt").get<std::string>();
    if (j.contains("deploymentId") && !j.at("deploymentId").is_null())
        o.deployment_id = j.at("deploymentId").get<std::string>();
    if (j.contains("deploymentImageTag") && !j.at("deploymentImageTag").is_null())
        o.deployment_image_tag = j.at("deploymentImageTag").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("enableDebugMode") && !j.at("enableDebugMode").is_null())
        j.at("enableDebugMode").get_to(o.enable_debug_mode);
    if (j.contains("gameName") && !j.at("gameName").is_null())
        j.at("gameName").get_to(o.game_name);
    if (j.contains("isResourceApplied") && !j.at("isResourceApplied").is_null())
        j.at("isResourceApplied").get_to(o.is_resource_applied);
    if (j.contains("memory") && !j.at("memory").is_null())
        o.memory = j.at("memory").get<models::ApimodelMemoryResponse>();
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
    if (j.contains("redeploymentInfo") && !j.at("redeploymentInfo").is_null())
        o.redeployment_info = j.at("redeploymentInfo").get<models::DomainAppRedeploymentInfo>();
    if (j.contains("replica") && !j.at("replica").is_null())
        o.replica = j.at("replica").get<models::ApimodelReplicaResponse>();
    if (j.contains("scenario") && !j.at("scenario").is_null())
        j.at("scenario").get_to(o.scenario);
    if (j.contains("servicePublicURL") && !j.at("servicePublicURL").is_null())
        o.service_public_url = j.at("servicePublicURL").get<std::string>();
    if (j.contains("serviceURL") && !j.at("serviceURL").is_null())
        o.service_url = j.at("serviceURL").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("vmSharingConfiguration") && !j.at("vmSharingConfiguration").is_null())
        j.at("vmSharingConfiguration").get_to(o.vm_sharing_configuration);
}
inline void to_json(nlohmann::json& j, ApimodelAppItem const& o)
{
    j = nlohmann::json{
        {"appId", o.app_id},
        {"appName", o.app_name},
        {"appStatus", o.app_status},
        {"createdAt", o.created_at},
        {"enableDebugMode", o.enable_debug_mode},
        {"gameName", o.game_name},
        {"isResourceApplied", o.is_resource_applied},
        {"scenario", o.scenario},
        {"updatedAt", o.updated_at},
        {"vmSharingConfiguration", o.vm_sharing_configuration}};
    if (o.app_repo_arn.has_value())
        j["appRepoArn"] = o.app_repo_arn.value();
    if (o.app_repo_url.has_value())
        j["appRepoUrl"] = o.app_repo_url.value();
    if (o.autoscaling.has_value())
        j["autoscaling"] = o.autoscaling.value();
    if (o.base_path.has_value())
        j["basePath"] = o.base_path.value();
    if (o.cpu.has_value())
        j["cpu"] = o.cpu.value();
    if (o.deleted_at.has_value())
        j["deletedAt"] = o.deleted_at.value();
    if (o.deployment_created_at.has_value())
        j["deploymentCreatedAt"] = o.deployment_created_at.value();
    if (o.deployment_id.has_value())
        j["deploymentId"] = o.deployment_id.value();
    if (o.deployment_image_tag.has_value())
        j["deploymentImageTag"] = o.deployment_image_tag.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.memory.has_value())
        j["memory"] = o.memory.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.redeployment_info.has_value())
        j["redeploymentInfo"] = o.redeployment_info.value();
    if (o.replica.has_value())
        j["replica"] = o.replica.value();
    if (o.service_public_url.has_value())
        j["servicePublicURL"] = o.service_public_url.value();
    if (o.service_url.has_value())
        j["serviceURL"] = o.service_url.value();
}
inline void from_json(nlohmann::json const& j, ApimodelGetAppImageListV5DataItem& o)
{
    if (j.contains("IsActive") && !j.at("IsActive").is_null())
        j.at("IsActive").get_to(o.is_active);
    if (j.contains("imageDigest") && !j.at("imageDigest").is_null())
        j.at("imageDigest").get_to(o.image_digest);
    if (j.contains("imageScanResult") && !j.at("imageScanResult").is_null())
        o.image_scan_result = j.at("imageScanResult").get<models::ApimodelGetAppImageListV5DataItemImageScanResult>();
    if (j.contains("imageScanStatus") && !j.at("imageScanStatus").is_null())
        o.image_scan_status = j.at("imageScanStatus").get<models::ApimodelGetAppImageListV5DataItemImageScanStatus>();
    if (j.contains("imageTag") && !j.at("imageTag").is_null())
        j.at("imageTag").get_to(o.image_tag);
    if (j.contains("size") && !j.at("size").is_null())
        j.at("size").get_to(o.size);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = j.at("updatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelGetAppImageListV5DataItem const& o)
{
    j = nlohmann::json{
        {"IsActive", o.is_active},
        {"imageDigest", o.image_digest},
        {"imageTag", o.image_tag},
        {"size", o.size}};
    if (o.image_scan_result.has_value())
        j["imageScanResult"] = o.image_scan_result.value();
    if (o.image_scan_status.has_value())
        j["imageScanStatus"] = o.image_scan_status.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}
inline void from_json(nlohmann::json const& j, ApimodelKeyValueResourceListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelKeyValueResourceListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, DomainEndpointInfoResult& o)
{
    if (j.contains("endpoints") && !j.at("endpoints").is_null())
        j.at("endpoints").get_to(o.endpoints);
    if (j.contains("hasAPISpec") && !j.at("hasAPISpec").is_null())
        j.at("hasAPISpec").get_to(o.has_api_spec);
    if (j.contains("hasGRPCReflection") && !j.at("hasGRPCReflection").is_null())
        j.at("hasGRPCReflection").get_to(o.has_grpc_reflection);
    if (j.contains("isAppRunning") && !j.at("isAppRunning").is_null())
        j.at("isAppRunning").get_to(o.is_app_running);
    if (j.contains("maximumSelectableEndpoints") && !j.at("maximumSelectableEndpoints").is_null())
        j.at("maximumSelectableEndpoints").get_to(o.maximum_selectable_endpoints);
}
inline void to_json(nlohmann::json& j, DomainEndpointInfoResult const& o)
{
    j = nlohmann::json{
        {"endpoints", o.endpoints},
        {"hasAPISpec", o.has_api_spec},
        {"hasGRPCReflection", o.has_grpc_reflection},
        {"isAppRunning", o.is_app_running},
        {"maximumSelectableEndpoints", o.maximum_selectable_endpoints}};
}
inline void from_json(nlohmann::json const& j, DomainEngagement& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("endpoints") && !j.at("endpoints").is_null())
        o.endpoints = j.at("endpoints").get<std::vector<models::DomainEndpoint>>();
    if (j.contains("engagementId") && !j.at("engagementId").is_null())
        j.at("engagementId").get_to(o.engagement_id);
    if (j.contains("errors") && !j.at("errors").is_null())
        o.errors = j.at("errors").get<std::vector<std::string>>();
    if (j.contains("findings") && !j.at("findings").is_null())
        o.findings = j.at("findings").get<std::vector<models::DomainFinding>>();
    if (j.contains("originalStatus") && !j.at("originalStatus").is_null())
        j.at("originalStatus").get_to(o.original_status);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("targetApp") && !j.at("targetApp").is_null())
        j.at("targetApp").get_to(o.target_app);
    if (j.contains("targetAppVersion") && !j.at("targetAppVersion").is_null())
        j.at("targetAppVersion").get_to(o.target_app_version);
    if (j.contains("targetNamespace") && !j.at("targetNamespace").is_null())
        j.at("targetNamespace").get_to(o.target_namespace);
    if (j.contains("testCaseCount") && !j.at("testCaseCount").is_null())
        o.test_case_count = j.at("testCaseCount").get<int32_t>();
}
inline void to_json(nlohmann::json& j, DomainEngagement const& o)
{
    j = nlohmann::json{
        {"engagementId", o.engagement_id},
        {"originalStatus", o.original_status},
        {"status", o.status},
        {"targetApp", o.target_app},
        {"targetAppVersion", o.target_app_version},
        {"targetNamespace", o.target_namespace}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.endpoints.has_value())
        j["endpoints"] = o.endpoints.value();
    if (o.errors.has_value())
        j["errors"] = o.errors.value();
    if (o.findings.has_value())
        j["findings"] = o.findings.value();
    if (o.test_case_count.has_value())
        j["testCaseCount"] = o.test_case_count.value();
}
inline void from_json(nlohmann::json const& j, ApimodelListAppsV5Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::GeneratedPagination>();
}
inline void to_json(nlohmann::json& j, ApimodelListAppsV5Response const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, ApimodelGetAppImageListV5Response& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        o.paging = j.at("paging").get<models::GeneratedPagination>();
    if (j.contains("vulnerabilityStatus") && !j.at("vulnerabilityStatus").is_null())
        j.at("vulnerabilityStatus").get_to(o.vulnerability_status);
}
inline void to_json(nlohmann::json& j, ApimodelGetAppImageListV5Response const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"vulnerabilityStatus", o.vulnerability_status}};
    if (o.paging.has_value())
        j["paging"] = o.paging.value();
}
inline void from_json(nlohmann::json const& j, ApimodelPentestingListResponse& o)
{
    if (j.contains("pentestings") && !j.at("pentestings").is_null())
        j.at("pentestings").get_to(o.pentestings);
}
inline void to_json(nlohmann::json& j, ApimodelPentestingListResponse const& o)
{
    j = nlohmann::json{
        {"pentestings", o.pentestings}};
}

} // namespace accelbyte::csm::models

#endif // !ACCELBYTE_CSM_MODELS_H_