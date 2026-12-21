// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

#ifndef ACCELBYTE_SDK_DSHUB_DSHUB_WS_SERVICE_H_
#define ACCELBYTE_SDK_DSHUB_DSHUB_WS_SERVICE_H_

// STL
#include <mutex>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>

// Third-party
#include <nlohmann/json.hpp>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IAccelByteInstance.h"
#include "accelbyte/SDK/Interfaces/IWebSocketConnection.h"
#include "accelbyte/SDK/Types/Expected.h"
#include "accelbyte/SDK/Types/WsError.h"
#include "accelbyte/SDK/WsUtil/AwesomeFormat.h"
#include "accelbyte/SDK/WsUtil/EventBus.h"
#include "accelbyte/SDK/WsUtil/LenientJson.h"

// Service message types (wire constants + message structs)
#include "dshub_ws_message_types.h"

namespace accelbyte::dshub {

// ── Nested helper types ───────────────────────────────────────────────────────

struct MatchingPartyMember {
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, MatchingPartyMember& o) -> void
{
    if (j.contains("user_id") && !j.at("user_id").is_null())
        o.user_id = j.at("user_id").get<std::string>();
}

inline auto to_json(nlohmann::json& j, MatchingPartyMember const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["user_id"] = o.user_id.value();
}

struct SessionServer {
    std::optional<std::string> namespace_{};
    std::optional<std::string> pod_name{};
    std::optional<std::string> image_version{};
    std::optional<std::string> ip{};
    std::optional<std::vector<std::string>> alternate_i_ps{};
    std::optional<int64_t> port{};
    std::optional<std::map<std::string, int64_t>> ports{};
    std::optional<std::string> protocol{};
    std::optional<std::string> provider{};
    std::optional<std::string> region{};
    std::optional<std::string> status{};
    std::optional<std::string> session_id{};
    std::optional<std::string> deployment{};
    std::optional<std::string> game_version{};
    std::optional<bool> is_ok{};
    std::optional<std::string> last_update{};
};

inline auto from_json(nlohmann::json const& j, SessionServer& o) -> void
{
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        o.namespace_ = j.at("Namespace").get<std::string>();
    if (j.contains("PodName") && !j.at("PodName").is_null())
        o.pod_name = j.at("PodName").get<std::string>();
    if (j.contains("ImageVersion") && !j.at("ImageVersion").is_null())
        o.image_version = j.at("ImageVersion").get<std::string>();
    if (j.contains("IP") && !j.at("IP").is_null())
        o.ip = j.at("IP").get<std::string>();
    if (j.contains("AlternateIPs") && !j.at("AlternateIPs").is_null())
        o.alternate_i_ps = j.at("AlternateIPs").get<std::vector<std::string>>();
    if (j.contains("Port") && !j.at("Port").is_null())
        o.port = ::accelbyte::ws_json::read_int<int64_t>(j.at("Port"));
    if (j.contains("Ports") && !j.at("Ports").is_null())
        o.ports = j.at("Ports").get<std::map<std::string, int64_t>>();
    if (j.contains("Protocol") && !j.at("Protocol").is_null())
        o.protocol = j.at("Protocol").get<std::string>();
    if (j.contains("Provider") && !j.at("Provider").is_null())
        o.provider = j.at("Provider").get<std::string>();
    if (j.contains("Region") && !j.at("Region").is_null())
        o.region = j.at("Region").get<std::string>();
    if (j.contains("Status") && !j.at("Status").is_null())
        o.status = j.at("Status").get<std::string>();
    if (j.contains("SessionID") && !j.at("SessionID").is_null())
        o.session_id = j.at("SessionID").get<std::string>();
    if (j.contains("Deployment") && !j.at("Deployment").is_null())
        o.deployment = j.at("Deployment").get<std::string>();
    if (j.contains("GameVersion") && !j.at("GameVersion").is_null())
        o.game_version = j.at("GameVersion").get<std::string>();
    if (j.contains("IsOK") && !j.at("IsOK").is_null())
        o.is_ok = ::accelbyte::ws_json::read_bool(j.at("IsOK"));
    if (j.contains("LastUpdate") && !j.at("LastUpdate").is_null())
        o.last_update = j.at("LastUpdate").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SessionServer const& o) -> void
{
    j = nlohmann::json::object();
    if (o.namespace_.has_value())
        j["Namespace"] = o.namespace_.value();
    if (o.pod_name.has_value())
        j["PodName"] = o.pod_name.value();
    if (o.image_version.has_value())
        j["ImageVersion"] = o.image_version.value();
    if (o.ip.has_value())
        j["IP"] = o.ip.value();
    if (o.alternate_i_ps.has_value())
        j["AlternateIPs"] = o.alternate_i_ps.value();
    if (o.port.has_value())
        j["Port"] = o.port.value();
    if (o.ports.has_value())
        j["Ports"] = o.ports.value();
    if (o.protocol.has_value())
        j["Protocol"] = o.protocol.value();
    if (o.provider.has_value())
        j["Provider"] = o.provider.value();
    if (o.region.has_value())
        j["Region"] = o.region.value();
    if (o.status.has_value())
        j["Status"] = o.status.value();
    if (o.session_id.has_value())
        j["SessionID"] = o.session_id.value();
    if (o.deployment.has_value())
        j["Deployment"] = o.deployment.value();
    if (o.game_version.has_value())
        j["GameVersion"] = o.game_version.value();
    if (o.is_ok.has_value())
        j["IsOK"] = o.is_ok.value();
    if (o.last_update.has_value())
        j["LastUpdate"] = o.last_update.value();
}

struct BackfillTicketPlayer {
    std::optional<std::string> player_id{};
    std::optional<std::map<std::string, nlohmann::json>> attributes{};
};

inline auto from_json(nlohmann::json const& j, BackfillTicketPlayer& o) -> void
{
    if (j.contains("PlayerID") && !j.at("PlayerID").is_null())
        o.player_id = j.at("PlayerID").get<std::string>();
    if (j.contains("Attributes") && !j.at("Attributes").is_null())
        o.attributes = j.at("Attributes").get<std::map<std::string, nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, BackfillTicketPlayer const& o) -> void
{
    j = nlohmann::json::object();
    if (o.player_id.has_value())
        j["PlayerID"] = o.player_id.value();
    if (o.attributes.has_value())
        j["Attributes"] = o.attributes.value();
}

struct MatchingParty {
    std::optional<std::string> party_id{};
    std::optional<std::map<std::string, nlohmann::json>> party_attributes{};
    std::optional<std::vector<MatchingPartyMember>> party_members{};
};

inline auto from_json(nlohmann::json const& j, MatchingParty& o) -> void
{
    if (j.contains("party_id") && !j.at("party_id").is_null())
        o.party_id = j.at("party_id").get<std::string>();
    if (j.contains("party_attributes") && !j.at("party_attributes").is_null())
        o.party_attributes = j.at("party_attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("party_members") && !j.at("party_members").is_null())
        o.party_members = j.at("party_members").get<std::vector<MatchingPartyMember>>();
}

inline auto to_json(nlohmann::json& j, MatchingParty const& o) -> void
{
    j = nlohmann::json::object();
    if (o.party_id.has_value())
        j["party_id"] = o.party_id.value();
    if (o.party_attributes.has_value())
        j["party_attributes"] = o.party_attributes.value();
    if (o.party_members.has_value())
        j["party_members"] = o.party_members.value();
}

struct SessionTeam {
    std::optional<std::string> team_id{};
    std::optional<std::vector<std::string>> user_i_ds{};
};

inline auto from_json(nlohmann::json const& j, SessionTeam& o) -> void
{
    if (j.contains("TeamID") && !j.at("TeamID").is_null())
        o.team_id = j.at("TeamID").get<std::string>();
    if (j.contains("UserIDs") && !j.at("UserIDs").is_null())
        o.user_i_ds = j.at("UserIDs").get<std::vector<std::string>>();
}

inline auto to_json(nlohmann::json& j, SessionTeam const& o) -> void
{
    j = nlohmann::json::object();
    if (o.team_id.has_value())
        j["TeamID"] = o.team_id.value();
    if (o.user_i_ds.has_value())
        j["UserIDs"] = o.user_i_ds.value();
}

struct SessionMember {
    std::optional<std::string> id{};
    std::optional<std::string> status{};
    std::optional<std::string> status_v2{};
    std::optional<std::string> previous_status{};
    std::optional<std::string> platform_id{};
    std::optional<std::string> updated_at{};
};

inline auto from_json(nlohmann::json const& j, SessionMember& o) -> void
{
    if (j.contains("ID") && !j.at("ID").is_null())
        o.id = j.at("ID").get<std::string>();
    if (j.contains("Status") && !j.at("Status").is_null())
        o.status = j.at("Status").get<std::string>();
    if (j.contains("StatusV2") && !j.at("StatusV2").is_null())
        o.status_v2 = j.at("StatusV2").get<std::string>();
    if (j.contains("PreviousStatus") && !j.at("PreviousStatus").is_null())
        o.previous_status = j.at("PreviousStatus").get<std::string>();
    if (j.contains("PlatformID") && !j.at("PlatformID").is_null())
        o.platform_id = j.at("PlatformID").get<std::string>();
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null())
        o.updated_at = j.at("UpdatedAt").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SessionMember const& o) -> void
{
    j = nlohmann::json::object();
    if (o.id.has_value())
        j["ID"] = o.id.value();
    if (o.status.has_value())
        j["Status"] = o.status.value();
    if (o.status_v2.has_value())
        j["StatusV2"] = o.status_v2.value();
    if (o.previous_status.has_value())
        j["PreviousStatus"] = o.previous_status.value();
    if (o.platform_id.has_value())
        j["PlatformID"] = o.platform_id.value();
    if (o.updated_at.has_value())
        j["UpdatedAt"] = o.updated_at.value();
}

struct SessionDSInformation {
    std::optional<SessionServer> server{};
    std::optional<std::string> status_v2{};
    std::optional<std::string> requested_at{};
};

inline auto from_json(nlohmann::json const& j, SessionDSInformation& o) -> void
{
    if (j.contains("Server") && !j.at("Server").is_null())
        o.server = j.at("Server").get<SessionServer>();
    if (j.contains("StatusV2") && !j.at("StatusV2").is_null())
        o.status_v2 = j.at("StatusV2").get<std::string>();
    if (j.contains("RequestedAt") && !j.at("RequestedAt").is_null())
        o.requested_at = j.at("RequestedAt").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SessionDSInformation const& o) -> void
{
    j = nlohmann::json::object();
    if (o.server.has_value())
        j["Server"] = o.server.value();
    if (o.status_v2.has_value())
        j["StatusV2"] = o.status_v2.value();
    if (o.requested_at.has_value())
        j["RequestedAt"] = o.requested_at.value();
}

struct SessionConfiguration {
    std::optional<std::string> type{};
    std::optional<int64_t> min_players{};
    std::optional<int64_t> max_players{};
    std::optional<std::string> joinability{};
    std::optional<std::vector<std::string>> requested_regions{};
    std::optional<int64_t> inactive_timeout{};
    std::optional<int64_t> invite_timeout{};
};

inline auto from_json(nlohmann::json const& j, SessionConfiguration& o) -> void
{
    if (j.contains("Type") && !j.at("Type").is_null())
        o.type = j.at("Type").get<std::string>();
    if (j.contains("MinPlayers") && !j.at("MinPlayers").is_null())
        o.min_players = ::accelbyte::ws_json::read_int<int64_t>(j.at("MinPlayers"));
    if (j.contains("MaxPlayers") && !j.at("MaxPlayers").is_null())
        o.max_players = ::accelbyte::ws_json::read_int<int64_t>(j.at("MaxPlayers"));
    if (j.contains("Joinability") && !j.at("Joinability").is_null())
        o.joinability = j.at("Joinability").get<std::string>();
    if (j.contains("RequestedRegions") && !j.at("RequestedRegions").is_null())
        o.requested_regions = j.at("RequestedRegions").get<std::vector<std::string>>();
    if (j.contains("InactiveTimeout") && !j.at("InactiveTimeout").is_null())
        o.inactive_timeout = ::accelbyte::ws_json::read_int<int64_t>(j.at("InactiveTimeout"));
    if (j.contains("InviteTimeout") && !j.at("InviteTimeout").is_null())
        o.invite_timeout = ::accelbyte::ws_json::read_int<int64_t>(j.at("InviteTimeout"));
}

inline auto to_json(nlohmann::json& j, SessionConfiguration const& o) -> void
{
    j = nlohmann::json::object();
    if (o.type.has_value())
        j["Type"] = o.type.value();
    if (o.min_players.has_value())
        j["MinPlayers"] = o.min_players.value();
    if (o.max_players.has_value())
        j["MaxPlayers"] = o.max_players.value();
    if (o.joinability.has_value())
        j["Joinability"] = o.joinability.value();
    if (o.requested_regions.has_value())
        j["RequestedRegions"] = o.requested_regions.value();
    if (o.inactive_timeout.has_value())
        j["InactiveTimeout"] = o.inactive_timeout.value();
    if (o.invite_timeout.has_value())
        j["InviteTimeout"] = o.invite_timeout.value();
}

struct ProposedTeam {
    std::optional<std::string> team_id{};
    std::optional<std::vector<std::string>> user_i_ds{};
    std::optional<std::vector<std::string>> parties{};
};

inline auto from_json(nlohmann::json const& j, ProposedTeam& o) -> void
{
    if (j.contains("TeamID") && !j.at("TeamID").is_null())
        o.team_id = j.at("TeamID").get<std::string>();
    if (j.contains("UserIDs") && !j.at("UserIDs").is_null())
        o.user_i_ds = j.at("UserIDs").get<std::vector<std::string>>();
    if (j.contains("Parties") && !j.at("Parties").is_null())
        o.parties = j.at("Parties").get<std::vector<std::string>>();
}

inline auto to_json(nlohmann::json& j, ProposedTeam const& o) -> void
{
    j = nlohmann::json::object();
    if (o.team_id.has_value())
        j["TeamID"] = o.team_id.value();
    if (o.user_i_ds.has_value())
        j["UserIDs"] = o.user_i_ds.value();
    if (o.parties.has_value())
        j["Parties"] = o.parties.value();
}

struct BackfillTicket {
    std::optional<std::string> ticket_id{};
    std::optional<std::string> match_pool{};
    std::optional<std::string> created_at{};
    std::optional<std::map<std::string, int64_t>> latencies{};
    std::optional<std::vector<BackfillTicketPlayer>> players{};
};

inline auto from_json(nlohmann::json const& j, BackfillTicket& o) -> void
{
    if (j.contains("TicketID") && !j.at("TicketID").is_null())
        o.ticket_id = j.at("TicketID").get<std::string>();
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        o.match_pool = j.at("MatchPool").get<std::string>();
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("Latencies") && !j.at("Latencies").is_null())
        o.latencies = j.at("Latencies").get<std::map<std::string, int64_t>>();
    if (j.contains("Players") && !j.at("Players").is_null())
        o.players = j.at("Players").get<std::vector<BackfillTicketPlayer>>();
}

inline auto to_json(nlohmann::json& j, BackfillTicket const& o) -> void
{
    j = nlohmann::json::object();
    if (o.ticket_id.has_value())
        j["TicketID"] = o.ticket_id.value();
    if (o.match_pool.has_value())
        j["MatchPool"] = o.match_pool.value();
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.latencies.has_value())
        j["Latencies"] = o.latencies.value();
    if (o.players.has_value())
        j["Players"] = o.players.value();
}

struct MatchingAlly {
    std::optional<std::vector<MatchingParty>> matching_parties{};
};

inline auto from_json(nlohmann::json const& j, MatchingAlly& o) -> void
{
    if (j.contains("matching_parties") && !j.at("matching_parties").is_null())
        o.matching_parties = j.at("matching_parties").get<std::vector<MatchingParty>>();
}

inline auto to_json(nlohmann::json& j, MatchingAlly const& o) -> void
{
    j = nlohmann::json::object();
    if (o.matching_parties.has_value())
        j["matching_parties"] = o.matching_parties.value();
}

// ── Request types ─────────────────────────────────────────────────────────────

// ── Response types ────────────────────────────────────────────────────────────

// ── Notification types ────────────────────────────────────────────────────────

struct ConnectedNotif {
    std::optional<std::string> connection_id{};
};

inline auto from_json(nlohmann::json const& j, ConnectedNotif& o) -> void
{
    if (j.contains("connectionId") && !j.at("connectionId").is_null())
        o.connection_id = j.at("connectionId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ConnectedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.connection_id.has_value())
        j["connectionId"] = o.connection_id.value();
}

struct DisconnectedNotif {
    std::optional<std::string> namespace_{};
    std::optional<int64_t> code{};
    std::optional<std::string> message{};
};

inline auto from_json(nlohmann::json const& j, DisconnectedNotif& o) -> void
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("code") && !j.at("code").is_null())
        o.code = ::accelbyte::ws_json::read_int<int64_t>(j.at("code"));
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::string>();
}

inline auto to_json(nlohmann::json& j, DisconnectedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.code.has_value())
        j["code"] = o.code.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
}

struct ServerClaimedNotif {
    std::optional<std::string> namespace_{};
    std::optional<std::string> session_id{};
    std::optional<std::string> game_mode{};
    std::optional<std::vector<MatchingAlly>> matching_allies{};
};

inline auto from_json(nlohmann::json const& j, ServerClaimedNotif& o) -> void
{
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("session_id") && !j.at("session_id").is_null())
        o.session_id = j.at("session_id").get<std::string>();
    if (j.contains("game_mode") && !j.at("game_mode").is_null())
        o.game_mode = j.at("game_mode").get<std::string>();
    if (j.contains("matching_allies") && !j.at("matching_allies").is_null())
        o.matching_allies = j.at("matching_allies").get<std::vector<MatchingAlly>>();
}

inline auto to_json(nlohmann::json& j, ServerClaimedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.session_id.has_value())
        j["session_id"] = o.session_id.value();
    if (o.game_mode.has_value())
        j["game_mode"] = o.game_mode.value();
    if (o.matching_allies.has_value())
        j["matching_allies"] = o.matching_allies.value();
}

struct BackfillProposalNotif {
    std::optional<std::string> backfill_ticket_id{};
    std::optional<std::string> proposal_id{};
    std::optional<std::string> match_pool{};
    std::optional<std::string> match_session_id{};
    std::optional<std::vector<ProposedTeam>> proposed_teams{};
    std::optional<std::vector<BackfillTicket>> added_tickets{};
};

inline auto from_json(nlohmann::json const& j, BackfillProposalNotif& o) -> void
{
    if (j.contains("BackfillTicketID") && !j.at("BackfillTicketID").is_null())
        o.backfill_ticket_id = j.at("BackfillTicketID").get<std::string>();
    if (j.contains("ProposalID") && !j.at("ProposalID").is_null())
        o.proposal_id = j.at("ProposalID").get<std::string>();
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        o.match_pool = j.at("MatchPool").get<std::string>();
    if (j.contains("MatchSessionID") && !j.at("MatchSessionID").is_null())
        o.match_session_id = j.at("MatchSessionID").get<std::string>();
    if (j.contains("ProposedTeams") && !j.at("ProposedTeams").is_null())
        o.proposed_teams = j.at("ProposedTeams").get<std::vector<ProposedTeam>>();
    if (j.contains("AddedTickets") && !j.at("AddedTickets").is_null())
        o.added_tickets = j.at("AddedTickets").get<std::vector<BackfillTicket>>();
}

inline auto to_json(nlohmann::json& j, BackfillProposalNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.backfill_ticket_id.has_value())
        j["BackfillTicketID"] = o.backfill_ticket_id.value();
    if (o.proposal_id.has_value())
        j["ProposalID"] = o.proposal_id.value();
    if (o.match_pool.has_value())
        j["MatchPool"] = o.match_pool.value();
    if (o.match_session_id.has_value())
        j["MatchSessionID"] = o.match_session_id.value();
    if (o.proposed_teams.has_value())
        j["ProposedTeams"] = o.proposed_teams.value();
    if (o.added_tickets.has_value())
        j["AddedTickets"] = o.added_tickets.value();
}

struct SessionMemberChangedNotif {
    std::optional<std::string> id{};
    std::optional<std::string> namespace_{};
    std::optional<bool> is_active{};
    std::optional<std::vector<SessionMember>> members{};
    std::optional<std::vector<SessionTeam>> teams{};
    std::optional<SessionDSInformation> ds_information{};
    std::optional<std::string> backfill_ticket_id{};
    std::optional<std::string> match_pool{};
    std::optional<SessionConfiguration> configuration{};
    std::optional<std::string> created_at{};
    std::optional<std::string> updated_at{};
};

inline auto from_json(nlohmann::json const& j, SessionMemberChangedNotif& o) -> void
{
    if (j.contains("ID") && !j.at("ID").is_null())
        o.id = j.at("ID").get<std::string>();
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        o.namespace_ = j.at("Namespace").get<std::string>();
    if (j.contains("IsActive") && !j.at("IsActive").is_null())
        o.is_active = ::accelbyte::ws_json::read_bool(j.at("IsActive"));
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionMember>>();
    if (j.contains("Teams") && !j.at("Teams").is_null())
        o.teams = j.at("Teams").get<std::vector<SessionTeam>>();
    if (j.contains("DSInformation") && !j.at("DSInformation").is_null())
        o.ds_information = j.at("DSInformation").get<SessionDSInformation>();
    if (j.contains("BackfillTicketID") && !j.at("BackfillTicketID").is_null())
        o.backfill_ticket_id = j.at("BackfillTicketID").get<std::string>();
    if (j.contains("MatchPool") && !j.at("MatchPool").is_null())
        o.match_pool = j.at("MatchPool").get<std::string>();
    if (j.contains("Configuration") && !j.at("Configuration").is_null())
        o.configuration = j.at("Configuration").get<SessionConfiguration>();
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null())
        o.updated_at = j.at("UpdatedAt").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SessionMemberChangedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.id.has_value())
        j["ID"] = o.id.value();
    if (o.namespace_.has_value())
        j["Namespace"] = o.namespace_.value();
    if (o.is_active.has_value())
        j["IsActive"] = o.is_active.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
    if (o.teams.has_value())
        j["Teams"] = o.teams.value();
    if (o.ds_information.has_value())
        j["DSInformation"] = o.ds_information.value();
    if (o.backfill_ticket_id.has_value())
        j["BackfillTicketID"] = o.backfill_ticket_id.value();
    if (o.match_pool.has_value())
        j["MatchPool"] = o.match_pool.value();
    if (o.configuration.has_value())
        j["Configuration"] = o.configuration.value();
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.updated_at.has_value())
        j["UpdatedAt"] = o.updated_at.value();
}

struct SessionEndedNotif {
    std::optional<std::string> session_id{};
    std::optional<bool> is_active{};
};

inline auto from_json(nlohmann::json const& j, SessionEndedNotif& o) -> void
{
    if (j.contains("session_id") && !j.at("session_id").is_null())
        o.session_id = j.at("session_id").get<std::string>();
    if (j.contains("is_active") && !j.at("is_active").is_null())
        o.is_active = ::accelbyte::ws_json::read_bool(j.at("is_active"));
}

inline auto to_json(nlohmann::json& j, SessionEndedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.session_id.has_value())
        j["session_id"] = o.session_id.value();
    if (o.is_active.has_value())
        j["is_active"] = o.is_active.value();
}

struct SessionServerSecretNotif {
    std::optional<std::string> secret{};
};

inline auto from_json(nlohmann::json const& j, SessionServerSecretNotif& o) -> void
{
    if (j.contains("secret") && !j.at("secret").is_null())
        o.secret = j.at("secret").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SessionServerSecretNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.secret.has_value())
        j["secret"] = o.secret.value();
}

struct BackfillTicketExpireNotif {
    std::optional<std::string> ticket_id{};
};

inline auto from_json(nlohmann::json const& j, BackfillTicketExpireNotif& o) -> void
{
    if (j.contains("ticket_id") && !j.at("ticket_id").is_null())
        o.ticket_id = j.at("ticket_id").get<std::string>();
}

inline auto to_json(nlohmann::json& j, BackfillTicketExpireNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.ticket_id.has_value())
        j["ticket_id"] = o.ticket_id.value();
}

// ── Void response sentinel (used when a request has no paired response type) ──

struct WsVoidResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, WsVoidResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

// ── Service class ─────────────────────────────────────────────────────────────

class DshubWsService {
public:
    explicit DshubWsService(
        IWebSocketConnection& conn,
        IAccelByteInstance* sdk = nullptr);

    DshubWsService(DshubWsService const&) = delete;
    auto operator=(DshubWsService const&) -> DshubWsService& = delete;
    DshubWsService(DshubWsService&&) = delete;
    auto operator=(DshubWsService&&) -> DshubWsService& = delete;
    ~DshubWsService();

    auto connect(std::unordered_map<std::string, std::string> const& extra_headers = {}) -> void;
    auto disconnect() -> void;
    // The session id the connect header carries: set by with_*(), or issued by the server.
    [[nodiscard]] auto session_id() const -> std::string;

    auto with_server_id(std::string const& value) -> DshubWsService&;

    // ── Notification buses (pub-sub) ─────────────────────────────────────────
    EventBus<Expected<ConnectedNotif, WsError>> on_connected_notif;
    EventBus<Expected<DisconnectedNotif, WsError>> on_disconnected_notif;
    EventBus<Expected<ServerClaimedNotif, WsError>> on_server_claimed_notif;
    EventBus<Expected<BackfillProposalNotif, WsError>> on_backfill_proposal_notif;
    EventBus<Expected<SessionMemberChangedNotif, WsError>> on_session_member_changed_notif;
    EventBus<Expected<SessionEndedNotif, WsError>> on_session_ended_notif;
    EventBus<Expected<SessionServerSecretNotif, WsError>> on_session_server_secret_notif;
    EventBus<Expected<BackfillTicketExpireNotif, WsError>> on_backfill_ticket_expire_notif;

    // ── Request methods (future-based) ───────────────────────────────────────

private:
    auto dispatch(std::string const& raw) -> void;

    [[nodiscard]] auto build_ws_url() const -> std::string;

    IWebSocketConnection& conn_;
    IAccelByteInstance* sdk_{nullptr};

    mutable std::mutex session_mu_{};
    std::string session_id_{};
};

} // namespace accelbyte::dshub

#endif // !ACCELBYTE_SDK_DSHUB_DSHUB_WS_SERVICE_H_