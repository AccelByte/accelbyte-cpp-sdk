// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_MODELS_H_
#define ACCELBYTE_SESSION_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::session::models {

/// Request to create a configuration alert for a namespace.
struct ApimodelsConfigAlertRequestCreate {
    /// Number of days the alert remains active.
    int32_t duration_days;
};
/// Configuration alert settings for a namespace.
struct ApimodelsConfigAlertResponse {
    /// Timestamp of alert creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Number of days the alert remains active.
    int32_t duration_days;
    /// Game namespace the alert applies to.
    std::string namespace_;
    /// Timestamp when the alert was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Request to delete game sessions in bulk.
struct ApimodelsDeleteBulkGameSessionRequest {
    /// List of game session IDs to delete.
    std::vector<std::string> ids;
};
/// Request to delete party sessions in bulk.
struct ApimodelsDeleteBulkPartySessionRequest {
    /// List of party session IDs to delete.
    std::vector<std::string> ids;
};
/// Environment variable configuration with its current and default values.
struct ApimodelsEnvironmentVariableResponse {
    /// Current active value of the environment variable.
    std::optional<std::string> actual_value;
    /// Default value of the environment variable when not explicitly configured.
    std::optional<std::string> default_value;
    std::optional<std::string> description;
    /// Name of the environment variable.
    std::string name;
};
struct ApimodelsGetPasswordResponse {
    std::string password;
};
/// Global configuration settings for the session service.
struct ApimodelsGlobalConfigurationResponse {
    /// List of namespaces excluded from session service metrics collection.
    std::optional<std::vector<std::string>> metric_excluded_namespaces;
    /// Mapping of primary regions to their fallback region lists for DS failover.
    std::map<std::string, nlohmann::json> region_retry_mapping;
    /// List of region-to-URL mappings for DS provider endpoints.
    std::vector<std::string> region_url_mapping;
    /// Game mode identifier used in test environments.
    std::string test_game_mode;
    /// List of region-to-URL mappings used in test environments.
    std::vector<std::string> test_region_url_mapping;
    /// List of AccelByte user IDs targeted for testing.
    std::vector<std::string> test_target_user_i_ds;
    /// Timestamp when the global configuration was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Request to join a session using a join code.
struct ApimodelsJoinByCodeRequest {
    /// Join code for the session to join.
    std::string code;
};
struct ApimodelsJoinSessionRequest {
    std::optional<std::string> password;
};
/// PlayStation Network app server credentials for session synchronization.
struct ApimodelsPSNAppServerCredentialRecord {
    /// PlayStation Network client ID for server-to-server authentication.
    std::string client_id;
    /// PlayStation Network client secret for server-to-server authentication.
    std::string client_secret;
    /// OAuth scope required for PlayStation Network session access.
    std::string scope;
};
/// Cursor-based pagination metadata for navigating result sets.
struct ApimodelsPagination {
    /// URL of the first page of results.
    std::string first;
    /// URL of the last page of results.
    std::string last;
    /// URL of the next page of results, or empty if this is the last page.
    std::string next;
    /// URL of the previous page of results, or empty if this is the first page.
    std::string previous;
};
/// Player platform information including their current platform and cross-play status.
struct ApimodelsPlayerPlatform {
    /// Whether cross-platform play is active for this player. Defaults to false.
    std::optional<bool> crossplay_enabled;
    /// The player's current active platform.
    std::string current_platform;
    /// AccelByte user ID of the player.
    std::string user_id;
};
/// Request to retrieve the current platform for a list of players.
struct ApimodelsPlayersCurrentPlatformRequest {
    /// List of AccelByte user IDs to query platform information for.
    std::vector<std::string> user_i_ds;
};
/// Request to promote a party member to leader.
struct ApimodelsPromoteLeaderRequest {
    /// AccelByte user ID of the member to promote as the new leader.
    std::string leader_id;
};
/// Request to update the global session service configuration.
struct ApimodelsPutGlobalConfigurationRequest {
    /// List of namespaces excluded from session service metrics collection.
    std::vector<std::string> metric_excluded_namespaces;
    /// Mapping of primary regions to their fallback region lists for DS failover.
    std::map<std::string, nlohmann::json> region_retry_mapping;
    /// List of region-to-URL mappings for DS provider endpoints.
    std::vector<std::string> region_url_mapping;
    /// Game mode identifier used in test environments.
    std::string test_game_mode;
    /// List of region-to-URL mappings used in test environments.
    std::vector<std::string> test_region_url_mapping;
    /// List of AccelByte user IDs targeted for testing.
    std::vector<std::string> test_target_user_i_ds;
};
/// Member entry for a session or party creation request.
struct ApimodelsRequestMember {
    /// AccelByte user ID of the member.
    std::string id;
    /// Platform identifier for the member's gaming platform.
    std::string platform_id;
    /// Platform-specific user ID for the member.
    std::string platform_user_id;
};
/// Individual result entry from a bulk game session deletion.
struct ApimodelsResponseDeleteBulkGameSessions {
    /// Error message if the service failed to delete the game session.
    std::string error;
    /// Unique identifier of the game session.
    std::string id;
};
/// Individual result entry from a bulk party session deletion.
struct ApimodelsResponseDeleteBulkPartySessions {
    /// Error message if the service failed to delete the party session.
    std::string error;
    /// Unique identifier of the party session.
    std::string id;
};
/// Shared secret used for session authentication.
struct ApimodelsServerSecret {
    /// Secret value used by the game server to authenticate session requests.
    std::string secret;
};
/// Request to invite a player to a session.
struct ApimodelsSessionInviteRequest {
    /// Optional metadata to attach to the invitation.
    std::optional<std::map<std::string, std::string>> metadata;
    /// Platform identifier of the invited player's gaming platform.
    std::string platform_id;
    /// AccelByte user ID of the player to invite.
    std::string user_id;
};
/// Response after sending a session invitation.
struct ApimodelsSessionInviteResponse {
    /// Platform-specific user ID of the invited player.
    std::string platform_user_id;
};
/// Request to update session storage data.
struct ApimodelsSessionStorageRequest {
    /// Storage data associated with the session leader, as a JSON object.
    std::map<std::string, nlohmann::json> leader;
};
/// Request to signal that a dedicated server is ready to accept players.
struct ApimodelsSetDSReadyRequest {
    /// Whether the dedicated server is ready to accept players. Set to true to mark the DS as ready.
    bool ready;
};
/// Request to update the backfill ticket ID for a game session.
struct ApimodelsUpdateGameSessionBackfillRequest {
    /// New matchmaking backfill ticket ID to associate with the game session.
    std::string backfill_ticket_id;
};
/// Response after updating a member's status in a game session.
struct ApimodelsUpdateGameSessionMemberStatusResponse {
    /// Member's session status (backward-compatible). Valid values: INVITED,JOINED,CONNECTED,DISCONNECTED,DROPPED,REJECTED,KICKED,LEFT,TIMEOUT,TERMINATED,CANCELLED.
    std::string status;
    /// Member's current session status. Valid values: INVITED,JOINED,CONNECTED,DISCONNECTED,DROPPED,REJECTED,KICKED,LEFT,TIMEOUT,TERMINATED,CANCELLED.
    std::string status_v2;
};
/// Request to update dedicated server information for a game session.
struct ApimodelsUpdateGamesessionDSInformationRequest {
    /// Region where the dedicated server runs.
    std::string created_region;
    /// DS deployment name for the dedicated server.
    std::string deployment;
    std::string description;
    /// IP address of the dedicated server.
    std::string ip;
    /// Port number on which the dedicated server is listening.
    int32_t port;
    /// Region where the dedicated server is running.
    std::string region;
    /// Unique identifier of the dedicated server.
    std::string server_id;
    /// DS provider source. Valid values: DSMC, AMS, custom.
    std::string source;
    /// Dedicated server status. Valid values: NEED_TO_REQUEST,REQUESTED,PREPARING,AVAILABLE,FAILED_TO_REQUEST,DS_ERROR,DS_CANCELLED,ENDED,UNKNOWN.
    std::string status;
};
/// Request to update an existing party session.
struct ApimodelsUpdatePartyRequest {
    /// Custom key-value attributes for the party.
    std::map<std::string, nlohmann::json> attributes;
    /// Seconds before the service removes a disconnected member from the party.
    int32_t inactive_timeout;
    /// Seconds a player has to respond to an invitation before it expires.
    int32_t invite_timeout;
    /// Controls who can join the party. Valid values: OPEN, INVITE_ONLY, CLOSED.
    std::string joinability;
    /// Member count cap for the party.
    int32_t max_players;
    /// Member count required for the party.
    int32_t min_players;
    std::optional<std::string> password;
    /// Party type. Valid values: NONE, P2P, DS.
    std::string type;
    /// Current version of the party, used for optimistic concurrency control.
    int32_t version;
};
struct ApimodelsUpdatePasswordRequest {
    std::string new_password;
};
/// Session member details including status and platform information.
struct ApimodelsUserResponse {
    /// AccelByte user ID of the session member.
    std::string id;
    /// Platform identifier for the member's gaming platform.
    std::string platform_id;
    /// Platform-specific user ID for the member.
    std::string platform_user_id;
    /// The member's status before their last websocket disconnect. Valid values: INVITED,JOINED,CONNECTED,DISCONNECTED,DROPPED,REJECTED,KICKED,LEFT,TIMEOUT,TERMINATED,CANCELLED.
    std::optional<std::string> previous_status;
    /// Member's session status (backward-compatible). Valid values: INVITED,JOINED,CONNECTED,DISCONNECTED,DROPPED,REJECTED,KICKED,LEFT,TIMEOUT,TERMINATED,CANCELLED.
    std::string status;
    /// Member's current session status. Valid values: INVITED,JOINED,CONNECTED,DISCONNECTED,DROPPED,REJECTED,KICKED,LEFT,TIMEOUT,TERMINATED,CANCELLED.
    std::string status_v2;
    /// Timestamp when the member's status was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Xbox Live business partner certificate details for native session synchronization.
struct ApimodelsXblCertificateResponseBody {
    /// Base64-encoded bytes of the Xbox Live business partner certificate file.
    std::string business_partner_cert_file_bytes;
    /// File name of the Xbox Live business partner certificate.
    std::string business_partner_cert_file_name;
    /// AccelByte user ID of the administrator who uploaded the certificate.
    std::string created_by;
    /// Game namespace for this certificate.
    std::string namespace_;
    /// Timestamp when the certificate was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Logging configuration for the session service.
struct LogconfigConfiguration {
    /// Log verbosity level. Valid values: debug, info, warn, error, fatal, panic.
    std::optional<std::string> log_level;
};
/// Native platform session member information.
struct ModelNativeSessionMember {
    /// Platform identifier for the member's gaming platform.
    std::string platform_id;
    /// Platform-specific user ID for the member.
    std::string platform_user_id;
    /// AccelByte user ID of the session member.
    std::string user_id;
};
/// Configuration for asynchronous dedicated server request processing.
struct ModelsAsyncProcessDSRequest {
    /// Whether the service processes DS requests asynchronously. Defaults to false.
    std::optional<bool> async;
    /// Timeout in seconds for asynchronous DS request processing.
    std::optional<int64_t> timeout;
};
/// Configuration for the Extend (custom gRPC) session integration.
struct ModelsExtendConfiguration {
    /// Name of the Extend application handling session events.
    std::optional<std::string> app_name;
    /// Custom gRPC URL for the Extend application.
    std::optional<std::string> custom_url;
    /// Bitmask indicating which session lifecycle events the service forwards to the Extend application.
    std::optional<int32_t> function_flag;
};
/// Active session tracking record for a member.
struct ModelsMemberActiveSession {
    /// Timestamp of record creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Unique identifier of this active session record.
    std::string id;
    /// AccelByte user ID of the member.
    std::string member_id;
    /// Game namespace this record belongs to.
    std::string namespace_;
    /// List of session IDs the member is currently active in.
    std::vector<std::string> session_i_ds;
    /// Name of the session configuration template used.
    std::string session_template;
    /// Total number of active sessions for this member.
    int32_t total;
    /// Timestamp when the record was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Native platform session synchronization settings for a session configuration.
struct ModelsNativeSessionSetting {
    /// List of PlayStation system UI menu items to disable for this session.
    std::optional<std::vector<std::string>> psn_disable_system_ui_menu;
    /// PlayStation Network service label identifying the multiplayer service.
    int32_t psn_service_label;
    /// List of PlayStation platforms that support this session type.
    std::optional<std::vector<std::string>> psn_supported_platforms;
    /// Title displayed for this session in native platform interfaces.
    std::string session_title;
    /// Whether the service synchronizes the session with native platform systems. Defaults to false.
    std::optional<bool> should_sync;
    /// Whether cross-platform play applies to Xbox sessions. Defaults to false.
    bool xbox_allow_cross_platform;
    /// Xbox Live sandbox identifier for this session.
    std::string xbox_sandbox_id;
    /// Xbox Live service configuration ID for multiplayer sessions.
    std::string xbox_service_config_id;
    /// Name of the Xbox Live session template used for this session.
    std::string xbox_session_template_name;
    /// Xbox Live title ID for this game.
    std::string xbox_title_id;
    /// Platforms to sync native sessions to. Allowed values: PSN, XBOX, STEAM. Empty means all platforms are active.
    std::optional<std::vector<std::string>> active_platforms;
    /// Map of locale codes to localized session names for native platform display.
    std::optional<std::map<std::string, nlohmann::json>> localized_session_name;
};
/// PlayStation Network app server credentials for native session synchronization.
struct ModelsPSNAppServerCredentials {
    /// PlayStation Network client ID for server-to-server authentication.
    std::string client_id;
    /// PlayStation Network client secret for server-to-server authentication.
    std::string client_secret;
    /// Timestamp of credential storage. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// AccelByte user ID of the administrator who stored the credentials.
    std::string created_by;
    /// OAuth scope required for PlayStation Network session access.
    std::string scope;
    /// Timestamp when the credentials were last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Party membership record associating a party with its member user IDs.
struct ModelsPartyMembers {
    /// Unique identifier of the party.
    std::optional<std::string> party_id;
    /// List of AccelByte user IDs belonging to the party.
    std::optional<std::vector<std::string>> user_i_ds;
};
/// Port configuration for a dedicated server managed by AMS.
struct ModelsPortConfigurationAMS {
    /// Name of the port configuration entry.
    std::string name;
    /// Network protocol for this port.
    std::string protocol;
};
/// Request to reconcile the active session count for a user.
struct ModelsRequestReconcileMaxActiveSession {
    /// AccelByte user ID to reconcile active session limits for.
    std::string user_id;
};
/// Player session activity information including recent play history.
struct ModelsUserInfoResponse {
    /// Timestamp when the player last participated in a session. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> last_played_time;
    /// Name of the matchmaking pool last used by the player.
    std::optional<std::string> match_pool;
    /// Game namespace for the player's activity.
    std::optional<std::string> namespace_;
    /// Name of the platform the player is playing on.
    std::optional<std::string> platform_name;
    /// Name of the session configuration template last used.
    std::optional<std::string> session_template;
    /// AccelByte user ID of the player.
    std::optional<std::string> user_id;
};
/// The user's active gaming platform and corresponding platform identity.
struct ModelsUserPlatformInfo {
    /// Name of the platform.
    std::string name;
    /// AccelByte user ID of the user.
    std::string user_id;
};
/// Xbox Live business partner certificate credential record.
struct ModelsXBLCertificateCredential {
    /// Base64-encoded bytes of the Xbox Live business partner certificate file.
    std::string business_partner_cert_file_bytes;
    /// File name of the Xbox Live business partner certificate.
    std::string business_partner_cert_file_name;
    /// Timestamp of certificate upload. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// AccelByte user ID of the administrator who uploaded the certificate.
    std::string created_by;
    std::optional<std::string> description;
    /// Game namespace for this certificate.
    std::string namespace_;
    /// Timestamp when the certificate was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Standard error response returned by the session service.
struct ResponseError {
    /// Extra error context attributes.
    std::map<std::string, std::string> attributes;
    /// AccelByte error code identifying the specific error condition.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
    /// Short error message.
    std::string message;
    /// Error name or category.
    std::string name;
};
/// Response containing a list of environment variable configurations.
struct ApimodelsEnvironmentVariableListResponse {
    /// List of environment variable entries.
    std::vector<models::ApimodelsEnvironmentVariableResponse> data;
};
/// Request to update platform credentials for native session synchronization.
struct ApimodelsPutPlatformCredentialsRequest {
    models::ApimodelsPSNAppServerCredentialRecord psn;
};
/// Response containing the current platform data for a list of players.
struct ApimodelsPlayersCurrentPlatformResponse {
    /// List of player platform entries.
    std::vector<models::ApimodelsPlayerPlatform> data;
};
/// Request to create a new party session.
struct ApimodelsCreatePartyRequest {
    /// Custom key-value attributes for the party.
    std::map<std::string, nlohmann::json> attributes;
    /// Name of the configuration template to apply to this party.
    std::string configuration_name;
    /// Seconds before the service removes a disconnected member from the party.
    int32_t inactive_timeout;
    /// Seconds a player has to respond to an invitation before it expires.
    int32_t invite_timeout;
    /// Controls who can join the party. Valid values: OPEN, INVITE_ONLY, CLOSED.
    std::string joinability;
    /// Member count cap for the party.
    int32_t max_players;
    /// List of initial members to add to the party.
    std::vector<models::ApimodelsRequestMember> members;
    /// Member count required for the party.
    int32_t min_players;
    std::optional<std::string> password;
    /// Whether text chat is active for the party. Defaults to false.
    bool text_chat;
    /// Party type. Valid values: NONE, P2P, DS.
    std::string type;
};
/// Outcome of a bulk game session deletion.
struct ApimodelsDeleteBulkGameSessionsAPIResponse {
    /// List of game session IDs the service failed to delete.
    std::optional<std::vector<models::ApimodelsResponseDeleteBulkGameSessions>> failed;
    /// List of game session IDs that were successfully deleted.
    std::optional<std::vector<std::string>> success;
};
/// Outcome of a bulk party session deletion.
struct ApimodelsDeleteBulkPartySessionsAPIResponse {
    /// List of party session IDs the service failed to delete.
    std::optional<std::vector<models::ApimodelsResponseDeleteBulkPartySessions>> failed;
    /// List of party session IDs that were successfully deleted.
    std::optional<std::vector<std::string>> success;
};
/// Response after kicking a member from a party.
struct ApimodelsKickResponse {
    /// AccelByte user ID of the current party leader.
    std::string leader_id;
    /// List of remaining party members after the kick.
    std::vector<models::ApimodelsUserResponse> members;
    /// Unique identifier of the party.
    std::string party_id;
};
/// Native platform session record for cross-platform session synchronization.
struct ModelNativeSession {
    /// Timestamp of native session creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Timestamp of native session deletion, or empty if still active. Format: ISO 8601 (RFC 3339).
    std::string deleted_at;
    /// Push notification context ID for this native session.
    std::string push_context_id;
    /// Unique identifier of the native session.
    std::string id;
    /// List of members in the native platform session.
    std::vector<models::ModelNativeSessionMember> members;
    /// Game namespace the native session belongs to.
    std::string namespace_;
    /// Map of platform identifiers to their native session data.
    std::map<std::string, std::string> native_session_platforms;
    /// Whether the native session persists after all members leave. Defaults to false.
    bool persistent;
};
/// Configuration template defining rules and settings for game sessions or parties.
struct ApimodelsConfigurationTemplateResponse {
    /// PlayStation Network base URL used for session synchronization.
    std::optional<std::string> psn_base_url;
    std::optional<std::string> psn_environment;
    /// Timeout in minutes for claiming a dedicated server from AMS.
    std::optional<int32_t> ams_claim_timeout_minutes;
    /// Name of the application associated with this configuration template.
    std::optional<std::string> app_name;
    std::optional<models::ModelsAsyncProcessDSRequest> async_process_ds_request;
    /// Custom key-value attributes attached to sessions created from this template.
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    /// Whether invited players are automatically joined without requiring explicit acceptance. Defaults to false.
    std::optional<bool> auto_join;
    /// Whether players are automatically removed from the session when they disconnect. Defaults to false.
    std::optional<bool> auto_leave_session;
    /// Required client version to join sessions using this template.
    std::string client_version;
    /// Timestamp of configuration template creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Custom gRPC URL for receiving session event callbacks.
    std::optional<std::string> custom_urlgrpc;
    /// DS deployment name used to provision dedicated servers for this template.
    std::string deployment;
    /// Whether the system disables join code generation for sessions using this template. Defaults to false.
    std::optional<bool> disable_code_generation;
    /// Whether the system suppresses automatic invite reminder notifications. Defaults to false.
    std::optional<bool> disable_resend_invite;
    /// Whether the DS must manually signal readiness before the session becomes available. Defaults to false.
    std::optional<bool> ds_manual_set_ready;
    /// DS provider used to spin up dedicated servers. Valid values: DSMC, AMS, custom.
    std::optional<std::string> ds_source;
    /// Whether the service generates a shared secret for session authentication. Defaults to false.
    std::optional<bool> enable_secret;
    /// List of fallback claim keys used when the preferred DS claim attempt fails.
    std::optional<std::vector<std::string>> fallback_claim_keys;
    std::optional<models::ModelsExtendConfiguration> grpc_session_config;
    /// Whether session storage becomes read-only after the initial write. Defaults to false.
    std::optional<bool> immutable_storage;
    /// Seconds before the service drops a disconnected player from the session.
    int32_t inactive_timeout;
    /// Seconds a player has to respond to an invitation before it expires.
    int32_t invite_timeout;
    /// Controls who can join sessions using this template. Valid values: OPEN, INVITE_ONLY, CLOSED.
    std::string joinability;
    /// Cursor used to fetch the next page of results.
    std::string last;
    /// Seconds to wait before promoting a new leader after the current leader disconnects.
    std::optional<int32_t> leader_election_grace_period;
    /// Whether players must manually rejoin the session after a websocket reconnect. Defaults to false.
    std::optional<bool> manual_rejoin;
    /// Concurrent active session cap per user under this template.
    std::optional<int32_t> max_active_sessions;
    /// Player count cap for a session.
    int32_t max_players;
    /// Player count required before requesting a dedicated server.
    int32_t min_players;
    /// Unique name of the configuration template.
    std::string name;
    /// Game namespace the configuration template belongs to.
    std::string namespace_;
    std::optional<models::ModelsNativeSessionSetting> native_session_setting;
    /// Character set used when generating party join codes.
    std::optional<std::string> party_code_generator_string;
    /// Length of generated party join codes.
    std::optional<int32_t> party_code_length;
    /// Whether the session persists after all players leave. Defaults to false.
    bool persistent;
    /// List of preferred claim keys used when requesting a dedicated server.
    std::optional<std::vector<std::string>> preferred_claim_keys;
    /// List of preferred regions for dedicated server deployment.
    std::optional<std::vector<std::string>> requested_regions;
    /// Whether text chat is active for sessions using this template. Defaults to false.
    bool text_chat;
    /// Text chat scope for sessions using this template. Valid values: GLOBAL, NAMESPACE, SESSION.
    std::optional<std::string> text_chat_mode;
    /// Whether the session ends automatically when team membership constraints are no longer satisfied. Defaults to false.
    std::optional<bool> tie_teams_session_lifetime;
    /// Session lifetime in hours before expiry. Max: 168.
    std::optional<int32_t> ttl_hours;
    /// Session type that determines how players connect. Valid values: NONE, P2P, DS.
    std::string type;
    /// Timestamp when the configuration template was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// Request to create a new session configuration template.
struct ApimodelsCreateConfigurationTemplateRequest {
    std::optional<models::ModelsNativeSessionSetting> native_session_setting;
    /// PlayStation Network base URL used for session synchronization.
    std::optional<std::string> psn_base_url;
    std::optional<std::string> psn_environment;
    /// Timeout in minutes for claiming a dedicated server from AMS.
    std::optional<int32_t> ams_claim_timeout_minutes;
    /// Name of the application associated with this configuration template.
    std::optional<std::string> app_name;
    std::optional<models::ModelsAsyncProcessDSRequest> async_process_ds_request;
    /// Custom key-value attributes attached to sessions created from this template.
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    /// Whether invited players are automatically joined without requiring explicit acceptance. Defaults to false.
    std::optional<bool> auto_join;
    /// Whether players are automatically removed when they disconnect. Defaults to false.
    std::optional<bool> auto_leave_session;
    /// Required client version to join sessions using this template.
    std::string client_version;
    /// Custom gRPC URL for receiving session event callbacks.
    std::optional<std::string> custom_urlgrpc;
    /// DS deployment name used to provision dedicated servers for this template.
    std::string deployment;
    /// Whether the system disables join code generation for sessions using this template. Defaults to false.
    std::optional<bool> disable_code_generation;
    /// Whether the system suppresses automatic invite reminder notifications. Defaults to false.
    std::optional<bool> disable_resend_invite;
    /// Whether the DS must manually signal readiness before the session is available. Defaults to false.
    std::optional<bool> ds_manual_set_ready;
    /// DS provider used to spin up dedicated servers. Valid values: DSMC, AMS, custom.
    std::optional<std::string> ds_source;
    /// Whether the service generates a shared secret for session authentication. Defaults to false.
    std::optional<bool> enable_secret;
    /// List of fallback claim keys used when the preferred DS claim attempt fails.
    std::optional<std::vector<std::string>> fallback_claim_keys;
    std::optional<models::ModelsExtendConfiguration> grpc_session_config;
    /// Whether session storage becomes read-only after the initial write. Defaults to false.
    std::optional<bool> immutable_storage;
    /// Seconds before the service drops a disconnected player from the session.
    int32_t inactive_timeout;
    /// Seconds a player has to respond to an invitation before it expires.
    int32_t invite_timeout;
    /// Controls who can join sessions using this template. Valid values: OPEN, INVITE_ONLY, CLOSED.
    std::string joinability;
    /// Seconds to wait before promoting a new leader after the current leader disconnects.
    std::optional<int32_t> leader_election_grace_period;
    /// Whether players must manually rejoin after a websocket reconnect. Defaults to false.
    std::optional<bool> manual_rejoin;
    /// Concurrent active session cap per user under this template.
    std::optional<int32_t> max_active_sessions;
    /// Player count cap for a session.
    int32_t max_players;
    /// Player count required before requesting a dedicated server.
    int32_t min_players;
    /// Unique name of the configuration template.
    std::string name;
    /// Character set used when generating party join codes.
    std::optional<std::string> party_code_generator_string;
    /// Length of generated party join codes.
    std::optional<int32_t> party_code_length;
    /// Whether the session persists after all players leave. Defaults to false.
    bool persistent;
    /// List of preferred claim keys used when requesting a dedicated server.
    std::optional<std::vector<std::string>> preferred_claim_keys;
    /// List of preferred regions for dedicated server deployment.
    std::vector<std::string> requested_regions;
    /// Whether text chat is active for sessions using this template. Defaults to false.
    bool text_chat;
    /// Text chat scope for sessions using this template. Valid values: GLOBAL, NAMESPACE, SESSION.
    std::optional<std::string> text_chat_mode;
    /// Whether the session ends when team membership constraints are no longer met. Defaults to false.
    std::optional<bool> tie_teams_session_lifetime;
    /// Session lifetime in hours before expiry. Max: 168.
    std::optional<int32_t> ttl_hours;
    /// Session type. Valid values: NONE, P2P, DS.
    std::string type;
};
/// Public session configuration for a namespace.
struct ApimodelsPublicConfiguration {
    /// PlayStation Network base URL used for session synchronization.
    std::optional<std::string> psn_base_url;
    std::optional<std::string> psn_environment;
    /// Timeout in minutes for claiming a dedicated server from AMS.
    std::optional<int32_t> ams_claim_timeout_minutes;
    /// Name of the application associated with this configuration.
    std::optional<std::string> app_name;
    std::optional<models::ModelsAsyncProcessDSRequest> async_process_ds_request;
    /// Custom key-value attributes attached to sessions created from this configuration.
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    /// Whether invited players are automatically joined. Defaults to false.
    bool auto_join;
    /// Required client version to join sessions using this configuration.
    std::string client_version;
    /// Custom gRPC URL for receiving session event callbacks.
    std::optional<std::string> custom_urlgrpc;
    /// DS deployment name used to provision dedicated servers.
    std::string deployment;
    /// Whether join code generation is off. Defaults to false.
    std::optional<bool> disable_code_generation;
    /// Whether automatic invite reminders are off. Defaults to false.
    std::optional<bool> disable_resend_invite;
    /// Whether the DS must manually signal readiness before the session is available. Defaults to false.
    std::optional<bool> ds_manual_set_ready;
    /// DS provider used to spin up dedicated servers. Valid values: DSMC, AMS, custom.
    std::optional<std::string> ds_source;
    /// Whether the service generates a shared secret for session authentication. Defaults to false.
    std::optional<bool> enable_secret;
    /// List of fallback claim keys used when the preferred DS claim fails.
    std::optional<std::vector<std::string>> fallback_claim_keys;
    std::optional<models::ModelsExtendConfiguration> grpc_session_config;
    /// Whether session storage becomes read-only after initial write. Defaults to false.
    std::optional<bool> immutable_storage;
    /// Seconds before the service drops a disconnected player from the session.
    int32_t inactive_timeout;
    /// Seconds a player has to respond to an invitation before it expires.
    int32_t invite_timeout;
    /// Controls who can join sessions. Valid values: OPEN, INVITE_ONLY, CLOSED.
    std::string joinability;
    /// Seconds to wait before promoting a new leader after the current leader disconnects.
    std::optional<int32_t> leader_election_grace_period;
    /// Whether players must manually rejoin after a websocket reconnect. Defaults to false.
    std::optional<bool> manual_rejoin;
    /// Concurrent active session cap per user.
    std::optional<int32_t> max_active_session;
    /// Player count cap for a session.
    int32_t max_players;
    /// Player count required before requesting a dedicated server.
    int32_t min_players;
    /// Unique name of this session configuration.
    std::string name;
    std::optional<models::ModelsNativeSessionSetting> native_session_setting;
    /// Character set used when generating party join codes.
    std::optional<std::string> party_code_generator_string;
    /// Length of generated party join codes.
    std::optional<int32_t> party_code_length;
    /// Whether the session persists after all players leave. Defaults to false.
    bool persistent;
    /// List of preferred claim keys when requesting a dedicated server.
    std::optional<std::vector<std::string>> preferred_claim_keys;
    /// List of preferred regions for dedicated server deployment.
    std::optional<std::vector<std::string>> requested_regions;
    /// Whether text chat is active. Defaults to false.
    bool text_chat;
    /// Text chat scope. Valid values: GLOBAL, NAMESPACE, SESSION.
    std::optional<std::string> text_chat_mode;
    /// Whether the session ends when team membership constraints are no longer met. Defaults to false.
    std::optional<bool> tie_teams_session_lifetime;
    /// Session lifetime in hours before expiry. Max: 168.
    std::optional<int32_t> ttl_hours;
    /// Session type. Valid values: NONE, P2P, DS.
    std::string type;
};
/// Request to update an existing session configuration template.
struct ApimodelsUpdateConfigurationTemplateRequest {
    std::optional<models::ModelsNativeSessionSetting> native_session_setting;
    /// PlayStation Network base URL used for session synchronization.
    std::optional<std::string> psn_base_url;
    std::optional<std::string> psn_environment;
    /// Timeout in minutes for claiming a dedicated server from AMS.
    std::optional<int32_t> ams_claim_timeout_minutes;
    /// Name of the application associated with this configuration template.
    std::optional<std::string> app_name;
    std::optional<models::ModelsAsyncProcessDSRequest> async_process_ds_request;
    /// Custom key-value attributes attached to sessions created from this template.
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    /// Whether invited players are automatically joined without requiring explicit acceptance. Defaults to false.
    std::optional<bool> auto_join;
    /// Whether players are automatically removed when they disconnect. Defaults to false.
    std::optional<bool> auto_leave_session;
    /// Required client version to join sessions using this template.
    std::string client_version;
    /// Custom gRPC URL for receiving session event callbacks.
    std::optional<std::string> custom_urlgrpc;
    /// DS deployment name used to provision dedicated servers for this template.
    std::string deployment;
    /// Whether the system disables join code generation for sessions using this template. Defaults to false.
    std::optional<bool> disable_code_generation;
    /// Whether the system suppresses automatic invite reminder notifications. Defaults to false.
    std::optional<bool> disable_resend_invite;
    /// Whether the DS must manually signal readiness before the session is available. Defaults to false.
    std::optional<bool> ds_manual_set_ready;
    /// DS provider used to spin up dedicated servers. Valid values: DSMC, AMS, custom.
    std::optional<std::string> ds_source;
    /// Whether the service generates a shared secret for session authentication. Defaults to false.
    std::optional<bool> enable_secret;
    /// List of fallback claim keys used when the preferred DS claim attempt fails.
    std::optional<std::vector<std::string>> fallback_claim_keys;
    std::optional<models::ModelsExtendConfiguration> grpc_session_config;
    /// Whether session storage becomes read-only after the initial write. Defaults to false.
    std::optional<bool> immutable_storage;
    /// Seconds before the service drops a disconnected player from the session.
    int32_t inactive_timeout;
    /// Seconds a player has to respond to an invitation before it expires.
    int32_t invite_timeout;
    /// Controls who can join sessions using this template. Valid values: OPEN, INVITE_ONLY, CLOSED.
    std::string joinability;
    /// Seconds to wait before promoting a new leader after the current leader disconnects.
    std::optional<int32_t> leader_election_grace_period;
    /// Whether players must manually rejoin after a websocket reconnect. Defaults to false.
    std::optional<bool> manual_rejoin;
    /// Concurrent active session cap per user under this template.
    std::optional<int32_t> max_active_sessions;
    /// Player count cap for a session.
    int32_t max_players;
    /// Player count required before requesting a dedicated server.
    int32_t min_players;
    /// Unique name of the configuration template.
    std::string name;
    /// Character set used when generating party join codes.
    std::optional<std::string> party_code_generator_string;
    /// Length of generated party join codes.
    std::optional<int32_t> party_code_length;
    /// Whether the session persists after all players leave. Defaults to false.
    bool persistent;
    /// List of preferred claim keys used when requesting a dedicated server.
    std::optional<std::vector<std::string>> preferred_claim_keys;
    /// List of preferred regions for dedicated server deployment.
    std::vector<std::string> requested_regions;
    /// Whether text chat is active for sessions using this template. Defaults to false.
    bool text_chat;
    /// Text chat scope for sessions using this template. Valid values: GLOBAL, NAMESPACE, SESSION.
    std::optional<std::string> text_chat_mode;
    /// Whether the session ends when team membership constraints are no longer met. Defaults to false.
    std::optional<bool> tie_teams_session_lifetime;
    /// Session lifetime in hours before expiry. Max: 168.
    std::optional<int32_t> ttl_hours;
    /// Session type. Valid values: NONE, P2P, DS.
    std::string type;
};
/// Team configuration within a game session.
struct ModelsTeam {
    /// List of party IDs assigned to this team.
    std::optional<std::vector<models::ModelsPartyMembers>> parties;
    /// Unique identifier of the team.
    std::optional<std::string> team_id;
    /// List of AccelByte user IDs on this team.
    std::optional<std::vector<std::string>> user_i_ds;
};
/// Dedicated game server details including network information and status.
struct ModelsGameServer {
    /// List of alternate IP addresses for the dedicated server.
    std::optional<std::vector<std::string>> alternate_ips;
    /// List of AMS protocol configurations for this server.
    std::optional<std::vector<models::ModelsPortConfigurationAMS>> ams_protocol;
    /// Custom attribute string for the dedicated server.
    std::string custom_attribute;
    /// DS deployment name associated with this server.
    std::optional<std::string> deployment;
    std::optional<std::string> description;
    /// Extend region hosting the dedicated server.
    std::optional<std::string> extend_region;
    /// Game version running on the dedicated server.
    std::optional<std::string> game_version;
    /// Container image version used for the dedicated server.
    std::optional<std::string> image_version;
    /// IP address of the dedicated server.
    std::optional<std::string> ip;
    /// Whether the game version is overriding the deployment default. Defaults to false.
    bool is_override_game_version;
    /// Timestamp when the server record was last updated. Format: ISO 8601 (RFC 3339).
    std::string last_update;
    /// Game namespace the dedicated server belongs to.
    std::string namespace_;
    /// Kubernetes pod name of the dedicated server container.
    std::optional<std::string> pod_name;
    /// Primary port number on which the dedicated server is listening.
    std::optional<int32_t> port;
    /// Map of named ports available on the dedicated server.
    std::optional<std::map<std::string, int64_t>> ports;
    /// Network protocol used by the dedicated server.
    std::optional<std::string> protocol;
    /// DS provider hosting this server. Valid values: DSMC, AMS, custom.
    std::optional<std::string> provider;
    /// Region where the dedicated server runs.
    std::string region;
    /// Unique identifier of the game session this server serves.
    std::string session_id;
    /// DS source identifier.
    std::string source;
    /// Current status of the dedicated server. Valid values: READY, BUSY, UNREACHABLE, ACTIVE.
    std::string status;
};
/// Response containing a list of recently encountered players.
struct ModelsRecentPlayerQueryResponse {
    /// List of recent player entries.
    std::vector<models::ModelsUserInfoResponse> data;
};
/// Request to store or update a player's session attributes.
struct ApimodelsPlayerAttributesRequestBody {
    /// Whether cross-platform play is active for this player. Defaults to false.
    bool crossplay_enabled;
    /// The player's current active platform.
    std::string current_platform;
    /// The parameter is optional
    std::map<std::string, nlohmann::json> data;
    /// The parameter is optional and the system populates it automatically. You can pass an empty array if needed.
    std::vector<models::ModelsUserPlatformInfo> platforms;
    /// List of roles assigned to the player.
    std::optional<std::vector<std::string>> roles;
    /// The parameter is optional and the system populates it automatically. You can pass an empty string if needed.
    std::string simultaneous_platform;
};
/// Player session attributes including platform and cross-play settings.
struct ApimodelsPlayerAttributesResponseBody {
    /// Whether cross-platform play is active for this player. Defaults to false.
    bool crossplay_enabled;
    /// The player's current active platform.
    std::string current_platform;
    /// Extra player attribute data.
    std::map<std::string, nlohmann::json> data;
    /// List of platforms the player is active on.
    std::vector<models::ModelsUserPlatformInfo> platforms;
    /// List of roles assigned to the player.
    std::vector<std::string> roles;
    /// AccelByte user ID of the player.
    std::string user_id;
};
/// Platform credentials for native session synchronization.
struct ModelsPlatformCredentials {
    models::ModelsPSNAppServerCredentials psn;
    /// Timestamp when the platform credentials were last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    std::optional<models::ModelsXBLCertificateCredential> xbox;
};
/// Paginated response containing native platform session data.
struct ApimodelsNativeSessionPagingResponse {
    /// List of native platform session entries.
    std::vector<models::ModelNativeSession> data;
    models::ApimodelsPagination paging;
};
/// Paginated list of configuration templates.
struct ApimodelsConfigurationTemplatesResponse {
    /// List of configuration templates.
    std::vector<models::ApimodelsConfigurationTemplateResponse> data;
    models::ApimodelsPagination paging;
};
/// Party session details including members, storage, and join information.
struct ApimodelsPartySessionResponse {
    /// Custom key-value attributes for the party session.
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    /// Join code that players can use to join this party directly.
    std::string code;
    models::ApimodelsPublicConfiguration configuration;
    /// Timestamp of party creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// AccelByte user ID of the player who created the party.
    std::string created_by;
    /// Timestamp when the party session expires. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> expired_at;
    /// Unique identifier of the party session.
    std::string id;
    /// Whether the party currently has at least one active member. Defaults to false.
    bool is_active;
    /// Whether the party has reached its member capacity cap. Defaults to false.
    bool is_full;
    /// AccelByte user ID of the current party leader.
    std::string leader_id;
    /// List of current party members and their statuses.
    std::vector<models::ApimodelsUserResponse> members;
    /// Game namespace the party belongs to.
    std::string namespace_;
    /// Party storage data organized by member user ID.
    std::optional<std::map<std::string, nlohmann::json>> storage;
    /// Timestamp when the party was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// Current version of the party, used for optimistic concurrency control.
    int32_t version;
};
/// Request to create a new game session.
struct ApimodelsCreateGameSessionRequest {
    /// Name of the application for the game session.
    std::optional<std::string> app_name;
    /// Custom key-value attributes for the game session.
    std::map<std::string, nlohmann::json> attributes;
    /// Whether invited players are automatically joined. Defaults to false.
    std::optional<bool> auto_join;
    /// Matchmaking backfill ticket ID used to fill vacancies in an existing match.
    std::string backfill_ticket_id;
    /// Required client version to join the session.
    std::string client_version;
    /// Name of the configuration template to apply to this session.
    std::string configuration_name;
    /// Custom gRPC URL for receiving session event callbacks.
    std::optional<std::string> custom_urlgrpc;
    /// DS deployment name used to provision a dedicated server.
    std::string deployment;
    /// DS provider to use. Valid values: DSMC, AMS, custom.
    std::optional<std::string> ds_source;
    /// List of fallback claim keys used if the preferred DS claim fails.
    std::optional<std::vector<std::string>> fallback_claim_keys;
    /// Seconds before the service removes a disconnected player from the session.
    int32_t inactive_timeout;
    /// Seconds a player has to respond to an invitation before it expires.
    int32_t invite_timeout;
    /// Controls who can join the session. Valid values: OPEN, INVITE_ONLY, CLOSED.
    std::string joinability;
    /// Name of the matchmaking pool associated with this session.
    std::string match_pool;
    /// Player count cap for the session.
    int32_t max_players;
    /// Player count required before requesting a dedicated server.
    int32_t min_players;
    std::optional<std::string> password;
    /// List of preferred claim keys when requesting a dedicated server.
    std::optional<std::vector<std::string>> preferred_claim_keys;
    /// List of preferred regions for dedicated server deployment.
    std::vector<std::string> requested_regions;
    /// Name of an existing server to claim for this session.
    std::string server_name;
    /// Initial storage data for the game session, organized by member user ID.
    std::optional<models::ApimodelsSessionStorageRequest> storage;
    /// List of initial team configurations for the session.
    std::vector<models::ModelsTeam> teams;
    /// Whether text chat is active for the session. Defaults to false.
    bool text_chat;
    /// Text chat scope for the session. Valid values: GLOBAL, NAMESPACE, SESSION.
    std::optional<std::string> text_chat_mode;
    /// List of matchmaking ticket IDs associated with this session.
    std::vector<std::string> ticket_i_ds;
    /// Whether the session ends when team membership constraints are no longer met. Defaults to false.
    std::optional<bool> tie_teams_session_lifetime;
    /// Session type. Valid values: NONE, P2P, DS.
    std::string type;
};
/// Request to update an existing game session.
struct ApimodelsUpdateGameSessionRequest {
    /// Custom key-value attributes for the game session.
    std::map<std::string, nlohmann::json> attributes;
    /// Matchmaking backfill ticket ID to associate with the session.
    std::string backfill_ticket_id;
    /// Required client version to join the session.
    std::string client_version;
    /// DS deployment name used to provision a dedicated server.
    std::string deployment;
    /// List of fallback claim keys used if the preferred DS claim fails.
    std::optional<std::vector<std::string>> fallback_claim_keys;
    /// Seconds before the service removes a disconnected player from the session.
    int32_t inactive_timeout;
    /// Seconds a player has to respond to an invitation before it expires.
    int32_t invite_timeout;
    /// Controls who can join the session. Valid values: OPEN, INVITE_ONLY, CLOSED.
    std::string joinability;
    /// Name of the matchmaking pool associated with this session.
    std::string match_pool;
    /// Player count cap for the session.
    int32_t max_players;
    /// Player count required before requesting a dedicated server.
    int32_t min_players;
    std::optional<std::string> password;
    /// List of preferred claim keys when requesting a dedicated server.
    std::optional<std::vector<std::string>> preferred_claim_keys;
    /// List of preferred regions for dedicated server deployment.
    std::vector<std::string> requested_regions;
    /// Updated list of team configurations for the session.
    std::vector<models::ModelsTeam> teams;
    /// List of matchmaking ticket IDs associated with this session.
    std::vector<std::string> ticket_i_ds;
    /// Whether the session ends when team membership constraints are no longer met. Defaults to false.
    std::optional<bool> tie_teams_session_lifetime;
    /// Session type. Valid values: NONE, P2P, DS.
    std::string type;
    /// Current version of the session, used for optimistic concurrency control.
    int32_t version;
};
/// Dedicated server information for a game session.
struct ApimodelsDSInformationResponse {
    /// Timestamp of server provisioning. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Timestamp of the server request. Format: ISO 8601 (RFC 3339).
    std::string requested_at;
    std::optional<models::ModelsGameServer> server;
    /// Dedicated server status (backward-compatible field). Valid values: NEED_TO_REQUEST, REQUESTED, PREPARING, AVAILABLE, FAILED_TO_REQUEST, DS_ERROR, DS_CANCELLED, ENDED, UNKNOWN.
    std::optional<std::string> status;
    /// Current dedicated server status. Valid values: NEED_TO_REQUEST, REQUESTED, PREPARING, AVAILABLE, FAILED_TO_REQUEST, DS_ERROR, DS_CANCELLED, ENDED, UNKNOWN.
    std::optional<std::string> status_v2;
};
/// Paginated query response containing party sessions.
struct ApimodelsPartyQueryResponse {
    /// List of party sessions matching the query.
    std::vector<models::ApimodelsPartySessionResponse> data;
    models::ApimodelsPagination paging;
};
/// Game session details including members, teams, and dedicated server information.
struct ApimodelsGameSessionResponse {
    models::ApimodelsDSInformationResponse ds_information;
    /// Custom key-value attributes for the game session.
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    /// Matchmaking backfill ticket ID associated with this session.
    std::string backfill_ticket_id;
    /// Join code that players can use to join this session directly.
    std::optional<std::string> code;
    models::ApimodelsPublicConfiguration configuration;
    /// Timestamp of game session creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// AccelByte user ID of the player who created the session.
    std::string created_by;
    /// Timestamp when the game session expires. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> expired_at;
    /// Unique identifier of the game session.
    std::string id;
    /// Whether the session currently has at least one active member. Defaults to false.
    bool is_active;
    /// Whether the session has reached its player capacity cap. Defaults to false.
    bool is_full;
    /// AccelByte user ID of the current session leader.
    std::string leader_id;
    /// Name of the matchmaking pool that created this session.
    std::string match_pool;
    /// List of current session members and their statuses.
    std::vector<models::ApimodelsUserResponse> members;
    /// Game namespace the session belongs to.
    std::string namespace_;
    /// Session storage data organized by member user ID.
    std::optional<std::map<std::string, nlohmann::json>> storage;
    /// List of team configurations in the session.
    std::optional<std::vector<models::ModelsTeam>> teams;
    /// List of matchmaking ticket IDs associated with this session.
    std::optional<std::vector<std::string>> ticket_i_ds;
    /// Timestamp when the session was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// Current version of the session, used for optimistic concurrency control.
    int32_t version;
};
/// Paginated query response containing game sessions.
struct ApimodelsGameSessionQueryResponse {
    /// List of game sessions matching the query.
    std::vector<models::ApimodelsGameSessionResponse> data;
    models::ApimodelsPagination paging;
};

inline void from_json(nlohmann::json const& j, ApimodelsConfigAlertRequestCreate& o)
{
    if (j.contains("durationDays") && !j.at("durationDays").is_null())
        j.at("durationDays").get_to(o.duration_days);
}
inline void to_json(nlohmann::json& j, ApimodelsConfigAlertRequestCreate const& o)
{
    j = nlohmann::json{
        {"durationDays", o.duration_days}};
}
inline void from_json(nlohmann::json const& j, ApimodelsConfigAlertResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("durationDays") && !j.at("durationDays").is_null())
        j.at("durationDays").get_to(o.duration_days);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelsConfigAlertResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"durationDays", o.duration_days},
        {"namespace", o.namespace_},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ApimodelsDeleteBulkGameSessionRequest& o)
{
    if (j.contains("ids") && !j.at("ids").is_null())
        j.at("ids").get_to(o.ids);
}
inline void to_json(nlohmann::json& j, ApimodelsDeleteBulkGameSessionRequest const& o)
{
    j = nlohmann::json{
        {"ids", o.ids}};
}
inline void from_json(nlohmann::json const& j, ApimodelsDeleteBulkPartySessionRequest& o)
{
    if (j.contains("ids") && !j.at("ids").is_null())
        j.at("ids").get_to(o.ids);
}
inline void to_json(nlohmann::json& j, ApimodelsDeleteBulkPartySessionRequest const& o)
{
    j = nlohmann::json{
        {"ids", o.ids}};
}
inline void from_json(nlohmann::json const& j, ApimodelsEnvironmentVariableResponse& o)
{
    if (j.contains("actualValue") && !j.at("actualValue").is_null())
        o.actual_value = j.at("actualValue").get<std::string>();
    if (j.contains("defaultValue") && !j.at("defaultValue").is_null())
        o.default_value = j.at("defaultValue").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApimodelsEnvironmentVariableResponse const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
    if (o.actual_value.has_value())
        j["actualValue"] = o.actual_value.value();
    if (o.default_value.has_value())
        j["defaultValue"] = o.default_value.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsGetPasswordResponse& o)
{
    if (j.contains("password") && !j.at("password").is_null())
        j.at("password").get_to(o.password);
}
inline void to_json(nlohmann::json& j, ApimodelsGetPasswordResponse const& o)
{
    j = nlohmann::json{
        {"password", o.password}};
}
inline void from_json(nlohmann::json const& j, ApimodelsGlobalConfigurationResponse& o)
{
    if (j.contains("metricExcludedNamespaces") && !j.at("metricExcludedNamespaces").is_null())
        o.metric_excluded_namespaces = j.at("metricExcludedNamespaces").get<std::vector<std::string>>();
    if (j.contains("regionRetryMapping") && !j.at("regionRetryMapping").is_null())
        j.at("regionRetryMapping").get_to(o.region_retry_mapping);
    if (j.contains("regionURLMapping") && !j.at("regionURLMapping").is_null())
        j.at("regionURLMapping").get_to(o.region_url_mapping);
    if (j.contains("testGameMode") && !j.at("testGameMode").is_null())
        j.at("testGameMode").get_to(o.test_game_mode);
    if (j.contains("testRegionURLMapping") && !j.at("testRegionURLMapping").is_null())
        j.at("testRegionURLMapping").get_to(o.test_region_url_mapping);
    if (j.contains("testTargetUserIDs") && !j.at("testTargetUserIDs").is_null())
        j.at("testTargetUserIDs").get_to(o.test_target_user_i_ds);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelsGlobalConfigurationResponse const& o)
{
    j = nlohmann::json{
        {"regionRetryMapping", o.region_retry_mapping},
        {"regionURLMapping", o.region_url_mapping},
        {"testGameMode", o.test_game_mode},
        {"testRegionURLMapping", o.test_region_url_mapping},
        {"testTargetUserIDs", o.test_target_user_i_ds},
        {"updatedAt", o.updated_at}};
    if (o.metric_excluded_namespaces.has_value())
        j["metricExcludedNamespaces"] = o.metric_excluded_namespaces.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsJoinByCodeRequest& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
}
inline void to_json(nlohmann::json& j, ApimodelsJoinByCodeRequest const& o)
{
    j = nlohmann::json{
        {"code", o.code}};
}
inline void from_json(nlohmann::json const& j, ApimodelsJoinSessionRequest& o)
{
    if (j.contains("password") && !j.at("password").is_null())
        o.password = j.at("password").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelsJoinSessionRequest const& o)
{
    j = nlohmann::json{};
    if (o.password.has_value())
        j["password"] = o.password.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsPSNAppServerCredentialRecord& o)
{
    if (j.contains("clientId") && !j.at("clientId").is_null())
        j.at("clientId").get_to(o.client_id);
    if (j.contains("clientSecret") && !j.at("clientSecret").is_null())
        j.at("clientSecret").get_to(o.client_secret);
    if (j.contains("scope") && !j.at("scope").is_null())
        j.at("scope").get_to(o.scope);
}
inline void to_json(nlohmann::json& j, ApimodelsPSNAppServerCredentialRecord const& o)
{
    j = nlohmann::json{
        {"clientId", o.client_id},
        {"clientSecret", o.client_secret},
        {"scope", o.scope}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPagination& o)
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
inline void to_json(nlohmann::json& j, ApimodelsPagination const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPlayerPlatform& o)
{
    if (j.contains("crossplayEnabled") && !j.at("crossplayEnabled").is_null())
        o.crossplay_enabled = j.at("crossplayEnabled").get<bool>();
    if (j.contains("currentPlatform") && !j.at("currentPlatform").is_null())
        j.at("currentPlatform").get_to(o.current_platform);
    if (j.contains("userID") && !j.at("userID").is_null())
        j.at("userID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ApimodelsPlayerPlatform const& o)
{
    j = nlohmann::json{
        {"currentPlatform", o.current_platform},
        {"userID", o.user_id}};
    if (o.crossplay_enabled.has_value())
        j["crossplayEnabled"] = o.crossplay_enabled.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsPlayersCurrentPlatformRequest& o)
{
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        j.at("userIDs").get_to(o.user_i_ds);
}
inline void to_json(nlohmann::json& j, ApimodelsPlayersCurrentPlatformRequest const& o)
{
    j = nlohmann::json{
        {"userIDs", o.user_i_ds}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPromoteLeaderRequest& o)
{
    if (j.contains("leaderID") && !j.at("leaderID").is_null())
        j.at("leaderID").get_to(o.leader_id);
}
inline void to_json(nlohmann::json& j, ApimodelsPromoteLeaderRequest const& o)
{
    j = nlohmann::json{
        {"leaderID", o.leader_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPutGlobalConfigurationRequest& o)
{
    if (j.contains("metricExcludedNamespaces") && !j.at("metricExcludedNamespaces").is_null())
        j.at("metricExcludedNamespaces").get_to(o.metric_excluded_namespaces);
    if (j.contains("regionRetryMapping") && !j.at("regionRetryMapping").is_null())
        j.at("regionRetryMapping").get_to(o.region_retry_mapping);
    if (j.contains("regionURLMapping") && !j.at("regionURLMapping").is_null())
        j.at("regionURLMapping").get_to(o.region_url_mapping);
    if (j.contains("testGameMode") && !j.at("testGameMode").is_null())
        j.at("testGameMode").get_to(o.test_game_mode);
    if (j.contains("testRegionURLMapping") && !j.at("testRegionURLMapping").is_null())
        j.at("testRegionURLMapping").get_to(o.test_region_url_mapping);
    if (j.contains("testTargetUserIDs") && !j.at("testTargetUserIDs").is_null())
        j.at("testTargetUserIDs").get_to(o.test_target_user_i_ds);
}
inline void to_json(nlohmann::json& j, ApimodelsPutGlobalConfigurationRequest const& o)
{
    j = nlohmann::json{
        {"metricExcludedNamespaces", o.metric_excluded_namespaces},
        {"regionRetryMapping", o.region_retry_mapping},
        {"regionURLMapping", o.region_url_mapping},
        {"testGameMode", o.test_game_mode},
        {"testRegionURLMapping", o.test_region_url_mapping},
        {"testTargetUserIDs", o.test_target_user_i_ds}};
}
inline void from_json(nlohmann::json const& j, ApimodelsRequestMember& o)
{
    if (j.contains("ID") && !j.at("ID").is_null())
        j.at("ID").get_to(o.id);
    if (j.contains("PlatformID") && !j.at("PlatformID").is_null())
        j.at("PlatformID").get_to(o.platform_id);
    if (j.contains("PlatformUserID") && !j.at("PlatformUserID").is_null())
        j.at("PlatformUserID").get_to(o.platform_user_id);
}
inline void to_json(nlohmann::json& j, ApimodelsRequestMember const& o)
{
    j = nlohmann::json{
        {"ID", o.id},
        {"PlatformID", o.platform_id},
        {"PlatformUserID", o.platform_user_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsResponseDeleteBulkGameSessions& o)
{
    if (j.contains("error") && !j.at("error").is_null())
        j.at("error").get_to(o.error);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}
inline void to_json(nlohmann::json& j, ApimodelsResponseDeleteBulkGameSessions const& o)
{
    j = nlohmann::json{
        {"error", o.error},
        {"id", o.id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsResponseDeleteBulkPartySessions& o)
{
    if (j.contains("error") && !j.at("error").is_null())
        j.at("error").get_to(o.error);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}
inline void to_json(nlohmann::json& j, ApimodelsResponseDeleteBulkPartySessions const& o)
{
    j = nlohmann::json{
        {"error", o.error},
        {"id", o.id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsServerSecret& o)
{
    if (j.contains("secret") && !j.at("secret").is_null())
        j.at("secret").get_to(o.secret);
}
inline void to_json(nlohmann::json& j, ApimodelsServerSecret const& o)
{
    j = nlohmann::json{
        {"secret", o.secret}};
}
inline void from_json(nlohmann::json const& j, ApimodelsSessionInviteRequest& o)
{
    if (j.contains("metadata") && !j.at("metadata").is_null())
        o.metadata = j.at("metadata").get<std::map<std::string, std::string>>();
    if (j.contains("platformID") && !j.at("platformID").is_null())
        j.at("platformID").get_to(o.platform_id);
    if (j.contains("userID") && !j.at("userID").is_null())
        j.at("userID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ApimodelsSessionInviteRequest const& o)
{
    j = nlohmann::json{
        {"platformID", o.platform_id},
        {"userID", o.user_id}};
    if (o.metadata.has_value())
        j["metadata"] = o.metadata.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsSessionInviteResponse& o)
{
    if (j.contains("platformUserID") && !j.at("platformUserID").is_null())
        j.at("platformUserID").get_to(o.platform_user_id);
}
inline void to_json(nlohmann::json& j, ApimodelsSessionInviteResponse const& o)
{
    j = nlohmann::json{
        {"platformUserID", o.platform_user_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsSessionStorageRequest& o)
{
    if (j.contains("leader") && !j.at("leader").is_null())
        j.at("leader").get_to(o.leader);
}
inline void to_json(nlohmann::json& j, ApimodelsSessionStorageRequest const& o)
{
    j = nlohmann::json{
        {"leader", o.leader}};
}
inline void from_json(nlohmann::json const& j, ApimodelsSetDSReadyRequest& o)
{
    if (j.contains("ready") && !j.at("ready").is_null())
        j.at("ready").get_to(o.ready);
}
inline void to_json(nlohmann::json& j, ApimodelsSetDSReadyRequest const& o)
{
    j = nlohmann::json{
        {"ready", o.ready}};
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateGameSessionBackfillRequest& o)
{
    if (j.contains("backfillTicketID") && !j.at("backfillTicketID").is_null())
        j.at("backfillTicketID").get_to(o.backfill_ticket_id);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateGameSessionBackfillRequest const& o)
{
    j = nlohmann::json{
        {"backfillTicketID", o.backfill_ticket_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateGameSessionMemberStatusResponse& o)
{
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("statusV2") && !j.at("statusV2").is_null())
        j.at("statusV2").get_to(o.status_v2);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateGameSessionMemberStatusResponse const& o)
{
    j = nlohmann::json{
        {"status", o.status},
        {"statusV2", o.status_v2}};
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateGamesessionDSInformationRequest& o)
{
    if (j.contains("createdRegion") && !j.at("createdRegion").is_null())
        j.at("createdRegion").get_to(o.created_region);
    if (j.contains("deployment") && !j.at("deployment").is_null())
        j.at("deployment").get_to(o.deployment);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("ip") && !j.at("ip").is_null())
        j.at("ip").get_to(o.ip);
    if (j.contains("port") && !j.at("port").is_null())
        j.at("port").get_to(o.port);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("serverId") && !j.at("serverId").is_null())
        j.at("serverId").get_to(o.server_id);
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateGamesessionDSInformationRequest const& o)
{
    j = nlohmann::json{
        {"createdRegion", o.created_region},
        {"deployment", o.deployment},
        {"description", o.description},
        {"ip", o.ip},
        {"port", o.port},
        {"region", o.region},
        {"serverId", o.server_id},
        {"source", o.source},
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdatePartyRequest& o)
{
    if (j.contains("attributes") && !j.at("attributes").is_null())
        j.at("attributes").get_to(o.attributes);
    if (j.contains("inactiveTimeout") && !j.at("inactiveTimeout").is_null())
        j.at("inactiveTimeout").get_to(o.inactive_timeout);
    if (j.contains("inviteTimeout") && !j.at("inviteTimeout").is_null())
        j.at("inviteTimeout").get_to(o.invite_timeout);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("maxPlayers") && !j.at("maxPlayers").is_null())
        j.at("maxPlayers").get_to(o.max_players);
    if (j.contains("minPlayers") && !j.at("minPlayers").is_null())
        j.at("minPlayers").get_to(o.min_players);
    if (j.contains("password") && !j.at("password").is_null())
        o.password = j.at("password").get<std::string>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdatePartyRequest const& o)
{
    j = nlohmann::json{
        {"attributes", o.attributes},
        {"inactiveTimeout", o.inactive_timeout},
        {"inviteTimeout", o.invite_timeout},
        {"joinability", o.joinability},
        {"maxPlayers", o.max_players},
        {"minPlayers", o.min_players},
        {"type", o.type},
        {"version", o.version}};
    if (o.password.has_value())
        j["password"] = o.password.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdatePasswordRequest& o)
{
    if (j.contains("newPassword") && !j.at("newPassword").is_null())
        j.at("newPassword").get_to(o.new_password);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdatePasswordRequest const& o)
{
    j = nlohmann::json{
        {"newPassword", o.new_password}};
}
inline void from_json(nlohmann::json const& j, ApimodelsUserResponse& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("platformID") && !j.at("platformID").is_null())
        j.at("platformID").get_to(o.platform_id);
    if (j.contains("platformUserID") && !j.at("platformUserID").is_null())
        j.at("platformUserID").get_to(o.platform_user_id);
    if (j.contains("previousStatus") && !j.at("previousStatus").is_null())
        o.previous_status = j.at("previousStatus").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("statusV2") && !j.at("statusV2").is_null())
        j.at("statusV2").get_to(o.status_v2);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelsUserResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"platformID", o.platform_id},
        {"platformUserID", o.platform_user_id},
        {"status", o.status},
        {"statusV2", o.status_v2},
        {"updatedAt", o.updated_at}};
    if (o.previous_status.has_value())
        j["previousStatus"] = o.previous_status.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsXblCertificateResponseBody& o)
{
    if (j.contains("businessPartnerCertFileBytes") && !j.at("businessPartnerCertFileBytes").is_null())
        j.at("businessPartnerCertFileBytes").get_to(o.business_partner_cert_file_bytes);
    if (j.contains("businessPartnerCertFileName") && !j.at("businessPartnerCertFileName").is_null())
        j.at("businessPartnerCertFileName").get_to(o.business_partner_cert_file_name);
    if (j.contains("createdBy") && !j.at("createdBy").is_null())
        j.at("createdBy").get_to(o.created_by);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelsXblCertificateResponseBody const& o)
{
    j = nlohmann::json{
        {"businessPartnerCertFileBytes", o.business_partner_cert_file_bytes},
        {"businessPartnerCertFileName", o.business_partner_cert_file_name},
        {"createdBy", o.created_by},
        {"namespace", o.namespace_},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, LogconfigConfiguration& o)
{
    if (j.contains("logLevel") && !j.at("logLevel").is_null())
        o.log_level = j.at("logLevel").get<std::string>();
}
inline void to_json(nlohmann::json& j, LogconfigConfiguration const& o)
{
    j = nlohmann::json{};
    if (o.log_level.has_value())
        j["logLevel"] = o.log_level.value();
}
inline void from_json(nlohmann::json const& j, ModelNativeSessionMember& o)
{
    if (j.contains("platformID") && !j.at("platformID").is_null())
        j.at("platformID").get_to(o.platform_id);
    if (j.contains("platformUserID") && !j.at("platformUserID").is_null())
        j.at("platformUserID").get_to(o.platform_user_id);
    if (j.contains("userID") && !j.at("userID").is_null())
        j.at("userID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelNativeSessionMember const& o)
{
    j = nlohmann::json{
        {"platformID", o.platform_id},
        {"platformUserID", o.platform_user_id},
        {"userID", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsAsyncProcessDSRequest& o)
{
    if (j.contains("async") && !j.at("async").is_null())
        o.async = j.at("async").get<bool>();
    if (j.contains("timeout") && !j.at("timeout").is_null())
        o.timeout = j.at("timeout").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ModelsAsyncProcessDSRequest const& o)
{
    j = nlohmann::json{};
    if (o.async.has_value())
        j["async"] = o.async.value();
    if (o.timeout.has_value())
        j["timeout"] = o.timeout.value();
}
inline void from_json(nlohmann::json const& j, ModelsExtendConfiguration& o)
{
    if (j.contains("appName") && !j.at("appName").is_null())
        o.app_name = j.at("appName").get<std::string>();
    if (j.contains("customURL") && !j.at("customURL").is_null())
        o.custom_url = j.at("customURL").get<std::string>();
    if (j.contains("functionFlag") && !j.at("functionFlag").is_null())
        o.function_flag = j.at("functionFlag").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ModelsExtendConfiguration const& o)
{
    j = nlohmann::json{};
    if (o.app_name.has_value())
        j["appName"] = o.app_name.value();
    if (o.custom_url.has_value())
        j["customURL"] = o.custom_url.value();
    if (o.function_flag.has_value())
        j["functionFlag"] = o.function_flag.value();
}
inline void from_json(nlohmann::json const& j, ModelsMemberActiveSession& o)
{
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        j.at("CreatedAt").get_to(o.created_at);
    if (j.contains("ID") && !j.at("ID").is_null())
        j.at("ID").get_to(o.id);
    if (j.contains("MemberID") && !j.at("MemberID").is_null())
        j.at("MemberID").get_to(o.member_id);
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        j.at("Namespace").get_to(o.namespace_);
    if (j.contains("SessionIDs") && !j.at("SessionIDs").is_null())
        j.at("SessionIDs").get_to(o.session_i_ds);
    if (j.contains("SessionTemplate") && !j.at("SessionTemplate").is_null())
        j.at("SessionTemplate").get_to(o.session_template);
    if (j.contains("Total") && !j.at("Total").is_null())
        j.at("Total").get_to(o.total);
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null())
        j.at("UpdatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsMemberActiveSession const& o)
{
    j = nlohmann::json{
        {"CreatedAt", o.created_at},
        {"ID", o.id},
        {"MemberID", o.member_id},
        {"Namespace", o.namespace_},
        {"SessionIDs", o.session_i_ds},
        {"SessionTemplate", o.session_template},
        {"Total", o.total},
        {"UpdatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ModelsNativeSessionSetting& o)
{
    if (j.contains("PSNDisableSystemUIMenu") && !j.at("PSNDisableSystemUIMenu").is_null())
        o.psn_disable_system_ui_menu = j.at("PSNDisableSystemUIMenu").get<std::vector<std::string>>();
    if (j.contains("PSNServiceLabel") && !j.at("PSNServiceLabel").is_null())
        j.at("PSNServiceLabel").get_to(o.psn_service_label);
    if (j.contains("PSNSupportedPlatforms") && !j.at("PSNSupportedPlatforms").is_null())
        o.psn_supported_platforms = j.at("PSNSupportedPlatforms").get<std::vector<std::string>>();
    if (j.contains("SessionTitle") && !j.at("SessionTitle").is_null())
        j.at("SessionTitle").get_to(o.session_title);
    if (j.contains("ShouldSync") && !j.at("ShouldSync").is_null())
        o.should_sync = j.at("ShouldSync").get<bool>();
    if (j.contains("XboxAllowCrossPlatform") && !j.at("XboxAllowCrossPlatform").is_null())
        j.at("XboxAllowCrossPlatform").get_to(o.xbox_allow_cross_platform);
    if (j.contains("XboxSandboxID") && !j.at("XboxSandboxID").is_null())
        j.at("XboxSandboxID").get_to(o.xbox_sandbox_id);
    if (j.contains("XboxServiceConfigID") && !j.at("XboxServiceConfigID").is_null())
        j.at("XboxServiceConfigID").get_to(o.xbox_service_config_id);
    if (j.contains("XboxSessionTemplateName") && !j.at("XboxSessionTemplateName").is_null())
        j.at("XboxSessionTemplateName").get_to(o.xbox_session_template_name);
    if (j.contains("XboxTitleID") && !j.at("XboxTitleID").is_null())
        j.at("XboxTitleID").get_to(o.xbox_title_id);
    if (j.contains("activePlatforms") && !j.at("activePlatforms").is_null())
        o.active_platforms = j.at("activePlatforms").get<std::vector<std::string>>();
    if (j.contains("localizedSessionName") && !j.at("localizedSessionName").is_null())
        o.localized_session_name = j.at("localizedSessionName").get<std::map<std::string, nlohmann::json>>();
}
inline void to_json(nlohmann::json& j, ModelsNativeSessionSetting const& o)
{
    j = nlohmann::json{
        {"PSNServiceLabel", o.psn_service_label},
        {"SessionTitle", o.session_title},
        {"XboxAllowCrossPlatform", o.xbox_allow_cross_platform},
        {"XboxSandboxID", o.xbox_sandbox_id},
        {"XboxServiceConfigID", o.xbox_service_config_id},
        {"XboxSessionTemplateName", o.xbox_session_template_name},
        {"XboxTitleID", o.xbox_title_id}};
    if (o.psn_disable_system_ui_menu.has_value())
        j["PSNDisableSystemUIMenu"] = o.psn_disable_system_ui_menu.value();
    if (o.psn_supported_platforms.has_value())
        j["PSNSupportedPlatforms"] = o.psn_supported_platforms.value();
    if (o.should_sync.has_value())
        j["ShouldSync"] = o.should_sync.value();
    if (o.active_platforms.has_value())
        j["activePlatforms"] = o.active_platforms.value();
    if (o.localized_session_name.has_value())
        j["localizedSessionName"] = o.localized_session_name.value();
}
inline void from_json(nlohmann::json const& j, ModelsPSNAppServerCredentials& o)
{
    if (j.contains("clientId") && !j.at("clientId").is_null())
        j.at("clientId").get_to(o.client_id);
    if (j.contains("clientSecret") && !j.at("clientSecret").is_null())
        j.at("clientSecret").get_to(o.client_secret);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("createdBy") && !j.at("createdBy").is_null())
        j.at("createdBy").get_to(o.created_by);
    if (j.contains("scope") && !j.at("scope").is_null())
        j.at("scope").get_to(o.scope);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsPSNAppServerCredentials const& o)
{
    j = nlohmann::json{
        {"clientId", o.client_id},
        {"clientSecret", o.client_secret},
        {"createdAt", o.created_at},
        {"createdBy", o.created_by},
        {"scope", o.scope},
        {"updatedAt", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ModelsPartyMembers& o)
{
    if (j.contains("partyID") && !j.at("partyID").is_null())
        o.party_id = j.at("partyID").get<std::string>();
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        o.user_i_ds = j.at("userIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelsPartyMembers const& o)
{
    j = nlohmann::json{};
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
    if (o.user_i_ds.has_value())
        j["userIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ModelsPortConfigurationAMS& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("protocol") && !j.at("protocol").is_null())
        j.at("protocol").get_to(o.protocol);
}
inline void to_json(nlohmann::json& j, ModelsPortConfigurationAMS const& o)
{
    j = nlohmann::json{
        {"name", o.name},
        {"protocol", o.protocol}};
}
inline void from_json(nlohmann::json const& j, ModelsRequestReconcileMaxActiveSession& o)
{
    if (j.contains("userID") && !j.at("userID").is_null())
        j.at("userID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsRequestReconcileMaxActiveSession const& o)
{
    j = nlohmann::json{
        {"userID", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsUserInfoResponse& o)
{
    if (j.contains("lastPlayedTime") && !j.at("lastPlayedTime").is_null())
        o.last_played_time = j.at("lastPlayedTime").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("platformName") && !j.at("platformName").is_null())
        o.platform_name = j.at("platformName").get<std::string>();
    if (j.contains("sessionTemplate") && !j.at("sessionTemplate").is_null())
        o.session_template = j.at("sessionTemplate").get<std::string>();
    if (j.contains("userID") && !j.at("userID").is_null())
        o.user_id = j.at("userID").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsUserInfoResponse const& o)
{
    j = nlohmann::json{};
    if (o.last_played_time.has_value())
        j["lastPlayedTime"] = o.last_played_time.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.platform_name.has_value())
        j["platformName"] = o.platform_name.value();
    if (o.session_template.has_value())
        j["sessionTemplate"] = o.session_template.value();
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsUserPlatformInfo& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("userID") && !j.at("userID").is_null())
        j.at("userID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUserPlatformInfo const& o)
{
    j = nlohmann::json{
        {"name", o.name},
        {"userID", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsXBLCertificateCredential& o)
{
    if (j.contains("businessPartnerCertFileBytes") && !j.at("businessPartnerCertFileBytes").is_null())
        j.at("businessPartnerCertFileBytes").get_to(o.business_partner_cert_file_bytes);
    if (j.contains("businessPartnerCertFileName") && !j.at("businessPartnerCertFileName").is_null())
        j.at("businessPartnerCertFileName").get_to(o.business_partner_cert_file_name);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("createdBy") && !j.at("createdBy").is_null())
        j.at("createdBy").get_to(o.created_by);
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsXBLCertificateCredential const& o)
{
    j = nlohmann::json{
        {"businessPartnerCertFileBytes", o.business_partner_cert_file_bytes},
        {"businessPartnerCertFileName", o.business_partner_cert_file_name},
        {"createdAt", o.created_at},
        {"createdBy", o.created_by},
        {"namespace", o.namespace_},
        {"updatedAt", o.updated_at}};
    if (o.description.has_value())
        j["description"] = o.description.value();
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
inline void from_json(nlohmann::json const& j, ApimodelsEnvironmentVariableListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsEnvironmentVariableListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPutPlatformCredentialsRequest& o)
{
    if (j.contains("psn") && !j.at("psn").is_null())
        j.at("psn").get_to(o.psn);
}
inline void to_json(nlohmann::json& j, ApimodelsPutPlatformCredentialsRequest const& o)
{
    j = nlohmann::json{
        {"psn", o.psn}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPlayersCurrentPlatformResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsPlayersCurrentPlatformResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsCreatePartyRequest& o)
{
    if (j.contains("attributes") && !j.at("attributes").is_null())
        j.at("attributes").get_to(o.attributes);
    if (j.contains("configurationName") && !j.at("configurationName").is_null())
        j.at("configurationName").get_to(o.configuration_name);
    if (j.contains("inactiveTimeout") && !j.at("inactiveTimeout").is_null())
        j.at("inactiveTimeout").get_to(o.inactive_timeout);
    if (j.contains("inviteTimeout") && !j.at("inviteTimeout").is_null())
        j.at("inviteTimeout").get_to(o.invite_timeout);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("maxPlayers") && !j.at("maxPlayers").is_null())
        j.at("maxPlayers").get_to(o.max_players);
    if (j.contains("members") && !j.at("members").is_null())
        j.at("members").get_to(o.members);
    if (j.contains("minPlayers") && !j.at("minPlayers").is_null())
        j.at("minPlayers").get_to(o.min_players);
    if (j.contains("password") && !j.at("password").is_null())
        o.password = j.at("password").get<std::string>();
    if (j.contains("textChat") && !j.at("textChat").is_null())
        j.at("textChat").get_to(o.text_chat);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApimodelsCreatePartyRequest const& o)
{
    j = nlohmann::json{
        {"attributes", o.attributes},
        {"configurationName", o.configuration_name},
        {"inactiveTimeout", o.inactive_timeout},
        {"inviteTimeout", o.invite_timeout},
        {"joinability", o.joinability},
        {"maxPlayers", o.max_players},
        {"members", o.members},
        {"minPlayers", o.min_players},
        {"textChat", o.text_chat},
        {"type", o.type}};
    if (o.password.has_value())
        j["password"] = o.password.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsDeleteBulkGameSessionsAPIResponse& o)
{
    if (j.contains("failed") && !j.at("failed").is_null())
        o.failed = j.at("failed").get<std::vector<models::ApimodelsResponseDeleteBulkGameSessions>>();
    if (j.contains("success") && !j.at("success").is_null())
        o.success = j.at("success").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ApimodelsDeleteBulkGameSessionsAPIResponse const& o)
{
    j = nlohmann::json{};
    if (o.failed.has_value())
        j["failed"] = o.failed.value();
    if (o.success.has_value())
        j["success"] = o.success.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsDeleteBulkPartySessionsAPIResponse& o)
{
    if (j.contains("failed") && !j.at("failed").is_null())
        o.failed = j.at("failed").get<std::vector<models::ApimodelsResponseDeleteBulkPartySessions>>();
    if (j.contains("success") && !j.at("success").is_null())
        o.success = j.at("success").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ApimodelsDeleteBulkPartySessionsAPIResponse const& o)
{
    j = nlohmann::json{};
    if (o.failed.has_value())
        j["failed"] = o.failed.value();
    if (o.success.has_value())
        j["success"] = o.success.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsKickResponse& o)
{
    if (j.contains("leaderID") && !j.at("leaderID").is_null())
        j.at("leaderID").get_to(o.leader_id);
    if (j.contains("members") && !j.at("members").is_null())
        j.at("members").get_to(o.members);
    if (j.contains("partyID") && !j.at("partyID").is_null())
        j.at("partyID").get_to(o.party_id);
}
inline void to_json(nlohmann::json& j, ApimodelsKickResponse const& o)
{
    j = nlohmann::json{
        {"leaderID", o.leader_id},
        {"members", o.members},
        {"partyID", o.party_id}};
}
inline void from_json(nlohmann::json const& j, ModelNativeSession& o)
{
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        j.at("CreatedAt").get_to(o.created_at);
    if (j.contains("DeletedAt") && !j.at("DeletedAt").is_null())
        j.at("DeletedAt").get_to(o.deleted_at);
    if (j.contains("PushContextID") && !j.at("PushContextID").is_null())
        j.at("PushContextID").get_to(o.push_context_id);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("members") && !j.at("members").is_null())
        j.at("members").get_to(o.members);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("nativeSessionPlatforms") && !j.at("nativeSessionPlatforms").is_null())
        j.at("nativeSessionPlatforms").get_to(o.native_session_platforms);
    if (j.contains("persistent") && !j.at("persistent").is_null())
        j.at("persistent").get_to(o.persistent);
}
inline void to_json(nlohmann::json& j, ModelNativeSession const& o)
{
    j = nlohmann::json{
        {"CreatedAt", o.created_at},
        {"DeletedAt", o.deleted_at},
        {"PushContextID", o.push_context_id},
        {"id", o.id},
        {"members", o.members},
        {"namespace", o.namespace_},
        {"nativeSessionPlatforms", o.native_session_platforms},
        {"persistent", o.persistent}};
}
inline void from_json(nlohmann::json const& j, ApimodelsConfigurationTemplateResponse& o)
{
    if (j.contains("PSNBaseUrl") && !j.at("PSNBaseUrl").is_null())
        o.psn_base_url = j.at("PSNBaseUrl").get<std::string>();
    if (j.contains("PSNEnvironment") && !j.at("PSNEnvironment").is_null())
        o.psn_environment = j.at("PSNEnvironment").get<std::string>();
    if (j.contains("amsClaimTimeoutMinutes") && !j.at("amsClaimTimeoutMinutes").is_null())
        o.ams_claim_timeout_minutes = j.at("amsClaimTimeoutMinutes").get<int32_t>();
    if (j.contains("appName") && !j.at("appName").is_null())
        o.app_name = j.at("appName").get<std::string>();
    if (j.contains("asyncProcessDSRequest") && !j.at("asyncProcessDSRequest").is_null())
        o.async_process_ds_request = j.at("asyncProcessDSRequest").get<models::ModelsAsyncProcessDSRequest>();
    if (j.contains("attributes") && !j.at("attributes").is_null())
        o.attributes = j.at("attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("autoJoin") && !j.at("autoJoin").is_null())
        o.auto_join = j.at("autoJoin").get<bool>();
    if (j.contains("autoLeaveSession") && !j.at("autoLeaveSession").is_null())
        o.auto_leave_session = j.at("autoLeaveSession").get<bool>();
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null())
        j.at("clientVersion").get_to(o.client_version);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("customURLGRPC") && !j.at("customURLGRPC").is_null())
        o.custom_urlgrpc = j.at("customURLGRPC").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null())
        j.at("deployment").get_to(o.deployment);
    if (j.contains("disableCodeGeneration") && !j.at("disableCodeGeneration").is_null())
        o.disable_code_generation = j.at("disableCodeGeneration").get<bool>();
    if (j.contains("disableResendInvite") && !j.at("disableResendInvite").is_null())
        o.disable_resend_invite = j.at("disableResendInvite").get<bool>();
    if (j.contains("dsManualSetReady") && !j.at("dsManualSetReady").is_null())
        o.ds_manual_set_ready = j.at("dsManualSetReady").get<bool>();
    if (j.contains("dsSource") && !j.at("dsSource").is_null())
        o.ds_source = j.at("dsSource").get<std::string>();
    if (j.contains("enableSecret") && !j.at("enableSecret").is_null())
        o.enable_secret = j.at("enableSecret").get<bool>();
    if (j.contains("fallbackClaimKeys") && !j.at("fallbackClaimKeys").is_null())
        o.fallback_claim_keys = j.at("fallbackClaimKeys").get<std::vector<std::string>>();
    if (j.contains("grpcSessionConfig") && !j.at("grpcSessionConfig").is_null())
        o.grpc_session_config = j.at("grpcSessionConfig").get<models::ModelsExtendConfiguration>();
    if (j.contains("immutableStorage") && !j.at("immutableStorage").is_null())
        o.immutable_storage = j.at("immutableStorage").get<bool>();
    if (j.contains("inactiveTimeout") && !j.at("inactiveTimeout").is_null())
        j.at("inactiveTimeout").get_to(o.inactive_timeout);
    if (j.contains("inviteTimeout") && !j.at("inviteTimeout").is_null())
        j.at("inviteTimeout").get_to(o.invite_timeout);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("last") && !j.at("last").is_null())
        j.at("last").get_to(o.last);
    if (j.contains("leaderElectionGracePeriod") && !j.at("leaderElectionGracePeriod").is_null())
        o.leader_election_grace_period = j.at("leaderElectionGracePeriod").get<int32_t>();
    if (j.contains("manualRejoin") && !j.at("manualRejoin").is_null())
        o.manual_rejoin = j.at("manualRejoin").get<bool>();
    if (j.contains("maxActiveSessions") && !j.at("maxActiveSessions").is_null())
        o.max_active_sessions = j.at("maxActiveSessions").get<int32_t>();
    if (j.contains("maxPlayers") && !j.at("maxPlayers").is_null())
        j.at("maxPlayers").get_to(o.max_players);
    if (j.contains("minPlayers") && !j.at("minPlayers").is_null())
        j.at("minPlayers").get_to(o.min_players);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("nativeSessionSetting") && !j.at("nativeSessionSetting").is_null())
        o.native_session_setting = j.at("nativeSessionSetting").get<models::ModelsNativeSessionSetting>();
    if (j.contains("partyCodeGeneratorString") && !j.at("partyCodeGeneratorString").is_null())
        o.party_code_generator_string = j.at("partyCodeGeneratorString").get<std::string>();
    if (j.contains("partyCodeLength") && !j.at("partyCodeLength").is_null())
        o.party_code_length = j.at("partyCodeLength").get<int32_t>();
    if (j.contains("persistent") && !j.at("persistent").is_null())
        j.at("persistent").get_to(o.persistent);
    if (j.contains("preferredClaimKeys") && !j.at("preferredClaimKeys").is_null())
        o.preferred_claim_keys = j.at("preferredClaimKeys").get<std::vector<std::string>>();
    if (j.contains("requestedRegions") && !j.at("requestedRegions").is_null())
        o.requested_regions = j.at("requestedRegions").get<std::vector<std::string>>();
    if (j.contains("textChat") && !j.at("textChat").is_null())
        j.at("textChat").get_to(o.text_chat);
    if (j.contains("textChatMode") && !j.at("textChatMode").is_null())
        o.text_chat_mode = j.at("textChatMode").get<std::string>();
    if (j.contains("tieTeamsSessionLifetime") && !j.at("tieTeamsSessionLifetime").is_null())
        o.tie_teams_session_lifetime = j.at("tieTeamsSessionLifetime").get<bool>();
    if (j.contains("ttlHours") && !j.at("ttlHours").is_null())
        o.ttl_hours = j.at("ttlHours").get<int32_t>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelsConfigurationTemplateResponse const& o)
{
    j = nlohmann::json{
        {"clientVersion", o.client_version},
        {"createdAt", o.created_at},
        {"deployment", o.deployment},
        {"inactiveTimeout", o.inactive_timeout},
        {"inviteTimeout", o.invite_timeout},
        {"joinability", o.joinability},
        {"last", o.last},
        {"maxPlayers", o.max_players},
        {"minPlayers", o.min_players},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"persistent", o.persistent},
        {"textChat", o.text_chat},
        {"type", o.type},
        {"updatedAt", o.updated_at}};
    if (o.psn_base_url.has_value())
        j["PSNBaseUrl"] = o.psn_base_url.value();
    if (o.psn_environment.has_value())
        j["PSNEnvironment"] = o.psn_environment.value();
    if (o.ams_claim_timeout_minutes.has_value())
        j["amsClaimTimeoutMinutes"] = o.ams_claim_timeout_minutes.value();
    if (o.app_name.has_value())
        j["appName"] = o.app_name.value();
    if (o.async_process_ds_request.has_value())
        j["asyncProcessDSRequest"] = o.async_process_ds_request.value();
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
    if (o.auto_join.has_value())
        j["autoJoin"] = o.auto_join.value();
    if (o.auto_leave_session.has_value())
        j["autoLeaveSession"] = o.auto_leave_session.value();
    if (o.custom_urlgrpc.has_value())
        j["customURLGRPC"] = o.custom_urlgrpc.value();
    if (o.disable_code_generation.has_value())
        j["disableCodeGeneration"] = o.disable_code_generation.value();
    if (o.disable_resend_invite.has_value())
        j["disableResendInvite"] = o.disable_resend_invite.value();
    if (o.ds_manual_set_ready.has_value())
        j["dsManualSetReady"] = o.ds_manual_set_ready.value();
    if (o.ds_source.has_value())
        j["dsSource"] = o.ds_source.value();
    if (o.enable_secret.has_value())
        j["enableSecret"] = o.enable_secret.value();
    if (o.fallback_claim_keys.has_value())
        j["fallbackClaimKeys"] = o.fallback_claim_keys.value();
    if (o.grpc_session_config.has_value())
        j["grpcSessionConfig"] = o.grpc_session_config.value();
    if (o.immutable_storage.has_value())
        j["immutableStorage"] = o.immutable_storage.value();
    if (o.leader_election_grace_period.has_value())
        j["leaderElectionGracePeriod"] = o.leader_election_grace_period.value();
    if (o.manual_rejoin.has_value())
        j["manualRejoin"] = o.manual_rejoin.value();
    if (o.max_active_sessions.has_value())
        j["maxActiveSessions"] = o.max_active_sessions.value();
    if (o.native_session_setting.has_value())
        j["nativeSessionSetting"] = o.native_session_setting.value();
    if (o.party_code_generator_string.has_value())
        j["partyCodeGeneratorString"] = o.party_code_generator_string.value();
    if (o.party_code_length.has_value())
        j["partyCodeLength"] = o.party_code_length.value();
    if (o.preferred_claim_keys.has_value())
        j["preferredClaimKeys"] = o.preferred_claim_keys.value();
    if (o.requested_regions.has_value())
        j["requestedRegions"] = o.requested_regions.value();
    if (o.text_chat_mode.has_value())
        j["textChatMode"] = o.text_chat_mode.value();
    if (o.tie_teams_session_lifetime.has_value())
        j["tieTeamsSessionLifetime"] = o.tie_teams_session_lifetime.value();
    if (o.ttl_hours.has_value())
        j["ttlHours"] = o.ttl_hours.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsCreateConfigurationTemplateRequest& o)
{
    if (j.contains("NativeSessionSetting") && !j.at("NativeSessionSetting").is_null())
        o.native_session_setting = j.at("NativeSessionSetting").get<models::ModelsNativeSessionSetting>();
    if (j.contains("PSNBaseUrl") && !j.at("PSNBaseUrl").is_null())
        o.psn_base_url = j.at("PSNBaseUrl").get<std::string>();
    if (j.contains("PSNEnvironment") && !j.at("PSNEnvironment").is_null())
        o.psn_environment = j.at("PSNEnvironment").get<std::string>();
    if (j.contains("amsClaimTimeoutMinutes") && !j.at("amsClaimTimeoutMinutes").is_null())
        o.ams_claim_timeout_minutes = j.at("amsClaimTimeoutMinutes").get<int32_t>();
    if (j.contains("appName") && !j.at("appName").is_null())
        o.app_name = j.at("appName").get<std::string>();
    if (j.contains("asyncProcessDSRequest") && !j.at("asyncProcessDSRequest").is_null())
        o.async_process_ds_request = j.at("asyncProcessDSRequest").get<models::ModelsAsyncProcessDSRequest>();
    if (j.contains("attributes") && !j.at("attributes").is_null())
        o.attributes = j.at("attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("autoJoin") && !j.at("autoJoin").is_null())
        o.auto_join = j.at("autoJoin").get<bool>();
    if (j.contains("autoLeaveSession") && !j.at("autoLeaveSession").is_null())
        o.auto_leave_session = j.at("autoLeaveSession").get<bool>();
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null())
        j.at("clientVersion").get_to(o.client_version);
    if (j.contains("customURLGRPC") && !j.at("customURLGRPC").is_null())
        o.custom_urlgrpc = j.at("customURLGRPC").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null())
        j.at("deployment").get_to(o.deployment);
    if (j.contains("disableCodeGeneration") && !j.at("disableCodeGeneration").is_null())
        o.disable_code_generation = j.at("disableCodeGeneration").get<bool>();
    if (j.contains("disableResendInvite") && !j.at("disableResendInvite").is_null())
        o.disable_resend_invite = j.at("disableResendInvite").get<bool>();
    if (j.contains("dsManualSetReady") && !j.at("dsManualSetReady").is_null())
        o.ds_manual_set_ready = j.at("dsManualSetReady").get<bool>();
    if (j.contains("dsSource") && !j.at("dsSource").is_null())
        o.ds_source = j.at("dsSource").get<std::string>();
    if (j.contains("enableSecret") && !j.at("enableSecret").is_null())
        o.enable_secret = j.at("enableSecret").get<bool>();
    if (j.contains("fallbackClaimKeys") && !j.at("fallbackClaimKeys").is_null())
        o.fallback_claim_keys = j.at("fallbackClaimKeys").get<std::vector<std::string>>();
    if (j.contains("grpcSessionConfig") && !j.at("grpcSessionConfig").is_null())
        o.grpc_session_config = j.at("grpcSessionConfig").get<models::ModelsExtendConfiguration>();
    if (j.contains("immutableStorage") && !j.at("immutableStorage").is_null())
        o.immutable_storage = j.at("immutableStorage").get<bool>();
    if (j.contains("inactiveTimeout") && !j.at("inactiveTimeout").is_null())
        j.at("inactiveTimeout").get_to(o.inactive_timeout);
    if (j.contains("inviteTimeout") && !j.at("inviteTimeout").is_null())
        j.at("inviteTimeout").get_to(o.invite_timeout);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("leaderElectionGracePeriod") && !j.at("leaderElectionGracePeriod").is_null())
        o.leader_election_grace_period = j.at("leaderElectionGracePeriod").get<int32_t>();
    if (j.contains("manualRejoin") && !j.at("manualRejoin").is_null())
        o.manual_rejoin = j.at("manualRejoin").get<bool>();
    if (j.contains("maxActiveSessions") && !j.at("maxActiveSessions").is_null())
        o.max_active_sessions = j.at("maxActiveSessions").get<int32_t>();
    if (j.contains("maxPlayers") && !j.at("maxPlayers").is_null())
        j.at("maxPlayers").get_to(o.max_players);
    if (j.contains("minPlayers") && !j.at("minPlayers").is_null())
        j.at("minPlayers").get_to(o.min_players);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("partyCodeGeneratorString") && !j.at("partyCodeGeneratorString").is_null())
        o.party_code_generator_string = j.at("partyCodeGeneratorString").get<std::string>();
    if (j.contains("partyCodeLength") && !j.at("partyCodeLength").is_null())
        o.party_code_length = j.at("partyCodeLength").get<int32_t>();
    if (j.contains("persistent") && !j.at("persistent").is_null())
        j.at("persistent").get_to(o.persistent);
    if (j.contains("preferredClaimKeys") && !j.at("preferredClaimKeys").is_null())
        o.preferred_claim_keys = j.at("preferredClaimKeys").get<std::vector<std::string>>();
    if (j.contains("requestedRegions") && !j.at("requestedRegions").is_null())
        j.at("requestedRegions").get_to(o.requested_regions);
    if (j.contains("textChat") && !j.at("textChat").is_null())
        j.at("textChat").get_to(o.text_chat);
    if (j.contains("textChatMode") && !j.at("textChatMode").is_null())
        o.text_chat_mode = j.at("textChatMode").get<std::string>();
    if (j.contains("tieTeamsSessionLifetime") && !j.at("tieTeamsSessionLifetime").is_null())
        o.tie_teams_session_lifetime = j.at("tieTeamsSessionLifetime").get<bool>();
    if (j.contains("ttlHours") && !j.at("ttlHours").is_null())
        o.ttl_hours = j.at("ttlHours").get<int32_t>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApimodelsCreateConfigurationTemplateRequest const& o)
{
    j = nlohmann::json{
        {"clientVersion", o.client_version},
        {"deployment", o.deployment},
        {"inactiveTimeout", o.inactive_timeout},
        {"inviteTimeout", o.invite_timeout},
        {"joinability", o.joinability},
        {"maxPlayers", o.max_players},
        {"minPlayers", o.min_players},
        {"name", o.name},
        {"persistent", o.persistent},
        {"requestedRegions", o.requested_regions},
        {"textChat", o.text_chat},
        {"type", o.type}};
    if (o.native_session_setting.has_value())
        j["NativeSessionSetting"] = o.native_session_setting.value();
    if (o.psn_base_url.has_value())
        j["PSNBaseUrl"] = o.psn_base_url.value();
    if (o.psn_environment.has_value())
        j["PSNEnvironment"] = o.psn_environment.value();
    if (o.ams_claim_timeout_minutes.has_value())
        j["amsClaimTimeoutMinutes"] = o.ams_claim_timeout_minutes.value();
    if (o.app_name.has_value())
        j["appName"] = o.app_name.value();
    if (o.async_process_ds_request.has_value())
        j["asyncProcessDSRequest"] = o.async_process_ds_request.value();
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
    if (o.auto_join.has_value())
        j["autoJoin"] = o.auto_join.value();
    if (o.auto_leave_session.has_value())
        j["autoLeaveSession"] = o.auto_leave_session.value();
    if (o.custom_urlgrpc.has_value())
        j["customURLGRPC"] = o.custom_urlgrpc.value();
    if (o.disable_code_generation.has_value())
        j["disableCodeGeneration"] = o.disable_code_generation.value();
    if (o.disable_resend_invite.has_value())
        j["disableResendInvite"] = o.disable_resend_invite.value();
    if (o.ds_manual_set_ready.has_value())
        j["dsManualSetReady"] = o.ds_manual_set_ready.value();
    if (o.ds_source.has_value())
        j["dsSource"] = o.ds_source.value();
    if (o.enable_secret.has_value())
        j["enableSecret"] = o.enable_secret.value();
    if (o.fallback_claim_keys.has_value())
        j["fallbackClaimKeys"] = o.fallback_claim_keys.value();
    if (o.grpc_session_config.has_value())
        j["grpcSessionConfig"] = o.grpc_session_config.value();
    if (o.immutable_storage.has_value())
        j["immutableStorage"] = o.immutable_storage.value();
    if (o.leader_election_grace_period.has_value())
        j["leaderElectionGracePeriod"] = o.leader_election_grace_period.value();
    if (o.manual_rejoin.has_value())
        j["manualRejoin"] = o.manual_rejoin.value();
    if (o.max_active_sessions.has_value())
        j["maxActiveSessions"] = o.max_active_sessions.value();
    if (o.party_code_generator_string.has_value())
        j["partyCodeGeneratorString"] = o.party_code_generator_string.value();
    if (o.party_code_length.has_value())
        j["partyCodeLength"] = o.party_code_length.value();
    if (o.preferred_claim_keys.has_value())
        j["preferredClaimKeys"] = o.preferred_claim_keys.value();
    if (o.text_chat_mode.has_value())
        j["textChatMode"] = o.text_chat_mode.value();
    if (o.tie_teams_session_lifetime.has_value())
        j["tieTeamsSessionLifetime"] = o.tie_teams_session_lifetime.value();
    if (o.ttl_hours.has_value())
        j["ttlHours"] = o.ttl_hours.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsPublicConfiguration& o)
{
    if (j.contains("PSNBaseURL") && !j.at("PSNBaseURL").is_null())
        o.psn_base_url = j.at("PSNBaseURL").get<std::string>();
    if (j.contains("PSNEnvironment") && !j.at("PSNEnvironment").is_null())
        o.psn_environment = j.at("PSNEnvironment").get<std::string>();
    if (j.contains("amsClaimTimeoutMinutes") && !j.at("amsClaimTimeoutMinutes").is_null())
        o.ams_claim_timeout_minutes = j.at("amsClaimTimeoutMinutes").get<int32_t>();
    if (j.contains("appName") && !j.at("appName").is_null())
        o.app_name = j.at("appName").get<std::string>();
    if (j.contains("asyncProcessDSRequest") && !j.at("asyncProcessDSRequest").is_null())
        o.async_process_ds_request = j.at("asyncProcessDSRequest").get<models::ModelsAsyncProcessDSRequest>();
    if (j.contains("attributes") && !j.at("attributes").is_null())
        o.attributes = j.at("attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("autoJoin") && !j.at("autoJoin").is_null())
        j.at("autoJoin").get_to(o.auto_join);
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null())
        j.at("clientVersion").get_to(o.client_version);
    if (j.contains("customURLGRPC") && !j.at("customURLGRPC").is_null())
        o.custom_urlgrpc = j.at("customURLGRPC").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null())
        j.at("deployment").get_to(o.deployment);
    if (j.contains("disableCodeGeneration") && !j.at("disableCodeGeneration").is_null())
        o.disable_code_generation = j.at("disableCodeGeneration").get<bool>();
    if (j.contains("disableResendInvite") && !j.at("disableResendInvite").is_null())
        o.disable_resend_invite = j.at("disableResendInvite").get<bool>();
    if (j.contains("dsManualSetReady") && !j.at("dsManualSetReady").is_null())
        o.ds_manual_set_ready = j.at("dsManualSetReady").get<bool>();
    if (j.contains("dsSource") && !j.at("dsSource").is_null())
        o.ds_source = j.at("dsSource").get<std::string>();
    if (j.contains("enableSecret") && !j.at("enableSecret").is_null())
        o.enable_secret = j.at("enableSecret").get<bool>();
    if (j.contains("fallbackClaimKeys") && !j.at("fallbackClaimKeys").is_null())
        o.fallback_claim_keys = j.at("fallbackClaimKeys").get<std::vector<std::string>>();
    if (j.contains("grpcSessionConfig") && !j.at("grpcSessionConfig").is_null())
        o.grpc_session_config = j.at("grpcSessionConfig").get<models::ModelsExtendConfiguration>();
    if (j.contains("immutableStorage") && !j.at("immutableStorage").is_null())
        o.immutable_storage = j.at("immutableStorage").get<bool>();
    if (j.contains("inactiveTimeout") && !j.at("inactiveTimeout").is_null())
        j.at("inactiveTimeout").get_to(o.inactive_timeout);
    if (j.contains("inviteTimeout") && !j.at("inviteTimeout").is_null())
        j.at("inviteTimeout").get_to(o.invite_timeout);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("leaderElectionGracePeriod") && !j.at("leaderElectionGracePeriod").is_null())
        o.leader_election_grace_period = j.at("leaderElectionGracePeriod").get<int32_t>();
    if (j.contains("manualRejoin") && !j.at("manualRejoin").is_null())
        o.manual_rejoin = j.at("manualRejoin").get<bool>();
    if (j.contains("maxActiveSession") && !j.at("maxActiveSession").is_null())
        o.max_active_session = j.at("maxActiveSession").get<int32_t>();
    if (j.contains("maxPlayers") && !j.at("maxPlayers").is_null())
        j.at("maxPlayers").get_to(o.max_players);
    if (j.contains("minPlayers") && !j.at("minPlayers").is_null())
        j.at("minPlayers").get_to(o.min_players);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("nativeSessionSetting") && !j.at("nativeSessionSetting").is_null())
        o.native_session_setting = j.at("nativeSessionSetting").get<models::ModelsNativeSessionSetting>();
    if (j.contains("partyCodeGeneratorString") && !j.at("partyCodeGeneratorString").is_null())
        o.party_code_generator_string = j.at("partyCodeGeneratorString").get<std::string>();
    if (j.contains("partyCodeLength") && !j.at("partyCodeLength").is_null())
        o.party_code_length = j.at("partyCodeLength").get<int32_t>();
    if (j.contains("persistent") && !j.at("persistent").is_null())
        j.at("persistent").get_to(o.persistent);
    if (j.contains("preferredClaimKeys") && !j.at("preferredClaimKeys").is_null())
        o.preferred_claim_keys = j.at("preferredClaimKeys").get<std::vector<std::string>>();
    if (j.contains("requestedRegions") && !j.at("requestedRegions").is_null())
        o.requested_regions = j.at("requestedRegions").get<std::vector<std::string>>();
    if (j.contains("textChat") && !j.at("textChat").is_null())
        j.at("textChat").get_to(o.text_chat);
    if (j.contains("textChatMode") && !j.at("textChatMode").is_null())
        o.text_chat_mode = j.at("textChatMode").get<std::string>();
    if (j.contains("tieTeamsSessionLifetime") && !j.at("tieTeamsSessionLifetime").is_null())
        o.tie_teams_session_lifetime = j.at("tieTeamsSessionLifetime").get<bool>();
    if (j.contains("ttlHours") && !j.at("ttlHours").is_null())
        o.ttl_hours = j.at("ttlHours").get<int32_t>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApimodelsPublicConfiguration const& o)
{
    j = nlohmann::json{
        {"autoJoin", o.auto_join},
        {"clientVersion", o.client_version},
        {"deployment", o.deployment},
        {"inactiveTimeout", o.inactive_timeout},
        {"inviteTimeout", o.invite_timeout},
        {"joinability", o.joinability},
        {"maxPlayers", o.max_players},
        {"minPlayers", o.min_players},
        {"name", o.name},
        {"persistent", o.persistent},
        {"textChat", o.text_chat},
        {"type", o.type}};
    if (o.psn_base_url.has_value())
        j["PSNBaseURL"] = o.psn_base_url.value();
    if (o.psn_environment.has_value())
        j["PSNEnvironment"] = o.psn_environment.value();
    if (o.ams_claim_timeout_minutes.has_value())
        j["amsClaimTimeoutMinutes"] = o.ams_claim_timeout_minutes.value();
    if (o.app_name.has_value())
        j["appName"] = o.app_name.value();
    if (o.async_process_ds_request.has_value())
        j["asyncProcessDSRequest"] = o.async_process_ds_request.value();
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
    if (o.custom_urlgrpc.has_value())
        j["customURLGRPC"] = o.custom_urlgrpc.value();
    if (o.disable_code_generation.has_value())
        j["disableCodeGeneration"] = o.disable_code_generation.value();
    if (o.disable_resend_invite.has_value())
        j["disableResendInvite"] = o.disable_resend_invite.value();
    if (o.ds_manual_set_ready.has_value())
        j["dsManualSetReady"] = o.ds_manual_set_ready.value();
    if (o.ds_source.has_value())
        j["dsSource"] = o.ds_source.value();
    if (o.enable_secret.has_value())
        j["enableSecret"] = o.enable_secret.value();
    if (o.fallback_claim_keys.has_value())
        j["fallbackClaimKeys"] = o.fallback_claim_keys.value();
    if (o.grpc_session_config.has_value())
        j["grpcSessionConfig"] = o.grpc_session_config.value();
    if (o.immutable_storage.has_value())
        j["immutableStorage"] = o.immutable_storage.value();
    if (o.leader_election_grace_period.has_value())
        j["leaderElectionGracePeriod"] = o.leader_election_grace_period.value();
    if (o.manual_rejoin.has_value())
        j["manualRejoin"] = o.manual_rejoin.value();
    if (o.max_active_session.has_value())
        j["maxActiveSession"] = o.max_active_session.value();
    if (o.native_session_setting.has_value())
        j["nativeSessionSetting"] = o.native_session_setting.value();
    if (o.party_code_generator_string.has_value())
        j["partyCodeGeneratorString"] = o.party_code_generator_string.value();
    if (o.party_code_length.has_value())
        j["partyCodeLength"] = o.party_code_length.value();
    if (o.preferred_claim_keys.has_value())
        j["preferredClaimKeys"] = o.preferred_claim_keys.value();
    if (o.requested_regions.has_value())
        j["requestedRegions"] = o.requested_regions.value();
    if (o.text_chat_mode.has_value())
        j["textChatMode"] = o.text_chat_mode.value();
    if (o.tie_teams_session_lifetime.has_value())
        j["tieTeamsSessionLifetime"] = o.tie_teams_session_lifetime.value();
    if (o.ttl_hours.has_value())
        j["ttlHours"] = o.ttl_hours.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateConfigurationTemplateRequest& o)
{
    if (j.contains("NativeSessionSetting") && !j.at("NativeSessionSetting").is_null())
        o.native_session_setting = j.at("NativeSessionSetting").get<models::ModelsNativeSessionSetting>();
    if (j.contains("PSNBaseUrl") && !j.at("PSNBaseUrl").is_null())
        o.psn_base_url = j.at("PSNBaseUrl").get<std::string>();
    if (j.contains("PSNEnvironment") && !j.at("PSNEnvironment").is_null())
        o.psn_environment = j.at("PSNEnvironment").get<std::string>();
    if (j.contains("amsClaimTimeoutMinutes") && !j.at("amsClaimTimeoutMinutes").is_null())
        o.ams_claim_timeout_minutes = j.at("amsClaimTimeoutMinutes").get<int32_t>();
    if (j.contains("appName") && !j.at("appName").is_null())
        o.app_name = j.at("appName").get<std::string>();
    if (j.contains("asyncProcessDSRequest") && !j.at("asyncProcessDSRequest").is_null())
        o.async_process_ds_request = j.at("asyncProcessDSRequest").get<models::ModelsAsyncProcessDSRequest>();
    if (j.contains("attributes") && !j.at("attributes").is_null())
        o.attributes = j.at("attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("autoJoin") && !j.at("autoJoin").is_null())
        o.auto_join = j.at("autoJoin").get<bool>();
    if (j.contains("autoLeaveSession") && !j.at("autoLeaveSession").is_null())
        o.auto_leave_session = j.at("autoLeaveSession").get<bool>();
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null())
        j.at("clientVersion").get_to(o.client_version);
    if (j.contains("customURLGRPC") && !j.at("customURLGRPC").is_null())
        o.custom_urlgrpc = j.at("customURLGRPC").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null())
        j.at("deployment").get_to(o.deployment);
    if (j.contains("disableCodeGeneration") && !j.at("disableCodeGeneration").is_null())
        o.disable_code_generation = j.at("disableCodeGeneration").get<bool>();
    if (j.contains("disableResendInvite") && !j.at("disableResendInvite").is_null())
        o.disable_resend_invite = j.at("disableResendInvite").get<bool>();
    if (j.contains("dsManualSetReady") && !j.at("dsManualSetReady").is_null())
        o.ds_manual_set_ready = j.at("dsManualSetReady").get<bool>();
    if (j.contains("dsSource") && !j.at("dsSource").is_null())
        o.ds_source = j.at("dsSource").get<std::string>();
    if (j.contains("enableSecret") && !j.at("enableSecret").is_null())
        o.enable_secret = j.at("enableSecret").get<bool>();
    if (j.contains("fallbackClaimKeys") && !j.at("fallbackClaimKeys").is_null())
        o.fallback_claim_keys = j.at("fallbackClaimKeys").get<std::vector<std::string>>();
    if (j.contains("grpcSessionConfig") && !j.at("grpcSessionConfig").is_null())
        o.grpc_session_config = j.at("grpcSessionConfig").get<models::ModelsExtendConfiguration>();
    if (j.contains("immutableStorage") && !j.at("immutableStorage").is_null())
        o.immutable_storage = j.at("immutableStorage").get<bool>();
    if (j.contains("inactiveTimeout") && !j.at("inactiveTimeout").is_null())
        j.at("inactiveTimeout").get_to(o.inactive_timeout);
    if (j.contains("inviteTimeout") && !j.at("inviteTimeout").is_null())
        j.at("inviteTimeout").get_to(o.invite_timeout);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("leaderElectionGracePeriod") && !j.at("leaderElectionGracePeriod").is_null())
        o.leader_election_grace_period = j.at("leaderElectionGracePeriod").get<int32_t>();
    if (j.contains("manualRejoin") && !j.at("manualRejoin").is_null())
        o.manual_rejoin = j.at("manualRejoin").get<bool>();
    if (j.contains("maxActiveSessions") && !j.at("maxActiveSessions").is_null())
        o.max_active_sessions = j.at("maxActiveSessions").get<int32_t>();
    if (j.contains("maxPlayers") && !j.at("maxPlayers").is_null())
        j.at("maxPlayers").get_to(o.max_players);
    if (j.contains("minPlayers") && !j.at("minPlayers").is_null())
        j.at("minPlayers").get_to(o.min_players);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("partyCodeGeneratorString") && !j.at("partyCodeGeneratorString").is_null())
        o.party_code_generator_string = j.at("partyCodeGeneratorString").get<std::string>();
    if (j.contains("partyCodeLength") && !j.at("partyCodeLength").is_null())
        o.party_code_length = j.at("partyCodeLength").get<int32_t>();
    if (j.contains("persistent") && !j.at("persistent").is_null())
        j.at("persistent").get_to(o.persistent);
    if (j.contains("preferredClaimKeys") && !j.at("preferredClaimKeys").is_null())
        o.preferred_claim_keys = j.at("preferredClaimKeys").get<std::vector<std::string>>();
    if (j.contains("requestedRegions") && !j.at("requestedRegions").is_null())
        j.at("requestedRegions").get_to(o.requested_regions);
    if (j.contains("textChat") && !j.at("textChat").is_null())
        j.at("textChat").get_to(o.text_chat);
    if (j.contains("textChatMode") && !j.at("textChatMode").is_null())
        o.text_chat_mode = j.at("textChatMode").get<std::string>();
    if (j.contains("tieTeamsSessionLifetime") && !j.at("tieTeamsSessionLifetime").is_null())
        o.tie_teams_session_lifetime = j.at("tieTeamsSessionLifetime").get<bool>();
    if (j.contains("ttlHours") && !j.at("ttlHours").is_null())
        o.ttl_hours = j.at("ttlHours").get<int32_t>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateConfigurationTemplateRequest const& o)
{
    j = nlohmann::json{
        {"clientVersion", o.client_version},
        {"deployment", o.deployment},
        {"inactiveTimeout", o.inactive_timeout},
        {"inviteTimeout", o.invite_timeout},
        {"joinability", o.joinability},
        {"maxPlayers", o.max_players},
        {"minPlayers", o.min_players},
        {"name", o.name},
        {"persistent", o.persistent},
        {"requestedRegions", o.requested_regions},
        {"textChat", o.text_chat},
        {"type", o.type}};
    if (o.native_session_setting.has_value())
        j["NativeSessionSetting"] = o.native_session_setting.value();
    if (o.psn_base_url.has_value())
        j["PSNBaseUrl"] = o.psn_base_url.value();
    if (o.psn_environment.has_value())
        j["PSNEnvironment"] = o.psn_environment.value();
    if (o.ams_claim_timeout_minutes.has_value())
        j["amsClaimTimeoutMinutes"] = o.ams_claim_timeout_minutes.value();
    if (o.app_name.has_value())
        j["appName"] = o.app_name.value();
    if (o.async_process_ds_request.has_value())
        j["asyncProcessDSRequest"] = o.async_process_ds_request.value();
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
    if (o.auto_join.has_value())
        j["autoJoin"] = o.auto_join.value();
    if (o.auto_leave_session.has_value())
        j["autoLeaveSession"] = o.auto_leave_session.value();
    if (o.custom_urlgrpc.has_value())
        j["customURLGRPC"] = o.custom_urlgrpc.value();
    if (o.disable_code_generation.has_value())
        j["disableCodeGeneration"] = o.disable_code_generation.value();
    if (o.disable_resend_invite.has_value())
        j["disableResendInvite"] = o.disable_resend_invite.value();
    if (o.ds_manual_set_ready.has_value())
        j["dsManualSetReady"] = o.ds_manual_set_ready.value();
    if (o.ds_source.has_value())
        j["dsSource"] = o.ds_source.value();
    if (o.enable_secret.has_value())
        j["enableSecret"] = o.enable_secret.value();
    if (o.fallback_claim_keys.has_value())
        j["fallbackClaimKeys"] = o.fallback_claim_keys.value();
    if (o.grpc_session_config.has_value())
        j["grpcSessionConfig"] = o.grpc_session_config.value();
    if (o.immutable_storage.has_value())
        j["immutableStorage"] = o.immutable_storage.value();
    if (o.leader_election_grace_period.has_value())
        j["leaderElectionGracePeriod"] = o.leader_election_grace_period.value();
    if (o.manual_rejoin.has_value())
        j["manualRejoin"] = o.manual_rejoin.value();
    if (o.max_active_sessions.has_value())
        j["maxActiveSessions"] = o.max_active_sessions.value();
    if (o.party_code_generator_string.has_value())
        j["partyCodeGeneratorString"] = o.party_code_generator_string.value();
    if (o.party_code_length.has_value())
        j["partyCodeLength"] = o.party_code_length.value();
    if (o.preferred_claim_keys.has_value())
        j["preferredClaimKeys"] = o.preferred_claim_keys.value();
    if (o.text_chat_mode.has_value())
        j["textChatMode"] = o.text_chat_mode.value();
    if (o.tie_teams_session_lifetime.has_value())
        j["tieTeamsSessionLifetime"] = o.tie_teams_session_lifetime.value();
    if (o.ttl_hours.has_value())
        j["ttlHours"] = o.ttl_hours.value();
}
inline void from_json(nlohmann::json const& j, ModelsTeam& o)
{
    if (j.contains("parties") && !j.at("parties").is_null())
        o.parties = j.at("parties").get<std::vector<models::ModelsPartyMembers>>();
    if (j.contains("teamID") && !j.at("teamID").is_null())
        o.team_id = j.at("teamID").get<std::string>();
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        o.user_i_ds = j.at("userIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelsTeam const& o)
{
    j = nlohmann::json{};
    if (o.parties.has_value())
        j["parties"] = o.parties.value();
    if (o.team_id.has_value())
        j["teamID"] = o.team_id.value();
    if (o.user_i_ds.has_value())
        j["userIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ModelsGameServer& o)
{
    if (j.contains("alternate_ips") && !j.at("alternate_ips").is_null())
        o.alternate_ips = j.at("alternate_ips").get<std::vector<std::string>>();
    if (j.contains("ams_protocol") && !j.at("ams_protocol").is_null())
        o.ams_protocol = j.at("ams_protocol").get<std::vector<models::ModelsPortConfigurationAMS>>();
    if (j.contains("custom_attribute") && !j.at("custom_attribute").is_null())
        j.at("custom_attribute").get_to(o.custom_attribute);
    if (j.contains("deployment") && !j.at("deployment").is_null())
        o.deployment = j.at("deployment").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        o.description = j.at("description").get<std::string>();
    if (j.contains("extend_region") && !j.at("extend_region").is_null())
        o.extend_region = j.at("extend_region").get<std::string>();
    if (j.contains("game_version") && !j.at("game_version").is_null())
        o.game_version = j.at("game_version").get<std::string>();
    if (j.contains("image_version") && !j.at("image_version").is_null())
        o.image_version = j.at("image_version").get<std::string>();
    if (j.contains("ip") && !j.at("ip").is_null())
        o.ip = j.at("ip").get<std::string>();
    if (j.contains("is_override_game_version") && !j.at("is_override_game_version").is_null())
        j.at("is_override_game_version").get_to(o.is_override_game_version);
    if (j.contains("last_update") && !j.at("last_update").is_null())
        j.at("last_update").get_to(o.last_update);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("pod_name") && !j.at("pod_name").is_null())
        o.pod_name = j.at("pod_name").get<std::string>();
    if (j.contains("port") && !j.at("port").is_null())
        o.port = j.at("port").get<int32_t>();
    if (j.contains("ports") && !j.at("ports").is_null())
        o.ports = j.at("ports").get<std::map<std::string, int64_t>>();
    if (j.contains("protocol") && !j.at("protocol").is_null())
        o.protocol = j.at("protocol").get<std::string>();
    if (j.contains("provider") && !j.at("provider").is_null())
        o.provider = j.at("provider").get<std::string>();
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("session_id") && !j.at("session_id").is_null())
        j.at("session_id").get_to(o.session_id);
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelsGameServer const& o)
{
    j = nlohmann::json{
        {"custom_attribute", o.custom_attribute},
        {"is_override_game_version", o.is_override_game_version},
        {"last_update", o.last_update},
        {"namespace", o.namespace_},
        {"region", o.region},
        {"session_id", o.session_id},
        {"source", o.source},
        {"status", o.status}};
    if (o.alternate_ips.has_value())
        j["alternate_ips"] = o.alternate_ips.value();
    if (o.ams_protocol.has_value())
        j["ams_protocol"] = o.ams_protocol.value();
    if (o.deployment.has_value())
        j["deployment"] = o.deployment.value();
    if (o.description.has_value())
        j["description"] = o.description.value();
    if (o.extend_region.has_value())
        j["extend_region"] = o.extend_region.value();
    if (o.game_version.has_value())
        j["game_version"] = o.game_version.value();
    if (o.image_version.has_value())
        j["image_version"] = o.image_version.value();
    if (o.ip.has_value())
        j["ip"] = o.ip.value();
    if (o.pod_name.has_value())
        j["pod_name"] = o.pod_name.value();
    if (o.port.has_value())
        j["port"] = o.port.value();
    if (o.ports.has_value())
        j["ports"] = o.ports.value();
    if (o.protocol.has_value())
        j["protocol"] = o.protocol.value();
    if (o.provider.has_value())
        j["provider"] = o.provider.value();
}
inline void from_json(nlohmann::json const& j, ModelsRecentPlayerQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsRecentPlayerQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPlayerAttributesRequestBody& o)
{
    if (j.contains("crossplayEnabled") && !j.at("crossplayEnabled").is_null())
        j.at("crossplayEnabled").get_to(o.crossplay_enabled);
    if (j.contains("currentPlatform") && !j.at("currentPlatform").is_null())
        j.at("currentPlatform").get_to(o.current_platform);
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("platforms") && !j.at("platforms").is_null())
        j.at("platforms").get_to(o.platforms);
    if (j.contains("roles") && !j.at("roles").is_null())
        o.roles = j.at("roles").get<std::vector<std::string>>();
    if (j.contains("simultaneousPlatform") && !j.at("simultaneousPlatform").is_null())
        j.at("simultaneousPlatform").get_to(o.simultaneous_platform);
}
inline void to_json(nlohmann::json& j, ApimodelsPlayerAttributesRequestBody const& o)
{
    j = nlohmann::json{
        {"crossplayEnabled", o.crossplay_enabled},
        {"currentPlatform", o.current_platform},
        {"data", o.data},
        {"platforms", o.platforms},
        {"simultaneousPlatform", o.simultaneous_platform}};
    if (o.roles.has_value())
        j["roles"] = o.roles.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsPlayerAttributesResponseBody& o)
{
    if (j.contains("crossplayEnabled") && !j.at("crossplayEnabled").is_null())
        j.at("crossplayEnabled").get_to(o.crossplay_enabled);
    if (j.contains("currentPlatform") && !j.at("currentPlatform").is_null())
        j.at("currentPlatform").get_to(o.current_platform);
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("platforms") && !j.at("platforms").is_null())
        j.at("platforms").get_to(o.platforms);
    if (j.contains("roles") && !j.at("roles").is_null())
        j.at("roles").get_to(o.roles);
    if (j.contains("userID") && !j.at("userID").is_null())
        j.at("userID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ApimodelsPlayerAttributesResponseBody const& o)
{
    j = nlohmann::json{
        {"crossplayEnabled", o.crossplay_enabled},
        {"currentPlatform", o.current_platform},
        {"data", o.data},
        {"platforms", o.platforms},
        {"roles", o.roles},
        {"userID", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsPlatformCredentials& o)
{
    if (j.contains("psn") && !j.at("psn").is_null())
        j.at("psn").get_to(o.psn);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("xbox") && !j.at("xbox").is_null())
        o.xbox = j.at("xbox").get<models::ModelsXBLCertificateCredential>();
}
inline void to_json(nlohmann::json& j, ModelsPlatformCredentials const& o)
{
    j = nlohmann::json{
        {"psn", o.psn},
        {"updatedAt", o.updated_at}};
    if (o.xbox.has_value())
        j["xbox"] = o.xbox.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsNativeSessionPagingResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsNativeSessionPagingResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsConfigurationTemplatesResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsConfigurationTemplatesResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPartySessionResponse& o)
{
    if (j.contains("attributes") && !j.at("attributes").is_null())
        o.attributes = j.at("attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("configuration") && !j.at("configuration").is_null())
        j.at("configuration").get_to(o.configuration);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("createdBy") && !j.at("createdBy").is_null())
        j.at("createdBy").get_to(o.created_by);
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        o.expired_at = j.at("expiredAt").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isActive") && !j.at("isActive").is_null())
        j.at("isActive").get_to(o.is_active);
    if (j.contains("isFull") && !j.at("isFull").is_null())
        j.at("isFull").get_to(o.is_full);
    if (j.contains("leaderID") && !j.at("leaderID").is_null())
        j.at("leaderID").get_to(o.leader_id);
    if (j.contains("members") && !j.at("members").is_null())
        j.at("members").get_to(o.members);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("storage") && !j.at("storage").is_null())
        o.storage = j.at("storage").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ApimodelsPartySessionResponse const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"configuration", o.configuration},
        {"createdAt", o.created_at},
        {"createdBy", o.created_by},
        {"id", o.id},
        {"isActive", o.is_active},
        {"isFull", o.is_full},
        {"leaderID", o.leader_id},
        {"members", o.members},
        {"namespace", o.namespace_},
        {"updatedAt", o.updated_at},
        {"version", o.version}};
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
    if (o.expired_at.has_value())
        j["expiredAt"] = o.expired_at.value();
    if (o.storage.has_value())
        j["storage"] = o.storage.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsCreateGameSessionRequest& o)
{
    if (j.contains("appName") && !j.at("appName").is_null())
        o.app_name = j.at("appName").get<std::string>();
    if (j.contains("attributes") && !j.at("attributes").is_null())
        j.at("attributes").get_to(o.attributes);
    if (j.contains("autoJoin") && !j.at("autoJoin").is_null())
        o.auto_join = j.at("autoJoin").get<bool>();
    if (j.contains("backfillTicketID") && !j.at("backfillTicketID").is_null())
        j.at("backfillTicketID").get_to(o.backfill_ticket_id);
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null())
        j.at("clientVersion").get_to(o.client_version);
    if (j.contains("configurationName") && !j.at("configurationName").is_null())
        j.at("configurationName").get_to(o.configuration_name);
    if (j.contains("customURLGRPC") && !j.at("customURLGRPC").is_null())
        o.custom_urlgrpc = j.at("customURLGRPC").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null())
        j.at("deployment").get_to(o.deployment);
    if (j.contains("dsSource") && !j.at("dsSource").is_null())
        o.ds_source = j.at("dsSource").get<std::string>();
    if (j.contains("fallbackClaimKeys") && !j.at("fallbackClaimKeys").is_null())
        o.fallback_claim_keys = j.at("fallbackClaimKeys").get<std::vector<std::string>>();
    if (j.contains("inactiveTimeout") && !j.at("inactiveTimeout").is_null())
        j.at("inactiveTimeout").get_to(o.inactive_timeout);
    if (j.contains("inviteTimeout") && !j.at("inviteTimeout").is_null())
        j.at("inviteTimeout").get_to(o.invite_timeout);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        j.at("matchPool").get_to(o.match_pool);
    if (j.contains("maxPlayers") && !j.at("maxPlayers").is_null())
        j.at("maxPlayers").get_to(o.max_players);
    if (j.contains("minPlayers") && !j.at("minPlayers").is_null())
        j.at("minPlayers").get_to(o.min_players);
    if (j.contains("password") && !j.at("password").is_null())
        o.password = j.at("password").get<std::string>();
    if (j.contains("preferredClaimKeys") && !j.at("preferredClaimKeys").is_null())
        o.preferred_claim_keys = j.at("preferredClaimKeys").get<std::vector<std::string>>();
    if (j.contains("requestedRegions") && !j.at("requestedRegions").is_null())
        j.at("requestedRegions").get_to(o.requested_regions);
    if (j.contains("serverName") && !j.at("serverName").is_null())
        j.at("serverName").get_to(o.server_name);
    if (j.contains("storage") && !j.at("storage").is_null())
        o.storage = j.at("storage").get<models::ApimodelsSessionStorageRequest>();
    if (j.contains("teams") && !j.at("teams").is_null())
        j.at("teams").get_to(o.teams);
    if (j.contains("textChat") && !j.at("textChat").is_null())
        j.at("textChat").get_to(o.text_chat);
    if (j.contains("textChatMode") && !j.at("textChatMode").is_null())
        o.text_chat_mode = j.at("textChatMode").get<std::string>();
    if (j.contains("ticketIDs") && !j.at("ticketIDs").is_null())
        j.at("ticketIDs").get_to(o.ticket_i_ds);
    if (j.contains("tieTeamsSessionLifetime") && !j.at("tieTeamsSessionLifetime").is_null())
        o.tie_teams_session_lifetime = j.at("tieTeamsSessionLifetime").get<bool>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApimodelsCreateGameSessionRequest const& o)
{
    j = nlohmann::json{
        {"attributes", o.attributes},
        {"backfillTicketID", o.backfill_ticket_id},
        {"clientVersion", o.client_version},
        {"configurationName", o.configuration_name},
        {"deployment", o.deployment},
        {"inactiveTimeout", o.inactive_timeout},
        {"inviteTimeout", o.invite_timeout},
        {"joinability", o.joinability},
        {"matchPool", o.match_pool},
        {"maxPlayers", o.max_players},
        {"minPlayers", o.min_players},
        {"requestedRegions", o.requested_regions},
        {"serverName", o.server_name},
        {"teams", o.teams},
        {"textChat", o.text_chat},
        {"ticketIDs", o.ticket_i_ds},
        {"type", o.type}};
    if (o.app_name.has_value())
        j["appName"] = o.app_name.value();
    if (o.auto_join.has_value())
        j["autoJoin"] = o.auto_join.value();
    if (o.custom_urlgrpc.has_value())
        j["customURLGRPC"] = o.custom_urlgrpc.value();
    if (o.ds_source.has_value())
        j["dsSource"] = o.ds_source.value();
    if (o.fallback_claim_keys.has_value())
        j["fallbackClaimKeys"] = o.fallback_claim_keys.value();
    if (o.password.has_value())
        j["password"] = o.password.value();
    if (o.preferred_claim_keys.has_value())
        j["preferredClaimKeys"] = o.preferred_claim_keys.value();
    if (o.storage.has_value())
        j["storage"] = o.storage.value();
    if (o.text_chat_mode.has_value())
        j["textChatMode"] = o.text_chat_mode.value();
    if (o.tie_teams_session_lifetime.has_value())
        j["tieTeamsSessionLifetime"] = o.tie_teams_session_lifetime.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsUpdateGameSessionRequest& o)
{
    if (j.contains("attributes") && !j.at("attributes").is_null())
        j.at("attributes").get_to(o.attributes);
    if (j.contains("backfillTicketID") && !j.at("backfillTicketID").is_null())
        j.at("backfillTicketID").get_to(o.backfill_ticket_id);
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null())
        j.at("clientVersion").get_to(o.client_version);
    if (j.contains("deployment") && !j.at("deployment").is_null())
        j.at("deployment").get_to(o.deployment);
    if (j.contains("fallbackClaimKeys") && !j.at("fallbackClaimKeys").is_null())
        o.fallback_claim_keys = j.at("fallbackClaimKeys").get<std::vector<std::string>>();
    if (j.contains("inactiveTimeout") && !j.at("inactiveTimeout").is_null())
        j.at("inactiveTimeout").get_to(o.inactive_timeout);
    if (j.contains("inviteTimeout") && !j.at("inviteTimeout").is_null())
        j.at("inviteTimeout").get_to(o.invite_timeout);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        j.at("matchPool").get_to(o.match_pool);
    if (j.contains("maxPlayers") && !j.at("maxPlayers").is_null())
        j.at("maxPlayers").get_to(o.max_players);
    if (j.contains("minPlayers") && !j.at("minPlayers").is_null())
        j.at("minPlayers").get_to(o.min_players);
    if (j.contains("password") && !j.at("password").is_null())
        o.password = j.at("password").get<std::string>();
    if (j.contains("preferredClaimKeys") && !j.at("preferredClaimKeys").is_null())
        o.preferred_claim_keys = j.at("preferredClaimKeys").get<std::vector<std::string>>();
    if (j.contains("requestedRegions") && !j.at("requestedRegions").is_null())
        j.at("requestedRegions").get_to(o.requested_regions);
    if (j.contains("teams") && !j.at("teams").is_null())
        j.at("teams").get_to(o.teams);
    if (j.contains("ticketIDs") && !j.at("ticketIDs").is_null())
        j.at("ticketIDs").get_to(o.ticket_i_ds);
    if (j.contains("tieTeamsSessionLifetime") && !j.at("tieTeamsSessionLifetime").is_null())
        o.tie_teams_session_lifetime = j.at("tieTeamsSessionLifetime").get<bool>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ApimodelsUpdateGameSessionRequest const& o)
{
    j = nlohmann::json{
        {"attributes", o.attributes},
        {"backfillTicketID", o.backfill_ticket_id},
        {"clientVersion", o.client_version},
        {"deployment", o.deployment},
        {"inactiveTimeout", o.inactive_timeout},
        {"inviteTimeout", o.invite_timeout},
        {"joinability", o.joinability},
        {"matchPool", o.match_pool},
        {"maxPlayers", o.max_players},
        {"minPlayers", o.min_players},
        {"requestedRegions", o.requested_regions},
        {"teams", o.teams},
        {"ticketIDs", o.ticket_i_ds},
        {"type", o.type},
        {"version", o.version}};
    if (o.fallback_claim_keys.has_value())
        j["fallbackClaimKeys"] = o.fallback_claim_keys.value();
    if (o.password.has_value())
        j["password"] = o.password.value();
    if (o.preferred_claim_keys.has_value())
        j["preferredClaimKeys"] = o.preferred_claim_keys.value();
    if (o.tie_teams_session_lifetime.has_value())
        j["tieTeamsSessionLifetime"] = o.tie_teams_session_lifetime.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsDSInformationResponse& o)
{
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        j.at("CreatedAt").get_to(o.created_at);
    if (j.contains("RequestedAt") && !j.at("RequestedAt").is_null())
        j.at("RequestedAt").get_to(o.requested_at);
    if (j.contains("Server") && !j.at("Server").is_null())
        o.server = j.at("Server").get<models::ModelsGameServer>();
    if (j.contains("Status") && !j.at("Status").is_null())
        o.status = j.at("Status").get<std::string>();
    if (j.contains("StatusV2") && !j.at("StatusV2").is_null())
        o.status_v2 = j.at("StatusV2").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelsDSInformationResponse const& o)
{
    j = nlohmann::json{
        {"CreatedAt", o.created_at},
        {"RequestedAt", o.requested_at}};
    if (o.server.has_value())
        j["Server"] = o.server.value();
    if (o.status.has_value())
        j["Status"] = o.status.value();
    if (o.status_v2.has_value())
        j["StatusV2"] = o.status_v2.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsPartyQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsPartyQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsGameSessionResponse& o)
{
    if (j.contains("DSInformation") && !j.at("DSInformation").is_null())
        j.at("DSInformation").get_to(o.ds_information);
    if (j.contains("attributes") && !j.at("attributes").is_null())
        o.attributes = j.at("attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("backfillTicketID") && !j.at("backfillTicketID").is_null())
        j.at("backfillTicketID").get_to(o.backfill_ticket_id);
    if (j.contains("code") && !j.at("code").is_null())
        o.code = j.at("code").get<std::string>();
    if (j.contains("configuration") && !j.at("configuration").is_null())
        j.at("configuration").get_to(o.configuration);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("createdBy") && !j.at("createdBy").is_null())
        j.at("createdBy").get_to(o.created_by);
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        o.expired_at = j.at("expiredAt").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isActive") && !j.at("isActive").is_null())
        j.at("isActive").get_to(o.is_active);
    if (j.contains("isFull") && !j.at("isFull").is_null())
        j.at("isFull").get_to(o.is_full);
    if (j.contains("leaderID") && !j.at("leaderID").is_null())
        j.at("leaderID").get_to(o.leader_id);
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        j.at("matchPool").get_to(o.match_pool);
    if (j.contains("members") && !j.at("members").is_null())
        j.at("members").get_to(o.members);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("storage") && !j.at("storage").is_null())
        o.storage = j.at("storage").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("teams") && !j.at("teams").is_null())
        o.teams = j.at("teams").get<std::vector<models::ModelsTeam>>();
    if (j.contains("ticketIDs") && !j.at("ticketIDs").is_null())
        o.ticket_i_ds = j.at("ticketIDs").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ApimodelsGameSessionResponse const& o)
{
    j = nlohmann::json{
        {"DSInformation", o.ds_information},
        {"backfillTicketID", o.backfill_ticket_id},
        {"configuration", o.configuration},
        {"createdAt", o.created_at},
        {"createdBy", o.created_by},
        {"id", o.id},
        {"isActive", o.is_active},
        {"isFull", o.is_full},
        {"leaderID", o.leader_id},
        {"matchPool", o.match_pool},
        {"members", o.members},
        {"namespace", o.namespace_},
        {"updatedAt", o.updated_at},
        {"version", o.version}};
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
    if (o.code.has_value())
        j["code"] = o.code.value();
    if (o.expired_at.has_value())
        j["expiredAt"] = o.expired_at.value();
    if (o.storage.has_value())
        j["storage"] = o.storage.value();
    if (o.teams.has_value())
        j["teams"] = o.teams.value();
    if (o.ticket_i_ds.has_value())
        j["ticketIDs"] = o.ticket_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsGameSessionQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsGameSessionQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}

} // namespace accelbyte::session::models

#endif // !ACCELBYTE_SESSION_MODELS_H_