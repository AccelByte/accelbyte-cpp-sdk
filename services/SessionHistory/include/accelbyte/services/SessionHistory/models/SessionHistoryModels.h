// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_MODELS_H_
#define ACCELBYTE_SESSION_HISTORY_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::session_history::models {

struct ApimodelsAcquiringDS {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<std::string> region;
    std::optional<bool> success;
    std::optional<int64_t> value;
};
struct ApimodelsAcquiringDsWaitTime {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<double> value;
};
struct ApimodelsCanceledMatchmakingTicket {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<int64_t> value;
};
struct ApimodelsCreatedMatchmakingTicket {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<int64_t> value;
};
struct ApimodelsExpiredMatchmakingTicket {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<int64_t> value;
};
struct ApimodelsMatchLengthDuration {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<double> value;
};
struct ApimodelsMatchMatchmaking {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<int64_t> value;
};
struct ApimodelsMatchMatchmakingTicket {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<int64_t> value;
};
struct ApimodelsPagination {
    std::string first;
    std::string last;
    std::string next;
    std::string previous;
};
struct ApimodelsTicketObservabilityHistory {
    std::string action;
    std::string expired_at;
    std::string id;
    std::map<std::string, nlohmann::json> payload;
    std::string pod_name;
    int64_t tick_id;
    std::string timestamp;
    std::string party_id;
    std::string ticket_id;
};
struct ApimodelsTotalActiveSession {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<std::string> region;
    std::optional<int64_t> value;
};
struct ApimodelsTotalPlayerPersession {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> namespace_;
    std::optional<std::string> region;
    std::optional<double> value;
};
/// Response returned after submitting a bulk ticket observability request, containing the IDs of the created records.
struct ApimodelsXRayBulkTicketObservabilityResponse {
    /// Ticket IDs of the observability records the server created.
    std::vector<std::string> ticket_i_ds;
};
struct ApimodelsXRayMatchPoolPodTickResult {
    std::string pod_name;
    std::string tick_id;
    std::string timestamp;
    int32_t total_match_backfilled;
    int32_t total_match_created;
    int32_t total_match_to_backfill;
    int32_t total_ticket_backfilled;
    int32_t total_ticket_for_backfill;
    int32_t total_ticket_for_match;
    int32_t total_ticket_in_queue;
    int32_t total_ticket_matched;
};
struct ApimodelsXRayMatchPoolResult {
    std::string pod_name;
};
/// Response returned after submitting a single ticket observability record.
struct ApimodelsXRayTicketObservabilityResponse {
    /// Unique identifier for the newly created ticket observability record.
    std::string ticket_id;
};
struct ApimodelsXRayTicketResult {
    double elapsed_time;
    std::string id;
    std::optional<bool> is_backfill;
    std::optional<bool> is_pivot;
    std::string matchpool;
    std::optional<std::map<std::string, nlohmann::json>> member_attributes;
    std::string pod_name;
    std::string reason;
    std::string region;
    std::string tick_id;
    std::string ticket_id;
    std::string ticket_status;
    std::string timestamp;
    std::optional<int32_t> total_players;
};
struct EnvconfigConfiguration {
    /// in nano seconds
    std::optional<int64_t> session_deletion_grace_period;
};
struct LogconfigConfiguration {
    std::optional<std::string> log_level;
};
/// Alliance size constraints used during matchmaking, specifying team count and players per team for a valid match.
struct ModelsAllianceRule {
    /// Upper limit on the number of alliances (teams) in the match.
    int32_t max_number;
    /// Lower limit on the number of alliances (teams) needed to form a match.
    int32_t min_number;
    /// Upper limit on players per alliance in the match.
    int32_t player_max_number;
    /// Lower limit on players per alliance needed to form a match.
    int32_t player_min_number;
};
struct ModelsGameServer {
    std::optional<std::vector<std::string>> alternate_ips;
    std::optional<std::string> custom_attribute;
    std::optional<std::string> deployment;
    std::optional<std::string> game_version;
    std::optional<std::string> image_version;
    std::optional<std::string> ip;
    std::optional<bool> is_override_game_version;
    std::optional<std::string> last_update;
    std::optional<std::string> namespace_;
    std::optional<std::string> pod_name;
    std::optional<int32_t> port;
    std::optional<std::map<std::string, int64_t>> ports;
    std::optional<std::string> protocol;
    std::optional<std::string> provider;
    std::optional<std::string> region;
    std::optional<std::string> session_id;
    std::optional<std::string> status;
};
/// A single matching rule that defines how the matchmaker compares player attributes to find compatible opponents.
struct ModelsMatchingRule {
    /// Player attribute name used in this rule, such as a skill rating or region.
    std::string attribute;
    /// Comparison operator applied to the attribute, such as "distance" or "equal".
    std::string criteria;
    /// Reference value used as the threshold or target for the comparison.
    double reference;
};
struct ModelsPartyMember {
    std::optional<std::map<std::string, nlohmann::json>> extra_attributes;
    std::string user_id;
};
struct ModelsPartyMembers {
    std::optional<std::string> party_id;
    std::optional<std::vector<std::string>> user_i_ds;
};
struct ModelsPartyTeam {
    std::optional<std::string> party_id;
    std::optional<std::vector<std::string>> user_i_ds;
};
struct ModelsPlayerData {
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    std::optional<std::string> party_id;
    std::optional<std::string> platform_id;
    std::optional<std::string> player_id;
};
struct ModelsProposedProposal {
    std::optional<std::string> backfill_id;
    std::optional<std::string> proposal_id;
    std::optional<std::string> status;
};
struct ModelsSessionConfig {
    std::optional<std::string> client_version;
    std::optional<std::string> deployment;
    std::optional<int32_t> inactive_timeout;
    std::optional<int32_t> invite_timeout;
    std::optional<std::string> joinability;
    std::optional<int32_t> max_players;
    std::optional<int32_t> min_players;
    std::optional<std::string> name;
    std::optional<bool> persistent;
    std::optional<std::vector<std::string>> requested_regions;
    std::optional<std::string> type;
};
struct ModelsSessionConfiguration {
    std::optional<std::string> client_version;
    std::optional<std::string> deployment;
    std::optional<int32_t> inactive_timeout;
    std::optional<int32_t> invite_timeout;
    std::optional<std::string> joinability;
    std::optional<int32_t> max_players;
    std::optional<int32_t> min_players;
    std::optional<bool> persistent;
    std::optional<std::vector<std::string>> requested_regions;
    std::optional<bool> text_chat;
    std::optional<std::string> type;
};
struct ModelsUser {
    std::optional<std::string> id;
    std::optional<std::string> platform_id;
    std::optional<std::string> platform_user_id;
    std::optional<std::string> status;
    std::optional<std::string> status_v2;
    std::optional<std::string> updated_at;
};
/// Standard error detail returned when an operation fails.
struct ResponseError {
    /// Key-value metadata associated with the error.
    std::map<std::string, std::string> attributes;
    /// AccelByte error code identifying the specific failure condition.
    int32_t error_code;
    /// Detailed description of the error condition.
    std::string error_message;
    /// Short human-readable summary of the error.
    std::string message;
    /// Error type name.
    std::string name;
};
struct ApimodelsXRayAcquiringDsQueryResponse {
    std::vector<models::ApimodelsAcquiringDS> data;
};
struct ApimodelsXRayAcquiringDsWaitTimeQueryResponse {
    std::vector<models::ApimodelsAcquiringDsWaitTime> data;
};
struct ApimodelsXRayCanceledMatchmakingTicketQueryResponse {
    std::vector<models::ApimodelsCanceledMatchmakingTicket> data;
};
struct ApimodelsXRayCreatedMatchmakingTicketQueryResponse {
    std::vector<models::ApimodelsCreatedMatchmakingTicket> data;
};
struct ApimodelsXRayExpiredMatchmakingTicketQueryResponse {
    std::vector<models::ApimodelsExpiredMatchmakingTicket> data;
};
struct ApimodelsXRayMatchLengthDurationQueryResponse {
    std::vector<models::ApimodelsMatchLengthDuration> data;
};
struct ApimodelsXRayMatchMatchmakingQueryResponse {
    std::vector<models::ApimodelsMatchMatchmaking> data;
};
struct ApimodelsXRayMatchMatchmakingTicketQueryResponse {
    std::vector<models::ApimodelsMatchMatchmakingTicket> data;
};
struct ApimodelsXRayTotalActiveSessionQueryResponse {
    int32_t current_active_session;
    std::vector<models::ApimodelsTotalActiveSession> data;
};
struct ApimodelsXRayTotalPlayerPersessionAVGQueryResponse {
    std::vector<models::ApimodelsTotalPlayerPersession> data;
};
struct ApimodelsXRayMatchPoolPodTickQueryResponse {
    std::vector<models::ApimodelsXRayMatchPoolPodTickResult> data;
    models::ApimodelsPagination paging;
};
struct ApimodelsXRayMatchPoolQueryResponse {
    std::vector<models::ApimodelsXRayMatchPoolResult> data;
};
struct ApimodelsXRayTicketQueryResponse {
    std::vector<models::ApimodelsXRayTicketResult> data;
    models::ApimodelsPagination paging;
};
struct ModelsDSInformation {
    std::optional<std::string> requested_at;
    std::optional<models::ModelsGameServer> server;
    std::optional<std::string> status;
    std::optional<std::string> status_v2;
};
/// Matchmaking observability record for a single ticket, capturing state at a specific point in the matchmaking process.
struct ApimodelsXRayTicketObservabilityRequest {
    /// Matchmaking result at the time of this record. Valid values: `matchFound`, `matchNotFound`, `flexed`.
    std::string action;
    std::optional<models::ModelsAllianceRule> active_alliance_rule;
    /// List of matching rules that were active during this matchmaking tick.
    std::optional<std::vector<models::ModelsMatchingRule>> active_matching_rule;
    /// Name of the matchmaking function that generated this record.
    std::optional<std::string> function;
    /// Name of the match pool this ticket targets.
    std::string game_mode;
    /// Whether matchmaking processes this ticket as a backfill rather than a new match.
    bool is_backfill_match;
    /// Whether matchmaking flexed the rule set during this tick.
    bool is_rule_set_flexed;
    /// Total matchmaking iterations run before finding a match.
    std::optional<int32_t> iteration;
    /// Unique identifier of the match created for this ticket. Populated only when the action is `matchFound`.
    std::optional<std::string> match_id;
    /// Namespace the ticket belongs to.
    std::string namespace_;
    /// Number of remaining players per ticket when matchmaking fails to find a match.
    std::optional<std::vector<int32_t>> remaining_players_per_ticket;
    /// Number of remaining tickets in the pool when matchmaking fails to find a match.
    std::optional<int32_t> remaining_tickets;
    /// Unique identifier for the matchmaking session tick, used to distinguish concurrent matching sessions.
    std::string session_tick_id;
    /// Sequential tick counter identifying the matchmaking tick this record belongs to.
    int64_t tick_id;
    /// Unique identifier of the matchmaking ticket.
    std::string ticket_id;
    /// Time elapsed in seconds from ticket creation to match found. Populated only when the action is `matchFound`.
    std::optional<double> time_to_match_sec;
    /// Submission timestamp for this observability record. Format: ISO 8601 (RFC 3339).
    std::string timestamp;
    /// Reason why the backfill attempt could not complete.
    std::optional<std::string> unbackfill_reason;
    /// Reason why matchmaking failed to find a match for this ticket.
    std::optional<std::string> unmatch_reason;
};
struct ModelsMatchingParty {
    int64_t first_ticket_created_at;
    std::optional<std::map<std::string, nlohmann::json>> party_attributes;
    std::string party_id;
    std::vector<models::ModelsPartyMember> party_members;
    std::string ticket_id;
};
struct ModelsGameSessionTeam {
    std::optional<std::vector<models::ModelsPartyMembers>> parties;
    std::optional<std::string> team_id;
    std::optional<std::vector<std::string>> user_i_ds;
};
struct ModelsTeam {
    std::optional<std::vector<models::ModelsPartyTeam>> parties;
    std::optional<std::string> team_id;
    std::optional<std::vector<std::string>> user_i_ds;
};
struct ApimodelsXRayTicketMatchesResult {
    std::optional<std::string> actual_time_to_match;
    std::optional<std::string> created_at;
    std::optional<bool> is_pivot;
    std::optional<std::map<std::string, int64_t>> latencies;
    std::optional<std::string> match_pool;
    std::optional<std::string> matched_at;
    std::optional<std::string> namespace_;
    std::optional<std::string> party_session_id;
    std::optional<std::vector<models::ModelsPlayerData>> players;
    std::optional<models::ModelsProposedProposal> proposed_proposal;
    std::optional<std::vector<std::string>> region_preference;
    std::optional<std::map<std::string, nlohmann::json>> ticket_attributes;
    std::optional<std::string> ticket_id;
    std::optional<double> time_to_match;
};
struct ModelsMatchTicket {
    std::optional<std::string> actual_time_to_match;
    std::optional<std::string> created_at;
    std::optional<bool> is_pivot;
    std::optional<std::map<std::string, int64_t>> latencies;
    std::optional<std::string> match_pool;
    std::optional<std::string> matched_at;
    std::optional<std::string> namespace_;
    std::optional<std::string> party_session_id;
    std::optional<std::vector<models::ModelsPlayerData>> players;
    std::optional<models::ModelsProposedProposal> proposed_proposal;
    std::optional<std::vector<std::string>> region_preference;
    std::optional<std::map<std::string, nlohmann::json>> ticket_attributes;
    std::optional<std::string> ticket_id;
    std::optional<double> time_to_match;
};
struct ModelsTicket {
    std::optional<std::string> created_at;
    std::optional<std::map<std::string, int64_t>> latencies;
    std::optional<std::string> match_pool;
    std::optional<std::string> matched_at;
    std::optional<std::string> namespace_;
    std::optional<std::string> party_session_id;
    std::optional<std::vector<models::ModelsPlayerData>> players;
    std::optional<models::ModelsProposedProposal> proposed_proposal;
    std::optional<std::map<std::string, nlohmann::json>> ticket_attributes;
    std::optional<std::string> ticket_id;
};
struct ModelsParty {
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    std::optional<std::string> code;
    std::optional<models::ModelsSessionConfiguration> configuration;
    std::optional<std::string> configuration_name;
    std::optional<std::string> created_at;
    std::optional<std::string> created_by;
    std::optional<std::string> expired_at;
    std::optional<std::string> id;
    std::optional<bool> is_active;
    std::optional<bool> is_full;
    std::optional<std::string> leader_id;
    std::optional<std::vector<models::ModelsUser>> members;
    std::optional<std::string> namespace_;
    std::optional<std::string> updated_at;
    std::optional<int32_t> version;
};
/// Bulk request for submitting matchmaking observability records for a batch of tickets in a single call.
struct ApimodelsXRayBulkTicketObservabilityRequest {
    /// List of individual ticket observability records to submit.
    std::vector<models::ApimodelsXRayTicketObservabilityRequest> ticket_observabilities;
};
struct ModelsMatchingAlly {
    std::vector<models::ModelsMatchingParty> matching_parties;
};
struct ModelsGameSession {
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    std::optional<std::string> backfill_ticket_id;
    std::optional<std::string> code;
    std::optional<models::ModelsSessionConfig> configuration;
    std::optional<std::string> configuration_name;
    std::optional<std::string> created_at;
    std::optional<std::string> created_by;
    std::optional<models::ModelsDSInformation> ds_information;
    std::optional<std::string> game_mode;
    std::optional<std::string> id;
    std::optional<bool> is_full;
    std::optional<std::string> leader_id;
    std::optional<std::string> match_pool;
    std::optional<std::vector<models::ModelsUser>> members;
    std::optional<std::string> namespace_;
    std::optional<int64_t> processing_time;
    std::optional<std::vector<models::ModelsGameSessionTeam>> teams;
    std::optional<std::vector<std::string>> ticket_i_ds;
    std::optional<std::string> updated_at;
    std::optional<int32_t> version;
    std::optional<bool> is_active;
};
struct ApimodelsXRayMatchesQueryResponse {
    std::vector<models::ApimodelsXRayTicketMatchesResult> data;
};
struct ModelsMatch {
    std::optional<bool> backfill;
    std::optional<std::string> client_version;
    std::optional<std::map<std::string, nlohmann::json>> match_attributes;
    std::optional<std::string> pivot_id;
    std::optional<std::vector<std::string>> region_preference;
    std::optional<std::string> server_name;
    std::optional<std::vector<models::ModelsTeam>> teams;
    std::optional<std::vector<models::ModelsMatchTicket>> tickets;
    std::optional<std::string> timestamp;
};
struct ModelsBackfillProposal {
    std::optional<std::vector<models::ModelsTicket>> added_tickets;
    std::optional<std::string> backfill_ticket_id;
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> match_session_id;
    std::optional<std::string> proposal_id;
    std::optional<std::vector<models::ModelsTeam>> proposed_teams;
};
struct ModelsTicketStatus {
    bool matched;
    models::ModelsTicket ticket;
};
struct ApimodelsPartyHistory {
    std::string event_name;
    models::ModelsParty payload;
    std::optional<std::string> requester_client_id;
    std::optional<std::string> requester_user_id;
    std::string timestamp;
};
struct ModelsMatchmakingResult {
    std::optional<std::string> channel;
    std::optional<std::string> client_version;
    std::optional<std::string> deployment;
    std::optional<int32_t> error_code;
    std::optional<std::string> error_message;
    std::optional<std::string> game_mode;
    std::optional<bool> joinable;
    std::string match_id;
    std::optional<std::string> match_session_id;
    std::vector<models::ModelsMatchingAlly> matching_allies;
    std::optional<std::string> namespace_;
    std::optional<std::map<std::string, nlohmann::json>> party_attributes;
    std::optional<std::string> party_id;
    int64_t queued_at;
    std::optional<std::string> region;
    std::optional<std::string> server_name;
    std::optional<std::string> status;
    std::string ticket_id;
    std::string updated_at;
};
struct ApimodelsHistory {
    std::string event_name;
    models::ModelsGameSession payload;
    std::optional<std::string> requester_client_id;
    std::optional<std::string> requester_user_id;
    std::string timestamp;
};
struct ApimodelsEventMatchHistory {
    std::string action;
    std::optional<models::ModelsMatch> match;
    std::string match_id;
    std::string matchpool;
    std::string namespace_;
    std::string pod_name;
    std::optional<std::string> rule_set;
    std::optional<std::string> tick_id;
    std::string timestamp;
};
struct ModelsBackfillTicket {
    std::optional<std::string> created_at;
    std::optional<std::string> match_pool;
    std::optional<std::string> match_session_id;
    std::optional<int32_t> match_session_version;
    std::optional<models::ModelsMatch> partial_match;
    std::optional<std::string> ticket_id;
};
struct ApimodelsXRayMatchPoolPodTickTicketResponse {
    std::vector<models::ModelsTicketStatus> data;
};
struct ApimodelsPartyDetail {
    std::string created_at;
    std::vector<models::ApimodelsPartyHistory> histories;
    std::string joinability;
    models::ModelsParty last_data;
    std::string leader_id;
    std::string namespace_;
    std::string party_session_id;
    std::string session_template;
    std::string updated_at;
};
struct ModelsTicketData {
    std::string action;
    std::optional<models::ModelsAllianceRule> active_alliance_rule;
    std::optional<std::vector<models::ModelsMatchingRule>> active_matching_rule;
    std::optional<double> elapsed_time;
    std::optional<std::string> function;
    std::string game_mode;
    bool is_backfill_match;
    bool is_pivot;
    bool is_rule_set_flexed;
    std::optional<int32_t> iteration;
    std::optional<std::string> match_id;
    std::string matched_region;
    std::map<std::string, nlohmann::json> member_attributes;
    std::string namespace_;
    std::string party_id;
    std::string pod_name;
    std::optional<std::vector<int32_t>> remaining_players_per_ticket;
    std::optional<int32_t> remaining_tickets;
    std::optional<models::ModelsMatchmakingResult> session;
    std::string session_tick_id;
    int64_t tick_id;
    std::optional<double> time_to_match_sec;
    std::string timestamp;
    int32_t total_players;
    std::optional<std::string> unbackfill_reason;
    std::optional<std::string> unmatch_reason;
};
struct ApimodelsGameSessionDetail {
    bool active;
    std::string created_at;
    std::string ds_status_v2;
    bool ended;
    std::vector<models::ApimodelsHistory> histories;
    std::string joinability;
    models::ModelsGameSession last_data;
    std::string match_pool;
    std::string namespace_;
    bool persistent;
    std::string pod_name;
    std::string session_id;
    std::string session_template;
    std::string updated_at;
};
struct ApimodelsXRayMatchHistorQueryResponse {
    std::vector<models::ApimodelsEventMatchHistory> data;
    models::ApimodelsPagination paging;
};
struct ApimodelsXRayMatchPoolPodTickMatchResponse {
    std::vector<models::ApimodelsEventMatchHistory> data;
};
struct ApimodelsXRayMatchTicketHistory {
    std::string action;
    std::optional<models::ApimodelsEventMatchHistory> match;
    std::optional<models::ModelsTicket> ticket;
    std::string timestamp;
};
struct ApimodelsMatchmakingHistory {
    std::optional<models::ModelsBackfillProposal> backfill_proposal;
    std::optional<models::ModelsBackfillTicket> backfill_ticket;
    std::optional<std::string> event_name;
    std::optional<std::string> requested_user_id;
    std::optional<models::ModelsTicket> ticket;
    std::optional<std::string> timestamp;
    std::optional<std::string> unbackfill_reason;
};
struct ApimodelsPartyDetailQueryResponse {
    std::vector<models::ApimodelsPartyDetail> data;
    models::ApimodelsPagination paging;
};
struct ModelsTicketObservability {
    models::ModelsTicketData ticket;
};
struct ApimodelsGameSessionDetailQueryResponse {
    std::vector<models::ApimodelsGameSessionDetail> data;
    models::ApimodelsPagination paging;
};
struct ApimodelsXRayMatchTicketHistoryQueryResponse {
    std::vector<models::ApimodelsXRayMatchTicketHistory> data;
};
struct ApimodelsMatchmakingDetail {
    std::optional<std::string> created_at;
    std::optional<std::string> expired_at;
    std::optional<std::string> game_session_id;
    std::optional<std::vector<models::ApimodelsMatchmakingHistory>> histories;
    std::optional<std::string> match_pool;
    std::optional<std::string> match_rule;
    std::optional<std::string> namespace_;
    std::optional<std::string> party_session_id;
    std::optional<std::map<std::string, nlohmann::json>> rule_set;
    std::optional<std::string> ticket_id;
};
struct ApimodelsTicketObservabilityDetail {
    std::string action;
    std::string created_at;
    std::string expired_at;
    std::string game_mode;
    std::optional<std::vector<models::ApimodelsTicketObservabilityHistory>> history;
    std::optional<models::ModelsTicketObservability> last_data;
    std::string match_id;
    std::string namespace_;
    std::string party_id;
    std::string regions;
    std::optional<std::vector<int32_t>> remaining_players_per_ticket;
    int32_t remaining_tickets;
    std::optional<std::vector<std::string>> requested_region;
    std::optional<std::map<std::string, nlohmann::json>> rule_set;
    std::optional<models::ModelsTicket> ticket;
    std::string ticket_id;
    std::optional<double> time_to_match_sec;
    std::string updated_at;
    std::optional<std::vector<std::string>> user_i_ds;
};
struct ApimodelsMatchmakingDetailQueryResponse {
    std::vector<models::ApimodelsMatchmakingDetail> data;
    models::ApimodelsPagination paging;
};
struct ApimodelsTicketDetailQueryResponse {
    std::vector<models::ApimodelsTicketObservabilityDetail> data;
    models::ApimodelsPagination paging;
};

inline void from_json(nlohmann::json const& j, ApimodelsAcquiringDS& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("region") && !j.at("region").is_null())
        o.region = j.at("region").get<std::string>();
    if (j.contains("success") && !j.at("success").is_null())
        o.success = j.at("success").get<bool>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsAcquiringDS const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.region.has_value())
        j["region"] = o.region.value();
    if (o.success.has_value())
        j["success"] = o.success.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsAcquiringDsWaitTime& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<double>();
}
inline void to_json(nlohmann::json& j, ApimodelsAcquiringDsWaitTime const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsCanceledMatchmakingTicket& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsCanceledMatchmakingTicket const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsCreatedMatchmakingTicket& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsCreatedMatchmakingTicket const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsExpiredMatchmakingTicket& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsExpiredMatchmakingTicket const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsMatchLengthDuration& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<double>();
}
inline void to_json(nlohmann::json& j, ApimodelsMatchLengthDuration const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsMatchMatchmaking& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsMatchMatchmaking const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsMatchMatchmakingTicket& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsMatchMatchmakingTicket const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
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
inline void from_json(nlohmann::json const& j, ApimodelsTicketObservabilityHistory& o)
{
    if (j.contains("Action") && !j.at("Action").is_null())
        j.at("Action").get_to(o.action);
    if (j.contains("ExpiredAt") && !j.at("ExpiredAt").is_null())
        j.at("ExpiredAt").get_to(o.expired_at);
    if (j.contains("ID") && !j.at("ID").is_null())
        j.at("ID").get_to(o.id);
    if (j.contains("Payload") && !j.at("Payload").is_null())
        j.at("Payload").get_to(o.payload);
    if (j.contains("PodName") && !j.at("PodName").is_null())
        j.at("PodName").get_to(o.pod_name);
    if (j.contains("TickID") && !j.at("TickID").is_null())
        j.at("TickID").get_to(o.tick_id);
    if (j.contains("Timestamp") && !j.at("Timestamp").is_null())
        j.at("Timestamp").get_to(o.timestamp);
    if (j.contains("party_id") && !j.at("party_id").is_null())
        j.at("party_id").get_to(o.party_id);
    if (j.contains("ticket_id") && !j.at("ticket_id").is_null())
        j.at("ticket_id").get_to(o.ticket_id);
}
inline void to_json(nlohmann::json& j, ApimodelsTicketObservabilityHistory const& o)
{
    j = nlohmann::json{
        {"Action", o.action},
        {"ExpiredAt", o.expired_at},
        {"ID", o.id},
        {"Payload", o.payload},
        {"PodName", o.pod_name},
        {"TickID", o.tick_id},
        {"Timestamp", o.timestamp},
        {"party_id", o.party_id},
        {"ticket_id", o.ticket_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsTotalActiveSession& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("region") && !j.at("region").is_null())
        o.region = j.at("region").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsTotalActiveSession const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.region.has_value())
        j["region"] = o.region.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsTotalPlayerPersession& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("region") && !j.at("region").is_null())
        o.region = j.at("region").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null())
        o.value = j.at("value").get<double>();
}
inline void to_json(nlohmann::json& j, ApimodelsTotalPlayerPersession const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.region.has_value())
        j["region"] = o.region.value();
    if (o.value.has_value())
        j["value"] = o.value.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayBulkTicketObservabilityResponse& o)
{
    if (j.contains("ticketIDs") && !j.at("ticketIDs").is_null())
        j.at("ticketIDs").get_to(o.ticket_i_ds);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayBulkTicketObservabilityResponse const& o)
{
    j = nlohmann::json{
        {"ticketIDs", o.ticket_i_ds}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchPoolPodTickResult& o)
{
    if (j.contains("podName") && !j.at("podName").is_null())
        j.at("podName").get_to(o.pod_name);
    if (j.contains("tickId") && !j.at("tickId").is_null())
        j.at("tickId").get_to(o.tick_id);
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        j.at("timestamp").get_to(o.timestamp);
    if (j.contains("totalMatchBackfilled") && !j.at("totalMatchBackfilled").is_null())
        j.at("totalMatchBackfilled").get_to(o.total_match_backfilled);
    if (j.contains("totalMatchCreated") && !j.at("totalMatchCreated").is_null())
        j.at("totalMatchCreated").get_to(o.total_match_created);
    if (j.contains("totalMatchToBackfill") && !j.at("totalMatchToBackfill").is_null())
        j.at("totalMatchToBackfill").get_to(o.total_match_to_backfill);
    if (j.contains("totalTicketBackfilled") && !j.at("totalTicketBackfilled").is_null())
        j.at("totalTicketBackfilled").get_to(o.total_ticket_backfilled);
    if (j.contains("totalTicketForBackfill") && !j.at("totalTicketForBackfill").is_null())
        j.at("totalTicketForBackfill").get_to(o.total_ticket_for_backfill);
    if (j.contains("totalTicketForMatch") && !j.at("totalTicketForMatch").is_null())
        j.at("totalTicketForMatch").get_to(o.total_ticket_for_match);
    if (j.contains("totalTicketInQueue") && !j.at("totalTicketInQueue").is_null())
        j.at("totalTicketInQueue").get_to(o.total_ticket_in_queue);
    if (j.contains("totalTicketMatched") && !j.at("totalTicketMatched").is_null())
        j.at("totalTicketMatched").get_to(o.total_ticket_matched);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchPoolPodTickResult const& o)
{
    j = nlohmann::json{
        {"podName", o.pod_name},
        {"tickId", o.tick_id},
        {"timestamp", o.timestamp},
        {"totalMatchBackfilled", o.total_match_backfilled},
        {"totalMatchCreated", o.total_match_created},
        {"totalMatchToBackfill", o.total_match_to_backfill},
        {"totalTicketBackfilled", o.total_ticket_backfilled},
        {"totalTicketForBackfill", o.total_ticket_for_backfill},
        {"totalTicketForMatch", o.total_ticket_for_match},
        {"totalTicketInQueue", o.total_ticket_in_queue},
        {"totalTicketMatched", o.total_ticket_matched}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchPoolResult& o)
{
    if (j.contains("podName") && !j.at("podName").is_null())
        j.at("podName").get_to(o.pod_name);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchPoolResult const& o)
{
    j = nlohmann::json{
        {"podName", o.pod_name}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayTicketObservabilityResponse& o)
{
    if (j.contains("ticketID") && !j.at("ticketID").is_null())
        j.at("ticketID").get_to(o.ticket_id);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayTicketObservabilityResponse const& o)
{
    j = nlohmann::json{
        {"ticketID", o.ticket_id}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayTicketResult& o)
{
    if (j.contains("elapsedTime") && !j.at("elapsedTime").is_null())
        j.at("elapsedTime").get_to(o.elapsed_time);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isBackfill") && !j.at("isBackfill").is_null())
        o.is_backfill = j.at("isBackfill").get<bool>();
    if (j.contains("isPivot") && !j.at("isPivot").is_null())
        o.is_pivot = j.at("isPivot").get<bool>();
    if (j.contains("matchpool") && !j.at("matchpool").is_null())
        j.at("matchpool").get_to(o.matchpool);
    if (j.contains("memberAttributes") && !j.at("memberAttributes").is_null())
        o.member_attributes = j.at("memberAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("podName") && !j.at("podName").is_null())
        j.at("podName").get_to(o.pod_name);
    if (j.contains("reason") && !j.at("reason").is_null())
        j.at("reason").get_to(o.reason);
    if (j.contains("region") && !j.at("region").is_null())
        j.at("region").get_to(o.region);
    if (j.contains("tickId") && !j.at("tickId").is_null())
        j.at("tickId").get_to(o.tick_id);
    if (j.contains("ticketId") && !j.at("ticketId").is_null())
        j.at("ticketId").get_to(o.ticket_id);
    if (j.contains("ticketStatus") && !j.at("ticketStatus").is_null())
        j.at("ticketStatus").get_to(o.ticket_status);
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        j.at("timestamp").get_to(o.timestamp);
    if (j.contains("totalPlayers") && !j.at("totalPlayers").is_null())
        o.total_players = j.at("totalPlayers").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ApimodelsXRayTicketResult const& o)
{
    j = nlohmann::json{
        {"elapsedTime", o.elapsed_time},
        {"id", o.id},
        {"matchpool", o.matchpool},
        {"podName", o.pod_name},
        {"reason", o.reason},
        {"region", o.region},
        {"tickId", o.tick_id},
        {"ticketId", o.ticket_id},
        {"ticketStatus", o.ticket_status},
        {"timestamp", o.timestamp}};
    if (o.is_backfill.has_value())
        j["isBackfill"] = o.is_backfill.value();
    if (o.is_pivot.has_value())
        j["isPivot"] = o.is_pivot.value();
    if (o.member_attributes.has_value())
        j["memberAttributes"] = o.member_attributes.value();
    if (o.total_players.has_value())
        j["totalPlayers"] = o.total_players.value();
}
inline void from_json(nlohmann::json const& j, EnvconfigConfiguration& o)
{
    if (j.contains("SESSION_DELETION_GRACE_PERIOD") && !j.at("SESSION_DELETION_GRACE_PERIOD").is_null())
        o.session_deletion_grace_period = j.at("SESSION_DELETION_GRACE_PERIOD").get<int64_t>();
}
inline void to_json(nlohmann::json& j, EnvconfigConfiguration const& o)
{
    j = nlohmann::json{};
    if (o.session_deletion_grace_period.has_value())
        j["SESSION_DELETION_GRACE_PERIOD"] = o.session_deletion_grace_period.value();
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
inline void from_json(nlohmann::json const& j, ModelsAllianceRule& o)
{
    if (j.contains("max_number") && !j.at("max_number").is_null())
        j.at("max_number").get_to(o.max_number);
    if (j.contains("min_number") && !j.at("min_number").is_null())
        j.at("min_number").get_to(o.min_number);
    if (j.contains("player_max_number") && !j.at("player_max_number").is_null())
        j.at("player_max_number").get_to(o.player_max_number);
    if (j.contains("player_min_number") && !j.at("player_min_number").is_null())
        j.at("player_min_number").get_to(o.player_min_number);
}
inline void to_json(nlohmann::json& j, ModelsAllianceRule const& o)
{
    j = nlohmann::json{
        {"max_number", o.max_number},
        {"min_number", o.min_number},
        {"player_max_number", o.player_max_number},
        {"player_min_number", o.player_min_number}};
}
inline void from_json(nlohmann::json const& j, ModelsGameServer& o)
{
    if (j.contains("alternate_ips") && !j.at("alternate_ips").is_null())
        o.alternate_ips = j.at("alternate_ips").get<std::vector<std::string>>();
    if (j.contains("custom_attribute") && !j.at("custom_attribute").is_null())
        o.custom_attribute = j.at("custom_attribute").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null())
        o.deployment = j.at("deployment").get<std::string>();
    if (j.contains("game_version") && !j.at("game_version").is_null())
        o.game_version = j.at("game_version").get<std::string>();
    if (j.contains("image_version") && !j.at("image_version").is_null())
        o.image_version = j.at("image_version").get<std::string>();
    if (j.contains("ip") && !j.at("ip").is_null())
        o.ip = j.at("ip").get<std::string>();
    if (j.contains("is_override_game_version") && !j.at("is_override_game_version").is_null())
        o.is_override_game_version = j.at("is_override_game_version").get<bool>();
    if (j.contains("last_update") && !j.at("last_update").is_null())
        o.last_update = j.at("last_update").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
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
        o.region = j.at("region").get<std::string>();
    if (j.contains("session_id") && !j.at("session_id").is_null())
        o.session_id = j.at("session_id").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsGameServer const& o)
{
    j = nlohmann::json{};
    if (o.alternate_ips.has_value())
        j["alternate_ips"] = o.alternate_ips.value();
    if (o.custom_attribute.has_value())
        j["custom_attribute"] = o.custom_attribute.value();
    if (o.deployment.has_value())
        j["deployment"] = o.deployment.value();
    if (o.game_version.has_value())
        j["game_version"] = o.game_version.value();
    if (o.image_version.has_value())
        j["image_version"] = o.image_version.value();
    if (o.ip.has_value())
        j["ip"] = o.ip.value();
    if (o.is_override_game_version.has_value())
        j["is_override_game_version"] = o.is_override_game_version.value();
    if (o.last_update.has_value())
        j["last_update"] = o.last_update.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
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
    if (o.region.has_value())
        j["region"] = o.region.value();
    if (o.session_id.has_value())
        j["session_id"] = o.session_id.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
}
inline void from_json(nlohmann::json const& j, ModelsMatchingRule& o)
{
    if (j.contains("attribute") && !j.at("attribute").is_null())
        j.at("attribute").get_to(o.attribute);
    if (j.contains("criteria") && !j.at("criteria").is_null())
        j.at("criteria").get_to(o.criteria);
    if (j.contains("reference") && !j.at("reference").is_null())
        j.at("reference").get_to(o.reference);
}
inline void to_json(nlohmann::json& j, ModelsMatchingRule const& o)
{
    j = nlohmann::json{
        {"attribute", o.attribute},
        {"criteria", o.criteria},
        {"reference", o.reference}};
}
inline void from_json(nlohmann::json const& j, ModelsPartyMember& o)
{
    if (j.contains("extra_attributes") && !j.at("extra_attributes").is_null())
        o.extra_attributes = j.at("extra_attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsPartyMember const& o)
{
    j = nlohmann::json{
        {"user_id", o.user_id}};
    if (o.extra_attributes.has_value())
        j["extra_attributes"] = o.extra_attributes.value();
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
inline void from_json(nlohmann::json const& j, ModelsPartyTeam& o)
{
    if (j.contains("PartyID") && !j.at("PartyID").is_null())
        o.party_id = j.at("PartyID").get<std::string>();
    if (j.contains("UserIDs") && !j.at("UserIDs").is_null())
        o.user_i_ds = j.at("UserIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelsPartyTeam const& o)
{
    j = nlohmann::json{};
    if (o.party_id.has_value())
        j["PartyID"] = o.party_id.value();
    if (o.user_i_ds.has_value())
        j["UserIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ModelsPlayerData& o)
{
    if (j.contains("Attributes") && !j.at("Attributes").is_null())
        o.attributes = j.at("Attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("PartyID") && !j.at("PartyID").is_null())
        o.party_id = j.at("PartyID").get<std::string>();
    if (j.contains("PlatformID") && !j.at("PlatformID").is_null())
        o.platform_id = j.at("PlatformID").get<std::string>();
    if (j.contains("PlayerID") && !j.at("PlayerID").is_null())
        o.player_id = j.at("PlayerID").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsPlayerData const& o)
{
    j = nlohmann::json{};
    if (o.attributes.has_value())
        j["Attributes"] = o.attributes.value();
    if (o.party_id.has_value())
        j["PartyID"] = o.party_id.value();
    if (o.platform_id.has_value())
        j["PlatformID"] = o.platform_id.value();
    if (o.player_id.has_value())
        j["PlayerID"] = o.player_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsProposedProposal& o)
{
    if (j.contains("BackfillID") && !j.at("BackfillID").is_null())
        o.backfill_id = j.at("BackfillID").get<std::string>();
    if (j.contains("ProposalID") && !j.at("ProposalID").is_null())
        o.proposal_id = j.at("ProposalID").get<std::string>();
    if (j.contains("Status") && !j.at("Status").is_null())
        o.status = j.at("Status").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsProposedProposal const& o)
{
    j = nlohmann::json{};
    if (o.backfill_id.has_value())
        j["BackfillID"] = o.backfill_id.value();
    if (o.proposal_id.has_value())
        j["ProposalID"] = o.proposal_id.value();
    if (o.status.has_value())
        j["Status"] = o.status.value();
}
inline void from_json(nlohmann::json const& j, ModelsSessionConfig& o)
{
    if (j.contains("ClientVersion") && !j.at("ClientVersion").is_null())
        o.client_version = j.at("ClientVersion").get<std::string>();
    if (j.contains("Deployment") && !j.at("Deployment").is_null())
        o.deployment = j.at("Deployment").get<std::string>();
    if (j.contains("InactiveTimeout") && !j.at("InactiveTimeout").is_null())
        o.inactive_timeout = j.at("InactiveTimeout").get<int32_t>();
    if (j.contains("InviteTimeout") && !j.at("InviteTimeout").is_null())
        o.invite_timeout = j.at("InviteTimeout").get<int32_t>();
    if (j.contains("Joinability") && !j.at("Joinability").is_null())
        o.joinability = j.at("Joinability").get<std::string>();
    if (j.contains("MaxPlayers") && !j.at("MaxPlayers").is_null())
        o.max_players = j.at("MaxPlayers").get<int32_t>();
    if (j.contains("MinPlayers") && !j.at("MinPlayers").is_null())
        o.min_players = j.at("MinPlayers").get<int32_t>();
    if (j.contains("Name") && !j.at("Name").is_null())
        o.name = j.at("Name").get<std::string>();
    if (j.contains("Persistent") && !j.at("Persistent").is_null())
        o.persistent = j.at("Persistent").get<bool>();
    if (j.contains("RequestedRegions") && !j.at("RequestedRegions").is_null())
        o.requested_regions = j.at("RequestedRegions").get<std::vector<std::string>>();
    if (j.contains("Type") && !j.at("Type").is_null())
        o.type = j.at("Type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsSessionConfig const& o)
{
    j = nlohmann::json{};
    if (o.client_version.has_value())
        j["ClientVersion"] = o.client_version.value();
    if (o.deployment.has_value())
        j["Deployment"] = o.deployment.value();
    if (o.inactive_timeout.has_value())
        j["InactiveTimeout"] = o.inactive_timeout.value();
    if (o.invite_timeout.has_value())
        j["InviteTimeout"] = o.invite_timeout.value();
    if (o.joinability.has_value())
        j["Joinability"] = o.joinability.value();
    if (o.max_players.has_value())
        j["MaxPlayers"] = o.max_players.value();
    if (o.min_players.has_value())
        j["MinPlayers"] = o.min_players.value();
    if (o.name.has_value())
        j["Name"] = o.name.value();
    if (o.persistent.has_value())
        j["Persistent"] = o.persistent.value();
    if (o.requested_regions.has_value())
        j["RequestedRegions"] = o.requested_regions.value();
    if (o.type.has_value())
        j["Type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ModelsSessionConfiguration& o)
{
    if (j.contains("ClientVersion") && !j.at("ClientVersion").is_null())
        o.client_version = j.at("ClientVersion").get<std::string>();
    if (j.contains("Deployment") && !j.at("Deployment").is_null())
        o.deployment = j.at("Deployment").get<std::string>();
    if (j.contains("InactiveTimeout") && !j.at("InactiveTimeout").is_null())
        o.inactive_timeout = j.at("InactiveTimeout").get<int32_t>();
    if (j.contains("InviteTimeout") && !j.at("InviteTimeout").is_null())
        o.invite_timeout = j.at("InviteTimeout").get<int32_t>();
    if (j.contains("Joinability") && !j.at("Joinability").is_null())
        o.joinability = j.at("Joinability").get<std::string>();
    if (j.contains("MaxPlayers") && !j.at("MaxPlayers").is_null())
        o.max_players = j.at("MaxPlayers").get<int32_t>();
    if (j.contains("MinPlayers") && !j.at("MinPlayers").is_null())
        o.min_players = j.at("MinPlayers").get<int32_t>();
    if (j.contains("Persistent") && !j.at("Persistent").is_null())
        o.persistent = j.at("Persistent").get<bool>();
    if (j.contains("RequestedRegions") && !j.at("RequestedRegions").is_null())
        o.requested_regions = j.at("RequestedRegions").get<std::vector<std::string>>();
    if (j.contains("TextChat") && !j.at("TextChat").is_null())
        o.text_chat = j.at("TextChat").get<bool>();
    if (j.contains("Type") && !j.at("Type").is_null())
        o.type = j.at("Type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsSessionConfiguration const& o)
{
    j = nlohmann::json{};
    if (o.client_version.has_value())
        j["ClientVersion"] = o.client_version.value();
    if (o.deployment.has_value())
        j["Deployment"] = o.deployment.value();
    if (o.inactive_timeout.has_value())
        j["InactiveTimeout"] = o.inactive_timeout.value();
    if (o.invite_timeout.has_value())
        j["InviteTimeout"] = o.invite_timeout.value();
    if (o.joinability.has_value())
        j["Joinability"] = o.joinability.value();
    if (o.max_players.has_value())
        j["MaxPlayers"] = o.max_players.value();
    if (o.min_players.has_value())
        j["MinPlayers"] = o.min_players.value();
    if (o.persistent.has_value())
        j["Persistent"] = o.persistent.value();
    if (o.requested_regions.has_value())
        j["RequestedRegions"] = o.requested_regions.value();
    if (o.text_chat.has_value())
        j["TextChat"] = o.text_chat.value();
    if (o.type.has_value())
        j["Type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ModelsUser& o)
{
    if (j.contains("ID") && !j.at("ID").is_null())
        o.id = j.at("ID").get<std::string>();
    if (j.contains("PlatformID") && !j.at("PlatformID").is_null())
        o.platform_id = j.at("PlatformID").get<std::string>();
    if (j.contains("PlatformUserID") && !j.at("PlatformUserID").is_null())
        o.platform_user_id = j.at("PlatformUserID").get<std::string>();
    if (j.contains("Status") && !j.at("Status").is_null())
        o.status = j.at("Status").get<std::string>();
    if (j.contains("StatusV2") && !j.at("StatusV2").is_null())
        o.status_v2 = j.at("StatusV2").get<std::string>();
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null())
        o.updated_at = j.at("UpdatedAt").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsUser const& o)
{
    j = nlohmann::json{};
    if (o.id.has_value())
        j["ID"] = o.id.value();
    if (o.platform_id.has_value())
        j["PlatformID"] = o.platform_id.value();
    if (o.platform_user_id.has_value())
        j["PlatformUserID"] = o.platform_user_id.value();
    if (o.status.has_value())
        j["Status"] = o.status.value();
    if (o.status_v2.has_value())
        j["StatusV2"] = o.status_v2.value();
    if (o.updated_at.has_value())
        j["UpdatedAt"] = o.updated_at.value();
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
inline void from_json(nlohmann::json const& j, ApimodelsXRayAcquiringDsQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayAcquiringDsQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayAcquiringDsWaitTimeQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayAcquiringDsWaitTimeQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayCanceledMatchmakingTicketQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayCanceledMatchmakingTicketQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayCreatedMatchmakingTicketQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayCreatedMatchmakingTicketQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayExpiredMatchmakingTicketQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayExpiredMatchmakingTicketQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchLengthDurationQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchLengthDurationQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchMatchmakingQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchMatchmakingQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchMatchmakingTicketQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchMatchmakingTicketQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayTotalActiveSessionQueryResponse& o)
{
    if (j.contains("currentActiveSession") && !j.at("currentActiveSession").is_null())
        j.at("currentActiveSession").get_to(o.current_active_session);
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayTotalActiveSessionQueryResponse const& o)
{
    j = nlohmann::json{
        {"currentActiveSession", o.current_active_session},
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayTotalPlayerPersessionAVGQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayTotalPlayerPersessionAVGQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchPoolPodTickQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchPoolPodTickQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchPoolQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchPoolQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayTicketQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayTicketQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsDSInformation& o)
{
    if (j.contains("RequestedAt") && !j.at("RequestedAt").is_null())
        o.requested_at = j.at("RequestedAt").get<std::string>();
    if (j.contains("Server") && !j.at("Server").is_null())
        o.server = j.at("Server").get<models::ModelsGameServer>();
    if (j.contains("Status") && !j.at("Status").is_null())
        o.status = j.at("Status").get<std::string>();
    if (j.contains("StatusV2") && !j.at("StatusV2").is_null())
        o.status_v2 = j.at("StatusV2").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsDSInformation const& o)
{
    j = nlohmann::json{};
    if (o.requested_at.has_value())
        j["RequestedAt"] = o.requested_at.value();
    if (o.server.has_value())
        j["Server"] = o.server.value();
    if (o.status.has_value())
        j["Status"] = o.status.value();
    if (o.status_v2.has_value())
        j["StatusV2"] = o.status_v2.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayTicketObservabilityRequest& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("activeAllianceRule") && !j.at("activeAllianceRule").is_null())
        o.active_alliance_rule = j.at("activeAllianceRule").get<models::ModelsAllianceRule>();
    if (j.contains("activeMatchingRule") && !j.at("activeMatchingRule").is_null())
        o.active_matching_rule = j.at("activeMatchingRule").get<std::vector<models::ModelsMatchingRule>>();
    if (j.contains("function") && !j.at("function").is_null())
        o.function = j.at("function").get<std::string>();
    if (j.contains("gameMode") && !j.at("gameMode").is_null())
        j.at("gameMode").get_to(o.game_mode);
    if (j.contains("isBackfillMatch") && !j.at("isBackfillMatch").is_null())
        j.at("isBackfillMatch").get_to(o.is_backfill_match);
    if (j.contains("isRuleSetFlexed") && !j.at("isRuleSetFlexed").is_null())
        j.at("isRuleSetFlexed").get_to(o.is_rule_set_flexed);
    if (j.contains("iteration") && !j.at("iteration").is_null())
        o.iteration = j.at("iteration").get<int32_t>();
    if (j.contains("matchID") && !j.at("matchID").is_null())
        o.match_id = j.at("matchID").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("remainingPlayersPerTicket") && !j.at("remainingPlayersPerTicket").is_null())
        o.remaining_players_per_ticket = j.at("remainingPlayersPerTicket").get<std::vector<int32_t>>();
    if (j.contains("remainingTickets") && !j.at("remainingTickets").is_null())
        o.remaining_tickets = j.at("remainingTickets").get<int32_t>();
    if (j.contains("sessionTickID") && !j.at("sessionTickID").is_null())
        j.at("sessionTickID").get_to(o.session_tick_id);
    if (j.contains("tickID") && !j.at("tickID").is_null())
        j.at("tickID").get_to(o.tick_id);
    if (j.contains("ticketID") && !j.at("ticketID").is_null())
        j.at("ticketID").get_to(o.ticket_id);
    if (j.contains("timeToMatchSec") && !j.at("timeToMatchSec").is_null())
        o.time_to_match_sec = j.at("timeToMatchSec").get<double>();
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        j.at("timestamp").get_to(o.timestamp);
    if (j.contains("unbackfillReason") && !j.at("unbackfillReason").is_null())
        o.unbackfill_reason = j.at("unbackfillReason").get<std::string>();
    if (j.contains("unmatchReason") && !j.at("unmatchReason").is_null())
        o.unmatch_reason = j.at("unmatchReason").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelsXRayTicketObservabilityRequest const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"gameMode", o.game_mode},
        {"isBackfillMatch", o.is_backfill_match},
        {"isRuleSetFlexed", o.is_rule_set_flexed},
        {"namespace", o.namespace_},
        {"sessionTickID", o.session_tick_id},
        {"tickID", o.tick_id},
        {"ticketID", o.ticket_id},
        {"timestamp", o.timestamp}};
    if (o.active_alliance_rule.has_value())
        j["activeAllianceRule"] = o.active_alliance_rule.value();
    if (o.active_matching_rule.has_value())
        j["activeMatchingRule"] = o.active_matching_rule.value();
    if (o.function.has_value())
        j["function"] = o.function.value();
    if (o.iteration.has_value())
        j["iteration"] = o.iteration.value();
    if (o.match_id.has_value())
        j["matchID"] = o.match_id.value();
    if (o.remaining_players_per_ticket.has_value())
        j["remainingPlayersPerTicket"] = o.remaining_players_per_ticket.value();
    if (o.remaining_tickets.has_value())
        j["remainingTickets"] = o.remaining_tickets.value();
    if (o.time_to_match_sec.has_value())
        j["timeToMatchSec"] = o.time_to_match_sec.value();
    if (o.unbackfill_reason.has_value())
        j["unbackfillReason"] = o.unbackfill_reason.value();
    if (o.unmatch_reason.has_value())
        j["unmatchReason"] = o.unmatch_reason.value();
}
inline void from_json(nlohmann::json const& j, ModelsMatchingParty& o)
{
    if (j.contains("first_ticket_created_at") && !j.at("first_ticket_created_at").is_null())
        j.at("first_ticket_created_at").get_to(o.first_ticket_created_at);
    if (j.contains("party_attributes") && !j.at("party_attributes").is_null())
        o.party_attributes = j.at("party_attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("party_id") && !j.at("party_id").is_null())
        j.at("party_id").get_to(o.party_id);
    if (j.contains("party_members") && !j.at("party_members").is_null())
        j.at("party_members").get_to(o.party_members);
    if (j.contains("ticket_id") && !j.at("ticket_id").is_null())
        j.at("ticket_id").get_to(o.ticket_id);
}
inline void to_json(nlohmann::json& j, ModelsMatchingParty const& o)
{
    j = nlohmann::json{
        {"first_ticket_created_at", o.first_ticket_created_at},
        {"party_id", o.party_id},
        {"party_members", o.party_members},
        {"ticket_id", o.ticket_id}};
    if (o.party_attributes.has_value())
        j["party_attributes"] = o.party_attributes.value();
}
inline void from_json(nlohmann::json const& j, ModelsGameSessionTeam& o)
{
    if (j.contains("parties") && !j.at("parties").is_null())
        o.parties = j.at("parties").get<std::vector<models::ModelsPartyMembers>>();
    if (j.contains("teamID") && !j.at("teamID").is_null())
        o.team_id = j.at("teamID").get<std::string>();
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        o.user_i_ds = j.at("userIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelsGameSessionTeam const& o)
{
    j = nlohmann::json{};
    if (o.parties.has_value())
        j["parties"] = o.parties.value();
    if (o.team_id.has_value())
        j["teamID"] = o.team_id.value();
    if (o.user_i_ds.has_value())
        j["userIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ModelsTeam& o)
{
    if (j.contains("Parties") && !j.at("Parties").is_null())
        o.parties = j.at("Parties").get<std::vector<models::ModelsPartyTeam>>();
    if (j.contains("TeamID") && !j.at("TeamID").is_null())
        o.team_id = j.at("TeamID").get<std::string>();
    if (j.contains("UserIDs") && !j.at("UserIDs").is_null())
        o.user_i_ds = j.at("UserIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelsTeam const& o)
{
    j = nlohmann::json{};
    if (o.parties.has_value())
        j["Parties"] = o.parties.value();
    if (o.team_id.has_value())
        j["TeamID"] = o.team_id.value();
    if (o.user_i_ds.has_value())
        j["UserIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayTicketMatchesResult& o)
{
    if (j.contains("ActualTimeToMatch") && !j.at("ActualTimeToMatch").is_null())
        o.actual_time_to_match = j.at("ActualTimeToMatch").get<std::string>();
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("IsPivot") && !j.at("IsPivot").is_null())
        o.is_pivot = j.at("IsPivot").get<bool>();
    if (j.contains("Latencies") && !j.at("Latencies").is_null())
        o.latencies = j.at("Latencies").get<std::map<std::string, int64_t>>();
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        o.match_pool = j.at("MatchPool").get<std::string>();
    if (j.contains("MatchedAt") && !j.at("MatchedAt").is_null())
        o.matched_at = j.at("MatchedAt").get<std::string>();
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        o.namespace_ = j.at("Namespace").get<std::string>();
    if (j.contains("PartySessionID") && !j.at("PartySessionID").is_null())
        o.party_session_id = j.at("PartySessionID").get<std::string>();
    if (j.contains("Players") && !j.at("Players").is_null())
        o.players = j.at("Players").get<std::vector<models::ModelsPlayerData>>();
    if (j.contains("ProposedProposal") && !j.at("ProposedProposal").is_null())
        o.proposed_proposal = j.at("ProposedProposal").get<models::ModelsProposedProposal>();
    if (j.contains("RegionPreference") && !j.at("RegionPreference").is_null())
        o.region_preference = j.at("RegionPreference").get<std::vector<std::string>>();
    if (j.contains("TicketAttributes") && !j.at("TicketAttributes").is_null())
        o.ticket_attributes = j.at("TicketAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("TicketID") && !j.at("TicketID").is_null())
        o.ticket_id = j.at("TicketID").get<std::string>();
    if (j.contains("TimeToMatch") && !j.at("TimeToMatch").is_null())
        o.time_to_match = j.at("TimeToMatch").get<double>();
}
inline void to_json(nlohmann::json& j, ApimodelsXRayTicketMatchesResult const& o)
{
    j = nlohmann::json{};
    if (o.actual_time_to_match.has_value())
        j["ActualTimeToMatch"] = o.actual_time_to_match.value();
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.is_pivot.has_value())
        j["IsPivot"] = o.is_pivot.value();
    if (o.latencies.has_value())
        j["Latencies"] = o.latencies.value();
    if (o.match_pool.has_value())
        j["MatchPool"] = o.match_pool.value();
    if (o.matched_at.has_value())
        j["MatchedAt"] = o.matched_at.value();
    if (o.namespace_.has_value())
        j["Namespace"] = o.namespace_.value();
    if (o.party_session_id.has_value())
        j["PartySessionID"] = o.party_session_id.value();
    if (o.players.has_value())
        j["Players"] = o.players.value();
    if (o.proposed_proposal.has_value())
        j["ProposedProposal"] = o.proposed_proposal.value();
    if (o.region_preference.has_value())
        j["RegionPreference"] = o.region_preference.value();
    if (o.ticket_attributes.has_value())
        j["TicketAttributes"] = o.ticket_attributes.value();
    if (o.ticket_id.has_value())
        j["TicketID"] = o.ticket_id.value();
    if (o.time_to_match.has_value())
        j["TimeToMatch"] = o.time_to_match.value();
}
inline void from_json(nlohmann::json const& j, ModelsMatchTicket& o)
{
    if (j.contains("ActualTimeToMatch") && !j.at("ActualTimeToMatch").is_null())
        o.actual_time_to_match = j.at("ActualTimeToMatch").get<std::string>();
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("IsPivot") && !j.at("IsPivot").is_null())
        o.is_pivot = j.at("IsPivot").get<bool>();
    if (j.contains("Latencies") && !j.at("Latencies").is_null())
        o.latencies = j.at("Latencies").get<std::map<std::string, int64_t>>();
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        o.match_pool = j.at("MatchPool").get<std::string>();
    if (j.contains("MatchedAt") && !j.at("MatchedAt").is_null())
        o.matched_at = j.at("MatchedAt").get<std::string>();
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        o.namespace_ = j.at("Namespace").get<std::string>();
    if (j.contains("PartySessionID") && !j.at("PartySessionID").is_null())
        o.party_session_id = j.at("PartySessionID").get<std::string>();
    if (j.contains("Players") && !j.at("Players").is_null())
        o.players = j.at("Players").get<std::vector<models::ModelsPlayerData>>();
    if (j.contains("ProposedProposal") && !j.at("ProposedProposal").is_null())
        o.proposed_proposal = j.at("ProposedProposal").get<models::ModelsProposedProposal>();
    if (j.contains("RegionPreference") && !j.at("RegionPreference").is_null())
        o.region_preference = j.at("RegionPreference").get<std::vector<std::string>>();
    if (j.contains("TicketAttributes") && !j.at("TicketAttributes").is_null())
        o.ticket_attributes = j.at("TicketAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("TicketID") && !j.at("TicketID").is_null())
        o.ticket_id = j.at("TicketID").get<std::string>();
    if (j.contains("TimeToMatch") && !j.at("TimeToMatch").is_null())
        o.time_to_match = j.at("TimeToMatch").get<double>();
}
inline void to_json(nlohmann::json& j, ModelsMatchTicket const& o)
{
    j = nlohmann::json{};
    if (o.actual_time_to_match.has_value())
        j["ActualTimeToMatch"] = o.actual_time_to_match.value();
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.is_pivot.has_value())
        j["IsPivot"] = o.is_pivot.value();
    if (o.latencies.has_value())
        j["Latencies"] = o.latencies.value();
    if (o.match_pool.has_value())
        j["MatchPool"] = o.match_pool.value();
    if (o.matched_at.has_value())
        j["MatchedAt"] = o.matched_at.value();
    if (o.namespace_.has_value())
        j["Namespace"] = o.namespace_.value();
    if (o.party_session_id.has_value())
        j["PartySessionID"] = o.party_session_id.value();
    if (o.players.has_value())
        j["Players"] = o.players.value();
    if (o.proposed_proposal.has_value())
        j["ProposedProposal"] = o.proposed_proposal.value();
    if (o.region_preference.has_value())
        j["RegionPreference"] = o.region_preference.value();
    if (o.ticket_attributes.has_value())
        j["TicketAttributes"] = o.ticket_attributes.value();
    if (o.ticket_id.has_value())
        j["TicketID"] = o.ticket_id.value();
    if (o.time_to_match.has_value())
        j["TimeToMatch"] = o.time_to_match.value();
}
inline void from_json(nlohmann::json const& j, ModelsTicket& o)
{
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("Latencies") && !j.at("Latencies").is_null())
        o.latencies = j.at("Latencies").get<std::map<std::string, int64_t>>();
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        o.match_pool = j.at("MatchPool").get<std::string>();
    if (j.contains("MatchedAt") && !j.at("MatchedAt").is_null())
        o.matched_at = j.at("MatchedAt").get<std::string>();
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        o.namespace_ = j.at("Namespace").get<std::string>();
    if (j.contains("PartySessionID") && !j.at("PartySessionID").is_null())
        o.party_session_id = j.at("PartySessionID").get<std::string>();
    if (j.contains("Players") && !j.at("Players").is_null())
        o.players = j.at("Players").get<std::vector<models::ModelsPlayerData>>();
    if (j.contains("ProposedProposal") && !j.at("ProposedProposal").is_null())
        o.proposed_proposal = j.at("ProposedProposal").get<models::ModelsProposedProposal>();
    if (j.contains("TicketAttributes") && !j.at("TicketAttributes").is_null())
        o.ticket_attributes = j.at("TicketAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("TicketID") && !j.at("TicketID").is_null())
        o.ticket_id = j.at("TicketID").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsTicket const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.latencies.has_value())
        j["Latencies"] = o.latencies.value();
    if (o.match_pool.has_value())
        j["MatchPool"] = o.match_pool.value();
    if (o.matched_at.has_value())
        j["MatchedAt"] = o.matched_at.value();
    if (o.namespace_.has_value())
        j["Namespace"] = o.namespace_.value();
    if (o.party_session_id.has_value())
        j["PartySessionID"] = o.party_session_id.value();
    if (o.players.has_value())
        j["Players"] = o.players.value();
    if (o.proposed_proposal.has_value())
        j["ProposedProposal"] = o.proposed_proposal.value();
    if (o.ticket_attributes.has_value())
        j["TicketAttributes"] = o.ticket_attributes.value();
    if (o.ticket_id.has_value())
        j["TicketID"] = o.ticket_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsParty& o)
{
    if (j.contains("Attributes") && !j.at("Attributes").is_null())
        o.attributes = j.at("Attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("Code") && !j.at("Code").is_null())
        o.code = j.at("Code").get<std::string>();
    if (j.contains("Configuration") && !j.at("Configuration").is_null())
        o.configuration = j.at("Configuration").get<models::ModelsSessionConfiguration>();
    if (j.contains("ConfigurationName") && !j.at("ConfigurationName").is_null())
        o.configuration_name = j.at("ConfigurationName").get<std::string>();
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("CreatedBy") && !j.at("CreatedBy").is_null())
        o.created_by = j.at("CreatedBy").get<std::string>();
    if (j.contains("ExpiredAt") && !j.at("ExpiredAt").is_null())
        o.expired_at = j.at("ExpiredAt").get<std::string>();
    if (j.contains("ID") && !j.at("ID").is_null())
        o.id = j.at("ID").get<std::string>();
    if (j.contains("IsActive") && !j.at("IsActive").is_null())
        o.is_active = j.at("IsActive").get<bool>();
    if (j.contains("IsFull") && !j.at("IsFull").is_null())
        o.is_full = j.at("IsFull").get<bool>();
    if (j.contains("LeaderID") && !j.at("LeaderID").is_null())
        o.leader_id = j.at("LeaderID").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<models::ModelsUser>>();
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        o.namespace_ = j.at("Namespace").get<std::string>();
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null())
        o.updated_at = j.at("UpdatedAt").get<std::string>();
    if (j.contains("Version") && !j.at("Version").is_null())
        o.version = j.at("Version").get<int32_t>();
}
inline void to_json(nlohmann::json& j, ModelsParty const& o)
{
    j = nlohmann::json{};
    if (o.attributes.has_value())
        j["Attributes"] = o.attributes.value();
    if (o.code.has_value())
        j["Code"] = o.code.value();
    if (o.configuration.has_value())
        j["Configuration"] = o.configuration.value();
    if (o.configuration_name.has_value())
        j["ConfigurationName"] = o.configuration_name.value();
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.created_by.has_value())
        j["CreatedBy"] = o.created_by.value();
    if (o.expired_at.has_value())
        j["ExpiredAt"] = o.expired_at.value();
    if (o.id.has_value())
        j["ID"] = o.id.value();
    if (o.is_active.has_value())
        j["IsActive"] = o.is_active.value();
    if (o.is_full.has_value())
        j["IsFull"] = o.is_full.value();
    if (o.leader_id.has_value())
        j["LeaderID"] = o.leader_id.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
    if (o.namespace_.has_value())
        j["Namespace"] = o.namespace_.value();
    if (o.updated_at.has_value())
        j["UpdatedAt"] = o.updated_at.value();
    if (o.version.has_value())
        j["Version"] = o.version.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayBulkTicketObservabilityRequest& o)
{
    if (j.contains("ticketObservabilities") && !j.at("ticketObservabilities").is_null())
        j.at("ticketObservabilities").get_to(o.ticket_observabilities);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayBulkTicketObservabilityRequest const& o)
{
    j = nlohmann::json{
        {"ticketObservabilities", o.ticket_observabilities}};
}
inline void from_json(nlohmann::json const& j, ModelsMatchingAlly& o)
{
    if (j.contains("matching_parties") && !j.at("matching_parties").is_null())
        j.at("matching_parties").get_to(o.matching_parties);
}
inline void to_json(nlohmann::json& j, ModelsMatchingAlly const& o)
{
    j = nlohmann::json{
        {"matching_parties", o.matching_parties}};
}
inline void from_json(nlohmann::json const& j, ModelsGameSession& o)
{
    if (j.contains("Attributes") && !j.at("Attributes").is_null())
        o.attributes = j.at("Attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("BackfillTicketID") && !j.at("BackfillTicketID").is_null())
        o.backfill_ticket_id = j.at("BackfillTicketID").get<std::string>();
    if (j.contains("Code") && !j.at("Code").is_null())
        o.code = j.at("Code").get<std::string>();
    if (j.contains("Configuration") && !j.at("Configuration").is_null())
        o.configuration = j.at("Configuration").get<models::ModelsSessionConfig>();
    if (j.contains("ConfigurationName") && !j.at("ConfigurationName").is_null())
        o.configuration_name = j.at("ConfigurationName").get<std::string>();
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("CreatedBy") && !j.at("CreatedBy").is_null())
        o.created_by = j.at("CreatedBy").get<std::string>();
    if (j.contains("DSInformation") && !j.at("DSInformation").is_null())
        o.ds_information = j.at("DSInformation").get<models::ModelsDSInformation>();
    if (j.contains("GameMode") && !j.at("GameMode").is_null())
        o.game_mode = j.at("GameMode").get<std::string>();
    if (j.contains("ID") && !j.at("ID").is_null())
        o.id = j.at("ID").get<std::string>();
    if (j.contains("IsFull") && !j.at("IsFull").is_null())
        o.is_full = j.at("IsFull").get<bool>();
    if (j.contains("LeaderID") && !j.at("LeaderID").is_null())
        o.leader_id = j.at("LeaderID").get<std::string>();
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        o.match_pool = j.at("MatchPool").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<models::ModelsUser>>();
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        o.namespace_ = j.at("Namespace").get<std::string>();
    if (j.contains("ProcessingTime") && !j.at("ProcessingTime").is_null())
        o.processing_time = j.at("ProcessingTime").get<int64_t>();
    if (j.contains("Teams") && !j.at("Teams").is_null())
        o.teams = j.at("Teams").get<std::vector<models::ModelsGameSessionTeam>>();
    if (j.contains("TicketIDs") && !j.at("TicketIDs").is_null())
        o.ticket_i_ds = j.at("TicketIDs").get<std::vector<std::string>>();
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null())
        o.updated_at = j.at("UpdatedAt").get<std::string>();
    if (j.contains("Version") && !j.at("Version").is_null())
        o.version = j.at("Version").get<int32_t>();
    if (j.contains("isActive") && !j.at("isActive").is_null())
        o.is_active = j.at("isActive").get<bool>();
}
inline void to_json(nlohmann::json& j, ModelsGameSession const& o)
{
    j = nlohmann::json{};
    if (o.attributes.has_value())
        j["Attributes"] = o.attributes.value();
    if (o.backfill_ticket_id.has_value())
        j["BackfillTicketID"] = o.backfill_ticket_id.value();
    if (o.code.has_value())
        j["Code"] = o.code.value();
    if (o.configuration.has_value())
        j["Configuration"] = o.configuration.value();
    if (o.configuration_name.has_value())
        j["ConfigurationName"] = o.configuration_name.value();
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.created_by.has_value())
        j["CreatedBy"] = o.created_by.value();
    if (o.ds_information.has_value())
        j["DSInformation"] = o.ds_information.value();
    if (o.game_mode.has_value())
        j["GameMode"] = o.game_mode.value();
    if (o.id.has_value())
        j["ID"] = o.id.value();
    if (o.is_full.has_value())
        j["IsFull"] = o.is_full.value();
    if (o.leader_id.has_value())
        j["LeaderID"] = o.leader_id.value();
    if (o.match_pool.has_value())
        j["MatchPool"] = o.match_pool.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
    if (o.namespace_.has_value())
        j["Namespace"] = o.namespace_.value();
    if (o.processing_time.has_value())
        j["ProcessingTime"] = o.processing_time.value();
    if (o.teams.has_value())
        j["Teams"] = o.teams.value();
    if (o.ticket_i_ds.has_value())
        j["TicketIDs"] = o.ticket_i_ds.value();
    if (o.updated_at.has_value())
        j["UpdatedAt"] = o.updated_at.value();
    if (o.version.has_value())
        j["Version"] = o.version.value();
    if (o.is_active.has_value())
        j["isActive"] = o.is_active.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchesQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchesQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsMatch& o)
{
    if (j.contains("Backfill") && !j.at("Backfill").is_null())
        o.backfill = j.at("Backfill").get<bool>();
    if (j.contains("ClientVersion") && !j.at("ClientVersion").is_null())
        o.client_version = j.at("ClientVersion").get<std::string>();
    if (j.contains("MatchAttributes") && !j.at("MatchAttributes").is_null())
        o.match_attributes = j.at("MatchAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("PivotID") && !j.at("PivotID").is_null())
        o.pivot_id = j.at("PivotID").get<std::string>();
    if (j.contains("RegionPreference") && !j.at("RegionPreference").is_null())
        o.region_preference = j.at("RegionPreference").get<std::vector<std::string>>();
    if (j.contains("ServerName") && !j.at("ServerName").is_null())
        o.server_name = j.at("ServerName").get<std::string>();
    if (j.contains("Teams") && !j.at("Teams").is_null())
        o.teams = j.at("Teams").get<std::vector<models::ModelsTeam>>();
    if (j.contains("Tickets") && !j.at("Tickets").is_null())
        o.tickets = j.at("Tickets").get<std::vector<models::ModelsMatchTicket>>();
    if (j.contains("Timestamp") && !j.at("Timestamp").is_null())
        o.timestamp = j.at("Timestamp").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsMatch const& o)
{
    j = nlohmann::json{};
    if (o.backfill.has_value())
        j["Backfill"] = o.backfill.value();
    if (o.client_version.has_value())
        j["ClientVersion"] = o.client_version.value();
    if (o.match_attributes.has_value())
        j["MatchAttributes"] = o.match_attributes.value();
    if (o.pivot_id.has_value())
        j["PivotID"] = o.pivot_id.value();
    if (o.region_preference.has_value())
        j["RegionPreference"] = o.region_preference.value();
    if (o.server_name.has_value())
        j["ServerName"] = o.server_name.value();
    if (o.teams.has_value())
        j["Teams"] = o.teams.value();
    if (o.tickets.has_value())
        j["Tickets"] = o.tickets.value();
    if (o.timestamp.has_value())
        j["Timestamp"] = o.timestamp.value();
}
inline void from_json(nlohmann::json const& j, ModelsBackfillProposal& o)
{
    if (j.contains("AddedTickets") && !j.at("AddedTickets").is_null())
        o.added_tickets = j.at("AddedTickets").get<std::vector<models::ModelsTicket>>();
    if (j.contains("BackfillTicketID") && !j.at("BackfillTicketID").is_null())
        o.backfill_ticket_id = j.at("BackfillTicketID").get<std::string>();
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        o.match_pool = j.at("MatchPool").get<std::string>();
    if (j.contains("MatchSessionID") && !j.at("MatchSessionID").is_null())
        o.match_session_id = j.at("MatchSessionID").get<std::string>();
    if (j.contains("ProposalID") && !j.at("ProposalID").is_null())
        o.proposal_id = j.at("ProposalID").get<std::string>();
    if (j.contains("ProposedTeams") && !j.at("ProposedTeams").is_null())
        o.proposed_teams = j.at("ProposedTeams").get<std::vector<models::ModelsTeam>>();
}
inline void to_json(nlohmann::json& j, ModelsBackfillProposal const& o)
{
    j = nlohmann::json{};
    if (o.added_tickets.has_value())
        j["AddedTickets"] = o.added_tickets.value();
    if (o.backfill_ticket_id.has_value())
        j["BackfillTicketID"] = o.backfill_ticket_id.value();
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["MatchPool"] = o.match_pool.value();
    if (o.match_session_id.has_value())
        j["MatchSessionID"] = o.match_session_id.value();
    if (o.proposal_id.has_value())
        j["ProposalID"] = o.proposal_id.value();
    if (o.proposed_teams.has_value())
        j["ProposedTeams"] = o.proposed_teams.value();
}
inline void from_json(nlohmann::json const& j, ModelsTicketStatus& o)
{
    if (j.contains("matched") && !j.at("matched").is_null())
        j.at("matched").get_to(o.matched);
    if (j.contains("ticket") && !j.at("ticket").is_null())
        j.at("ticket").get_to(o.ticket);
}
inline void to_json(nlohmann::json& j, ModelsTicketStatus const& o)
{
    j = nlohmann::json{
        {"matched", o.matched},
        {"ticket", o.ticket}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPartyHistory& o)
{
    if (j.contains("eventName") && !j.at("eventName").is_null())
        j.at("eventName").get_to(o.event_name);
    if (j.contains("payload") && !j.at("payload").is_null())
        j.at("payload").get_to(o.payload);
    if (j.contains("requesterClientID") && !j.at("requesterClientID").is_null())
        o.requester_client_id = j.at("requesterClientID").get<std::string>();
    if (j.contains("requesterUserID") && !j.at("requesterUserID").is_null())
        o.requester_user_id = j.at("requesterUserID").get<std::string>();
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        j.at("timestamp").get_to(o.timestamp);
}
inline void to_json(nlohmann::json& j, ApimodelsPartyHistory const& o)
{
    j = nlohmann::json{
        {"eventName", o.event_name},
        {"payload", o.payload},
        {"timestamp", o.timestamp}};
    if (o.requester_client_id.has_value())
        j["requesterClientID"] = o.requester_client_id.value();
    if (o.requester_user_id.has_value())
        j["requesterUserID"] = o.requester_user_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsMatchmakingResult& o)
{
    if (j.contains("channel") && !j.at("channel").is_null())
        o.channel = j.at("channel").get<std::string>();
    if (j.contains("client_version") && !j.at("client_version").is_null())
        o.client_version = j.at("client_version").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null())
        o.deployment = j.at("deployment").get<std::string>();
    if (j.contains("error_code") && !j.at("error_code").is_null())
        o.error_code = j.at("error_code").get<int32_t>();
    if (j.contains("error_message") && !j.at("error_message").is_null())
        o.error_message = j.at("error_message").get<std::string>();
    if (j.contains("game_mode") && !j.at("game_mode").is_null())
        o.game_mode = j.at("game_mode").get<std::string>();
    if (j.contains("joinable") && !j.at("joinable").is_null())
        o.joinable = j.at("joinable").get<bool>();
    if (j.contains("match_id") && !j.at("match_id").is_null())
        j.at("match_id").get_to(o.match_id);
    if (j.contains("match_session_id") && !j.at("match_session_id").is_null())
        o.match_session_id = j.at("match_session_id").get<std::string>();
    if (j.contains("matching_allies") && !j.at("matching_allies").is_null())
        j.at("matching_allies").get_to(o.matching_allies);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("party_attributes") && !j.at("party_attributes").is_null())
        o.party_attributes = j.at("party_attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("party_id") && !j.at("party_id").is_null())
        o.party_id = j.at("party_id").get<std::string>();
    if (j.contains("queued_at") && !j.at("queued_at").is_null())
        j.at("queued_at").get_to(o.queued_at);
    if (j.contains("region") && !j.at("region").is_null())
        o.region = j.at("region").get<std::string>();
    if (j.contains("server_name") && !j.at("server_name").is_null())
        o.server_name = j.at("server_name").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("ticket_id") && !j.at("ticket_id").is_null())
        j.at("ticket_id").get_to(o.ticket_id);
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsMatchmakingResult const& o)
{
    j = nlohmann::json{
        {"match_id", o.match_id},
        {"matching_allies", o.matching_allies},
        {"queued_at", o.queued_at},
        {"ticket_id", o.ticket_id},
        {"updated_at", o.updated_at}};
    if (o.channel.has_value())
        j["channel"] = o.channel.value();
    if (o.client_version.has_value())
        j["client_version"] = o.client_version.value();
    if (o.deployment.has_value())
        j["deployment"] = o.deployment.value();
    if (o.error_code.has_value())
        j["error_code"] = o.error_code.value();
    if (o.error_message.has_value())
        j["error_message"] = o.error_message.value();
    if (o.game_mode.has_value())
        j["game_mode"] = o.game_mode.value();
    if (o.joinable.has_value())
        j["joinable"] = o.joinable.value();
    if (o.match_session_id.has_value())
        j["match_session_id"] = o.match_session_id.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.party_attributes.has_value())
        j["party_attributes"] = o.party_attributes.value();
    if (o.party_id.has_value())
        j["party_id"] = o.party_id.value();
    if (o.region.has_value())
        j["region"] = o.region.value();
    if (o.server_name.has_value())
        j["server_name"] = o.server_name.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsHistory& o)
{
    if (j.contains("eventName") && !j.at("eventName").is_null())
        j.at("eventName").get_to(o.event_name);
    if (j.contains("payload") && !j.at("payload").is_null())
        j.at("payload").get_to(o.payload);
    if (j.contains("requesterClientID") && !j.at("requesterClientID").is_null())
        o.requester_client_id = j.at("requesterClientID").get<std::string>();
    if (j.contains("requesterUserID") && !j.at("requesterUserID").is_null())
        o.requester_user_id = j.at("requesterUserID").get<std::string>();
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        j.at("timestamp").get_to(o.timestamp);
}
inline void to_json(nlohmann::json& j, ApimodelsHistory const& o)
{
    j = nlohmann::json{
        {"eventName", o.event_name},
        {"payload", o.payload},
        {"timestamp", o.timestamp}};
    if (o.requester_client_id.has_value())
        j["requesterClientID"] = o.requester_client_id.value();
    if (o.requester_user_id.has_value())
        j["requesterUserID"] = o.requester_user_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsEventMatchHistory& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("match") && !j.at("match").is_null())
        o.match = j.at("match").get<models::ModelsMatch>();
    if (j.contains("matchID") && !j.at("matchID").is_null())
        j.at("matchID").get_to(o.match_id);
    if (j.contains("matchpool") && !j.at("matchpool").is_null())
        j.at("matchpool").get_to(o.matchpool);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("podName") && !j.at("podName").is_null())
        j.at("podName").get_to(o.pod_name);
    if (j.contains("ruleSet") && !j.at("ruleSet").is_null())
        o.rule_set = j.at("ruleSet").get<std::string>();
    if (j.contains("tickID") && !j.at("tickID").is_null())
        o.tick_id = j.at("tickID").get<std::string>();
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        j.at("timestamp").get_to(o.timestamp);
}
inline void to_json(nlohmann::json& j, ApimodelsEventMatchHistory const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"matchID", o.match_id},
        {"matchpool", o.matchpool},
        {"namespace", o.namespace_},
        {"podName", o.pod_name},
        {"timestamp", o.timestamp}};
    if (o.match.has_value())
        j["match"] = o.match.value();
    if (o.rule_set.has_value())
        j["ruleSet"] = o.rule_set.value();
    if (o.tick_id.has_value())
        j["tickID"] = o.tick_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsBackfillTicket& o)
{
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        o.match_pool = j.at("MatchPool").get<std::string>();
    if (j.contains("MatchSessionID") && !j.at("MatchSessionID").is_null())
        o.match_session_id = j.at("MatchSessionID").get<std::string>();
    if (j.contains("MatchSessionVersion") && !j.at("MatchSessionVersion").is_null())
        o.match_session_version = j.at("MatchSessionVersion").get<int32_t>();
    if (j.contains("PartialMatch") && !j.at("PartialMatch").is_null())
        o.partial_match = j.at("PartialMatch").get<models::ModelsMatch>();
    if (j.contains("TicketID") && !j.at("TicketID").is_null())
        o.ticket_id = j.at("TicketID").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsBackfillTicket const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.match_pool.has_value())
        j["MatchPool"] = o.match_pool.value();
    if (o.match_session_id.has_value())
        j["MatchSessionID"] = o.match_session_id.value();
    if (o.match_session_version.has_value())
        j["MatchSessionVersion"] = o.match_session_version.value();
    if (o.partial_match.has_value())
        j["PartialMatch"] = o.partial_match.value();
    if (o.ticket_id.has_value())
        j["TicketID"] = o.ticket_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchPoolPodTickTicketResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchPoolPodTickTicketResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsPartyDetail& o)
{
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("histories") && !j.at("histories").is_null())
        j.at("histories").get_to(o.histories);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("last_data") && !j.at("last_data").is_null())
        j.at("last_data").get_to(o.last_data);
    if (j.contains("leader_id") && !j.at("leader_id").is_null())
        j.at("leader_id").get_to(o.leader_id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("partySessionID") && !j.at("partySessionID").is_null())
        j.at("partySessionID").get_to(o.party_session_id);
    if (j.contains("session_template") && !j.at("session_template").is_null())
        j.at("session_template").get_to(o.session_template);
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelsPartyDetail const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"histories", o.histories},
        {"joinability", o.joinability},
        {"last_data", o.last_data},
        {"leader_id", o.leader_id},
        {"namespace", o.namespace_},
        {"partySessionID", o.party_session_id},
        {"session_template", o.session_template},
        {"updated_at", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ModelsTicketData& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("activeAllianceRule") && !j.at("activeAllianceRule").is_null())
        o.active_alliance_rule = j.at("activeAllianceRule").get<models::ModelsAllianceRule>();
    if (j.contains("activeMatchingRule") && !j.at("activeMatchingRule").is_null())
        o.active_matching_rule = j.at("activeMatchingRule").get<std::vector<models::ModelsMatchingRule>>();
    if (j.contains("elapsedTime") && !j.at("elapsedTime").is_null())
        o.elapsed_time = j.at("elapsedTime").get<double>();
    if (j.contains("function") && !j.at("function").is_null())
        o.function = j.at("function").get<std::string>();
    if (j.contains("gameMode") && !j.at("gameMode").is_null())
        j.at("gameMode").get_to(o.game_mode);
    if (j.contains("isBackfillMatch") && !j.at("isBackfillMatch").is_null())
        j.at("isBackfillMatch").get_to(o.is_backfill_match);
    if (j.contains("isPivot") && !j.at("isPivot").is_null())
        j.at("isPivot").get_to(o.is_pivot);
    if (j.contains("isRuleSetFlexed") && !j.at("isRuleSetFlexed").is_null())
        j.at("isRuleSetFlexed").get_to(o.is_rule_set_flexed);
    if (j.contains("iteration") && !j.at("iteration").is_null())
        o.iteration = j.at("iteration").get<int32_t>();
    if (j.contains("matchID") && !j.at("matchID").is_null())
        o.match_id = j.at("matchID").get<std::string>();
    if (j.contains("matchedRegion") && !j.at("matchedRegion").is_null())
        j.at("matchedRegion").get_to(o.matched_region);
    if (j.contains("memberAttributes") && !j.at("memberAttributes").is_null())
        j.at("memberAttributes").get_to(o.member_attributes);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("partyID") && !j.at("partyID").is_null())
        j.at("partyID").get_to(o.party_id);
    if (j.contains("podName") && !j.at("podName").is_null())
        j.at("podName").get_to(o.pod_name);
    if (j.contains("remainingPlayersPerTicket") && !j.at("remainingPlayersPerTicket").is_null())
        o.remaining_players_per_ticket = j.at("remainingPlayersPerTicket").get<std::vector<int32_t>>();
    if (j.contains("remainingTickets") && !j.at("remainingTickets").is_null())
        o.remaining_tickets = j.at("remainingTickets").get<int32_t>();
    if (j.contains("session") && !j.at("session").is_null())
        o.session = j.at("session").get<models::ModelsMatchmakingResult>();
    if (j.contains("sessionTickID") && !j.at("sessionTickID").is_null())
        j.at("sessionTickID").get_to(o.session_tick_id);
    if (j.contains("tickID") && !j.at("tickID").is_null())
        j.at("tickID").get_to(o.tick_id);
    if (j.contains("timeToMatchSec") && !j.at("timeToMatchSec").is_null())
        o.time_to_match_sec = j.at("timeToMatchSec").get<double>();
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        j.at("timestamp").get_to(o.timestamp);
    if (j.contains("totalPlayers") && !j.at("totalPlayers").is_null())
        j.at("totalPlayers").get_to(o.total_players);
    if (j.contains("unbackfillReason") && !j.at("unbackfillReason").is_null())
        o.unbackfill_reason = j.at("unbackfillReason").get<std::string>();
    if (j.contains("unmatchReason") && !j.at("unmatchReason").is_null())
        o.unmatch_reason = j.at("unmatchReason").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsTicketData const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"gameMode", o.game_mode},
        {"isBackfillMatch", o.is_backfill_match},
        {"isPivot", o.is_pivot},
        {"isRuleSetFlexed", o.is_rule_set_flexed},
        {"matchedRegion", o.matched_region},
        {"memberAttributes", o.member_attributes},
        {"namespace", o.namespace_},
        {"partyID", o.party_id},
        {"podName", o.pod_name},
        {"sessionTickID", o.session_tick_id},
        {"tickID", o.tick_id},
        {"timestamp", o.timestamp},
        {"totalPlayers", o.total_players}};
    if (o.active_alliance_rule.has_value())
        j["activeAllianceRule"] = o.active_alliance_rule.value();
    if (o.active_matching_rule.has_value())
        j["activeMatchingRule"] = o.active_matching_rule.value();
    if (o.elapsed_time.has_value())
        j["elapsedTime"] = o.elapsed_time.value();
    if (o.function.has_value())
        j["function"] = o.function.value();
    if (o.iteration.has_value())
        j["iteration"] = o.iteration.value();
    if (o.match_id.has_value())
        j["matchID"] = o.match_id.value();
    if (o.remaining_players_per_ticket.has_value())
        j["remainingPlayersPerTicket"] = o.remaining_players_per_ticket.value();
    if (o.remaining_tickets.has_value())
        j["remainingTickets"] = o.remaining_tickets.value();
    if (o.session.has_value())
        j["session"] = o.session.value();
    if (o.time_to_match_sec.has_value())
        j["timeToMatchSec"] = o.time_to_match_sec.value();
    if (o.unbackfill_reason.has_value())
        j["unbackfillReason"] = o.unbackfill_reason.value();
    if (o.unmatch_reason.has_value())
        j["unmatchReason"] = o.unmatch_reason.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsGameSessionDetail& o)
{
    if (j.contains("active") && !j.at("active").is_null())
        j.at("active").get_to(o.active);
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("ds_status_v2") && !j.at("ds_status_v2").is_null())
        j.at("ds_status_v2").get_to(o.ds_status_v2);
    if (j.contains("ended") && !j.at("ended").is_null())
        j.at("ended").get_to(o.ended);
    if (j.contains("histories") && !j.at("histories").is_null())
        j.at("histories").get_to(o.histories);
    if (j.contains("joinability") && !j.at("joinability").is_null())
        j.at("joinability").get_to(o.joinability);
    if (j.contains("last_data") && !j.at("last_data").is_null())
        j.at("last_data").get_to(o.last_data);
    if (j.contains("match_pool") && !j.at("match_pool").is_null())
        j.at("match_pool").get_to(o.match_pool);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("persistent") && !j.at("persistent").is_null())
        j.at("persistent").get_to(o.persistent);
    if (j.contains("pod_name") && !j.at("pod_name").is_null())
        j.at("pod_name").get_to(o.pod_name);
    if (j.contains("sessionID") && !j.at("sessionID").is_null())
        j.at("sessionID").get_to(o.session_id);
    if (j.contains("session_template") && !j.at("session_template").is_null())
        j.at("session_template").get_to(o.session_template);
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ApimodelsGameSessionDetail const& o)
{
    j = nlohmann::json{
        {"active", o.active},
        {"created_at", o.created_at},
        {"ds_status_v2", o.ds_status_v2},
        {"ended", o.ended},
        {"histories", o.histories},
        {"joinability", o.joinability},
        {"last_data", o.last_data},
        {"match_pool", o.match_pool},
        {"namespace", o.namespace_},
        {"persistent", o.persistent},
        {"pod_name", o.pod_name},
        {"sessionID", o.session_id},
        {"session_template", o.session_template},
        {"updated_at", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchHistorQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchHistorQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchPoolPodTickMatchResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchPoolPodTickMatchResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchTicketHistory& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("match") && !j.at("match").is_null())
        o.match = j.at("match").get<models::ApimodelsEventMatchHistory>();
    if (j.contains("ticket") && !j.at("ticket").is_null())
        o.ticket = j.at("ticket").get<models::ModelsTicket>();
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        j.at("timestamp").get_to(o.timestamp);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchTicketHistory const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"timestamp", o.timestamp}};
    if (o.match.has_value())
        j["match"] = o.match.value();
    if (o.ticket.has_value())
        j["ticket"] = o.ticket.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsMatchmakingHistory& o)
{
    if (j.contains("backfillProposal") && !j.at("backfillProposal").is_null())
        o.backfill_proposal = j.at("backfillProposal").get<models::ModelsBackfillProposal>();
    if (j.contains("backfillTicket") && !j.at("backfillTicket").is_null())
        o.backfill_ticket = j.at("backfillTicket").get<models::ModelsBackfillTicket>();
    if (j.contains("eventName") && !j.at("eventName").is_null())
        o.event_name = j.at("eventName").get<std::string>();
    if (j.contains("requestedUserID") && !j.at("requestedUserID").is_null())
        o.requested_user_id = j.at("requestedUserID").get<std::string>();
    if (j.contains("ticket") && !j.at("ticket").is_null())
        o.ticket = j.at("ticket").get<models::ModelsTicket>();
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        o.timestamp = j.at("timestamp").get<std::string>();
    if (j.contains("unbackfillReason") && !j.at("unbackfillReason").is_null())
        o.unbackfill_reason = j.at("unbackfillReason").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelsMatchmakingHistory const& o)
{
    j = nlohmann::json{};
    if (o.backfill_proposal.has_value())
        j["backfillProposal"] = o.backfill_proposal.value();
    if (o.backfill_ticket.has_value())
        j["backfillTicket"] = o.backfill_ticket.value();
    if (o.event_name.has_value())
        j["eventName"] = o.event_name.value();
    if (o.requested_user_id.has_value())
        j["requestedUserID"] = o.requested_user_id.value();
    if (o.ticket.has_value())
        j["ticket"] = o.ticket.value();
    if (o.timestamp.has_value())
        j["timestamp"] = o.timestamp.value();
    if (o.unbackfill_reason.has_value())
        j["unbackfillReason"] = o.unbackfill_reason.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsPartyDetailQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsPartyDetailQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsTicketObservability& o)
{
    if (j.contains("ticket") && !j.at("ticket").is_null())
        j.at("ticket").get_to(o.ticket);
}
inline void to_json(nlohmann::json& j, ModelsTicketObservability const& o)
{
    j = nlohmann::json{
        {"ticket", o.ticket}};
}
inline void from_json(nlohmann::json const& j, ApimodelsGameSessionDetailQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsGameSessionDetailQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsXRayMatchTicketHistoryQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ApimodelsXRayMatchTicketHistoryQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ApimodelsMatchmakingDetail& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<std::string>();
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        o.expired_at = j.at("expiredAt").get<std::string>();
    if (j.contains("gameSessionID") && !j.at("gameSessionID").is_null())
        o.game_session_id = j.at("gameSessionID").get<std::string>();
    if (j.contains("histories") && !j.at("histories").is_null())
        o.histories = j.at("histories").get<std::vector<models::ApimodelsMatchmakingHistory>>();
    if (j.contains("matchPool") && !j.at("matchPool").is_null())
        o.match_pool = j.at("matchPool").get<std::string>();
    if (j.contains("matchRule") && !j.at("matchRule").is_null())
        o.match_rule = j.at("matchRule").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("partySessionID") && !j.at("partySessionID").is_null())
        o.party_session_id = j.at("partySessionID").get<std::string>();
    if (j.contains("ruleSet") && !j.at("ruleSet").is_null())
        o.rule_set = j.at("ruleSet").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("ticketID") && !j.at("ticketID").is_null())
        o.ticket_id = j.at("ticketID").get<std::string>();
}
inline void to_json(nlohmann::json& j, ApimodelsMatchmakingDetail const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.expired_at.has_value())
        j["expiredAt"] = o.expired_at.value();
    if (o.game_session_id.has_value())
        j["gameSessionID"] = o.game_session_id.value();
    if (o.histories.has_value())
        j["histories"] = o.histories.value();
    if (o.match_pool.has_value())
        j["matchPool"] = o.match_pool.value();
    if (o.match_rule.has_value())
        j["matchRule"] = o.match_rule.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.party_session_id.has_value())
        j["partySessionID"] = o.party_session_id.value();
    if (o.rule_set.has_value())
        j["ruleSet"] = o.rule_set.value();
    if (o.ticket_id.has_value())
        j["ticketID"] = o.ticket_id.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsTicketObservabilityDetail& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        j.at("expiredAt").get_to(o.expired_at);
    if (j.contains("game_mode") && !j.at("game_mode").is_null())
        j.at("game_mode").get_to(o.game_mode);
    if (j.contains("history") && !j.at("history").is_null())
        o.history = j.at("history").get<std::vector<models::ApimodelsTicketObservabilityHistory>>();
    if (j.contains("lastData") && !j.at("lastData").is_null())
        o.last_data = j.at("lastData").get<models::ModelsTicketObservability>();
    if (j.contains("matchId") && !j.at("matchId").is_null())
        j.at("matchId").get_to(o.match_id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("party_id") && !j.at("party_id").is_null())
        j.at("party_id").get_to(o.party_id);
    if (j.contains("regions") && !j.at("regions").is_null())
        j.at("regions").get_to(o.regions);
    if (j.contains("remainingPlayersPerTicket") && !j.at("remainingPlayersPerTicket").is_null())
        o.remaining_players_per_ticket = j.at("remainingPlayersPerTicket").get<std::vector<int32_t>>();
    if (j.contains("remainingTickets") && !j.at("remainingTickets").is_null())
        j.at("remainingTickets").get_to(o.remaining_tickets);
    if (j.contains("requestedRegion") && !j.at("requestedRegion").is_null())
        o.requested_region = j.at("requestedRegion").get<std::vector<std::string>>();
    if (j.contains("ruleSet") && !j.at("ruleSet").is_null())
        o.rule_set = j.at("ruleSet").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("ticket") && !j.at("ticket").is_null())
        o.ticket = j.at("ticket").get<models::ModelsTicket>();
    if (j.contains("ticket_id") && !j.at("ticket_id").is_null())
        j.at("ticket_id").get_to(o.ticket_id);
    if (j.contains("timeToMatchSec") && !j.at("timeToMatchSec").is_null())
        o.time_to_match_sec = j.at("timeToMatchSec").get<double>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        o.user_i_ds = j.at("userIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ApimodelsTicketObservabilityDetail const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"createdAt", o.created_at},
        {"expiredAt", o.expired_at},
        {"game_mode", o.game_mode},
        {"matchId", o.match_id},
        {"namespace", o.namespace_},
        {"party_id", o.party_id},
        {"regions", o.regions},
        {"remainingTickets", o.remaining_tickets},
        {"ticket_id", o.ticket_id},
        {"updatedAt", o.updated_at}};
    if (o.history.has_value())
        j["history"] = o.history.value();
    if (o.last_data.has_value())
        j["lastData"] = o.last_data.value();
    if (o.remaining_players_per_ticket.has_value())
        j["remainingPlayersPerTicket"] = o.remaining_players_per_ticket.value();
    if (o.requested_region.has_value())
        j["requestedRegion"] = o.requested_region.value();
    if (o.rule_set.has_value())
        j["ruleSet"] = o.rule_set.value();
    if (o.ticket.has_value())
        j["ticket"] = o.ticket.value();
    if (o.time_to_match_sec.has_value())
        j["timeToMatchSec"] = o.time_to_match_sec.value();
    if (o.user_i_ds.has_value())
        j["userIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ApimodelsMatchmakingDetailQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsMatchmakingDetailQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ApimodelsTicketDetailQueryResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ApimodelsTicketDetailQueryResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}

} // namespace accelbyte::session_history::models

#endif // !ACCELBYTE_SESSION_HISTORY_MODELS_H_