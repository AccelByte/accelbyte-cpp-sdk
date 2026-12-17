// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_MODELS_H_
#define ACCELBYTE_MATCHMAKING_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::matchmaking::models {

/// Request body for accepting a backfill proposal, specifying which tickets to accept.
struct ApiBackFillAcceptRequest {
    /// List of ticket IDs within the proposal to accept. The matchmaker rejects and reactivates any unlisted tickets for future proposals. Omit or set to nil to accept all tickets.
    std::optional<std::vector<std::string>> accepted_ticket_ids;
    /// Unique identifier of the backfill proposal to accept.
    std::string proposal_id;
    /// Whether to stop the backfill ticket after accepting the proposal.
    bool stop;
};
/// Request body for creating a backfill ticket.
struct ApiBackFillCreateRequest {
    /// Name of the match pool to create the backfill ticket for.
    std::string match_pool;
    /// Unique identifier of the game session requesting backfill.
    std::string session_id;
};
/// Response returned after successfully creating a backfill ticket.
struct ApiBackfillCreateResponse {
    /// Unique identifier of the created backfill ticket.
    std::string id;
};
/// Record of an external flow failure metric for a match pool.
struct ApiExternalFailureMetricRecord {
    /// The external failure category. Valid values: connectDS, getExternalDS.
    std::string type;
};
/// Configuration for a registered match function, including its name and service address.
struct ApiMatchFunctionConfig {
    /// Name of the match function.
    std::string match_function;
    /// Name of the service application hosting this match function.
    std::optional<std::string> service_app_name;
    /// URL of the gRPC service implementing this match function.
    std::string url;
};
/// Per-phase match function overrides, allowing custom logic for specific matchmaking stages.
struct ApiMatchFunctionOverride {
    /// Match function to use for the backfill matches phase.
    std::optional<std::string> backfill_matches;
    /// Match functions to use for the enrichment phase.
    std::optional<std::vector<std::string>> enrichment;
    /// Match function to use for the make matches phase.
    std::optional<std::string> make_matches;
    /// Stat codes to fetch for enrichment during matchmaking.
    std::optional<std::vector<std::string>> stat_codes;
    /// Match functions to use for the validation phase.
    std::optional<std::vector<std::string>> validation;
};
/// Request body for creating or updating a match function registration.
struct ApiMatchFunctionRequest {
    /// Name of the match function to register.
    std::string match_function;
    /// Name of the service application hosting this match function.
    std::optional<std::string> service_app_name;
    /// URL of the gRPC service implementing this match function.
    std::string url;
};
/// Name reference for a rule set.
struct ApiMatchRuleSetNameData {
    /// Name of the rule set.
    std::string name;
};
/// Request body for creating a matchmaking ticket.
struct ApiMatchTicketRequest {
    /// Custom attributes for the matchmaking ticket, passed to the match function.
    std::map<std::string, nlohmann::json> attributes;
    /// List of game session IDs to exclude from match results, such as sessions the player recently left.
    std::optional<std::vector<std::string>> excluded_sessions;
    /// Map of region name to player latency in milliseconds, used for region selection.
    std::map<std::string, int64_t> latencies;
    /// Name of the match pool to submit this ticket to.
    std::string match_pool;
    /// Unique identifier of the game session associated with this ticket.
    std::optional<std::string> session_id;
    /// Leader session storage
    std::optional<std::map<std::string, nlohmann::json>> storage;
};
/// Response returned after successfully creating a matchmaking ticket.
struct ApiMatchTicketResponse {
    /// Unique identifier of the created matchmaking ticket.
    std::string match_ticket_id;
    /// Estimated time in seconds the ticket may spend in the queue.
    int32_t queue_time;
};
/// A group of players queuing together as a single matchmaking unit.
struct ApiParty {
    /// Unique identifier for the party.
    std::optional<std::string> party_id;
    /// List of user IDs belonging to the party.
    std::optional<std::vector<std::string>> user_i_ds;
};
/// Partial update request for namespace-level matchmaking configuration.
struct ApiPatchNamespaceConfigRequest {
    /// Whether to exclude the player's current platform from cross-platform matching.
    std::optional<bool> cross_platform_no_current_platform;
    /// Extra platforms included alongside the login method in the cross-platform attribute.
    std::optional<std::vector<std::string>> extra_platforms;
    /// Whether to match players that share any common platform, rather than requiring an exact platform match.
    std::optional<bool> match_any_common;
    /// Mapping of platform group names to the list of platform identifiers in each group.
    std::optional<std::map<std::string, nlohmann::json>> platform_group;
    /// Number of users whitelisted for X-Ray analytics in this namespace.
    std::optional<int32_t> xray_max_whitelisted_user_count;
};
/// Player-specific data attached to a match ticket, including identity and matchmaking attributes.
struct ApiPlayerData {
    /// Arbitrary key-value matchmaking attributes for the player.
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    /// Unique identifier for the party this player belongs to.
    std::optional<std::string> party_id;
    /// Unique identifier for the player.
    std::optional<std::string> player_id;
};
/// Metric record containing the count of players currently in the matchmaking queue.
struct ApiPlayerMetricRecord {
    /// Number of players currently waiting in the matchmaking queue.
    int32_t player_in_queue;
};
/// A proposed match returned to a player's ticket when the matchmaker finds a suitable match.
struct ApiProposedProposal {
    /// Unique identifier for the backfill proposal, if this is a backfill match.
    std::optional<std::string> backfill_id;
    /// Unique identifier for the match proposal.
    std::optional<std::string> proposal_id;
    /// Current status of the match proposal.
    std::optional<std::string> status;
};
/// Data for creating or updating a rule set used to configure matchmaking logic.
struct ApiRuleSetPayload {
    /// Rule set configuration data defining the matchmaking rules and criteria.
    std::map<std::string, nlohmann::json> data;
    /// Whether to enable a custom match function for this rule set instead of the default matchmaking logic.
    bool enable_custom_match_function;
    /// Name of the rule set.
    std::string name;
};
/// Metric record for a match ticket, containing queue time statistics.
struct ApiTicketMetricResultRecord {
    /// Total time the ticket spent in the matchmaking queue, in seconds.
    int32_t queue_time;
};
/// Request body for rejecting a backfill match proposal.
struct ApiBackFillRejectRequest {
    /// Unique identifier for the backfill proposal to reject.
    std::string proposal_id;
    /// Whether to stop the backfill process entirely after rejecting this proposal.
    bool stop;
};
/// An environment variable used to configure the service, including its name, default value, and current effective value.
struct ConfigEnvironmentVariable {
    /// The effective value of the environment variable as resolved at runtime.
    std::optional<std::string> actual_value;
    /// The default value of the environment variable when not explicitly set.
    std::optional<std::string> default_value;
    /// Human-readable description of what this environment variable controls.
    std::optional<std::string> description;
    /// Name of the environment variable.
    std::string name;
};
/// Namespace-level configuration for cross-platform matchmaking behavior.
struct ConfigmodelsNamespaceConfig {
    /// Whether to exclude the player's current platform from cross-platform matching.
    std::optional<bool> cross_platform_no_current_platform;
    /// Extra platforms included alongside the login method in the cross-platform attribute.
    std::optional<std::vector<std::string>> extra_platforms;
    /// Whether to match players that share any common platform, rather than requiring an exact platform match.
    std::optional<bool> match_any_common;
    /// Namespace the configuration belongs to.
    std::string namespace_;
    /// Mapping of platform group names to the list of platform identifiers in each group.
    std::optional<std::map<std::string, nlohmann::json>> platform_group;
    /// Number of users whitelisted for X-Ray analytics in this namespace.
    int32_t xray_max_whitelisted_user_count;
};
/// Logging configuration for the service.
struct LogconfigConfiguration {
    /// Severity level threshold for log messages. Valid values: trace, debug, info, warning, error, fatal, panic.
    std::optional<std::string> log_level;
};
/// A group of players queuing together as a single matchmaking unit, as tracked by the matchmaker.
struct MatchmakerParty {
    /// Unique identifier for the party.
    std::optional<std::string> party_id;
    /// List of user IDs belonging to the party.
    std::optional<std::vector<std::string>> user_i_ds;
};
/// A proposed match as tracked internally by the matchmaker, including backfill and proposal identifiers.
struct MatchmakerProposedProposal {
    /// Unique identifier for the backfill proposal, if this is a backfill match.
    std::string backfill_id;
    /// Unique identifier for the match proposal.
    std::string proposal_id;
    /// Current status of the match proposal.
    std::string status;
};
/// Game session configuration defining player limits, timeouts, joinability, and server deployment settings.
struct ModelsConfiguration {
    /// Lowest client version that can join the session.
    std::string client_version;
    /// Deployment configuration name used to provision the dedicated server.
    std::string deployment;
    /// Duration in seconds before an inactive session is automatically terminated.
    int32_t inactive_timeout;
    /// Duration in seconds before an unanswered session invite expires.
    int32_t invite_timeout;
    /// Joinability setting controlling who can join the session.
    std::string joinability;
    /// Player cap for the session.
    int32_t max_players;
    /// Number of players required to start the session.
    int32_t min_players;
    /// Name of the session configuration template.
    std::string name;
    /// Preferred regions for dedicated server allocation, in priority order.
    std::vector<std::string> requested_regions;
    /// Session type determining the server provisioning model.
    std::string type;
};
/// Cursor-based pagination metadata for navigating large result sets.
struct ModelsPagination {
    /// Cursor pointing to the first page of results.
    std::string first;
    /// Cursor pointing to the last page of results.
    std::string last;
    /// Cursor for the next page of results. Empty when on the last page.
    std::string next;
    /// Cursor for the previous page of results. Empty when on the first page.
    std::string previous;
};
/// Feature flags controlling automatic match cancellation behavior for a namespace.
struct ModelsPlayFeatureFlag {
    /// Whether to automatically cancel a match when a player disconnects.
    bool enable_auto_cancel_match_user_disconnect;
    /// Whether to automatically cancel a match when a player leaves the session.
    bool enable_auto_cancel_match_user_leave;
};
/// Dedicated server instance details, including network address, deployment configuration, and current status.
struct ModelsServer {
    /// Alternate IP addresses for the server.
    std::vector<std::string> alternate_ips;
    /// Custom attribute string set on the server at provisioning time.
    std::string custom_attribute;
    /// Deployment configuration name used to provision this server.
    std::string deployment;
    /// Game version running on the server.
    std::string game_version;
    /// Container image version used to run the server.
    std::string image_version;
    /// Primary IP address of the server.
    std::string ip;
    /// Whether the game version on this server overrides the default deployment version.
    bool is_override_game_version;
    /// Timestamp when the server record was last updated. Format: ISO 8601 (RFC 3339).
    std::string last_update;
    /// Namespace the server belongs to.
    std::string namespace_;
    /// Kubernetes pod name for the dedicated server instance.
    std::string pod_name;
    /// Primary network port the server listens on.
    int32_t port;
    /// Map of named port labels to port numbers exposed by the server.
    std::map<std::string, int64_t> ports;
    /// Network protocol used by the server.
    std::string protocol;
    /// Cloud or infrastructure provider hosting the server.
    std::string provider;
    /// Deployment region hosting the server.
    std::string region;
    /// Unique identifier for the session this server is hosting.
    std::string session_id;
    /// Current operational status of the dedicated server.
    std::string status;
};
/// A user member within a game session, including their platform identity and session status.
struct ModelsUser {
    /// Unique identifier for the user.
    std::string id;
    /// Third-party platform identifier.
    std::string platform_id;
    /// User identifier on the third-party platform.
    std::string platform_user_id;
    /// The user's session status before the most recent status change.
    std::optional<std::string> previous_status;
    /// Current session status of the user.
    std::string status;
    /// Current session status of the user, using the v2 status schema.
    std::string status_v2;
    /// Timestamp when the user's session record was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
};
/// X-Ray analytics configuration response, including the list of whitelisted users.
struct ModelsXRayConfigHttpResponse {
    /// User IDs whitelisted to receive X-Ray analytics data.
    std::vector<std::string> whitelisted_users;
};
/// Request body for updating X-Ray analytics configuration.
struct ModelsXRayConfigHttpUpdateRequest {
    /// User IDs to whitelist for X-Ray analytics data.
    std::vector<std::string> whitelisted_users;
};
/// Player-specific data used by the matchmaker, including identity, party assignment, and matchmaking attributes.
struct PlayerPlayerData {
    /// Arbitrary key-value matchmaking attributes for the player.
    std::map<std::string, nlohmann::json> attributes;
    /// Unique identifier for the party this player belongs to.
    std::string party_id;
    /// Third-party platform identifier.
    std::string platform_id;
    /// Unique identifier for the player.
    std::string player_id;
};
/// Standard error returned when a request fails.
struct ResponseError {
    /// Numeric error code identifying the specific failure condition.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
};
/// Matchmaking pool configuration, defining rules, match functions, and ticket timeout settings.
struct ApiMatchPool {
    /// Whether to automatically accept backfill proposals without requiring explicit player acceptance.
    bool auto_accept_backfill_proposal;
    /// Number of seconds before a backfill proposal expires if not accepted or rejected.
    int32_t backfill_proposal_expiration_seconds;
    /// Number of seconds before a backfill ticket expires. Defaults to 300.
    int32_t backfill_ticket_expiration_seconds;
    /// Method used to calculate the best latency when selecting a region for the match.
    std::optional<std::string> best_latency_calculation_method;
    /// Whether this pool disables cross-platform play. Defaults to false.
    std::optional<bool> crossplay_disabled;
    /// Name of the match function used for matchmaking in this pool.
    std::string match_function;
    models::ApiMatchFunctionOverride match_function_override;
    /// Name of the match pool.
    std::string name;
    /// Whether this pool enables platform grouping, restricting matches to players on the same platform group.
    std::optional<bool> platform_group_enabled;
    /// Name of the rule set applied to this match pool.
    std::string rule_set;
    /// Name of the session template used to create game sessions for matches in this pool.
    std::string session_template;
    /// Number of seconds before a matchmaking ticket expires. Defaults to 300.
    int32_t ticket_expiration_seconds;
};
/// Configuration fields for creating or updating a match pool.
struct ApiMatchPoolConfig {
    /// Whether to automatically accept backfill proposals without requiring explicit player acceptance.
    bool auto_accept_backfill_proposal;
    /// Number of seconds before a backfill proposal expires if not accepted or rejected.
    int32_t backfill_proposal_expiration_seconds;
    /// Number of seconds before a backfill ticket expires. Defaults to 300.
    int32_t backfill_ticket_expiration_seconds;
    /// Method used to calculate the best latency when selecting a region for the match.
    std::optional<std::string> best_latency_calculation_method;
    /// Whether this pool disables cross-platform play. Defaults to false.
    std::optional<bool> crossplay_disabled;
    /// Name of the match function used for matchmaking in this pool.
    std::string match_function;
    models::ApiMatchFunctionOverride match_function_override;
    /// Whether this pool enables platform grouping.
    std::optional<bool> platform_group_enabled;
    /// Name of the rule set applied to this match pool.
    std::string rule_set;
    /// Name of the session template used to create game sessions for matches in this pool.
    std::string session_template;
    /// Number of seconds before a matchmaking ticket expires. Defaults to 300.
    int32_t ticket_expiration_seconds;
};
/// A team formed by the matchmaker, consisting of parties and their member players.
struct ApiTeam {
    /// Parties assigned to this team.
    std::optional<std::vector<models::ApiParty>> parties;
    /// Unique identifier for the team.
    std::optional<std::string> team_id;
    /// User IDs of all players on this team.
    std::optional<std::vector<std::string>> user_i_ds;
};
/// A matchmaking ticket representing a player or party's request to join a game session through matchmaking.
struct ApiTicket {
    /// Timestamp of ticket creation. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Map of region names to the player's measured latency in milliseconds for each region.
    std::optional<std::map<std::string, int64_t>> latencies;
    /// Name of the match pool where this ticket queues.
    std::optional<std::string> match_pool;
    /// Namespace the ticket belongs to.
    std::optional<std::string> namespace_;
    /// Unique identifier for the party session associated with this ticket.
    std::optional<std::string> party_session_id;
    /// Players included in this ticket, each with their individual matchmaking attributes.
    std::optional<std::vector<models::ApiPlayerData>> players;
    /// Arbitrary key-value attributes attached to the ticket for matchmaking rule evaluation.
    std::optional<std::map<std::string, nlohmann::json>> ticket_attributes;
    /// Unique identifier for the match ticket.
    std::optional<std::string> ticket_id;
};
/// Current status of a match ticket, including match pool assignment, match result, and session details.
struct ApiMatchTicketStatus {
    /// Whether the match ticket is currently active in the matchmaking queue.
    std::optional<bool> is_active;
    /// Whether the matchmaker has found a match for this ticket.
    bool match_found;
    /// Name of the match pool where this ticket queues.
    std::optional<std::string> match_pool;
    /// Unique identifier for the match ticket.
    std::optional<std::string> match_ticket_id;
    /// The proposed match returned once the matchmaker finds a match.
    std::optional<models::ApiProposedProposal> proposed_proposal;
    /// Unique identifier for the session associated with the matched proposal.
    std::string session_id;
};
/// List of environment variables and their current values.
struct ApiListEnvironmentVariablesResponse {
    /// List of environment variable definitions.
    std::vector<models::ConfigEnvironmentVariable> data;
};
/// List of namespace-level matchmaking configuration records.
struct ApiNamespaceConfigList {
    /// Namespace configuration entries.
    std::vector<models::ConfigmodelsNamespaceConfig> configs;
};
/// A team formed by the matchmaker, as tracked in the matchmaker's internal record.
struct MatchmakerTeam {
    /// Parties assigned to this team.
    std::optional<std::vector<models::MatchmakerParty>> parties;
    /// Unique identifier for the team.
    std::optional<std::string> team_id;
    /// User IDs of all players on this team.
    std::optional<std::vector<std::string>> user_i_ds;
};
/// Paginated list of match functions.
struct ApiListMatchFunctionsResponse {
    /// List of match function configurations.
    std::optional<std::vector<models::ApiMatchFunctionConfig>> configs;
    /// List of registered match function names.
    std::vector<std::string> functions;
    models::ModelsPagination pagination;
};
/// Paginated list of rule sets.
struct ApiListRuleSetsResponse {
    /// List of rule set name records.
    std::optional<std::vector<models::ApiMatchRuleSetNameData>> data;
    std::optional<models::ModelsPagination> pagination;
};
/// Dedicated server allocation information for a game session, including server details and provisioning status.
struct ModelsDSInformation {
    /// Number of players required before the system provisions the dedicated server.
    int32_t min_players;
    /// Timestamp of the dedicated server request. Format: ISO 8601 (RFC 3339).
    std::string requested_at;
    /// Preferred regions for dedicated server allocation, in priority order.
    std::vector<std::string> requested_regions;
    models::ModelsServer server;
    /// Current provisioning status of the dedicated server.
    std::string status;
};
/// Internal matchmaker representation of a match ticket, containing full state used during the matching process.
struct MatchmakerTicket {
    /// Timestamp of ticket creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Session IDs the matchmaker must not place this ticket into.
    std::vector<std::string> excluded_sessions;
    /// Whether the ticket is currently active in the matchmaking queue.
    bool is_active;
    /// Whether this ticket is the pivot ticket driving the current match attempt.
    bool is_pivot;
    /// Whether this ticket is for a single-play session that does not allow rejoining.
    bool is_single_play;
    /// Map of region names to the player's measured latency in milliseconds for each region.
    std::map<std::string, int64_t> latencies;
    /// Name of the match pool where this ticket queues.
    std::string match_pool;
    /// Timestamp of match completion. Format: ISO 8601 (RFC 3339).
    std::string matched_at;
    /// Namespace the ticket belongs to.
    std::string namespace_;
    /// Unique identifier for the party session associated with this ticket.
    std::string party_session_id;
    /// Players included in this ticket, each with their individual matchmaking attributes.
    std::vector<models::PlayerPlayerData> players;
    models::MatchmakerProposedProposal proposed_proposal;
    /// Arbitrary key-value attributes attached to the ticket for matchmaking rule evaluation.
    std::map<std::string, nlohmann::json> ticket_attributes;
    /// Unique identifier for the match ticket.
    std::string ticket_id;
    /// Supplemental metadata about the ticket used internally by the matchmaker.
    std::map<std::string, nlohmann::json> ticket_information;
};
/// Paginated list of match pools.
struct ApiListMatchPoolsResponse {
    /// List of match pool records.
    std::optional<std::vector<models::ApiMatchPool>> data;
    std::optional<models::ModelsPagination> pagination;
};
/// Proposed backfill match for an active backfill ticket.
struct ApiBackfillProposalResponse {
    /// Unique identifier of the backfill ticket this proposal belongs to.
    std::optional<std::string> backfill_ticket_id;
    /// Timestamp of backfill proposal creation. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Name of the match pool for this backfill proposal.
    std::optional<std::string> match_pool;
    /// Unique identifier of the game session associated with this proposal.
    std::optional<std::string> match_session_id;
    /// Unique identifier of this backfill proposal.
    std::optional<std::string> proposal_id;
    /// Proposed team assignments for the backfill match.
    std::optional<std::vector<models::ApiTeam>> proposed_teams;
    /// Tickets included in this backfill proposal.
    std::optional<std::vector<models::ApiTicket>> tickets;
};
/// A completed or in-progress match, including teams, tickets, and server information.
struct ApiMatch {
    /// Whether backfill created this match.
    std::optional<bool> backfill;
    /// Client version required for this match.
    std::optional<std::string> client_version;
    /// Arbitrary attributes associated with this match, used by the match function.
    std::optional<std::map<std::string, nlohmann::json>> match_attributes;
    /// Ordered list of preferred regions for the match server.
    std::optional<std::vector<std::string>> region_preference;
    /// Name of the dedicated server assigned to this match.
    std::optional<std::string> server_name;
    /// Teams assigned in this match.
    std::optional<std::vector<models::ApiTeam>> teams;
    /// Matchmaking tickets included in this match.
    std::optional<std::vector<models::ApiTicket>> tickets;
};
/// Paginated list of match ticket status records.
struct ApiMatchTicketStatuses {
    /// List of match ticket status records.
    std::vector<models::ApiMatchTicketStatus> data;
    std::optional<models::ModelsPagination> pagination;
};
/// A game session created after a successful match, containing team assignments, server details, and session state.
struct ModelsGameSession {
    models::ModelsDSInformation ds_information;
    /// Game mode for this session.
    std::string game_mode;
    /// Whether the session has reached its player capacity.
    bool is_full;
    /// Join type determining how players can enter the session.
    std::string join_type;
    /// Current members in the game session.
    std::vector<models::ModelsUser> members;
    /// Arbitrary key-value attributes for the session, used to store custom game data.
    std::map<std::string, nlohmann::json> attributes;
    /// Unique identifier for the active backfill ticket, if backfill is in progress for this session.
    std::string backfill_ticket_id;
    models::ModelsConfiguration configuration;
    /// Timestamp of game session creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Unique identifier for the game session.
    std::string id;
    /// User ID of the session leader.
    std::string leader_id;
    /// Name of the match pool that created this session.
    std::string match_pool;
    /// Namespace the game session belongs to.
    std::string namespace_;
    /// Teams formed by the matchmaker for this session.
    std::vector<models::MatchmakerTeam> teams;
    /// Timestamp when the game session was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// Optimistic-lock version number, incremented on each update.
    int32_t version;
};
/// Persistent record of a match ticket stored by the matchmaker, including its current state and associated session.
struct MatchmakerMatchTicketRecord {
    /// Timestamp of ticket creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Timestamp when the ticket expires. Format: ISO 8601 (RFC 3339).
    std::string expired_at;
    /// Whether the ticket is currently active in the matchmaking queue.
    bool is_active;
    /// Unique identifier for the party session associated with this ticket.
    std::string party_session_id;
    models::MatchmakerProposedProposal proposed_proposal;
    /// Unique identifier for the game session assigned once the matchmaker finds a match.
    std::string session_id;
    models::MatchmakerTicket ticket;
    /// Unique identifier for the match ticket.
    std::string ticket_id;
    /// System-generated globally unique identifier for the ticket, distinct from the user-facing ticket ID.
    std::string unique_ticket_id;
};
/// A backfill ticket representing an open slot in an existing game session, awaiting more players.
struct ApiBackfillGetResponse {
    /// Timestamp of backfill ticket creation. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> created_at;
    /// Name of the match pool the backfill ticket belongs to.
    std::optional<std::string> match_pool;
    /// Unique identifier of the game session associated with this backfill ticket.
    std::optional<std::string> match_session_id;
    std::optional<models::ApiMatch> partial_match;
    /// Unique identifier of the backfill ticket.
    std::optional<std::string> ticket_id;
};
/// Paginated list of tickets in a match pool queue.
struct ApiListMatchPoolTicketsResponse {
    /// List of match ticket records currently in the queue.
    std::vector<models::MatchmakerMatchTicketRecord> data;
    std::optional<models::ModelsPagination> pagination;
    /// Total number of tickets currently in the match pool queue.
    int32_t total_data;
};
/// Paginated list of backfill tickets.
struct ApiListBackfillQueryResponse {
    /// List of backfill ticket records.
    std::vector<models::ApiBackfillGetResponse> data;
    std::optional<models::ModelsPagination> pagination;
};

inline void from_json(nlohmann::json const& j, ApiBackFillAcceptRequest& o)
{
    if (j.contains("acceptedTicketIds") && !j.at("acceptedTicketIds").is_null())
        o.accepted_ticket_ids = j.at("acceptedTicketIds").get<std::vector<std::string>>();
    if (j.contains("proposalId") && !j.at("proposalId").is_null())
        j.at("proposalId").get_to(o.proposal_id);
    if (j.contains("stop") && !j.at("stop").is_null())
        j.at("stop").get_to(o.stop);
}
inline void to_json(nlohmann::json& j, ApiBackFillAcceptRequest const& o)
{
    j = nlohmann::json{
        {"proposalId", o.proposal_id},
        {"stop", o.stop}};
    if (o.accepted_ticket_ids.has_value())
        j["acceptedTicketIds"] = o.accepted_ticket_ids.value();
}
inline void from_json(nlohmann::json const& j, ApiBackFillCreateRequest& o)
{
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        j.at("matchPool").get_to(o.match_pool);
    if (j.contains("sessionId") && !j.at("sessionId").is_null())
        j.at("sessionId").get_to(o.session_id);
}
inline void to_json(nlohmann::json& j, ApiBackFillCreateRequest const& o)
{
    j = nlohmann::json{
        {"matchPool", o.match_pool},
        {"sessionId", o.session_id}};
}
inline void from_json(nlohmann::json const& j, ApiBackfillCreateResponse& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}
inline void to_json(nlohmann::json& j, ApiBackfillCreateResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id}};
}
inline void from_json(nlohmann::json const& j, ApiExternalFailureMetricRecord& o)
{
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApiExternalFailureMetricRecord const& o)
{
    j = nlohmann::json{
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ApiMatchFunctionConfig& o)
{
    if (j.contains("match_function") && !j.at("match_function").is_null())
        j.at("match_function").get_to(o.match_function);
    if (j.contains("serviceAppName") && !j.at("serviceAppName").is_null())
        o.service_app_name = j.at("serviceAppName").get<std::string>();
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ApiMatchFunctionConfig const& o)
{
    j = nlohmann::json{
        {"match_function", o.match_function},
        {"url", o.url}};
    if (o.service_app_name.has_value())
        j["serviceAppName"] = o.service_app_name.value();
}
inline void from_json(nlohmann::json const& j, ApiMatchFunctionOverride& o)
{
    if (j.contains("backfill_matches") && !j.at("backfill_matches").is_null())
        o.backfill_matches = j.at("backfill_matches").get<std::string>();
    if (j.contains("enrichment") && !j.at("enrichment").is_null())
        o.enrichment = j.at("enrichment").get<std::vector<std::string>>();
    if (j.contains("make_matches") && !j.at("make_matches").is_null())
        o.make_matches = j.at("make_matches").get<std::string>();
    if (j.contains("stat_codes") && !j.at("stat_codes").is_null())
        o.stat_codes = j.at("stat_codes").get<std::vector<std::string>>();
    if (j.contains("validation") && !j.at("validation").is_null())
        o.validation = j.at("validation").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ApiMatchFunctionOverride const& o)
{
    j = nlohmann::json{};
    if (o.backfill_matches.has_value())
        j["backfill_matches"] = o.backfill_matches.value();
    if (o.enrichment.has_value())
        j["enrichment"] = o.enrichment.value();
    if (o.make_matches.has_value())
        j["make_matches"] = o.make_matches.value();
    if (o.stat_codes.has_value())
        j["stat_codes"] = o.stat_codes.value();
    if (o.validation.has_value())
        j["validation"] = o.validation.value();
}
inline void from_json(nlohmann::json const& j, ApiMatchFunctionRequest& o)
{
    if (j.contains("match_function") && !j.at("match_function").is_null())
        j.at("match_function").get_to(o.match_function);
    if (j.contains("serviceAppName") && !j.at("serviceAppName").is_null())
        o.service_app_name = j.at("serviceAppName").get<std::string>();
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ApiMatchFunctionRequest const& o)
{
    j = nlohmann::json{
        {"match_function", o.match_function},
        {"url", o.url}};
    if (o.service_app_name.has_value())
        j["serviceAppName"] = o.service_app_name.value();
}
inline void from_json(nlohmann::json const& j, ApiMatchRuleSetNameData& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApiMatchRuleSetNameData const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ApiMatchTicketRequest& o)
{
    if (j.contains("attributes") && !j.at("attributes").is_null())
        j.at("attributes").get_to(o.attributes);
    if (j.contains("excludedSessions") && !j.at("excludedSessions").is_null())
        o.excluded_sessions = j.at("excludedSessions").get<std::vector<std::string>>();
    if (j.contains("latencies") && !j.at("latencies").is_null())
        j.at("latencies").get_to(o.latencies);
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        j.at("matchPool").get_to(o.match_pool);
    if (j.contains("sessionID") && !j.at("sessionID").is_null())
        o.session_id = j.at("sessionID").get<std::string>();
    if (j.contains("storage") && !j.at("storage").is_null())
        o.storage = j.at("storage").get<std::map<std::string, nlohmann::json>>();
}
inline void to_json(nlohmann::json& j, ApiMatchTicketRequest const& o)
{
    j = nlohmann::json{
        {"attributes", o.attributes},
        {"latencies", o.latencies},
        {"matchPool", o.match_pool}};
    if (o.excluded_sessions.has_value())
        j["excludedSessions"] = o.excluded_sessions.value();
    if (o.session_id.has_value())
        j["sessionID"] = o.session_id.value();
    if (o.storage.has_value())
        j["storage"] = o.storage.value();
}
inline void from_json(nlohmann::json const& j, ApiMatchTicketResponse& o)
{
    if (j.contains("matchTicketID") && !j.at("matchTicketID").is_null())
        j.at("matchTicketID").get_to(o.match_ticket_id);
    if (j.contains("queueTime") && !j.at("queueTime").is_null())
        j.at("queueTime").get_to(o.queue_time);
}
inline void to_json(nlohmann::json& j, ApiMatchTicketResponse const& o)
{
    j = nlohmann::json{
        {"matchTicketID", o.match_ticket_id},
        {"queueTime", o.queue_time}};
}
inline void from_json(nlohmann::json const& j, ApiParty& o)
{
    if (j.contains("partyID") && !j.at("partyID").is_null())
        o.party_id = j.at("partyID").get<std::string>();
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        o.user_i_ds = j.at("userIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ApiParty const& o)
{
    j = nlohmann::json{};
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
    if (o.user_i_ds.has_value())
        j["userIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ApiPatchNamespaceConfigRequest& o)
{
    if (j.contains("crossPlatformNoCurrentPlatform") && !j.at("crossPlatformNoCurrentPlatform").is_null())
        o.cross_platform_no_current_platform = j.at("crossPlatformNoCurrentPlatform").get<bool>();
    if (j.contains("extraPlatforms") && !j.at("extraPlatforms").is_null())
        o.extra_platforms = j.at("extraPlatforms").get<std::vector<std::string>>();
    if (j.contains("matchAnyCommon") && !j.at("matchAnyCommon").is_null())
        o.match_any_common = j.at("matchAnyCommon").get<bool>();
    if (j.contains("platformGroup") && !j.at("platformGroup").is_null())
        o.platform_group = j.at("platformGroup").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("xrayMaxWhitelistedUserCount") && !j.at("xrayMaxWhitelistedUserCount").is_null())
        o.xray_max_whitelisted_user_count = j.at("xrayMaxWhitelistedUserCount").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApiPatchNamespaceConfigRequest const& o)
{
    j = nlohmann::json{};
    if (o.cross_platform_no_current_platform.has_value())
        j["crossPlatformNoCurrentPlatform"] = o.cross_platform_no_current_platform.value();
    if (o.extra_platforms.has_value())
        j["extraPlatforms"] = o.extra_platforms.value();
    if (o.match_any_common.has_value())
        j["matchAnyCommon"] = o.match_any_common.value();
    if (o.platform_group.has_value())
        j["platformGroup"] = o.platform_group.value();
    if (o.xray_max_whitelisted_user_count.has_value())
        j["xrayMaxWhitelistedUserCount"] = o.xray_max_whitelisted_user_count.value();
}
inline void from_json(nlohmann::json const& j, ApiPlayerData& o)
{
    if (j.contains("attributes") && !j.at("attributes").is_null())
        o.attributes = j.at("attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("partyID") && !j.at("partyID").is_null())
        o.party_id = j.at("partyID").get<std::string>();
    if (j.contains("playerID") && !j.at("playerID").is_null())
        o.player_id = j.at("playerID").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApiPlayerData const& o)
{
    j = nlohmann::json{};
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
    if (o.player_id.has_value())
        j["playerID"] = o.player_id.value();
}
inline void from_json(nlohmann::json const& j, ApiPlayerMetricRecord& o)
{
    if (j.contains("playerInQueue") && !j.at("playerInQueue").is_null())
        j.at("playerInQueue").get_to(o.player_in_queue);
}
inline void to_json(nlohmann::json& j, ApiPlayerMetricRecord const& o)
{
    j = nlohmann::json{
        {"playerInQueue", o.player_in_queue}};
}
inline void from_json(nlohmann::json const& j, ApiProposedProposal& o)
{
    if (j.contains("backfillID") && !j.at("backfillID").is_null())
        o.backfill_id = j.at("backfillID").get<std::string>();
    if (j.contains("proposalID") && !j.at("proposalID").is_null())
        o.proposal_id = j.at("proposalID").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApiProposedProposal const& o)
{
    j = nlohmann::json{};
    if (o.backfill_id.has_value())
        j["backfillID"] = o.backfill_id.value();
    if (o.proposal_id.has_value())
        j["proposalID"] = o.proposal_id.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
}
inline void from_json(nlohmann::json const& j, ApiRuleSetPayload& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("enable_custom_match_function") && !j.at("enable_custom_match_function").is_null())
        j.at("enable_custom_match_function").get_to(o.enable_custom_match_function);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApiRuleSetPayload const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"enable_custom_match_function", o.enable_custom_match_function},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ApiTicketMetricResultRecord& o)
{
    if (j.contains("queueTime") && !j.at("queueTime").is_null())
        j.at("queueTime").get_to(o.queue_time);
}
inline void to_json(nlohmann::json& j, ApiTicketMetricResultRecord const& o)
{
    j = nlohmann::json{
        {"queueTime", o.queue_time}};
}
inline void from_json(nlohmann::json const& j, ApiBackFillRejectRequest& o)
{
    if (j.contains("proposalId") && !j.at("proposalId").is_null())
        j.at("proposalId").get_to(o.proposal_id);
    if (j.contains("stop") && !j.at("stop").is_null())
        j.at("stop").get_to(o.stop);
}
inline void to_json(nlohmann::json& j, ApiBackFillRejectRequest const& o)
{
    j = nlohmann::json{
        {"proposalId", o.proposal_id},
        {"stop", o.stop}};
}
inline void from_json(nlohmann::json const& j, ConfigEnvironmentVariable& o)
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
inline void to_json(nlohmann::json& j, ConfigEnvironmentVariable const& o)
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
inline void from_json(nlohmann::json const& j, ConfigmodelsNamespaceConfig& o)
{
    if (j.contains("crossPlatformNoCurrentPlatform") && !j.at("crossPlatformNoCurrentPlatform").is_null())
        o.cross_platform_no_current_platform = j.at("crossPlatformNoCurrentPlatform").get<bool>();
    if (j.contains("extraPlatforms") && !j.at("extraPlatforms").is_null())
        o.extra_platforms = j.at("extraPlatforms").get<std::vector<std::string>>();
    if (j.contains("matchAnyCommon") && !j.at("matchAnyCommon").is_null())
        o.match_any_common = j.at("matchAnyCommon").get<bool>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platformGroup") && !j.at("platformGroup").is_null())
        o.platform_group = j.at("platformGroup").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("xrayMaxWhitelistedUserCount") && !j.at("xrayMaxWhitelistedUserCount").is_null())
        j.at("xrayMaxWhitelistedUserCount").get_to(o.xray_max_whitelisted_user_count);
}
inline void to_json(nlohmann::json& j, ConfigmodelsNamespaceConfig const& o)
{
    j = nlohmann::json{
        {"namespace", o.namespace_},
        {"xrayMaxWhitelistedUserCount", o.xray_max_whitelisted_user_count}};
    if (o.cross_platform_no_current_platform.has_value())
        j["crossPlatformNoCurrentPlatform"] = o.cross_platform_no_current_platform.value();
    if (o.extra_platforms.has_value())
        j["extraPlatforms"] = o.extra_platforms.value();
    if (o.match_any_common.has_value())
        j["matchAnyCommon"] = o.match_any_common.value();
    if (o.platform_group.has_value())
        j["platformGroup"] = o.platform_group.value();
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
inline void from_json(nlohmann::json const& j, MatchmakerParty& o)
{
    if (j.contains("partyID") && !j.at("partyID").is_null())
        o.party_id = j.at("partyID").get<std::string>();
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        o.user_i_ds = j.at("userIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, MatchmakerParty const& o)
{
    j = nlohmann::json{};
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
    if (o.user_i_ds.has_value())
        j["userIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, MatchmakerProposedProposal& o)
{
    if (j.contains("BackfillID") && !j.at("BackfillID").is_null())
        j.at("BackfillID").get_to(o.backfill_id);
    if (j.contains("ProposalID") && !j.at("ProposalID").is_null())
        j.at("ProposalID").get_to(o.proposal_id);
    if (j.contains("Status") && !j.at("Status").is_null())
        j.at("Status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, MatchmakerProposedProposal const& o)
{
    j = nlohmann::json{
        {"BackfillID", o.backfill_id},
        {"ProposalID", o.proposal_id},
        {"Status", o.status}};
}
inline void from_json(nlohmann::json const& j, ModelsConfiguration& o)
{
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null())
        j.at("clientVersion").get_to(o.client_version);
    if (j.contains("deployment") && !j.at("deployment").is_null())
        j.at("deployment").get_to(o.deployment);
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
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("requestedRegions") && !j.at("requestedRegions").is_null())
        j.at("requestedRegions").get_to(o.requested_regions);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelsConfiguration const& o)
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
        {"requestedRegions", o.requested_regions},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ModelsPagination& o)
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
inline void to_json(nlohmann::json& j, ModelsPagination const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsPlayFeatureFlag& o)
{
    if (j.contains("ENABLE_AUTO_CANCEL_MATCH_USER_DISCONNECT") && !j.at("ENABLE_AUTO_CANCEL_MATCH_USER_DISCONNECT").is_null())
        j.at("ENABLE_AUTO_CANCEL_MATCH_USER_DISCONNECT").get_to(o.enable_auto_cancel_match_user_disconnect);
    if (j.contains("ENABLE_AUTO_CANCEL_MATCH_USER_LEAVE") && !j.at("ENABLE_AUTO_CANCEL_MATCH_USER_LEAVE").is_null())
        j.at("ENABLE_AUTO_CANCEL_MATCH_USER_LEAVE").get_to(o.enable_auto_cancel_match_user_leave);
}
inline void to_json(nlohmann::json& j, ModelsPlayFeatureFlag const& o)
{
    j = nlohmann::json{
        {"ENABLE_AUTO_CANCEL_MATCH_USER_DISCONNECT", o.enable_auto_cancel_match_user_disconnect},
        {"ENABLE_AUTO_CANCEL_MATCH_USER_LEAVE", o.enable_auto_cancel_match_user_leave}};
}
inline void from_json(nlohmann::json const& j, ModelsServer& o)
{
    if (j.contains("alternate_ips") && !j.at("alternate_ips").is_null())
        j.at("alternate_ips").get_to(o.alternate_ips);
    if (j.contains("custom_attribute") && !j.at("custom_attribute").is_null())
        j.at("custom_attribute").get_to(o.custom_attribute);
    if (j.contains("deployment") && !j.at("deployment").is_null())
        j.at("deployment").get_to(o.deployment);
    if (j.contains("game_version") && !j.at("game_version").is_null())
        j.at("game_version").get_to(o.game_version);
    if (j.contains("image_version") && !j.at("image_version").is_null())
        j.at("image_version").get_to(o.image_version);
    if (j.contains("ip") && !j.at("ip").is_null())
        j.at("ip").get_to(o.ip);
    if (j.contains("is_override_game_version") && !j.at("is_override_game_version").is_null())
        j.at("is_override_game_version").get_to(o.is_override_game_version);
    if (j.contains("last_update") && !j.at("last_update").is_null())
        j.at("last_update").get_to(o.last_update);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("pod_name") && !j.at("pod_name").is_null())
        j.at("pod_name").get_to(o.pod_name);
    if (j.contains("port") && !j.at("port").is_null())
        j.at("port").get_to(o.port);
    if (j.contains("ports") && !j.at("ports").is_null())
        j.at("ports").get_to(o.ports);
    if (j.contains("protocol") && !j.at("protocol").is_null())
        j.at("protocol").get_to(o.protocol);
    if (j.contains("provider") && !j.at("provider").is_null())
        j.at("provider").get_to(o.provider);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("session_id") && !j.at("session_id").is_null())
        j.at("session_id").get_to(o.session_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelsServer const& o)
{
    j = nlohmann::json{
        {"alternate_ips", o.alternate_ips},
        {"custom_attribute", o.custom_attribute},
        {"deployment", o.deployment},
        {"game_version", o.game_version},
        {"image_version", o.image_version},
        {"ip", o.ip},
        {"is_override_game_version", o.is_override_game_version},
        {"last_update", o.last_update},
        {"namespace", o.namespace_},
        {"pod_name", o.pod_name},
        {"port", o.port},
        {"ports", o.ports},
        {"protocol", o.protocol},
        {"provider", o.provider},
        {"region", o.region},
        {"session_id", o.session_id},
        {"status", o.status}};
}
inline void from_json(nlohmann::json const& j, ModelsUser& o)
{
    if (j.contains("ID") && !j.at("ID").is_null())
        j.at("ID").get_to(o.id);
    if (j.contains("PlatformID") && !j.at("PlatformID").is_null())
        j.at("PlatformID").get_to(o.platform_id);
    if (j.contains("PlatformUserID") && !j.at("PlatformUserID").is_null())
        j.at("PlatformUserID").get_to(o.platform_user_id);
    if (j.contains("PreviousStatus") && !j.at("PreviousStatus").is_null())
        o.previous_status = j.at("PreviousStatus").get<std::string>();
    if (j.contains("Status") && !j.at("Status").is_null())
        j.at("Status").get_to(o.status);
    if (j.contains("StatusV2") && !j.at("StatusV2").is_null())
        j.at("StatusV2").get_to(o.status_v2);
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null())
        j.at("UpdatedAt").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsUser const& o)
{
    j = nlohmann::json{
        {"ID", o.id},
        {"PlatformID", o.platform_id},
        {"PlatformUserID", o.platform_user_id},
        {"Status", o.status},
        {"StatusV2", o.status_v2},
        {"UpdatedAt", o.updated_at}};
    if (o.previous_status.has_value())
        j["PreviousStatus"] = o.previous_status.value();
}
inline void from_json(nlohmann::json const& j, ModelsXRayConfigHttpResponse& o)
{
    if (j.contains("whitelistedUsers") && !j.at("whitelistedUsers").is_null())
        j.at("whitelistedUsers").get_to(o.whitelisted_users);
}
inline void to_json(nlohmann::json& j, ModelsXRayConfigHttpResponse const& o)
{
    j = nlohmann::json{
        {"whitelistedUsers", o.whitelisted_users}};
}
inline void from_json(nlohmann::json const& j, ModelsXRayConfigHttpUpdateRequest& o)
{
    if (j.contains("whitelistedUsers") && !j.at("whitelistedUsers").is_null())
        j.at("whitelistedUsers").get_to(o.whitelisted_users);
}
inline void to_json(nlohmann::json& j, ModelsXRayConfigHttpUpdateRequest const& o)
{
    j = nlohmann::json{
        {"whitelistedUsers", o.whitelisted_users}};
}
inline void from_json(nlohmann::json const& j, PlayerPlayerData& o)
{
    if (j.contains("Attributes") && !j.at("Attributes").is_null())
        j.at("Attributes").get_to(o.attributes);
    if (j.contains("PartyID") && !j.at("PartyID").is_null())
        j.at("PartyID").get_to(o.party_id);
    if (j.contains("PlatformID") && !j.at("PlatformID").is_null())
        j.at("PlatformID").get_to(o.platform_id);
    if (j.contains("PlayerID") && !j.at("PlayerID").is_null())
        j.at("PlayerID").get_to(o.player_id);
}
inline void to_json(nlohmann::json& j, PlayerPlayerData const& o)
{
    j = nlohmann::json{
        {"Attributes", o.attributes},
        {"PartyID", o.party_id},
        {"PlatformID", o.platform_id},
        {"PlayerID", o.player_id}};
}
inline void from_json(nlohmann::json const& j, ResponseError& o)
{
    if (j.contains("ErrorCode") && !j.at("ErrorCode").is_null())
        j.at("ErrorCode").get_to(o.error_code);
    if (j.contains("ErrorMessage") && !j.at("ErrorMessage").is_null())
        j.at("ErrorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, ResponseError const& o)
{
    j = nlohmann::json{
        {"ErrorCode", o.error_code},
        {"ErrorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, ApiMatchPool& o)
{
    if (j.contains("auto_accept_backfill_proposal") && !j.at("auto_accept_backfill_proposal").is_null())
        j.at("auto_accept_backfill_proposal").get_to(o.auto_accept_backfill_proposal);
    if (j.contains("backfill_proposal_expiration_seconds") && !j.at("backfill_proposal_expiration_seconds").is_null())
        j.at("backfill_proposal_expiration_seconds").get_to(o.backfill_proposal_expiration_seconds);
    if (j.contains("backfill_ticket_expiration_seconds") && !j.at("backfill_ticket_expiration_seconds").is_null())
        j.at("backfill_ticket_expiration_seconds").get_to(o.backfill_ticket_expiration_seconds);
    if (j.contains("best_latency_calculation_method") && !j.at("best_latency_calculation_method").is_null())
        o.best_latency_calculation_method = j.at("best_latency_calculation_method").get<std::string>();
    if (j.contains("crossplay_disabled") && !j.at("crossplay_disabled").is_null())
        o.crossplay_disabled = j.at("crossplay_disabled").get<bool>();
    if (j.contains("match_function") && !j.at("match_function").is_null())
        j.at("match_function").get_to(o.match_function);
    if (j.contains("match_function_override") && !j.at("match_function_override").is_null())
        j.at("match_function_override").get_to(o.match_function_override);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("platform_group_enabled") && !j.at("platform_group_enabled").is_null())
        o.platform_group_enabled = j.at("platform_group_enabled").get<bool>();
    if (j.contains("rule_set") && !j.at("rule_set").is_null())
        j.at("rule_set").get_to(o.rule_set);
    if (j.contains("session_template") && !j.at("session_template").is_null())
        j.at("session_template").get_to(o.session_template);
    if (j.contains("ticket_expiration_seconds") && !j.at("ticket_expiration_seconds").is_null())
        j.at("ticket_expiration_seconds").get_to(o.ticket_expiration_seconds);
}
inline void to_json(nlohmann::json& j, ApiMatchPool const& o)
{
    j = nlohmann::json{
        {"auto_accept_backfill_proposal", o.auto_accept_backfill_proposal},
        {"backfill_proposal_expiration_seconds", o.backfill_proposal_expiration_seconds},
        {"backfill_ticket_expiration_seconds", o.backfill_ticket_expiration_seconds},
        {"match_function", o.match_function},
        {"match_function_override", o.match_function_override},
        {"name", o.name},
        {"rule_set", o.rule_set},
        {"session_template", o.session_template},
        {"ticket_expiration_seconds", o.ticket_expiration_seconds}};
    if (o.best_latency_calculation_method.has_value())
        j["best_latency_calculation_method"] = o.best_latency_calculation_method.value();
    if (o.crossplay_disabled.has_value())
        j["crossplay_disabled"] = o.crossplay_disabled.value();
    if (o.platform_group_enabled.has_value())
        j["platform_group_enabled"] = o.platform_group_enabled.value();
}
inline void from_json(nlohmann::json const& j, ApiMatchPoolConfig& o)
{
    if (j.contains("auto_accept_backfill_proposal") && !j.at("auto_accept_backfill_proposal").is_null())
        j.at("auto_accept_backfill_proposal").get_to(o.auto_accept_backfill_proposal);
    if (j.contains("backfill_proposal_expiration_seconds") && !j.at("backfill_proposal_expiration_seconds").is_null())
        j.at("backfill_proposal_expiration_seconds").get_to(o.backfill_proposal_expiration_seconds);
    if (j.contains("backfill_ticket_expiration_seconds") && !j.at("backfill_ticket_expiration_seconds").is_null())
        j.at("backfill_ticket_expiration_seconds").get_to(o.backfill_ticket_expiration_seconds);
    if (j.contains("best_latency_calculation_method") && !j.at("best_latency_calculation_method").is_null())
        o.best_latency_calculation_method = j.at("best_latency_calculation_method").get<std::string>();
    if (j.contains("crossplay_disabled") && !j.at("crossplay_disabled").is_null())
        o.crossplay_disabled = j.at("crossplay_disabled").get<bool>();
    if (j.contains("match_function") && !j.at("match_function").is_null())
        j.at("match_function").get_to(o.match_function);
    if (j.contains("match_function_override") && !j.at("match_function_override").is_null())
        j.at("match_function_override").get_to(o.match_function_override);
    if (j.contains("platform_group_enabled") && !j.at("platform_group_enabled").is_null())
        o.platform_group_enabled = j.at("platform_group_enabled").get<bool>();
    if (j.contains("rule_set") && !j.at("rule_set").is_null())
        j.at("rule_set").get_to(o.rule_set);
    if (j.contains("session_template") && !j.at("session_template").is_null())
        j.at("session_template").get_to(o.session_template);
    if (j.contains("ticket_expiration_seconds") && !j.at("ticket_expiration_seconds").is_null())
        j.at("ticket_expiration_seconds").get_to(o.ticket_expiration_seconds);
}
inline void to_json(nlohmann::json& j, ApiMatchPoolConfig const& o)
{
    j = nlohmann::json{
        {"auto_accept_backfill_proposal", o.auto_accept_backfill_proposal},
        {"backfill_proposal_expiration_seconds", o.backfill_proposal_expiration_seconds},
        {"backfill_ticket_expiration_seconds", o.backfill_ticket_expiration_seconds},
        {"match_function", o.match_function},
        {"match_function_override", o.match_function_override},
        {"rule_set", o.rule_set},
        {"session_template", o.session_template},
        {"ticket_expiration_seconds", o.ticket_expiration_seconds}};
    if (o.best_latency_calculation_method.has_value())
        j["best_latency_calculation_method"] = o.best_latency_calculation_method.value();
    if (o.crossplay_disabled.has_value())
        j["crossplay_disabled"] = o.crossplay_disabled.value();
    if (o.platform_group_enabled.has_value())
        j["platform_group_enabled"] = o.platform_group_enabled.value();
}
inline void from_json(nlohmann::json const& j, ApiTeam& o)
{
    if (j.contains("parties") && !j.at("parties").is_null())
        o.parties = j.at("parties").get<std::vector<models::ApiParty>>();
    if (j.contains("teamID") && !j.at("teamID").is_null())
        o.team_id = j.at("teamID").get<std::string>();
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        o.user_i_ds = j.at("userIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ApiTeam const& o)
{
    j = nlohmann::json{};
    if (o.parties.has_value())
        j["parties"] = o.parties.value();
    if (o.team_id.has_value())
        j["teamID"] = o.team_id.value();
    if (o.user_i_ds.has_value())
        j["userIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ApiTicket& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("latencies") && !j.at("latencies").is_null())
        o.latencies = j.at("latencies").get<std::map<std::string, int64_t>>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("partySessionID") && !j.at("partySessionID").is_null())
        o.party_session_id = j.at("partySessionID").get<std::string>();
    if (j.contains("players") && !j.at("players").is_null())
        o.players = j.at("players").get<std::vector<models::ApiPlayerData>>();
    if (j.contains("ticketAttributes") && !j.at("ticketAttributes").is_null())
        o.ticket_attributes = j.at("ticketAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("ticketID") && !j.at("ticketID").is_null())
        o.ticket_id = j.at("ticketID").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApiTicket const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.latencies.has_value())
        j["latencies"] = o.latencies.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.party_session_id.has_value())
        j["partySessionID"] = o.party_session_id.value();
    if (o.players.has_value())
        j["players"] = o.players.value();
    if (o.ticket_attributes.has_value())
        j["ticketAttributes"] = o.ticket_attributes.value();
    if (o.ticket_id.has_value())
        j["ticketID"] = o.ticket_id.value();
}
inline void from_json(nlohmann::json const& j, ApiMatchTicketStatus& o)
{
    if (j.contains("isActive") && !j.at("isActive").is_null())
        o.is_active = j.at("isActive").get<bool>();
    if (j.contains("matchFound") && !j.at("matchFound").is_null())
        j.at("matchFound").get_to(o.match_found);
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("matchTicketID") && !j.at("matchTicketID").is_null())
        o.match_ticket_id = j.at("matchTicketID").get<std::string>();
    if (j.contains("proposedProposal") && !j.at("proposedProposal").is_null())
        o.proposed_proposal = j.at("proposedProposal").get<models::ApiProposedProposal>();
    if (j.contains("sessionID") && !j.at("sessionID").is_null())
        j.at("sessionID").get_to(o.session_id);
}
inline void to_json(nlohmann::json& j, ApiMatchTicketStatus const& o)
{
    j = nlohmann::json{
        {"matchFound", o.match_found},
        {"sessionID", o.session_id}};
    if (o.is_active.has_value())
        j["isActive"] = o.is_active.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.match_ticket_id.has_value())
        j["matchTicketID"] = o.match_ticket_id.value();
    if (o.proposed_proposal.has_value())
        j["proposedProposal"] = o.proposed_proposal.value();
}
inline void from_json(nlohmann::json const& j, ApiListEnvironmentVariablesResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApiListEnvironmentVariablesResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApiNamespaceConfigList& o)
{
    if (j.contains("configs") && !j.at("configs").is_null())
        j.at("configs").get_to(o.configs);
}
inline void to_json(nlohmann::json& j, ApiNamespaceConfigList const& o)
{
    j = nlohmann::json{
        {"configs", o.configs}};
}
inline void from_json(nlohmann::json const& j, MatchmakerTeam& o)
{
    if (j.contains("Parties") && !j.at("Parties").is_null())
        o.parties = j.at("Parties").get<std::vector<models::MatchmakerParty>>();
    if (j.contains("TeamID") && !j.at("TeamID").is_null())
        o.team_id = j.at("TeamID").get<std::string>();
    if (j.contains("UserIDs") && !j.at("UserIDs").is_null())
        o.user_i_ds = j.at("UserIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, MatchmakerTeam const& o)
{
    j = nlohmann::json{};
    if (o.parties.has_value())
        j["Parties"] = o.parties.value();
    if (o.team_id.has_value())
        j["TeamID"] = o.team_id.value();
    if (o.user_i_ds.has_value())
        j["UserIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ApiListMatchFunctionsResponse& o)
{
    if (j.contains("configs") && !j.at("configs").is_null())
        o.configs = j.at("configs").get<std::vector<models::ApiMatchFunctionConfig>>();
    if (j.contains("functions") && !j.at("functions").is_null())
        j.at("functions").get_to(o.functions);
    if (j.contains("pagination") && !j.at("pagination").is_null())
        j.at("pagination").get_to(o.pagination);
}
inline void to_json(nlohmann::json& j, ApiListMatchFunctionsResponse const& o)
{
    j = nlohmann::json{
        {"functions", o.functions},
        {"pagination", o.pagination}};
    if (o.configs.has_value())
        j["configs"] = o.configs.value();
}
inline void from_json(nlohmann::json const& j, ApiListRuleSetsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<models::ApiMatchRuleSetNameData>>();
    if (j.contains("pagination") && !j.at("pagination").is_null())
        o.pagination = j.at("pagination").get<models::ModelsPagination>();
}
inline void to_json(nlohmann::json& j, ApiListRuleSetsResponse const& o)
{
    j = nlohmann::json{};
    if (o.data.has_value())
        j["data"] = o.data.value();
    if (o.pagination.has_value())
        j["pagination"] = o.pagination.value();
}
inline void from_json(nlohmann::json const& j, ModelsDSInformation& o)
{
    if (j.contains("MinPlayers") && !j.at("MinPlayers").is_null())
        j.at("MinPlayers").get_to(o.min_players);
    if (j.contains("RequestedAt") && !j.at("RequestedAt").is_null())
        j.at("RequestedAt").get_to(o.requested_at);
    if (j.contains("RequestedRegions") && !j.at("RequestedRegions").is_null())
        j.at("RequestedRegions").get_to(o.requested_regions);
    if (j.contains("Server") && !j.at("Server").is_null())
        j.at("Server").get_to(o.server);
    if (j.contains("Status") && !j.at("Status").is_null())
        j.at("Status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelsDSInformation const& o)
{
    j = nlohmann::json{
        {"MinPlayers", o.min_players},
        {"RequestedAt", o.requested_at},
        {"RequestedRegions", o.requested_regions},
        {"Server", o.server},
        {"Status", o.status}};
}
inline void from_json(nlohmann::json const& j, MatchmakerTicket& o)
{
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        j.at("CreatedAt").get_to(o.created_at);
    if (j.contains("ExcludedSessions") && !j.at("ExcludedSessions").is_null())
        j.at("ExcludedSessions").get_to(o.excluded_sessions);
    if (j.contains("IsActive") && !j.at("IsActive").is_null())
        j.at("IsActive").get_to(o.is_active);
    if (j.contains("IsPivot") && !j.at("IsPivot").is_null())
        j.at("IsPivot").get_to(o.is_pivot);
    if (j.contains("IsSinglePlay") && !j.at("IsSinglePlay").is_null())
        j.at("IsSinglePlay").get_to(o.is_single_play);
    if (j.contains("Latencies") && !j.at("Latencies").is_null())
        j.at("Latencies").get_to(o.latencies);
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        j.at("MatchPool").get_to(o.match_pool);
    if (j.contains("MatchedAt") && !j.at("MatchedAt").is_null())
        j.at("MatchedAt").get_to(o.matched_at);
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        j.at("Namespace").get_to(o.namespace_);
    if (j.contains("PartySessionID") && !j.at("PartySessionID").is_null())
        j.at("PartySessionID").get_to(o.party_session_id);
    if (j.contains("Players") && !j.at("Players").is_null())
        j.at("Players").get_to(o.players);
    if (j.contains("ProposedProposal") && !j.at("ProposedProposal").is_null())
        j.at("ProposedProposal").get_to(o.proposed_proposal);
    if (j.contains("TicketAttributes") && !j.at("TicketAttributes").is_null())
        j.at("TicketAttributes").get_to(o.ticket_attributes);
    if (j.contains("TicketID") && !j.at("TicketID").is_null())
        j.at("TicketID").get_to(o.ticket_id);
    if (j.contains("TicketInformation") && !j.at("TicketInformation").is_null())
        j.at("TicketInformation").get_to(o.ticket_information);
}
inline void to_json(nlohmann::json& j, MatchmakerTicket const& o)
{
    j = nlohmann::json{
        {"CreatedAt", o.created_at},
        {"ExcludedSessions", o.excluded_sessions},
        {"IsActive", o.is_active},
        {"IsPivot", o.is_pivot},
        {"IsSinglePlay", o.is_single_play},
        {"Latencies", o.latencies},
        {"MatchPool", o.match_pool},
        {"MatchedAt", o.matched_at},
        {"Namespace", o.namespace_},
        {"PartySessionID", o.party_session_id},
        {"Players", o.players},
        {"ProposedProposal", o.proposed_proposal},
        {"TicketAttributes", o.ticket_attributes},
        {"TicketID", o.ticket_id},
        {"TicketInformation", o.ticket_information}};
}
inline void from_json(nlohmann::json const& j, ApiListMatchPoolsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<models::ApiMatchPool>>();
    if (j.contains("pagination") && !j.at("pagination").is_null())
        o.pagination = j.at("pagination").get<models::ModelsPagination>();
}
inline void to_json(nlohmann::json& j, ApiListMatchPoolsResponse const& o)
{
    j = nlohmann::json{};
    if (o.data.has_value())
        j["data"] = o.data.value();
    if (o.pagination.has_value())
        j["pagination"] = o.pagination.value();
}
inline void from_json(nlohmann::json const& j, ApiBackfillProposalResponse& o)
{
    if (j.contains("backfillTicketID") && !j.at("backfillTicketID").is_null())
        o.backfill_ticket_id = j.at("backfillTicketID").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("matchSessionID") && !j.at("matchSessionID").is_null())
        o.match_session_id = j.at("matchSessionID").get<std::string>();
    if (j.contains("proposalID") && !j.at("proposalID").is_null())
        o.proposal_id = j.at("proposalID").get<std::string>();
    if (j.contains("proposedTeams") && !j.at("proposedTeams").is_null())
        o.proposed_teams = j.at("proposedTeams").get<std::vector<models::ApiTeam>>();
    if (j.contains("tickets") && !j.at("tickets").is_null())
        o.tickets = j.at("tickets").get<std::vector<models::ApiTicket>>();
}
inline void to_json(nlohmann::json& j, ApiBackfillProposalResponse const& o)
{
    j = nlohmann::json{};
    if (o.backfill_ticket_id.has_value())
        j["backfillTicketID"] = o.backfill_ticket_id.value();
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.match_session_id.has_value())
        j["matchSessionID"] = o.match_session_id.value();
    if (o.proposal_id.has_value())
        j["proposalID"] = o.proposal_id.value();
    if (o.proposed_teams.has_value())
        j["proposedTeams"] = o.proposed_teams.value();
    if (o.tickets.has_value())
        j["tickets"] = o.tickets.value();
}
inline void from_json(nlohmann::json const& j, ApiMatch& o)
{
    if (j.contains("backfill") && !j.at("backfill").is_null())
        o.backfill = j.at("backfill").get<bool>();
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null())
        o.client_version = j.at("clientVersion").get<std::string>();
    if (j.contains("matchAttributes") && !j.at("matchAttributes").is_null())
        o.match_attributes = j.at("matchAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("regionPreference") && !j.at("regionPreference").is_null())
        o.region_preference = j.at("regionPreference").get<std::vector<std::string>>();
    if (j.contains("serverName") && !j.at("serverName").is_null())
        o.server_name = j.at("serverName").get<std::string>();
    if (j.contains("teams") && !j.at("teams").is_null())
        o.teams = j.at("teams").get<std::vector<models::ApiTeam>>();
    if (j.contains("tickets") && !j.at("tickets").is_null())
        o.tickets = j.at("tickets").get<std::vector<models::ApiTicket>>();
}
inline void to_json(nlohmann::json& j, ApiMatch const& o)
{
    j = nlohmann::json{};
    if (o.backfill.has_value())
        j["backfill"] = o.backfill.value();
    if (o.client_version.has_value())
        j["clientVersion"] = o.client_version.value();
    if (o.match_attributes.has_value())
        j["matchAttributes"] = o.match_attributes.value();
    if (o.region_preference.has_value())
        j["regionPreference"] = o.region_preference.value();
    if (o.server_name.has_value())
        j["serverName"] = o.server_name.value();
    if (o.teams.has_value())
        j["teams"] = o.teams.value();
    if (o.tickets.has_value())
        j["tickets"] = o.tickets.value();
}
inline void from_json(nlohmann::json const& j, ApiMatchTicketStatuses& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("pagination") && !j.at("pagination").is_null())
        o.pagination = j.at("pagination").get<models::ModelsPagination>();
}
inline void to_json(nlohmann::json& j, ApiMatchTicketStatuses const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.pagination.has_value())
        j["pagination"] = o.pagination.value();
}
inline void from_json(nlohmann::json const& j, ModelsGameSession& o)
{
    if (j.contains("DSInformation") && !j.at("DSInformation").is_null())
        j.at("DSInformation").get_to(o.ds_information);
    if (j.contains("GameMode") && !j.at("GameMode").is_null())
        j.at("GameMode").get_to(o.game_mode);
    if (j.contains("IsFull") && !j.at("IsFull").is_null())
        j.at("IsFull").get_to(o.is_full);
    if (j.contains("JoinType") && !j.at("JoinType").is_null())
        j.at("JoinType").get_to(o.join_type);
    if (j.contains("Members") && !j.at("Members").is_null())
        j.at("Members").get_to(o.members);
    if (j.contains("attributes") && !j.at("attributes").is_null())
        j.at("attributes").get_to(o.attributes);
    if (j.contains("backfillTicketID") && !j.at("backfillTicketID").is_null())
        j.at("backfillTicketID").get_to(o.backfill_ticket_id);
    if (j.contains("configuration") && !j.at("configuration").is_null())
        j.at("configuration").get_to(o.configuration);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("leaderID") && !j.at("leaderID").is_null())
        j.at("leaderID").get_to(o.leader_id);
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        j.at("matchPool").get_to(o.match_pool);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("teams") && !j.at("teams").is_null())
        j.at("teams").get_to(o.teams);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ModelsGameSession const& o)
{
    j = nlohmann::json{
        {"DSInformation", o.ds_information},
        {"GameMode", o.game_mode},
        {"IsFull", o.is_full},
        {"JoinType", o.join_type},
        {"Members", o.members},
        {"attributes", o.attributes},
        {"backfillTicketID", o.backfill_ticket_id},
        {"configuration", o.configuration},
        {"createdAt", o.created_at},
        {"id", o.id},
        {"leaderID", o.leader_id},
        {"matchPool", o.match_pool},
        {"namespace", o.namespace_},
        {"teams", o.teams},
        {"updatedAt", o.updated_at},
        {"version", o.version}};
}
inline void from_json(nlohmann::json const& j, MatchmakerMatchTicketRecord& o)
{
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        j.at("CreatedAt").get_to(o.created_at);
    if (j.contains("ExpiredAt") && !j.at("ExpiredAt").is_null())
        j.at("ExpiredAt").get_to(o.expired_at);
    if (j.contains("IsActive") && !j.at("IsActive").is_null())
        j.at("IsActive").get_to(o.is_active);
    if (j.contains("PartySessionID") && !j.at("PartySessionID").is_null())
        j.at("PartySessionID").get_to(o.party_session_id);
    if (j.contains("ProposedProposal") && !j.at("ProposedProposal").is_null())
        j.at("ProposedProposal").get_to(o.proposed_proposal);
    if (j.contains("SessionID") && !j.at("SessionID").is_null())
        j.at("SessionID").get_to(o.session_id);
    if (j.contains("Ticket") && !j.at("Ticket").is_null())
        j.at("Ticket").get_to(o.ticket);
    if (j.contains("TicketID") && !j.at("TicketID").is_null())
        j.at("TicketID").get_to(o.ticket_id);
    if (j.contains("UniqueTicketID") && !j.at("UniqueTicketID").is_null())
        j.at("UniqueTicketID").get_to(o.unique_ticket_id);
}
inline void to_json(nlohmann::json& j, MatchmakerMatchTicketRecord const& o)
{
    j = nlohmann::json{
        {"CreatedAt", o.created_at},
        {"ExpiredAt", o.expired_at},
        {"IsActive", o.is_active},
        {"PartySessionID", o.party_session_id},
        {"ProposedProposal", o.proposed_proposal},
        {"SessionID", o.session_id},
        {"Ticket", o.ticket},
        {"TicketID", o.ticket_id},
        {"UniqueTicketID", o.unique_ticket_id}};
}
inline void from_json(nlohmann::json const& j, ApiBackfillGetResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("matchSessionID") && !j.at("matchSessionID").is_null())
        o.match_session_id = j.at("matchSessionID").get<std::string>();
    if (j.contains("partialMatch") && !j.at("partialMatch").is_null())
        o.partial_match = j.at("partialMatch").get<models::ApiMatch>();
    if (j.contains("ticketID") && !j.at("ticketID").is_null())
        o.ticket_id = j.at("ticketID").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApiBackfillGetResponse const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.match_session_id.has_value())
        j["matchSessionID"] = o.match_session_id.value();
    if (o.partial_match.has_value())
        j["partialMatch"] = o.partial_match.value();
    if (o.ticket_id.has_value())
        j["ticketID"] = o.ticket_id.value();
}
inline void from_json(nlohmann::json const& j, ApiListMatchPoolTicketsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("pagination") && !j.at("pagination").is_null())
        o.pagination = j.at("pagination").get<models::ModelsPagination>();
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, ApiListMatchPoolTicketsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"totalData", o.total_data}};
    if (o.pagination.has_value())
        j["pagination"] = o.pagination.value();
}
inline void from_json(nlohmann::json const& j, ApiListBackfillQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("pagination") && !j.at("pagination").is_null())
        o.pagination = j.at("pagination").get<models::ModelsPagination>();
}
inline void to_json(nlohmann::json& j, ApiListBackfillQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
    if (o.pagination.has_value())
        j["pagination"] = o.pagination.value();
}

} // namespace accelbyte::matchmaking::models

#endif // !ACCELBYTE_MATCHMAKING_MODELS_H_