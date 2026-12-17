// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_MODELS_H_
#define ACCELBYTE_AMS_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::ams::models {

/// Available AMS regions returned by the service.
struct ApiAMSRegionsResponse {
    /// List of region identifiers available for AMS fleets and services.
    std::optional<std::vector<std::string>> regions;
};
/// Request body for creating an AMS account.
struct ApiAccountCreateRequest {
    /// Display name for the new AMS account.
    std::string name;
};
/// Limits and quotas configured for an AMS account.
struct ApiAccountLimits {
    /// Node classes the account can use for fleets.
    std::optional<std::vector<std::string>> allowed_node_classes;
    /// Regions the account can use for fleets and services.
    std::optional<std::vector<std::string>> allowed_regions;
    /// Fleet limit for the account.
    std::optional<int32_t> fleet_count;
    /// Fleet virtual machine limit for the account.
    std::optional<int32_t> fleet_vm_count;
    /// Image storage quota for the account, in bytes.
    std::optional<int64_t> image_storage_quota_bytes;
};
/// Request body for linking an AMS account to a namespace.
struct ApiAccountLinkRequest {
    /// Link token used to associate the account with the namespace.
    std::string token;
};
/// Link token returned for associating an AMS account with a namespace.
struct ApiAccountLinkTokenResponse {
    /// Link token used to associate the account with the namespace.
    std::string token;
};
/// Sampling rule that controls whether the system collects an artifact type and at what rate.
struct ApiArtifactSamplingRule {
    /// Whether the system should collect artifacts of this type.
    bool collect;
    /// Percentage of matching artifacts to collect.
    int64_t percentage;
};
/// Signed URL returned for downloading an artifact.
struct ApiArtifactURLResponse {
    /// Signed URL clients can use to access the artifact.
    std::string url;
};
/// Artifact storage usage and quota information for a namespace.
struct ApiArtifactUsageResponse {
    /// Total artifact storage quota for the namespace, in bytes.
    int64_t quota_bytes;
    /// Remaining artifact storage available for the namespace, in bytes.
    int64_t remaining_bytes;
    /// Artifact storage currently used by the namespace, in bytes.
    int64_t used_bytes;
};
/// Available capacity information for an instance type in a region.
struct ApiCapacity {
    /// Region where the instance type capacity is available.
    std::string region;
    /// Number of virtual machines available for the instance type in the region.
    int32_t vm_count;
};
/// Dedicated server host configuration details.
struct ApiDSHostConfiguration {
    /// Unique identifier for the host instance.
    std::string instance_id;
    /// Infrastructure provider that hosts the instance.
    std::string instance_provider;
    /// Instance type used for the host machine.
    std::string instance_type;
    /// Number of dedicated servers that can run on each virtual machine.
    int32_t servers_per_vm;
};
/// Parameters that identify a host instance and its server density.
struct ApiDSHostConfigurationParameters {
    /// Unique identifier for the host instance.
    std::string instance_id;
    /// Number of dedicated servers that can run on the host instance.
    int32_t servers_per_vm;
};
/// Response returned after creating a development server configuration.
struct ApiDevelopmentServerConfigurationCreateResponse {
    /// Name of the created development server configuration.
    std::string name;
};
/// Error details for a fleet item in a bulk action response.
struct ApiFleetBulkActionErrorItemResponse {
    /// Human-readable error message for the bulk action failure.
    std::optional<std::string> error_message;
    /// Category of error returned for the bulk action failure.
    std::optional<std::string> error_type;
    /// Unique identifier for the fleet associated with the error.
    std::string fleet_id;
};
/// Fleet IDs to delete in one bulk request.
struct ApiFleetBulkDeleteRequest {
    /// Fleet identifiers to delete in the bulk request.
    std::vector<std::string> fleet_ids;
};
/// Request body for claiming a fleet by claim keys.
struct ApiFleetClaimByKeysReq {
    /// Claim keys used to identify an available fleet.
    std::vector<std::string> claim_keys;
    /// Regions to search when claiming a fleet.
    std::vector<std::string> regions;
    /// Unique identifier for the session requesting the fleet claim.
    std::string session_id;
};
/// Request body for claiming a fleet in a specific region.
struct ApiFleetClaimReq {
    /// Region where the client should claim the fleet.
    std::string region;
    /// Unique identifier for the session requesting the fleet claim.
    std::string session_id;
};
/// Connection details for a successfully claimed fleet.
struct ApiFleetClaimResponse {
    /// Unique identifier for the claimed fleet.
    std::string fleet_id;
    /// IP address used to connect to the claimed fleet.
    std::string ip;
    /// Named ports exposed by the claimed fleet.
    std::map<std::string, int64_t> ports;
    /// Region where the client claimed the fleet.
    std::string region;
    /// Unique identifier for the server assigned to the claimed fleet.
    std::string server_id;
};
/// Response returned after creating a fleet.
struct ApiFleetCreateResponse {
    /// Unique identifier for the created fleet.
    std::string id;
};
/// Server and VM counts for a fleet in a specific region.
struct ApiFleetRegionalServerCounts {
    /// Number of claimed servers in the region.
    int32_t claimed_server_count;
    /// Number of ready servers in the region.
    int32_t ready_server_count;
    /// Region these counts apply to.
    std::string region;
    /// Number of virtual machines currently running in the region.
    int32_t running_vm_count;
    /// Target number of dedicated servers in the region.
    int32_t target_ds_count;
    /// Target number of virtual machines in the region.
    int32_t target_vm_count;
};
/// Image storage usage and quota information.
struct ApiImageStorage {
    /// Bytes currently used by images marked for deletion.
    int64_t current_marked_for_deletion_bytes;
    /// Bytes currently used by stored images.
    int64_t current_usage_bytes;
    /// Image storage quota in bytes.
    int64_t quota_bytes;
};
/// Request body for updating image metadata.
struct ApiImageUpdate {
    /// Tags to add to the image.
    std::vector<std::string> added_tags;
    /// Whether the system should protect the image from deletion.
    std::optional<bool> is_protected;
    /// Updated name for the image.
    std::optional<std::string> name;
    /// Tags to remove from the image.
    std::vector<std::string> removed_tags;
};
/// Pagination metadata for list responses.
struct ApiPagingInfo {
    /// Current page number in the result set.
    int32_t current_page;
    /// Whether another page exists after the current page.
    bool has_next;
    /// Whether the result set spans more than one page.
    bool has_pages;
    /// Whether a page exists before the current page.
    bool has_prev;
    /// Cursor or link used to fetch the next page.
    std::string next;
    /// Page numbers available for navigation.
    std::vector<int32_t> page_nums;
    /// Cursor or link used to fetch the previous page.
    std::string previous;
    /// Total number of items available across all pages.
    int32_t total;
};
/// Named port configuration exposed by a server or image.
struct ApiPortConfiguration {
    /// Name of the configured port.
    std::string name;
    /// Network protocol used by the port.
    std::string protocol;
};
/// Fleet reference associated with an image.
struct ApiReferencingFleet {
    /// Environment where the fleet reference exists.
    std::string environment;
    /// Unique identifier for the referencing fleet.
    std::string fleet_id;
    /// Namespace that owns the referencing fleet.
    std::string namespace_;
};
/// Per-region fleet scaling configuration.
struct ApiRegionConfig {
    /// Servers kept ready in the region buffer.
    int32_t buffer_size;
    /// Whether the region buffer size adjusts dynamically.
    bool dynamic_buffer;
    /// Server limit for the region.
    int32_t max_server_count;
    /// Server floor for the region.
    int32_t min_server_count;
    /// Region these scaling settings apply to.
    std::string region;
    std::optional<std::string> state;
};
/// Contains fleet timeout configuration.  Fields accept duration strings (e.g. '30s', '1h30m'), an integer number of seconds.
struct ApiTimeout {
    /// Time clients have to claim the dedicated server after creation, for example `4h`.
    std::optional<int64_t> claim;
    /// Time allowed for the DS to become ready, for example '30s'.
    std::optional<int64_t> creation;
    /// Time allowed for the DS to drain gracefully after a drain signal before termination, for example '30s'.
    std::optional<int64_t> drain;
    /// Time the game session can run, for example `1h30m`.
    std::optional<int64_t> session;
    /// Time allowed for the DS to remain unresponsive before termination, for example '1m'.
    std::optional<int64_t> unresponsive;
};
/// Request body for updating a server.
struct ApiUpdateServerRequest {
    /// Updated status to apply to the server.
    std::string status;
};
/// Cursor-based pagination metadata for list responses.
struct PaginationPaginationInfo {
    /// Cursor or link used to fetch the first page.
    std::string first;
    /// Cursor or link used to fetch the last page.
    std::string last;
    /// Cursor or link used to fetch the next page.
    std::string next;
    /// Cursor or link used to fetch the previous page.
    std::string previous;
    /// Total number of items available across all pages.
    int32_t total;
};
/// Standard error response returned by the API.
struct ResponseErrorResponse {
    /// Human-readable error message.
    std::string error_message;
    /// Category of error returned by the API.
    std::string error_type;
    /// Trace identifier clients can use to correlate logs for the error.
    std::string trace_id;
};
/// AMS account details returned after account creation.
struct ApiAccountCreateResponse {
    models::ApiAccountLimits limits;
    /// Unique identifier for the AMS account.
    std::string id;
    /// Display name for the AMS account.
    std::string name;
    /// Namespaces associated with the AMS account.
    std::vector<std::string> namespaces;
};
/// AMS account details returned after linking an account to a namespace.
struct ApiAccountLinkResponse {
    models::ApiAccountLimits limits;
    /// Unique identifier for the AMS account.
    std::string id;
    /// Display name for the AMS account.
    std::string name;
    /// Namespaces associated with the AMS account.
    std::vector<std::string> namespaces;
};
/// AMS account details associated with the namespace.
struct ApiAccountResponse {
    models::ApiAccountLimits limits;
    /// Unique identifier for the AMS account.
    std::string id;
    /// Display name for the AMS account.
    std::string name;
    /// Namespaces associated with the AMS account.
    std::vector<std::string> namespaces;
};
/// Sampling rules grouped by artifact outcome type.
struct ApiArtifactTypeSamplingRules {
    models::ApiArtifactSamplingRule crashed;
    models::ApiArtifactSamplingRule success;
    std::optional<models::ApiArtifactSamplingRule> unclaimed;
};
/// Sampling rules for coredump artifact collection.
struct ApiCoredumpSamplingRules {
    models::ApiArtifactSamplingRule crashed;
};
/// Available compute instance type details.
struct ApiInstanceType {
    /// Capacity information for the instance type across regions.
    std::vector<models::ApiCapacity> capacity;
    /// Human-readable description of the instance type.
    std::string description;
    /// Unique identifier for the instance type.
    std::string id;
    /// Whether the instance type is bare metal.
    bool is_baremetal;
    /// Memory available on the instance type in GiB.
    double memory_gi_b;
    /// Lowest network or disk speed associated with the instance type.
    std::string min_speed;
    /// Display name of the instance type.
    std::string name;
    /// Unique identifier for the account that owns the instance type.
    std::string owner_account_id;
    /// Processor architecture supported by the instance type.
    std::string processor_architecture;
    /// Infrastructure provider that offers the instance type.
    std::string provider;
    /// Number of virtual CPUs available on the instance type.
    int32_t virtual_cpu;
};
/// Result summary for a bulk fleet delete request.
struct ApiFleetBulkDeleteResponse {
    /// Fleet delete failures encountered while processing the bulk request.
    std::vector<models::ApiFleetBulkActionErrorItemResponse> errors;
    /// Number of fleets deleted successfully.
    int32_t success_count;
    /// Total number of fleets included in the bulk delete request.
    int32_t total_count;
};
/// Fleet summary returned in fleet list responses.
struct ApiFleetListItemResponse {
    /// Whether the fleet is active.
    bool active;
    /// Regional server counts for the fleet.
    std::vector<models::ApiFleetRegionalServerCounts> counts;
    /// Name of the fallback fleet used when this fleet is unavailable.
    std::string fallback_fleet;
    /// Unique identifier for the fleet.
    std::string id;
    /// Image name associated with the fleet.
    std::string image;
    /// Infrastructure provider used by the fleet.
    std::string instance_provider;
    /// Whether the fleet is a local fleet.
    bool is_local;
    /// Name of the fleet.
    std::string name;
    /// Whether the fleet uses on-demand capacity.
    bool on_demand;
    /// Name of the primary fleet associated with this fleet.
    std::string primary_fleet;
    /// Regions where the fleet is available.
    std::vector<std::string> regions;
};
/// Request body for creating a development server configuration.
struct ApiDevelopmentServerConfigurationCreateRequest {
    /// Command-line arguments passed to the development server process.
    std::string command_line_arguments;
    std::optional<std::string> expires_at;
    /// Unique identifier for the image used by the development server configuration.
    std::string image_id;
    /// Name of the development server configuration.
    std::string name;
};
/// Development server configuration returned by the API.
struct ApiDevelopmentServerConfigurationGetResponse {
    /// Command-line arguments passed to the development server process.
    std::string command_line_arguments;
    std::optional<std::string> created_at;
    std::optional<std::string> expires_at;
    /// Unique identifier for the image used by the development server configuration.
    std::string image_id;
    /// Name of the development server configuration.
    std::string name;
};
/// Request body for updating a development server configuration.
struct ApiDevelopmentServerConfigurationUpdateRequest {
    /// Command-line arguments passed to the development server process.
    std::optional<std::string> command_line_arguments;
    std::optional<std::string> expires_at;
};
/// Connection details clients need to connect to a fleet server.
struct ApiFleetServerConnectionInfoResponse {
    std::string expires_at;
    /// Host name or address for connecting to the fleet server.
    std::string host;
    /// Port used to connect to the fleet server log stream.
    int32_t logstream_port;
    /// Secret token required to authenticate the connection.
    std::string secret;
};
/// Detailed information about a fleet server.
struct ApiFleetServerInfoResponse {
    std::string created_at;
    /// Unique identifier for the fleet associated with the server.
    std::string fleet_id;
    /// Name of the fleet associated with the server.
    std::string fleet_name;
    /// Command used to launch the server image.
    std::string image_cmd;
    /// Unique identifier for the image running on the server.
    std::string image_id;
    /// Instance type used to host the server.
    std::string instance_type;
    /// IP address assigned to the server.
    std::string ip_address;
    /// Configured port mappings for the server.
    std::vector<models::ApiPortConfiguration> port_configuration;
    /// Named ports exposed by the server.
    std::map<std::string, int64_t> ports;
    /// Region where the server is running.
    std::string region;
    /// Server configuration name associated with the server.
    std::string server_configuration;
    /// Unique identifier for the server.
    std::string server_id;
    /// Unique identifier for the session using the server.
    std::string session_id;
    /// Current status of the server.
    std::string status;
};
/// Deployment settings used to run an image.
struct ApiImageDeploymentProfile {
    /// Command line used when launching the image.
    std::string command_line;
    /// Unique identifier for the image to deploy.
    std::string image_id;
    /// Port configurations exposed by the deployed image.
    std::vector<models::ApiPortConfiguration> port_configurations;
    std::optional<models::ApiTimeout> timeout;
};
/// Artifact details returned by the artifact APIs.
struct ApiArtifactResponse {
    /// Artifact type collected for the dedicated server.
    std::string artifact_type;
    std::string created_on;
    /// Unique identifier for the dedicated server associated with the artifact.
    std::string ds_id;
    std::string expires_on;
    /// Filename of the stored artifact.
    std::string filename;
    /// Unique identifier for the fleet associated with the artifact.
    std::string fleet_id;
    /// Unique identifier for the artifact.
    std::string id;
    /// Unique identifier for the image associated with the artifact.
    std::string image_id;
    /// Namespace that owns the artifact.
    std::string namespace_;
    /// Reason the system collected or generated the artifact.
    std::optional<std::string> reason;
    /// Region where the system collected the artifact.
    std::string region;
    /// Artifact size in bytes.
    int64_t size_bytes;
    /// Current status of the artifact.
    std::string status;
};
/// History event recorded for a dedicated server.
struct ApiDSHistoryEvent {
    std::string created_at;
    /// Process exit code recorded for the server event.
    int32_t exit_code;
    /// IP address assigned to the dedicated server during the event.
    std::string ip_address;
    /// Reason associated with the server history event.
    std::string reason;
    /// Region where the dedicated server was running for the event.
    std::string region;
    /// Unique identifier for the dedicated server.
    std::string server_id;
    /// Unique identifier for the session associated with the server event.
    std::string session_id;
    /// Status of the dedicated server during the event.
    std::string status;
};
/// State transition event for a fleet server.
struct ApiFleetServerHistoryEventResponse {
    std::string created_at;
    /// Exit code reported for the server event.
    int32_t exit_code;
    /// Unique identifier for the fleet associated with the event.
    std::string fleet_id;
    /// Server state after the event occurred.
    std::string new_state;
    /// Server state before the event occurred.
    std::string old_state;
    /// Reason associated with the server state change.
    std::string reason;
    /// Unique identifier for the server associated with the event.
    std::string server_id;
};
/// Detailed metadata for an image.
struct ApiImageDetails {
    std::string created_at;
    /// Time when the system will delete the image.
    std::optional<std::string> delete_at;
    /// Executable file or entrypoint used by the image.
    std::string executable;
    /// Unique identifier for the image.
    std::string id;
    /// Whether the system protects the image from deletion.
    bool is_protected;
    /// Name of the image.
    std::string name;
    /// Fleets that currently reference the image.
    std::vector<models::ApiReferencingFleet> referencing_fleets;
    /// Size of the image in bytes.
    int64_t size_in_byte;
    /// Current lifecycle status of the image.
    std::string status;
    /// Tags associated with the image.
    std::vector<std::string> tags;
    /// Target architecture supported by the image.
    std::string target_architecture;
    std::string uploaded_at;
    /// Identity of the user or system that uploaded the image.
    std::string uploaded_by;
};
/// Summary metadata for an image in list responses.
struct ApiImageListItem {
    std::string created_at;
    /// Time when the system will delete the image.
    std::optional<std::string> delete_at;
    /// Executable file or entrypoint used by the image.
    std::string executable;
    /// Unique identifier for the image.
    std::string id;
    /// Whether the system protects the image from deletion.
    bool is_protected;
    /// Name of the image.
    std::string name;
    /// Number of development server configurations that reference the image.
    int32_t referencing_configs;
    /// Number of fleets that reference the image.
    int32_t referencing_fleets;
    /// Size of the image in bytes.
    int64_t size_in_byte;
    /// Current lifecycle status of the image.
    std::string status;
    /// Tags associated with the image.
    std::vector<std::string> tags;
    /// Target architecture supported by the image.
    std::string target_architecture;
    std::string uploaded_at;
    /// Identity of the user or system that uploaded the image.
    std::string uploaded_by;
};
/// Quality-of-service server details.
struct ApiQoSServer {
    /// Alias used to identify the QoS server.
    std::string alias;
    /// IP address of the QoS server.
    std::string ip;
    std::string last_update;
    /// Port used to access the QoS server.
    int32_t port;
    /// Region where the QoS server runs.
    std::string region;
    /// Current status of the QoS server.
    std::string status;
};
/// Artifact sampling rules applied to a fleet.
struct ApiFleetArtifactsSampleRules {
    models::ApiCoredumpSamplingRules coredumps;
    models::ApiArtifactTypeSamplingRules logs;
};
/// List of available instance types.
struct ApiInstanceTypesResponse {
    /// Available instance types returned by the request.
    std::vector<models::ApiInstanceType> available_instance_types;
};
/// Paginated list of fleets.
struct ApiFleetListResponse {
    /// Fleet summaries returned for the current page.
    std::vector<models::ApiFleetListItemResponse> fleets;
    models::PaginationPaginationInfo paging;
};
/// Paginated list of development server configurations.
struct ApiDevelopmentServerConfigurationListResponse {
    /// Development server configurations returned for the current page.
    std::vector<models::ApiDevelopmentServerConfigurationGetResponse> data;
    models::PaginationPaginationInfo paging;
    /// Total number of development server configurations matching the request.
    int32_t total_data;
};
/// Paginated fleet server listing with regional counts.
struct ApiFleetServersResponse {
    models::ApiPagingInfo paging;
    /// Regional server counts included with the response.
    std::vector<models::ApiFleetRegionalServerCounts> regions;
    /// Fleet servers returned for the current page.
    std::vector<models::ApiFleetServerInfoResponse> servers;
};
/// List of artifacts returned by the artifact query.
struct ApiArtifactListResponse {
    /// Artifacts that match the requested filters.
    std::vector<models::ApiArtifactResponse> data;
    /// Total number of matching artifacts.
    int32_t total_data;
};
/// Paged list of dedicated server history events.
struct ApiDSHistoryList {
    /// History events included in the current page of results.
    std::vector<models::ApiDSHistoryEvent> events;
    models::ApiPagingInfo paging;
};
/// History of state changes for a fleet server.
struct ApiFleetServerHistoryResponse {
    /// Server history events returned for the request.
    std::vector<models::ApiFleetServerHistoryEventResponse> events;
};
/// Paginated list of images.
struct ApiImageList {
    /// Images returned for the current page.
    std::vector<models::ApiImageListItem> images;
    models::ApiPagingInfo paging;
};
/// Quality-of-service connection details for a region.
struct ApiQoSEndpointResponse {
    /// QoS servers returned for the region.
    std::vector<models::ApiQoSServer> servers;
};
/// Detailed fleet configuration and status information.
struct ApiFleetGetResponse {
    /// Whether the fleet is active.
    bool active;
    /// Claim keys clients can use to claim the fleet.
    std::vector<std::string> claim_keys;
    models::ApiDSHostConfiguration ds_host_configuration;
    /// Name of the fallback fleet used when this fleet is unavailable.
    std::string fallback_fleet;
    /// Time before the system hibernates an unused on-demand fleet, for example `1h`.
    std::optional<std::string> hibernate_after_period;
    /// Unique identifier for the fleet.
    std::string id;
    models::ApiImageDeploymentProfile image_deployment_profile;
    /// Whether the fleet is a local fleet.
    bool is_local;
    /// Name of the fleet.
    std::string name;
    /// Whether the fleet uses on-demand capacity.
    bool on_demand;
    /// Name of the primary fleet associated with this fleet.
    std::string primary_fleet;
    /// Region-specific configuration for the fleet.
    std::vector<models::ApiRegionConfig> regions;
    models::ApiFleetArtifactsSampleRules sampling_rules;
};
/// Parameters used to create or update a fleet.
struct ApiFleetParameters {
    /// Whether the fleet is active.
    bool active;
    /// Claim keys clients can use to claim the fleet.
    std::optional<std::vector<std::string>> claim_keys;
    models::ApiDSHostConfigurationParameters ds_host_configuration;
    /// Name of the fallback fleet used when this fleet is unavailable.
    std::optional<std::string> fallback_fleet;
    /// Time before an unused on-demand fleet hibernates, for example '1h'.
    std::optional<std::string> hibernate_after_period;
    models::ApiImageDeploymentProfile image_deployment_profile;
    /// Name of the fleet.
    std::string name;
    /// Whether the fleet uses on-demand capacity.
    bool on_demand;
    /// Region-specific configuration for the fleet.
    std::vector<models::ApiRegionConfig> regions;
    std::optional<models::ApiFleetArtifactsSampleRules> sampling_rules;
};

inline void from_json(nlohmann::json const& j, ApiAMSRegionsResponse& o)
{
    if (j.contains("regions") && !j.at("regions").is_null())
        o.regions = j.at("regions").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ApiAMSRegionsResponse const& o)
{
    j = nlohmann::json{};
    if (o.regions.has_value())
        j["regions"] = o.regions.value();
}
inline void from_json(nlohmann::json const& j, ApiAccountCreateRequest& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApiAccountCreateRequest const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ApiAccountLimits& o)
{
    if (j.contains("allowedNodeClasses") && !j.at("allowedNodeClasses").is_null())
        o.allowed_node_classes = j.at("allowedNodeClasses").get<std::vector<std::string>>();
    if (j.contains("allowedRegions") && !j.at("allowedRegions").is_null())
        o.allowed_regions = j.at("allowedRegions").get<std::vector<std::string>>();
    if (j.contains("fleetCount") && !j.at("fleetCount").is_null())
        o.fleet_count = j.at("fleetCount").get<int32_t>();
    if (j.contains("fleetVmCount") && !j.at("fleetVmCount").is_null())
        o.fleet_vm_count = j.at("fleetVmCount").get<int32_t>();
    if (j.contains("imageStorageQuotaBytes") && !j.at("imageStorageQuotaBytes").is_null())
        o.image_storage_quota_bytes = j.at("imageStorageQuotaBytes").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ApiAccountLimits const& o)
{
    j = nlohmann::json{};
    if (o.allowed_node_classes.has_value())
        j["allowedNodeClasses"] = o.allowed_node_classes.value();
    if (o.allowed_regions.has_value())
        j["allowedRegions"] = o.allowed_regions.value();
    if (o.fleet_count.has_value())
        j["fleetCount"] = o.fleet_count.value();
    if (o.fleet_vm_count.has_value())
        j["fleetVmCount"] = o.fleet_vm_count.value();
    if (o.image_storage_quota_bytes.has_value())
        j["imageStorageQuotaBytes"] = o.image_storage_quota_bytes.value();
}
inline void from_json(nlohmann::json const& j, ApiAccountLinkRequest& o)
{
    if (j.contains("token") && !j.at("token").is_null())
        j.at("token").get_to(o.token);
}
inline void to_json(nlohmann::json& j, ApiAccountLinkRequest const& o)
{
    j = nlohmann::json{
        {"token", o.token}};
}
inline void from_json(nlohmann::json const& j, ApiAccountLinkTokenResponse& o)
{
    if (j.contains("token") && !j.at("token").is_null())
        j.at("token").get_to(o.token);
}
inline void to_json(nlohmann::json& j, ApiAccountLinkTokenResponse const& o)
{
    j = nlohmann::json{
        {"token", o.token}};
}
inline void from_json(nlohmann::json const& j, ApiArtifactSamplingRule& o)
{
    if (j.contains("collect") && !j.at("collect").is_null())
        j.at("collect").get_to(o.collect);
    if (j.contains("percentage") && !j.at("percentage").is_null())
        j.at("percentage").get_to(o.percentage);
}
inline void to_json(nlohmann::json& j, ApiArtifactSamplingRule const& o)
{
    j = nlohmann::json{
        {"collect", o.collect},
        {"percentage", o.percentage}};
}
inline void from_json(nlohmann::json const& j, ApiArtifactURLResponse& o)
{
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ApiArtifactURLResponse const& o)
{
    j = nlohmann::json{
        {"url", o.url}};
}
inline void from_json(nlohmann::json const& j, ApiArtifactUsageResponse& o)
{
    if (j.contains("quotaBytes") && !j.at("quotaBytes").is_null())
        j.at("quotaBytes").get_to(o.quota_bytes);
    if (j.contains("remainingBytes") && !j.at("remainingBytes").is_null())
        j.at("remainingBytes").get_to(o.remaining_bytes);
    if (j.contains("usedBytes") && !j.at("usedBytes").is_null())
        j.at("usedBytes").get_to(o.used_bytes);
}
inline void to_json(nlohmann::json& j, ApiArtifactUsageResponse const& o)
{
    j = nlohmann::json{
        {"quotaBytes", o.quota_bytes},
        {"remainingBytes", o.remaining_bytes},
        {"usedBytes", o.used_bytes}};
}
inline void from_json(nlohmann::json const& j, ApiCapacity& o)
{
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("vmCount") && !j.at("vmCount").is_null())
        j.at("vmCount").get_to(o.vm_count);
}
inline void to_json(nlohmann::json& j, ApiCapacity const& o)
{
    j = nlohmann::json{
        {"region", o.region},
        {"vmCount", o.vm_count}};
}
inline void from_json(nlohmann::json const& j, ApiDSHostConfiguration& o)
{
    if (j.contains("instanceId") && !j.at("instanceId").is_null())
        j.at("instanceId").get_to(o.instance_id);
    if (j.contains("instanceProvider") && !j.at("instanceProvider").is_null())
        j.at("instanceProvider").get_to(o.instance_provider);
    if (j.contains("instanceType") && !j.at("instanceType").is_null())
        j.at("instanceType").get_to(o.instance_type);
    if (j.contains("serversPerVm") && !j.at("serversPerVm").is_null())
        j.at("serversPerVm").get_to(o.servers_per_vm);
}
inline void to_json(nlohmann::json& j, ApiDSHostConfiguration const& o)
{
    j = nlohmann::json{
        {"instanceId", o.instance_id},
        {"instanceProvider", o.instance_provider},
        {"instanceType", o.instance_type},
        {"serversPerVm", o.servers_per_vm}};
}
inline void from_json(nlohmann::json const& j, ApiDSHostConfigurationParameters& o)
{
    if (j.contains("instanceId") && !j.at("instanceId").is_null())
        j.at("instanceId").get_to(o.instance_id);
    if (j.contains("serversPerVm") && !j.at("serversPerVm").is_null())
        j.at("serversPerVm").get_to(o.servers_per_vm);
}
inline void to_json(nlohmann::json& j, ApiDSHostConfigurationParameters const& o)
{
    j = nlohmann::json{
        {"instanceId", o.instance_id},
        {"serversPerVm", o.servers_per_vm}};
}
inline void from_json(nlohmann::json const& j, ApiDevelopmentServerConfigurationCreateResponse& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApiDevelopmentServerConfigurationCreateResponse const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ApiFleetBulkActionErrorItemResponse& o)
{
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        o.error_message = j.at("errorMessage").get<std::string>();
    if (j.contains("errorType") && !j.at("errorType").is_null())
        o.error_type = j.at("errorType").get<std::string>();
    if (j.contains("fleetId") && !j.at("fleetId").is_null())
        j.at("fleetId").get_to(o.fleet_id);
}
inline void to_json(nlohmann::json& j, ApiFleetBulkActionErrorItemResponse const& o)
{
    j = nlohmann::json{
        {"fleetId", o.fleet_id}};
    if (o.error_message.has_value())
        j["errorMessage"] = o.error_message.value();
    if (o.error_type.has_value())
        j["errorType"] = o.error_type.value();
}
inline void from_json(nlohmann::json const& j, ApiFleetBulkDeleteRequest& o)
{
    if (j.contains("fleetIds") && !j.at("fleetIds").is_null())
        j.at("fleetIds").get_to(o.fleet_ids);
}
inline void to_json(nlohmann::json& j, ApiFleetBulkDeleteRequest const& o)
{
    j = nlohmann::json{
        {"fleetIds", o.fleet_ids}};
}
inline void from_json(nlohmann::json const& j, ApiFleetClaimByKeysReq& o)
{
    if (j.contains("claimKeys") && !j.at("claimKeys").is_null())
        j.at("claimKeys").get_to(o.claim_keys);
    if (j.contains("regions") && !j.at("regions").is_null())
        j.at("regions").get_to(o.regions);
    if (j.contains("sessionId") && !j.at("sessionId").is_null())
        j.at("sessionId").get_to(o.session_id);
}
inline void to_json(nlohmann::json& j, ApiFleetClaimByKeysReq const& o)
{
    j = nlohmann::json{
        {"claimKeys", o.claim_keys},
        {"regions", o.regions},
        {"sessionId", o.session_id}};
}
inline void from_json(nlohmann::json const& j, ApiFleetClaimReq& o)
{
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("sessionId") && !j.at("sessionId").is_null())
        j.at("sessionId").get_to(o.session_id);
}
inline void to_json(nlohmann::json& j, ApiFleetClaimReq const& o)
{
    j = nlohmann::json{
        {"region", o.region},
        {"sessionId", o.session_id}};
}
inline void from_json(nlohmann::json const& j, ApiFleetClaimResponse& o)
{
    if (j.contains("fleetId") && !j.at("fleetId").is_null())
        j.at("fleetId").get_to(o.fleet_id);
    if (j.contains("ip") && !j.at("ip").is_null())
        j.at("ip").get_to(o.ip);
    if (j.contains("ports") && !j.at("ports").is_null())
        j.at("ports").get_to(o.ports);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("serverId") && !j.at("serverId").is_null())
        j.at("serverId").get_to(o.server_id);
}
inline void to_json(nlohmann::json& j, ApiFleetClaimResponse const& o)
{
    j = nlohmann::json{
        {"fleetId", o.fleet_id},
        {"ip", o.ip},
        {"ports", o.ports},
        {"region", o.region},
        {"serverId", o.server_id}};
}
inline void from_json(nlohmann::json const& j, ApiFleetCreateResponse& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}
inline void to_json(nlohmann::json& j, ApiFleetCreateResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
}
inline void from_json(nlohmann::json const& j, ApiFleetRegionalServerCounts& o)
{
    if (j.contains("claimedServerCount") && !j.at("claimedServerCount").is_null())
        j.at("claimedServerCount").get_to(o.claimed_server_count);
    if (j.contains("readyServerCount") && !j.at("readyServerCount").is_null())
        j.at("readyServerCount").get_to(o.ready_server_count);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("runningVmCount") && !j.at("runningVmCount").is_null())
        j.at("runningVmCount").get_to(o.running_vm_count);
    if (j.contains("targetDsCount") && !j.at("targetDsCount").is_null())
        j.at("targetDsCount").get_to(o.target_ds_count);
    if (j.contains("targetVmCount") && !j.at("targetVmCount").is_null())
        j.at("targetVmCount").get_to(o.target_vm_count);
}
inline void to_json(nlohmann::json& j, ApiFleetRegionalServerCounts const& o)
{
    j = nlohmann::json{
        {"claimedServerCount", o.claimed_server_count},
        {"readyServerCount", o.ready_server_count},
        {"region", o.region},
        {"runningVmCount", o.running_vm_count},
        {"targetDsCount", o.target_ds_count},
        {"targetVmCount", o.target_vm_count}};
}
inline void from_json(nlohmann::json const& j, ApiImageStorage& o)
{
    if (j.contains("currentMarkedForDeletionBytes") && !j.at("currentMarkedForDeletionBytes").is_null())
        j.at("currentMarkedForDeletionBytes").get_to(o.current_marked_for_deletion_bytes);
    if (j.contains("currentUsageBytes") && !j.at("currentUsageBytes").is_null())
        j.at("currentUsageBytes").get_to(o.current_usage_bytes);
    if (j.contains("quotaBytes") && !j.at("quotaBytes").is_null())
        j.at("quotaBytes").get_to(o.quota_bytes);
}
inline void to_json(nlohmann::json& j, ApiImageStorage const& o)
{
    j = nlohmann::json{
        {"currentMarkedForDeletionBytes", o.current_marked_for_deletion_bytes},
        {"currentUsageBytes", o.current_usage_bytes},
        {"quotaBytes", o.quota_bytes}};
}
inline void from_json(nlohmann::json const& j, ApiImageUpdate& o)
{
    if (j.contains("addedTags") && !j.at("addedTags").is_null())
        j.at("addedTags").get_to(o.added_tags);
    if (j.contains("isProtected") && !j.at("isProtected").is_null())
        o.is_protected = j.at("isProtected").get<bool>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("removedTags") && !j.at("removedTags").is_null())
        j.at("removedTags").get_to(o.removed_tags);
}
inline void to_json(nlohmann::json& j, ApiImageUpdate const& o)
{
    j = nlohmann::json{
        {"addedTags", o.added_tags},
        {"removedTags", o.removed_tags}};
    if (o.is_protected.has_value())
        j["isProtected"] = o.is_protected.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
}
inline void from_json(nlohmann::json const& j, ApiPagingInfo& o)
{
    if (j.contains("currentPage") && !j.at("currentPage").is_null())
        j.at("currentPage").get_to(o.current_page);
    if (j.contains("hasNext") && !j.at("hasNext").is_null())
        j.at("hasNext").get_to(o.has_next);
    if (j.contains("hasPages") && !j.at("hasPages").is_null())
        j.at("hasPages").get_to(o.has_pages);
    if (j.contains("hasPrev") && !j.at("hasPrev").is_null())
        j.at("hasPrev").get_to(o.has_prev);
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("pageNums") && !j.at("pageNums").is_null())
        j.at("pageNums").get_to(o.page_nums);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
    if (j.contains("total") && !j.at("total").is_null())
        j.at("total").get_to(o.total);
}
inline void to_json(nlohmann::json& j, ApiPagingInfo const& o)
{
    j = nlohmann::json{
        {"currentPage", o.current_page},
        {"hasNext", o.has_next},
        {"hasPages", o.has_pages},
        {"hasPrev", o.has_prev},
        {"next", o.next},
        {"pageNums", o.page_nums},
        {"previous", o.previous},
        {"total", o.total}};
}
inline void from_json(nlohmann::json const& j, ApiPortConfiguration& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("protocol") && !j.at("protocol").is_null())
        j.at("protocol").get_to(o.protocol);
}
inline void to_json(nlohmann::json& j, ApiPortConfiguration const& o)
{
    j = nlohmann::json{
        {"name", o.name},
        {"protocol", o.protocol}};
}
inline void from_json(nlohmann::json const& j, ApiReferencingFleet& o)
{
    if (j.contains("environment") && !j.at("environment").is_null())
        j.at("environment").get_to(o.environment);
    if (j.contains("fleetId") && !j.at("fleetId").is_null())
        j.at("fleetId").get_to(o.fleet_id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, ApiReferencingFleet const& o)
{
    j = nlohmann::json{
        {"environment", o.environment},
        {"fleetId", o.fleet_id},
        {"namespace", o.namespace_}};
}
inline void from_json(nlohmann::json const& j, ApiRegionConfig& o)
{
    if (j.contains("bufferSize") && !j.at("bufferSize").is_null())
        j.at("bufferSize").get_to(o.buffer_size);
    if (j.contains("dynamicBuffer") && !j.at("dynamicBuffer").is_null())
        j.at("dynamicBuffer").get_to(o.dynamic_buffer);
    if (j.contains("maxServerCount") && !j.at("maxServerCount").is_null())
        j.at("maxServerCount").get_to(o.max_server_count);
    if (j.contains("minServerCount") && !j.at("minServerCount").is_null())
        j.at("minServerCount").get_to(o.min_server_count);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("state") && !j.at("state").is_null())
        o.state = j.at("state").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApiRegionConfig const& o)
{
    j = nlohmann::json{
        {"bufferSize", o.buffer_size},
        {"dynamicBuffer", o.dynamic_buffer},
        {"maxServerCount", o.max_server_count},
        {"minServerCount", o.min_server_count},
        {"region", o.region}};
    if (o.state.has_value())
        j["state"] = o.state.value();
}
inline void from_json(nlohmann::json const& j, ApiTimeout& o)
{
    if (j.contains("claim") && !j.at("claim").is_null())
        o.claim = j.at("claim").get<int64_t>();
    if (j.contains("creation") && !j.at("creation").is_null())
        o.creation = j.at("creation").get<int64_t>();
    if (j.contains("drain") && !j.at("drain").is_null())
        o.drain = j.at("drain").get<int64_t>();
    if (j.contains("session") && !j.at("session").is_null())
        o.session = j.at("session").get<int64_t>();
    if (j.contains("unresponsive") && !j.at("unresponsive").is_null())
        o.unresponsive = j.at("unresponsive").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ApiTimeout const& o)
{
    j = nlohmann::json{};
    if (o.claim.has_value())
        j["claim"] = o.claim.value();
    if (o.creation.has_value())
        j["creation"] = o.creation.value();
    if (o.drain.has_value())
        j["drain"] = o.drain.value();
    if (o.session.has_value())
        j["session"] = o.session.value();
    if (o.unresponsive.has_value())
        j["unresponsive"] = o.unresponsive.value();
}
inline void from_json(nlohmann::json const& j, ApiUpdateServerRequest& o)
{
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApiUpdateServerRequest const& o)
{
    j = nlohmann::json{
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, PaginationPaginationInfo& o)
{
    if (j.contains("first") && !j.at("first").is_null())
        j.at("first").get_to(o.first);
    if (j.contains("last") && !j.at("last").is_null())
        j.at("last").get_to(o.last);
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
    if (j.contains("total") && !j.at("total").is_null())
        j.at("total").get_to(o.total);
}
inline void to_json(nlohmann::json& j, PaginationPaginationInfo const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous},
        {"total", o.total}};
}
inline void from_json(nlohmann::json const& j, ResponseErrorResponse& o)
{
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
    if (j.contains("errorType") && !j.at("errorType").is_null())
        j.at("errorType").get_to(o.error_type);
    if (j.contains("traceId") && !j.at("traceId").is_null())
        j.at("traceId").get_to(o.trace_id);
}
inline void to_json(nlohmann::json& j, ResponseErrorResponse const& o)
{
    j = nlohmann::json{
        {"errorMessage", o.error_message},
        {"errorType", o.error_type},
        {"traceId", o.trace_id}};
}
inline void from_json(nlohmann::json const& j, ApiAccountCreateResponse& o)
{
    if (j.contains("Limits") && !j.at("Limits").is_null())
        j.at("Limits").get_to(o.limits);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespaces") && !j.at("namespaces").is_null())
        j.at("namespaces").get_to(o.namespaces);
}
inline void to_json(nlohmann::json& j, ApiAccountCreateResponse const& o)
{
    j = nlohmann::json{
        {"Limits", o.limits},
        {"id", o.id},
        {"name", o.name},
        {"namespaces", o.namespaces}};
}
inline void from_json(nlohmann::json const& j, ApiAccountLinkResponse& o)
{
    if (j.contains("Limits") && !j.at("Limits").is_null())
        j.at("Limits").get_to(o.limits);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespaces") && !j.at("namespaces").is_null())
        j.at("namespaces").get_to(o.namespaces);
}
inline void to_json(nlohmann::json& j, ApiAccountLinkResponse const& o)
{
    j = nlohmann::json{
        {"Limits", o.limits},
        {"id", o.id},
        {"name", o.name},
        {"namespaces", o.namespaces}};
}
inline void from_json(nlohmann::json const& j, ApiAccountResponse& o)
{
    if (j.contains("Limits") && !j.at("Limits").is_null())
        j.at("Limits").get_to(o.limits);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespaces") && !j.at("namespaces").is_null())
        j.at("namespaces").get_to(o.namespaces);
}
inline void to_json(nlohmann::json& j, ApiAccountResponse const& o)
{
    j = nlohmann::json{
        {"Limits", o.limits},
        {"id", o.id},
        {"name", o.name},
        {"namespaces", o.namespaces}};
}
inline void from_json(nlohmann::json const& j, ApiArtifactTypeSamplingRules& o)
{
    if (j.contains("crashed") && !j.at("crashed").is_null())
        j.at("crashed").get_to(o.crashed);
    if (j.contains("success") && !j.at("success").is_null())
        j.at("success").get_to(o.success);
    if (j.contains("unclaimed") && !j.at("unclaimed").is_null())
        o.unclaimed = j.at("unclaimed").get<models::ApiArtifactSamplingRule>();
}
inline void to_json(nlohmann::json& j, ApiArtifactTypeSamplingRules const& o)
{
    j = nlohmann::json{
        {"crashed", o.crashed},
        {"success", o.success}};
    if (o.unclaimed.has_value())
        j["unclaimed"] = o.unclaimed.value();
}
inline void from_json(nlohmann::json const& j, ApiCoredumpSamplingRules& o)
{
    if (j.contains("crashed") && !j.at("crashed").is_null())
        j.at("crashed").get_to(o.crashed);
}
inline void to_json(nlohmann::json& j, ApiCoredumpSamplingRules const& o)
{
    j = nlohmann::json{
        {"crashed", o.crashed}};
}
inline void from_json(nlohmann::json const& j, ApiInstanceType& o)
{
    if (j.contains("capacity") && !j.at("capacity").is_null())
        j.at("capacity").get_to(o.capacity);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isBaremetal") && !j.at("isBaremetal").is_null())
        j.at("isBaremetal").get_to(o.is_baremetal);
    if (j.contains("memoryGiB") && !j.at("memoryGiB").is_null())
        j.at("memoryGiB").get_to(o.memory_gi_b);
    if (j.contains("minSpeed") && !j.at("minSpeed").is_null())
        j.at("minSpeed").get_to(o.min_speed);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("ownerAccountId") && !j.at("ownerAccountId").is_null())
        j.at("ownerAccountId").get_to(o.owner_account_id);
    if (j.contains("processorArchitecture") && !j.at("processorArchitecture").is_null())
        j.at("processorArchitecture").get_to(o.processor_architecture);
    if (j.contains("provider") && !j.at("provider").is_null())
        j.at("provider").get_to(o.provider);
    if (j.contains("virtualCpu") && !j.at("virtualCpu").is_null())
        j.at("virtualCpu").get_to(o.virtual_cpu);
}
inline void to_json(nlohmann::json& j, ApiInstanceType const& o)
{
    j = nlohmann::json{
        {"capacity", o.capacity},
        {"description", o.description},
        {"id", o.id},
        {"isBaremetal", o.is_baremetal},
        {"memoryGiB", o.memory_gi_b},
        {"minSpeed", o.min_speed},
        {"name", o.name},
        {"ownerAccountId", o.owner_account_id},
        {"processorArchitecture", o.processor_architecture},
        {"provider", o.provider},
        {"virtualCpu", o.virtual_cpu}};
}
inline void from_json(nlohmann::json const& j, ApiFleetBulkDeleteResponse& o)
{
    if (j.contains("errors") && !j.at("errors").is_null())
        j.at("errors").get_to(o.errors);
    if (j.contains("successCount") && !j.at("successCount").is_null())
        j.at("successCount").get_to(o.success_count);
    if (j.contains("totalCount") && !j.at("totalCount").is_null())
        j.at("totalCount").get_to(o.total_count);
}
inline void to_json(nlohmann::json& j, ApiFleetBulkDeleteResponse const& o)
{
    j = nlohmann::json{
        {"errors", o.errors},
        {"successCount", o.success_count},
        {"totalCount", o.total_count}};
}
inline void from_json(nlohmann::json const& j, ApiFleetListItemResponse& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("counts") && !j.at("counts").is_null())
        j.at("counts").get_to(o.counts);
    if (j.contains("fallbackFleet") && !j.at("fallbackFleet").is_null())
        j.at("fallbackFleet").get_to(o.fallback_fleet);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("image") && !j.at("image").is_null())
        j.at("image").get_to(o.image);
    if (j.contains("instanceProvider") && !j.at("instanceProvider").is_null())
        j.at("instanceProvider").get_to(o.instance_provider);
    if (j.contains("isLocal") && !j.at("isLocal").is_null())
        j.at("isLocal").get_to(o.is_local);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("onDemand") && !j.at("onDemand").is_null())
        j.at("onDemand").get_to(o.on_demand);
    if (j.contains("primaryFleet") && !j.at("primaryFleet").is_null())
        j.at("primaryFleet").get_to(o.primary_fleet);
    if (j.contains("regions") && !j.at("regions").is_null())
        j.at("regions").get_to(o.regions);
}
inline void to_json(nlohmann::json& j, ApiFleetListItemResponse const& o)
{
    j = nlohmann::json{
        {"active", o.active},
        {"counts", o.counts},
        {"fallbackFleet", o.fallback_fleet},
        {"id", o.id},
        {"image", o.image},
        {"instanceProvider", o.instance_provider},
        {"isLocal", o.is_local},
        {"name", o.name},
        {"onDemand", o.on_demand},
        {"primaryFleet", o.primary_fleet},
        {"regions", o.regions}};
}
inline void from_json(nlohmann::json const& j, ApiDevelopmentServerConfigurationCreateRequest& o)
{
    if (j.contains("commandLineArguments") && !j.at("commandLineArguments").is_null())
        j.at("commandLineArguments").get_to(o.command_line_arguments);
    if (j.contains("expiresAt") && !j.at("expiresAt").is_null())
        o.expires_at = j.at("expiresAt").get<std::string>();
    if (j.contains("imageId") && !j.at("imageId").is_null())
        j.at("imageId").get_to(o.image_id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApiDevelopmentServerConfigurationCreateRequest const& o)
{
    j = nlohmann::json{
        {"commandLineArguments", o.command_line_arguments},
        {"imageId", o.image_id},
        {"name", o.name}};
    if (o.expires_at.has_value())
        j["expiresAt"] = o.expires_at.value();
}
inline void from_json(nlohmann::json const& j, ApiDevelopmentServerConfigurationGetResponse& o)
{
    if (j.contains("commandLineArguments") && !j.at("commandLineArguments").is_null())
        j.at("commandLineArguments").get_to(o.command_line_arguments);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("expiresAt") && !j.at("expiresAt").is_null())
        o.expires_at = j.at("expiresAt").get<std::string>();
    if (j.contains("imageId") && !j.at("imageId").is_null())
        j.at("imageId").get_to(o.image_id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApiDevelopmentServerConfigurationGetResponse const& o)
{
    j = nlohmann::json{
        {"commandLineArguments", o.command_line_arguments},
        {"imageId", o.image_id},
        {"name", o.name}};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.expires_at.has_value())
        j["expiresAt"] = o.expires_at.value();
}
inline void from_json(nlohmann::json const& j, ApiDevelopmentServerConfigurationUpdateRequest& o)
{
    if (j.contains("commandLineArguments") && !j.at("commandLineArguments").is_null())
        o.command_line_arguments = j.at("commandLineArguments").get<std::string>();
    if (j.contains("expiresAt") && !j.at("expiresAt").is_null())
        o.expires_at = j.at("expiresAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApiDevelopmentServerConfigurationUpdateRequest const& o)
{
    j = nlohmann::json{};
    if (o.command_line_arguments.has_value())
        j["commandLineArguments"] = o.command_line_arguments.value();
    if (o.expires_at.has_value())
        j["expiresAt"] = o.expires_at.value();
}
inline void from_json(nlohmann::json const& j, ApiFleetServerConnectionInfoResponse& o)
{
    if (j.contains("expiresAt") && !j.at("expiresAt").is_null())
        j.at("expiresAt").get_to(o.expires_at);
    if (j.contains("host") && !j.at("host").is_null())
        j.at("host").get_to(o.host);
    if (j.contains("logstreamPort") && !j.at("logstreamPort").is_null())
        j.at("logstreamPort").get_to(o.logstream_port);
    if (j.contains("secret") && !j.at("secret").is_null())
        j.at("secret").get_to(o.secret);
}
inline void to_json(nlohmann::json& j, ApiFleetServerConnectionInfoResponse const& o)
{
    j = nlohmann::json{
        {"expiresAt", o.expires_at},
        {"host", o.host},
        {"logstreamPort", o.logstream_port},
        {"secret", o.secret}};
}
inline void from_json(nlohmann::json const& j, ApiFleetServerInfoResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("fleetId") && !j.at("fleetId").is_null())
        j.at("fleetId").get_to(o.fleet_id);
    if (j.contains("fleetName") && !j.at("fleetName").is_null())
        j.at("fleetName").get_to(o.fleet_name);
    if (j.contains("imageCmd") && !j.at("imageCmd").is_null())
        j.at("imageCmd").get_to(o.image_cmd);
    if (j.contains("imageId") && !j.at("imageId").is_null())
        j.at("imageId").get_to(o.image_id);
    if (j.contains("instanceType") && !j.at("instanceType").is_null())
        j.at("instanceType").get_to(o.instance_type);
    if (j.contains("ipAddress") && !j.at("ipAddress").is_null())
        j.at("ipAddress").get_to(o.ip_address);
    if (j.contains("portConfiguration") && !j.at("portConfiguration").is_null())
        j.at("portConfiguration").get_to(o.port_configuration);
    if (j.contains("ports") && !j.at("ports").is_null())
        j.at("ports").get_to(o.ports);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("serverConfiguration") && !j.at("serverConfiguration").is_null())
        j.at("serverConfiguration").get_to(o.server_configuration);
    if (j.contains("serverId") && !j.at("serverId").is_null())
        j.at("serverId").get_to(o.server_id);
    if (j.contains("sessionId") && !j.at("sessionId").is_null())
        j.at("sessionId").get_to(o.session_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApiFleetServerInfoResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"fleetId", o.fleet_id},
        {"fleetName", o.fleet_name},
        {"imageCmd", o.image_cmd},
        {"imageId", o.image_id},
        {"instanceType", o.instance_type},
        {"ipAddress", o.ip_address},
        {"portConfiguration", o.port_configuration},
        {"ports", o.ports},
        {"region", o.region},
        {"serverConfiguration", o.server_configuration},
        {"serverId", o.server_id},
        {"sessionId", o.session_id},
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ApiImageDeploymentProfile& o)
{
    if (j.contains("commandLine") && !j.at("commandLine").is_null())
        j.at("commandLine").get_to(o.command_line);
    if (j.contains("imageId") && !j.at("imageId").is_null())
        j.at("imageId").get_to(o.image_id);
    if (j.contains("portConfigurations") && !j.at("portConfigurations").is_null())
        j.at("portConfigurations").get_to(o.port_configurations);
    if (j.contains("timeout") && !j.at("timeout").is_null())
        o.timeout = j.at("timeout").get<models::ApiTimeout>();
}
inline void to_json(nlohmann::json& j, ApiImageDeploymentProfile const& o)
{
    j = nlohmann::json{
        {"commandLine", o.command_line},
        {"imageId", o.image_id},
        {"portConfigurations", o.port_configurations}};
    if (o.timeout.has_value())
        j["timeout"] = o.timeout.value();
}
inline void from_json(nlohmann::json const& j, ApiArtifactResponse& o)
{
    if (j.contains("artifactType") && !j.at("artifactType").is_null())
        j.at("artifactType").get_to(o.artifact_type);
    if (j.contains("createdOn") && !j.at("createdOn").is_null())
        j.at("createdOn").get_to(o.created_on);
    if (j.contains("dsId") && !j.at("dsId").is_null())
        j.at("dsId").get_to(o.ds_id);
    if (j.contains("expiresOn") && !j.at("expiresOn").is_null())
        j.at("expiresOn").get_to(o.expires_on);
    if (j.contains("filename") && !j.at("filename").is_null())
        j.at("filename").get_to(o.filename);
    if (j.contains("fleetId") && !j.at("fleetId").is_null())
        j.at("fleetId").get_to(o.fleet_id);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("imageId") && !j.at("imageId").is_null())
        j.at("imageId").get_to(o.image_id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("reason") && !j.at("reason").is_null())
        o.reason = j.at("reason").get<std::string>();
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("sizeBytes") && !j.at("sizeBytes").is_null())
        j.at("sizeBytes").get_to(o.size_bytes);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApiArtifactResponse const& o)
{
    j = nlohmann::json{
        {"artifactType", o.artifact_type},
        {"createdOn", o.created_on},
        {"dsId", o.ds_id},
        {"expiresOn", o.expires_on},
        {"filename", o.filename},
        {"fleetId", o.fleet_id},
        {"id", o.id},
        {"imageId", o.image_id},
        {"namespace", o.namespace_},
        {"region", o.region},
        {"sizeBytes", o.size_bytes},
        {"status", o.status}};
    if (o.reason.has_value())
        j["reason"] = o.reason.value();
}
inline void from_json(nlohmann::json const& j, ApiDSHistoryEvent& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("exitCode") && !j.at("exitCode").is_null())
        j.at("exitCode").get_to(o.exit_code);
    if (j.contains("ipAddress") && !j.at("ipAddress").is_null())
        j.at("ipAddress").get_to(o.ip_address);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("serverId") && !j.at("serverId").is_null())
        j.at("serverId").get_to(o.server_id);
    if (j.contains("sessionId") && !j.at("sessionId").is_null())
        j.at("sessionId").get_to(o.session_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApiDSHistoryEvent const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"exitCode", o.exit_code},
        {"ipAddress", o.ip_address},
        {"reason", o.reason},
        {"region", o.region},
        {"serverId", o.server_id},
        {"sessionId", o.session_id},
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ApiFleetServerHistoryEventResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("exitCode") && !j.at("exitCode").is_null())
        j.at("exitCode").get_to(o.exit_code);
    if (j.contains("fleetId") && !j.at("fleetId").is_null())
        j.at("fleetId").get_to(o.fleet_id);
    if (j.contains("newState") && !j.at("newState").is_null())
        j.at("newState").get_to(o.new_state);
    if (j.contains("oldState") && !j.at("oldState").is_null())
        j.at("oldState").get_to(o.old_state);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("serverId") && !j.at("serverId").is_null())
        j.at("serverId").get_to(o.server_id);
}
inline void to_json(nlohmann::json& j, ApiFleetServerHistoryEventResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"exitCode", o.exit_code},
        {"fleetId", o.fleet_id},
        {"newState", o.new_state},
        {"oldState", o.old_state},
        {"reason", o.reason},
        {"serverId", o.server_id}};
}
inline void from_json(nlohmann::json const& j, ApiImageDetails& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("deleteAt") && !j.at("deleteAt").is_null())
        o.delete_at = j.at("deleteAt").get<std::string>();
    if (j.contains("executable") && !j.at("executable").is_null())
        j.at("executable").get_to(o.executable);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isProtected") && !j.at("isProtected").is_null())
        j.at("isProtected").get_to(o.is_protected);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("referencingFleets") && !j.at("referencingFleets").is_null())
        j.at("referencingFleets").get_to(o.referencing_fleets);
    if (j.contains("sizeInByte") && !j.at("sizeInByte").is_null())
        j.at("sizeInByte").get_to(o.size_in_byte);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("targetArchitecture") && !j.at("targetArchitecture").is_null())
        j.at("targetArchitecture").get_to(o.target_architecture);
    if (j.contains("uploadedAt") && !j.at("uploadedAt").is_null())
        j.at("uploadedAt").get_to(o.uploaded_at);
    if (j.contains("uploadedBy") && !j.at("uploadedBy").is_null())
        j.at("uploadedBy").get_to(o.uploaded_by);
}
inline void to_json(nlohmann::json& j, ApiImageDetails const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"executable", o.executable},
        {"id", o.id},
        {"isProtected", o.is_protected},
        {"name", o.name},
        {"referencingFleets", o.referencing_fleets},
        {"sizeInByte", o.size_in_byte},
        {"status", o.status},
        {"tags", o.tags},
        {"targetArchitecture", o.target_architecture},
        {"uploadedAt", o.uploaded_at},
        {"uploadedBy", o.uploaded_by}};
    if (o.delete_at.has_value())
        j["deleteAt"] = o.delete_at.value();
}
inline void from_json(nlohmann::json const& j, ApiImageListItem& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("deleteAt") && !j.at("deleteAt").is_null())
        o.delete_at = j.at("deleteAt").get<std::string>();
    if (j.contains("executable") && !j.at("executable").is_null())
        j.at("executable").get_to(o.executable);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isProtected") && !j.at("isProtected").is_null())
        j.at("isProtected").get_to(o.is_protected);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("referencingConfigs") && !j.at("referencingConfigs").is_null())
        j.at("referencingConfigs").get_to(o.referencing_configs);
    if (j.contains("referencingFleets") && !j.at("referencingFleets").is_null())
        j.at("referencingFleets").get_to(o.referencing_fleets);
    if (j.contains("sizeInByte") && !j.at("sizeInByte").is_null())
        j.at("sizeInByte").get_to(o.size_in_byte);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("targetArchitecture") && !j.at("targetArchitecture").is_null())
        j.at("targetArchitecture").get_to(o.target_architecture);
    if (j.contains("uploadedAt") && !j.at("uploadedAt").is_null())
        j.at("uploadedAt").get_to(o.uploaded_at);
    if (j.contains("uploadedBy") && !j.at("uploadedBy").is_null())
        j.at("uploadedBy").get_to(o.uploaded_by);
}
inline void to_json(nlohmann::json& j, ApiImageListItem const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"executable", o.executable},
        {"id", o.id},
        {"isProtected", o.is_protected},
        {"name", o.name},
        {"referencingConfigs", o.referencing_configs},
        {"referencingFleets", o.referencing_fleets},
        {"sizeInByte", o.size_in_byte},
        {"status", o.status},
        {"tags", o.tags},
        {"targetArchitecture", o.target_architecture},
        {"uploadedAt", o.uploaded_at},
        {"uploadedBy", o.uploaded_by}};
    if (o.delete_at.has_value())
        j["deleteAt"] = o.delete_at.value();
}
inline void from_json(nlohmann::json const& j, ApiQoSServer& o)
{
    if (j.contains("alias") && !j.at("alias").is_null())
        j.at("alias").get_to(o.alias);
    if (j.contains("ip") && !j.at("ip").is_null())
        j.at("ip").get_to(o.ip);
    if (j.contains("last_update") && !j.at("last_update").is_null())
        j.at("last_update").get_to(o.last_update);
    if (j.contains("port") && !j.at("port").is_null())
        j.at("port").get_to(o.port);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApiQoSServer const& o)
{
    j = nlohmann::json{
        {"alias", o.alias},
        {"ip", o.ip},
        {"last_update", o.last_update},
        {"port", o.port},
        {"region", o.region},
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ApiFleetArtifactsSampleRules& o)
{
    if (j.contains("coredumps") && !j.at("coredumps").is_null())
        j.at("coredumps").get_to(o.coredumps);
    if (j.contains("logs") && !j.at("logs").is_null())
        j.at("logs").get_to(o.logs);
}
inline void to_json(nlohmann::json& j, ApiFleetArtifactsSampleRules const& o)
{
    j = nlohmann::json{
        {"coredumps", o.coredumps},
        {"logs", o.logs}};
}
inline void from_json(nlohmann::json const& j, ApiInstanceTypesResponse& o)
{
    if (j.contains("availableInstanceTypes") && !j.at("availableInstanceTypes").is_null())
        j.at("availableInstanceTypes").get_to(o.available_instance_types);
}
inline void to_json(nlohmann::json& j, ApiInstanceTypesResponse const& o)
{
    j = nlohmann::json{
        {"availableInstanceTypes", o.available_instance_types}};
}
inline void from_json(nlohmann::json const& j, ApiFleetListResponse& o)
{
    if (j.contains("fleets") && !j.at("fleets").is_null())
        j.at("fleets").get_to(o.fleets);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApiFleetListResponse const& o)
{
    j = nlohmann::json{
        {"fleets", o.fleets},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApiDevelopmentServerConfigurationListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, ApiDevelopmentServerConfigurationListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging},
        {"totalData", o.total_data}};
}
inline void from_json(nlohmann::json const& j, ApiFleetServersResponse& o)
{
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
    if (j.contains("regions") && !j.at("regions").is_null())
        j.at("regions").get_to(o.regions);
    if (j.contains("servers") && !j.at("servers").is_null())
        j.at("servers").get_to(o.servers);
}
inline void to_json(nlohmann::json& j, ApiFleetServersResponse const& o)
{
    j = nlohmann::json{
        {"paging", o.paging},
        {"regions", o.regions},
        {"servers", o.servers}};
}
inline void from_json(nlohmann::json const& j, ApiArtifactListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, ApiArtifactListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"totalData", o.total_data}};
}
inline void from_json(nlohmann::json const& j, ApiDSHistoryList& o)
{
    if (j.contains("events") && !j.at("events").is_null())
        j.at("events").get_to(o.events);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApiDSHistoryList const& o)
{
    j = nlohmann::json{
        {"events", o.events},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApiFleetServerHistoryResponse& o)
{
    if (j.contains("events") && !j.at("events").is_null())
        j.at("events").get_to(o.events);
}
inline void to_json(nlohmann::json& j, ApiFleetServerHistoryResponse const& o)
{
    j = nlohmann::json{
        {"events", o.events}};
}
inline void from_json(nlohmann::json const& j, ApiImageList& o)
{
    if (j.contains("images") && !j.at("images").is_null())
        j.at("images").get_to(o.images);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApiImageList const& o)
{
    j = nlohmann::json{
        {"images", o.images},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApiQoSEndpointResponse& o)
{
    if (j.contains("servers") && !j.at("servers").is_null())
        j.at("servers").get_to(o.servers);
}
inline void to_json(nlohmann::json& j, ApiQoSEndpointResponse const& o)
{
    j = nlohmann::json{
        {"servers", o.servers}};
}
inline void from_json(nlohmann::json const& j, ApiFleetGetResponse& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("claimKeys") && !j.at("claimKeys").is_null())
        j.at("claimKeys").get_to(o.claim_keys);
    if (j.contains("dsHostConfiguration") && !j.at("dsHostConfiguration").is_null())
        j.at("dsHostConfiguration").get_to(o.ds_host_configuration);
    if (j.contains("fallbackFleet") && !j.at("fallbackFleet").is_null())
        j.at("fallbackFleet").get_to(o.fallback_fleet);
    if (j.contains("hibernateAfterPeriod") && !j.at("hibernateAfterPeriod").is_null())
        o.hibernate_after_period = j.at("hibernateAfterPeriod").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("imageDeploymentProfile") && !j.at("imageDeploymentProfile").is_null())
        j.at("imageDeploymentProfile").get_to(o.image_deployment_profile);
    if (j.contains("isLocal") && !j.at("isLocal").is_null())
        j.at("isLocal").get_to(o.is_local);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("onDemand") && !j.at("onDemand").is_null())
        j.at("onDemand").get_to(o.on_demand);
    if (j.contains("primaryFleet") && !j.at("primaryFleet").is_null())
        j.at("primaryFleet").get_to(o.primary_fleet);
    if (j.contains("regions") && !j.at("regions").is_null())
        j.at("regions").get_to(o.regions);
    if (j.contains("samplingRules") && !j.at("samplingRules").is_null())
        j.at("samplingRules").get_to(o.sampling_rules);
}
inline void to_json(nlohmann::json& j, ApiFleetGetResponse const& o)
{
    j = nlohmann::json{
        {"active", o.active},
        {"claimKeys", o.claim_keys},
        {"dsHostConfiguration", o.ds_host_configuration},
        {"fallbackFleet", o.fallback_fleet},
        {"id", o.id},
        {"imageDeploymentProfile", o.image_deployment_profile},
        {"isLocal", o.is_local},
        {"name", o.name},
        {"onDemand", o.on_demand},
        {"primaryFleet", o.primary_fleet},
        {"regions", o.regions},
        {"samplingRules", o.sampling_rules}};
    if (o.hibernate_after_period.has_value())
        j["hibernateAfterPeriod"] = o.hibernate_after_period.value();
}
inline void from_json(nlohmann::json const& j, ApiFleetParameters& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("claimKeys") && !j.at("claimKeys").is_null())
        o.claim_keys = j.at("claimKeys").get<std::vector<std::string>>();
    if (j.contains("dsHostConfiguration") && !j.at("dsHostConfiguration").is_null())
        j.at("dsHostConfiguration").get_to(o.ds_host_configuration);
    if (j.contains("fallbackFleet") && !j.at("fallbackFleet").is_null())
        o.fallback_fleet = j.at("fallbackFleet").get<std::string>();
    if (j.contains("hibernateAfterPeriod") && !j.at("hibernateAfterPeriod").is_null())
        o.hibernate_after_period = j.at("hibernateAfterPeriod").get<std::string>();
    if (j.contains("imageDeploymentProfile") && !j.at("imageDeploymentProfile").is_null())
        j.at("imageDeploymentProfile").get_to(o.image_deployment_profile);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("onDemand") && !j.at("onDemand").is_null())
        j.at("onDemand").get_to(o.on_demand);
    if (j.contains("regions") && !j.at("regions").is_null())
        j.at("regions").get_to(o.regions);
    if (j.contains("samplingRules") && !j.at("samplingRules").is_null())
        o.sampling_rules = j.at("samplingRules").get<models::ApiFleetArtifactsSampleRules>();
}
inline void to_json(nlohmann::json& j, ApiFleetParameters const& o)
{
    j = nlohmann::json{
        {"active", o.active},
        {"dsHostConfiguration", o.ds_host_configuration},
        {"imageDeploymentProfile", o.image_deployment_profile},
        {"name", o.name},
        {"onDemand", o.on_demand},
        {"regions", o.regions}};
    if (o.claim_keys.has_value())
        j["claimKeys"] = o.claim_keys.value();
    if (o.fallback_fleet.has_value())
        j["fallbackFleet"] = o.fallback_fleet.value();
    if (o.hibernate_after_period.has_value())
        j["hibernateAfterPeriod"] = o.hibernate_after_period.value();
    if (o.sampling_rules.has_value())
        j["samplingRules"] = o.sampling_rules.value();
}

} // namespace accelbyte::ams::models

#endif // !ACCELBYTE_AMS_MODELS_H_