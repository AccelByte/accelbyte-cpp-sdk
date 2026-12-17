// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

#ifndef ACCELBYTE_SDK_LOBBY_LOBBY_WS_SERVICE_H_
#define ACCELBYTE_SDK_LOBBY_LOBBY_WS_SERVICE_H_

// STL
#include <atomic>
#include <chrono>
#include <cstdint>
#include <future>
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
#include "accelbyte/SDK/WsUtil/PendingRequest.h"

// Service message types (wire constants + message structs)
#include "lobby_ws_message_types.h"

namespace accelbyte::lobby {

// ── Wire-compat helper ────────────────────────────────────────────────────────
// AwesomeFormat list values arrive as a JSON array ("[a,b,]" coerced by the dispatcher) or as
// a plain string (single id or comma-separated list). Handles both.
inline auto parse_string_list(nlohmann::json const& j) -> std::vector<std::string>
{
    if (j.is_array())
        return j.get<std::vector<std::string>>();
    if (j.is_string()) {
        // A notification list arrives as the raw text: "[a, b, c]" (the lobby joins some lists with ", ") or
        // "a,b,c" or one id. Drop the brackets and the blanks around each element, and skip empty elements.
        auto const trim_blanks = [](std::string const& t) {
            auto const b = t.find_first_not_of(" 	");
            if (b == std::string::npos)
                return std::string{};
            return t.substr(b, t.find_last_not_of(" 	") - b + 1);
        };
        auto s = trim_blanks(j.get<std::string>());
        if (!s.empty() && s.front() == '[')
            s.erase(0, 1);
        if (!s.empty() && s.back() == ']')
            s.pop_back();
        std::vector<std::string> result;
        std::size_t start = 0;
        while (true) {
            auto end = s.find(',', start);
            auto elem = trim_blanks(s.substr(start, end == std::string::npos ? end : end - start));
            if (!elem.empty())
                result.push_back(std::move(elem));
            if (end == std::string::npos)
                break;
            start = end + 1;
        }
        return result;
    }
    return {};
}

// ── Nested helper types ───────────────────────────────────────────────────────

struct SessionV2MemberData {
    std::optional<std::string> id{};
    std::optional<std::string> status{};
    std::optional<std::string> status_v2{};
    std::optional<std::string> updated_at{};
    std::optional<std::string> platform_id{};
};

inline auto from_json(nlohmann::json const& j, SessionV2MemberData& o) -> void
{
    if (j.contains("ID") && !j.at("ID").is_null() && j.at("ID").is_string())
        o.id = j.at("ID").get<std::string>();
    if (j.contains("Status") && !j.at("Status").is_null() && j.at("Status").is_string())
        o.status = j.at("Status").get<std::string>();
    if (j.contains("StatusV2") && !j.at("StatusV2").is_null() && j.at("StatusV2").is_string())
        o.status_v2 = j.at("StatusV2").get<std::string>();
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null() && j.at("UpdatedAt").is_string())
        o.updated_at = j.at("UpdatedAt").get<std::string>();
    if (j.contains("PlatformID") && !j.at("PlatformID").is_null() && j.at("PlatformID").is_string())
        o.platform_id = j.at("PlatformID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SessionV2MemberData const& o) -> void
{
    j = nlohmann::json::object();
    if (o.id.has_value())
        j["ID"] = o.id.value();
    if (o.status.has_value())
        j["Status"] = o.status.value();
    if (o.status_v2.has_value())
        j["StatusV2"] = o.status_v2.value();
    if (o.updated_at.has_value())
        j["UpdatedAt"] = o.updated_at.value();
    if (o.platform_id.has_value())
        j["PlatformID"] = o.platform_id.value();
}

// ── Request types ─────────────────────────────────────────────────────────────

struct AcceptFriendsRequest {
    std::string friend_id{};
};

inline auto from_json(nlohmann::json const& j, AcceptFriendsRequest& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, AcceptFriendsRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["friendId"] = o.friend_id;
}

struct BlockPlayerRequest {
    std::string blocked_user_id{};
    std::string namespace_{};
};

inline auto from_json(nlohmann::json const& j, BlockPlayerRequest& o) -> void
{
    if (j.contains("blockedUserId") && !j.at("blockedUserId").is_null() && j.at("blockedUserId").is_string())
        o.blocked_user_id = j.at("blockedUserId").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
}

inline auto to_json(nlohmann::json& j, BlockPlayerRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["blockedUserId"] = o.blocked_user_id;
    j["namespace"] = o.namespace_;
}

struct CancelFriendsRequest {
    std::string friend_id{};
};

inline auto from_json(nlohmann::json const& j, CancelFriendsRequest& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, CancelFriendsRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["friendId"] = o.friend_id;
}

struct CancelMatchmakingRequest {
    std::string game_mode{};
    bool is_temp_party{};
};

inline auto from_json(nlohmann::json const& j, CancelMatchmakingRequest& o) -> void
{
    if (j.contains("gameMode") && !j.at("gameMode").is_null() && j.at("gameMode").is_string())
        o.game_mode = j.at("gameMode").get<std::string>();
    if (j.contains("isTempParty") && !j.at("isTempParty").is_null())
        o.is_temp_party = ::accelbyte::ws_json::read_bool(j.at("isTempParty"));
}

inline auto to_json(nlohmann::json& j, CancelMatchmakingRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["gameMode"] = o.game_mode;
    j["isTempParty"] = o.is_temp_party;
}

struct ChangeRegionRequest {
    std::optional<std::string> region{};
};

inline auto from_json(nlohmann::json const& j, ChangeRegionRequest& o) -> void
{
    if (j.contains("region") && !j.at("region").is_null() && j.at("region").is_string())
        o.region = j.at("region").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ChangeRegionRequest const& o) -> void
{
    j = nlohmann::json::object();
    if (o.region.has_value())
        j["region"] = o.region.value();
}

struct ClearPartyMatchmakingRequest {
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, ClearPartyMatchmakingRequest& o) -> void
{
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ClearPartyMatchmakingRequest const& o) -> void
{
    j = nlohmann::json::object();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
}

struct CreateDSRequest {
    std::optional<std::string> match_id{};
    std::optional<std::string> game_mode{};
    std::optional<std::string> server_name{};
    std::optional<std::string> client_version{};
    std::optional<std::string> region{};
    std::optional<std::string> deployment{};
};

inline auto from_json(nlohmann::json const& j, CreateDSRequest& o) -> void
{
    if (j.contains("matchId") && !j.at("matchId").is_null() && j.at("matchId").is_string())
        o.match_id = j.at("matchId").get<std::string>();
    if (j.contains("gameMode") && !j.at("gameMode").is_null() && j.at("gameMode").is_string())
        o.game_mode = j.at("gameMode").get<std::string>();
    if (j.contains("serverName") && !j.at("serverName").is_null() && j.at("serverName").is_string())
        o.server_name = j.at("serverName").get<std::string>();
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null() && j.at("clientVersion").is_string())
        o.client_version = j.at("clientVersion").get<std::string>();
    if (j.contains("region") && !j.at("region").is_null() && j.at("region").is_string())
        o.region = j.at("region").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null() && j.at("deployment").is_string())
        o.deployment = j.at("deployment").get<std::string>();
}

inline auto to_json(nlohmann::json& j, CreateDSRequest const& o) -> void
{
    j = nlohmann::json::object();
    if (o.match_id.has_value())
        j["matchId"] = o.match_id.value();
    if (o.game_mode.has_value())
        j["gameMode"] = o.game_mode.value();
    if (o.server_name.has_value())
        j["serverName"] = o.server_name.value();
    if (o.client_version.has_value())
        j["clientVersion"] = o.client_version.value();
    if (o.region.has_value())
        j["region"] = o.region.value();
    if (o.deployment.has_value())
        j["deployment"] = o.deployment.value();
}

struct FriendsStatusRequest {
};

inline auto from_json(nlohmann::json const& j, FriendsStatusRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, FriendsStatusRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct GetAllSessionAttributeRequest {
};

inline auto from_json(nlohmann::json const& j, GetAllSessionAttributeRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, GetAllSessionAttributeRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct GetBlockedPlayerRequest {
};

inline auto from_json(nlohmann::json const& j, GetBlockedPlayerRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, GetBlockedPlayerRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct GetFriendshipStatusRequest {
    std::string friend_id{};
};

inline auto from_json(nlohmann::json const& j, GetFriendshipStatusRequest& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, GetFriendshipStatusRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["friendId"] = o.friend_id;
}

struct GetSessionAttributeRequest {
    std::string key{};
};

inline auto from_json(nlohmann::json const& j, GetSessionAttributeRequest& o) -> void
{
    if (j.contains("key") && !j.at("key").is_null() && j.at("key").is_string())
        o.key = j.at("key").get<std::string>();
}

inline auto to_json(nlohmann::json& j, GetSessionAttributeRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["key"] = o.key;
}

struct JoinDefaultChannelRequest {
};

inline auto from_json(nlohmann::json const& j, JoinDefaultChannelRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, JoinDefaultChannelRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct ListIncomingFriendsRequest {
};

inline auto from_json(nlohmann::json const& j, ListIncomingFriendsRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, ListIncomingFriendsRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct ListIncomingFriendsWithTimeRequest {
};

inline auto from_json(nlohmann::json const& j, ListIncomingFriendsWithTimeRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, ListIncomingFriendsWithTimeRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct ListOfFriendsRequest {
};

inline auto from_json(nlohmann::json const& j, ListOfFriendsRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, ListOfFriendsRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct ListOutgoingFriendsRequest {
};

inline auto from_json(nlohmann::json const& j, ListOutgoingFriendsRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, ListOutgoingFriendsRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct ListOutgoingFriendsWithTimeRequest {
};

inline auto from_json(nlohmann::json const& j, ListOutgoingFriendsWithTimeRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, ListOutgoingFriendsWithTimeRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct OfflineNotificationRequest {
};

inline auto from_json(nlohmann::json const& j, OfflineNotificationRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, OfflineNotificationRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct PartyChatRequest {
    std::string from{};
    std::string payload{};
    std::string received_at{};
    std::string to{};
};

inline auto from_json(nlohmann::json const& j, PartyChatRequest& o) -> void
{
    if (j.contains("from") && !j.at("from").is_null() && j.at("from").is_string())
        o.from = j.at("from").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("receivedAt") && !j.at("receivedAt").is_null() && j.at("receivedAt").is_string())
        o.received_at = j.at("receivedAt").get<std::string>();
    if (j.contains("to") && !j.at("to").is_null() && j.at("to").is_string())
        o.to = j.at("to").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyChatRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["from"] = o.from;
    j["payload"] = o.payload;
    j["receivedAt"] = o.received_at;
    j["to"] = o.to;
}

struct PartyCreateRequest {
};

inline auto from_json(nlohmann::json const& j, PartyCreateRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, PartyCreateRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct PartyDeleteCodeRequest {
};

inline auto from_json(nlohmann::json const& j, PartyDeleteCodeRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, PartyDeleteCodeRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct PartyGenerateCodeRequest {
};

inline auto from_json(nlohmann::json const& j, PartyGenerateCodeRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, PartyGenerateCodeRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct PartyGetCodeRequest {
};

inline auto from_json(nlohmann::json const& j, PartyGetCodeRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, PartyGetCodeRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct PartyInfoRequest {
};

inline auto from_json(nlohmann::json const& j, PartyInfoRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, PartyInfoRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct PartyInviteRequest {
    std::string friend_id{};
};

inline auto from_json(nlohmann::json const& j, PartyInviteRequest& o) -> void
{
    if (j.contains("friendID") && !j.at("friendID").is_null() && j.at("friendID").is_string())
        o.friend_id = j.at("friendID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyInviteRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["friendID"] = o.friend_id;
}

struct PartyJoinRequest {
    std::string invitation_token{};
    std::string party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyJoinRequest& o) -> void
{
    if (j.contains("invitationToken") && !j.at("invitationToken").is_null() && j.at("invitationToken").is_string())
        o.invitation_token = j.at("invitationToken").get<std::string>();
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyJoinRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["invitationToken"] = o.invitation_token;
    j["partyID"] = o.party_id;
}

struct PartyJoinViaCodeRequest {
    std::optional<std::string> party_code{};
};

inline auto from_json(nlohmann::json const& j, PartyJoinViaCodeRequest& o) -> void
{
    if (j.contains("partyCode") && !j.at("partyCode").is_null() && j.at("partyCode").is_string())
        o.party_code = j.at("partyCode").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyJoinViaCodeRequest const& o) -> void
{
    j = nlohmann::json::object();
    if (o.party_code.has_value())
        j["partyCode"] = o.party_code.value();
}

struct PartyKickRequest {
    std::string member_id{};
};

inline auto from_json(nlohmann::json const& j, PartyKickRequest& o) -> void
{
    if (j.contains("memberID") && !j.at("memberID").is_null() && j.at("memberID").is_string())
        o.member_id = j.at("memberID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyKickRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["memberID"] = o.member_id;
}

struct PartyLeaveRequest {
    bool ignore_user_registry{};
};

inline auto from_json(nlohmann::json const& j, PartyLeaveRequest& o) -> void
{
    if (j.contains("ignoreUserRegistry") && !j.at("ignoreUserRegistry").is_null())
        o.ignore_user_registry = ::accelbyte::ws_json::read_bool(j.at("ignoreUserRegistry"));
}

inline auto to_json(nlohmann::json& j, PartyLeaveRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["ignoreUserRegistry"] = o.ignore_user_registry;
}

struct PartyPromoteLeaderRequest {
    std::string new_leader_user_id{};
};

inline auto from_json(nlohmann::json const& j, PartyPromoteLeaderRequest& o) -> void
{
    if (j.contains("newLeaderUserId") && !j.at("newLeaderUserId").is_null() && j.at("newLeaderUserId").is_string())
        o.new_leader_user_id = j.at("newLeaderUserId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyPromoteLeaderRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["newLeaderUserId"] = o.new_leader_user_id;
}

struct PartyRejectRequest {
    std::string invitation_token{};
    std::string party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyRejectRequest& o) -> void
{
    if (j.contains("invitationToken") && !j.at("invitationToken").is_null() && j.at("invitationToken").is_string())
        o.invitation_token = j.at("invitationToken").get<std::string>();
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyRejectRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["invitationToken"] = o.invitation_token;
    j["partyID"] = o.party_id;
}

struct PartySendNotifRequest {
    std::optional<std::string> topic{};
    std::optional<std::string> payload{};
};

inline auto from_json(nlohmann::json const& j, PartySendNotifRequest& o) -> void
{
    if (j.contains("topic") && !j.at("topic").is_null() && j.at("topic").is_string())
        o.topic = j.at("topic").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartySendNotifRequest const& o) -> void
{
    j = nlohmann::json::object();
    if (o.topic.has_value())
        j["topic"] = o.topic.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
}

struct PersonalChatHistoryRequest {
    std::string friend_id{};
};

inline auto from_json(nlohmann::json const& j, PersonalChatHistoryRequest& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PersonalChatHistoryRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["friendId"] = o.friend_id;
}

struct PersonalChatRequest {
    std::string from{};
    std::string payload{};
    std::string received_at{};
    std::string to{};
};

inline auto from_json(nlohmann::json const& j, PersonalChatRequest& o) -> void
{
    if (j.contains("from") && !j.at("from").is_null() && j.at("from").is_string())
        o.from = j.at("from").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("receivedAt") && !j.at("receivedAt").is_null() && j.at("receivedAt").is_string())
        o.received_at = j.at("receivedAt").get<std::string>();
    if (j.contains("to") && !j.at("to").is_null() && j.at("to").is_string())
        o.to = j.at("to").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PersonalChatRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["from"] = o.from;
    j["payload"] = o.payload;
    j["receivedAt"] = o.received_at;
    j["to"] = o.to;
}

struct RefreshTokenRequest {
    std::string token{};
};

inline auto from_json(nlohmann::json const& j, RefreshTokenRequest& o) -> void
{
    if (j.contains("token") && !j.at("token").is_null() && j.at("token").is_string())
        o.token = j.at("token").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RefreshTokenRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["token"] = o.token;
}

struct RejectFriendsRequest {
    std::string friend_id{};
};

inline auto from_json(nlohmann::json const& j, RejectFriendsRequest& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RejectFriendsRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["friendId"] = o.friend_id;
}

struct RequestFriendsByPublicIDRequest {
    std::string friend_public_id{};
};

inline auto from_json(nlohmann::json const& j, RequestFriendsByPublicIDRequest& o) -> void
{
    if (j.contains("friendPublicId") && !j.at("friendPublicId").is_null() && j.at("friendPublicId").is_string())
        o.friend_public_id = j.at("friendPublicId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RequestFriendsByPublicIDRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["friendPublicId"] = o.friend_public_id;
}

struct RequestFriendsRequest {
    std::string friend_id{};
};

inline auto from_json(nlohmann::json const& j, RequestFriendsRequest& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RequestFriendsRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["friendId"] = o.friend_id;
}

struct SendChannelChatRequest {
    std::string channel_slug{};
    std::string payload{};
};

inline auto from_json(nlohmann::json const& j, SendChannelChatRequest& o) -> void
{
    if (j.contains("channelSlug") && !j.at("channelSlug").is_null() && j.at("channelSlug").is_string())
        o.channel_slug = j.at("channelSlug").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SendChannelChatRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["channelSlug"] = o.channel_slug;
    j["payload"] = o.payload;
}

struct SetReadyConsentRequest {
    std::string match_id{};
};

inline auto from_json(nlohmann::json const& j, SetReadyConsentRequest& o) -> void
{
    if (j.contains("matchId") && !j.at("matchId").is_null() && j.at("matchId").is_string())
        o.match_id = j.at("matchId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SetReadyConsentRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["matchId"] = o.match_id;
}

struct SetRejectConsentRequest {
    std::optional<std::string> match_id{};
};

inline auto from_json(nlohmann::json const& j, SetRejectConsentRequest& o) -> void
{
    if (j.contains("matchId") && !j.at("matchId").is_null() && j.at("matchId").is_string())
        o.match_id = j.at("matchId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SetRejectConsentRequest const& o) -> void
{
    j = nlohmann::json::object();
    if (o.match_id.has_value())
        j["matchId"] = o.match_id.value();
}

struct SetSessionAttributeRequest {
    std::string key{};
    std::string namespace_{};
    std::string value{};
};

inline auto from_json(nlohmann::json const& j, SetSessionAttributeRequest& o) -> void
{
    if (j.contains("key") && !j.at("key").is_null() && j.at("key").is_string())
        o.key = j.at("key").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("value") && !j.at("value").is_null() && j.at("value").is_string())
        o.value = j.at("value").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SetSessionAttributeRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["key"] = o.key;
    j["namespace"] = o.namespace_;
    j["value"] = o.value;
}

struct SetUserStatusRequest {
    std::string activity{};
    std::string availability{};
    std::optional<std::string> platform{};
};

inline auto from_json(nlohmann::json const& j, SetUserStatusRequest& o) -> void
{
    if (j.contains("activity") && !j.at("activity").is_null() && j.at("activity").is_string())
        o.activity = j.at("activity").get<std::string>();
    if (j.contains("availability") && !j.at("availability").is_null() && j.at("availability").is_string())
        o.availability = j.at("availability").get<std::string>();
    if (j.contains("platform") && !j.at("platform").is_null() && j.at("platform").is_string())
        o.platform = j.at("platform").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SetUserStatusRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["activity"] = o.activity;
    j["availability"] = o.availability;
    if (o.platform.has_value())
        j["platform"] = o.platform.value();
}

struct StartMatchmakingRequest {
    std::string extra_attributes{};
    std::string game_mode{};
    std::map<std::string, nlohmann::json> party_attributes{};
    int64_t priority{};
    std::string temp_party{};
    std::optional<std::string> ticket_id{};
    std::optional<std::string> server_name{};
    std::optional<std::string> client_version{};
    std::optional<std::string> latencies{};
};

inline auto from_json(nlohmann::json const& j, StartMatchmakingRequest& o) -> void
{
    if (j.contains("extraAttributes") && !j.at("extraAttributes").is_null() && j.at("extraAttributes").is_string())
        o.extra_attributes = j.at("extraAttributes").get<std::string>();
    if (j.contains("gameMode") && !j.at("gameMode").is_null() && j.at("gameMode").is_string())
        o.game_mode = j.at("gameMode").get<std::string>();
    if (j.contains("partyAttributes") && !j.at("partyAttributes").is_null()) {
        auto const& v = j.at("partyAttributes");
        if (v.is_object()) {
            o.party_attributes = v.get<std::map<std::string, nlohmann::json>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.party_attributes = parsed.get<std::map<std::string, nlohmann::json>>();
        }
    }
    if (j.contains("priority") && !j.at("priority").is_null())
        o.priority = ::accelbyte::ws_json::read_int<int64_t>(j.at("priority"));
    if (j.contains("tempParty") && !j.at("tempParty").is_null() && j.at("tempParty").is_string())
        o.temp_party = j.at("tempParty").get<std::string>();
    if (j.contains("ticketId") && !j.at("ticketId").is_null() && j.at("ticketId").is_string())
        o.ticket_id = j.at("ticketId").get<std::string>();
    if (j.contains("serverName") && !j.at("serverName").is_null() && j.at("serverName").is_string())
        o.server_name = j.at("serverName").get<std::string>();
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null() && j.at("clientVersion").is_string())
        o.client_version = j.at("clientVersion").get<std::string>();
    if (j.contains("latencies") && !j.at("latencies").is_null() && j.at("latencies").is_string())
        o.latencies = j.at("latencies").get<std::string>();
}

inline auto to_json(nlohmann::json& j, StartMatchmakingRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["extraAttributes"] = o.extra_attributes;
    j["gameMode"] = o.game_mode;
    j["partyAttributes"] = o.party_attributes;
    j["priority"] = o.priority;
    j["tempParty"] = o.temp_party;
    if (o.ticket_id.has_value())
        j["ticketId"] = o.ticket_id.value();
    if (o.server_name.has_value())
        j["serverName"] = o.server_name.value();
    if (o.client_version.has_value())
        j["clientVersion"] = o.client_version.value();
    if (o.latencies.has_value())
        j["latencies"] = o.latencies.value();
}

struct UnblockPlayerRequest {
    std::string namespace_{};
    std::string unblocked_user_id{};
};

inline auto from_json(nlohmann::json const& j, UnblockPlayerRequest& o) -> void
{
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("unblockedUserId") && !j.at("unblockedUserId").is_null() && j.at("unblockedUserId").is_string())
        o.unblocked_user_id = j.at("unblockedUserId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UnblockPlayerRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["namespace"] = o.namespace_;
    j["unblockedUserId"] = o.unblocked_user_id;
}

struct UnfriendRequest {
    std::string friend_id{};
};

inline auto from_json(nlohmann::json const& j, UnfriendRequest& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UnfriendRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["friendId"] = o.friend_id;
}

struct UserMetricRequest {
};

inline auto from_json(nlohmann::json const& j, UserMetricRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, UserMetricRequest const& o) -> void
{
    j = nlohmann::json::object();
}

struct ClientResetRequest {
    std::string namespace_{};
    std::string user_id{};
};

inline auto from_json(nlohmann::json const& j, ClientResetRequest& o) -> void
{
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null() && j.at("userId").is_string())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ClientResetRequest const& o) -> void
{
    j = nlohmann::json::object();
    j["namespace"] = o.namespace_;
    j["userId"] = o.user_id;
}

struct ListOnlineFriendsRequest {
};

inline auto from_json(nlohmann::json const& j, ListOnlineFriendsRequest& o) -> void
{
}

inline auto to_json(nlohmann::json& j, ListOnlineFriendsRequest const& o) -> void
{
    j = nlohmann::json::object();
}

// ── Response types ────────────────────────────────────────────────────────────

struct AcceptFriendsResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, AcceptFriendsResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, AcceptFriendsResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct BlockPlayerResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> blocked_user_id{};
    std::optional<std::string> namespace_{};
};

inline auto from_json(nlohmann::json const& j, BlockPlayerResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("blockedUserId") && !j.at("blockedUserId").is_null() && j.at("blockedUserId").is_string())
        o.blocked_user_id = j.at("blockedUserId").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
}

inline auto to_json(nlohmann::json& j, BlockPlayerResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.blocked_user_id.has_value())
        j["blockedUserId"] = o.blocked_user_id.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
}

struct CancelFriendsResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, CancelFriendsResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, CancelFriendsResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct CancelMatchmakingResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> ticket_id{};
};

inline auto from_json(nlohmann::json const& j, CancelMatchmakingResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("ticketId") && !j.at("ticketId").is_null() && j.at("ticketId").is_string())
        o.ticket_id = j.at("ticketId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, CancelMatchmakingResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.ticket_id.has_value())
        j["ticketId"] = o.ticket_id.value();
}

struct ChangeRegionResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, ChangeRegionResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, ChangeRegionResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct ClearMatchmakingResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, ClearMatchmakingResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, ClearMatchmakingResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct CreateDSResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, CreateDSResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, CreateDSResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct FriendsStatusResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::vector<std::string>> activity{};
    std::optional<std::vector<std::string>> availability{};
    std::optional<std::vector<std::string>> friends_id{};
    std::optional<std::vector<std::string>> platform{};
    std::optional<std::vector<std::string>> last_seen_at{};
};

inline auto from_json(nlohmann::json const& j, FriendsStatusResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("activity") && !j.at("activity").is_null())
        o.activity = parse_string_list(j.at("activity"));
    if (j.contains("availability") && !j.at("availability").is_null())
        o.availability = parse_string_list(j.at("availability"));
    if (j.contains("friendsId") && !j.at("friendsId").is_null())
        o.friends_id = parse_string_list(j.at("friendsId"));
    if (j.contains("platform") && !j.at("platform").is_null())
        o.platform = parse_string_list(j.at("platform"));
    if (j.contains("lastSeenAt") && !j.at("lastSeenAt").is_null())
        o.last_seen_at = parse_string_list(j.at("lastSeenAt"));
}

inline auto to_json(nlohmann::json& j, FriendsStatusResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.activity.has_value())
        j["activity"] = o.activity.value();
    if (o.availability.has_value())
        j["availability"] = o.availability.value();
    if (o.friends_id.has_value())
        j["friendsId"] = o.friends_id.value();
    if (o.platform.has_value())
        j["platform"] = o.platform.value();
    if (o.last_seen_at.has_value())
        j["lastSeenAt"] = o.last_seen_at.value();
}

struct GetAllSessionAttributeResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::map<std::string, std::string>> attributes{};
};

inline auto from_json(nlohmann::json const& j, GetAllSessionAttributeResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("attributes") && !j.at("attributes").is_null()) {
        auto const& v = j.at("attributes");
        if (v.is_object()) {
            o.attributes = v.get<std::map<std::string, std::string>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.attributes = parsed.get<std::map<std::string, std::string>>();
        }
    }
}

inline auto to_json(nlohmann::json& j, GetAllSessionAttributeResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
}

struct GetBlockedPlayerResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::vector<std::string>> blocked_user_ids{};
};

inline auto from_json(nlohmann::json const& j, GetBlockedPlayerResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("blockedUserIds") && !j.at("blockedUserIds").is_null())
        o.blocked_user_ids = parse_string_list(j.at("blockedUserIds"));
}

inline auto to_json(nlohmann::json& j, GetBlockedPlayerResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.blocked_user_ids.has_value())
        j["blockedUserIds"] = o.blocked_user_ids.value();
}

struct GetFriendshipStatusResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> friendship_status{};
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, GetFriendshipStatusResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendshipStatus") && !j.at("friendshipStatus").is_null()) {
        auto const& v = j.at("friendshipStatus");
        o.friendship_status = v.is_string() ? v.get<std::string>() : v.dump();
    }
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, GetFriendshipStatusResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friendship_status.has_value())
        j["friendshipStatus"] = o.friendship_status.value();
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct GetSessionAttributeResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> value{};
};

inline auto from_json(nlohmann::json const& j, GetSessionAttributeResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("value") && !j.at("value").is_null() && j.at("value").is_string())
        o.value = j.at("value").get<std::string>();
}

inline auto to_json(nlohmann::json& j, GetSessionAttributeResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.value.has_value())
        j["value"] = o.value.value();
}

struct JoinDefaultChannelResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> channel_slug{};
};

inline auto from_json(nlohmann::json const& j, JoinDefaultChannelResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("channelSlug") && !j.at("channelSlug").is_null() && j.at("channelSlug").is_string())
        o.channel_slug = j.at("channelSlug").get<std::string>();
}

inline auto to_json(nlohmann::json& j, JoinDefaultChannelResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.channel_slug.has_value())
        j["channelSlug"] = o.channel_slug.value();
}

struct ListIncomingFriendsResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::vector<std::string>> friends_id{};
};

inline auto from_json(nlohmann::json const& j, ListIncomingFriendsResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendsId") && !j.at("friendsId").is_null())
        o.friends_id = parse_string_list(j.at("friendsId"));
}

inline auto to_json(nlohmann::json& j, ListIncomingFriendsResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friends_id.has_value())
        j["friendsId"] = o.friends_id.value();
}

struct ListIncomingFriendsWithTimeResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::vector<nlohmann::json>> data{};
};

inline auto from_json(nlohmann::json const& j, ListIncomingFriendsWithTimeResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, ListIncomingFriendsWithTimeResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.data.has_value())
        j["data"] = o.data.value();
}

struct ListOfFriendsResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::vector<std::string>> friends_id{};
};

inline auto from_json(nlohmann::json const& j, ListOfFriendsResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendsId") && !j.at("friendsId").is_null())
        o.friends_id = parse_string_list(j.at("friendsId"));
}

inline auto to_json(nlohmann::json& j, ListOfFriendsResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friends_id.has_value())
        j["friendsId"] = o.friends_id.value();
}

struct ListOutgoingFriendsResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::vector<std::string>> friends_id{};
};

inline auto from_json(nlohmann::json const& j, ListOutgoingFriendsResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendsId") && !j.at("friendsId").is_null())
        o.friends_id = parse_string_list(j.at("friendsId"));
}

inline auto to_json(nlohmann::json& j, ListOutgoingFriendsResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friends_id.has_value())
        j["friendsId"] = o.friends_id.value();
}

struct ListOutgoingFriendsWithTimeResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::vector<nlohmann::json>> data{};
};

inline auto from_json(nlohmann::json const& j, ListOutgoingFriendsWithTimeResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("data") && !j.at("data").is_null())
        o.data = j.at("data").get<std::vector<nlohmann::json>>();
}

inline auto to_json(nlohmann::json& j, ListOutgoingFriendsWithTimeResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.data.has_value())
        j["data"] = o.data.value();
}

struct OfflineNotificationResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, OfflineNotificationResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, OfflineNotificationResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct PartyChatResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, PartyChatResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, PartyChatResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct PartyCreateResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> invitation_token{};
    std::optional<std::vector<std::string>> invitees{};
    std::optional<std::string> leader{};
    std::optional<std::string> leader_id{};
    std::optional<std::vector<std::string>> members{};
    std::optional<std::string> party_id{};
    std::optional<std::string> party_code{};
};

inline auto from_json(nlohmann::json const& j, PartyCreateResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("invitationToken") && !j.at("invitationToken").is_null() && j.at("invitationToken").is_string())
        o.invitation_token = j.at("invitationToken").get<std::string>();
    if (j.contains("invitees") && !j.at("invitees").is_null())
        o.invitees = parse_string_list(j.at("invitees"));
    if (j.contains("leader") && !j.at("leader").is_null() && j.at("leader").is_string())
        o.leader = j.at("leader").get<std::string>();
    if (j.contains("leaderID") && !j.at("leaderID").is_null() && j.at("leaderID").is_string())
        o.leader_id = j.at("leaderID").get<std::string>();
    if (j.contains("members") && !j.at("members").is_null())
        o.members = parse_string_list(j.at("members"));
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
    if (j.contains("partyCode") && !j.at("partyCode").is_null() && j.at("partyCode").is_string())
        o.party_code = j.at("partyCode").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyCreateResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.invitation_token.has_value())
        j["invitationToken"] = o.invitation_token.value();
    if (o.invitees.has_value())
        j["invitees"] = o.invitees.value();
    if (o.leader.has_value())
        j["leader"] = o.leader.value();
    if (o.leader_id.has_value())
        j["leaderID"] = o.leader_id.value();
    if (o.members.has_value())
        j["members"] = o.members.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
    if (o.party_code.has_value())
        j["partyCode"] = o.party_code.value();
}

struct PartyDeleteCodeResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, PartyDeleteCodeResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, PartyDeleteCodeResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct PartyGenerateCodeResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> party_code{};
};

inline auto from_json(nlohmann::json const& j, PartyGenerateCodeResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("partyCode") && !j.at("partyCode").is_null() && j.at("partyCode").is_string())
        o.party_code = j.at("partyCode").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyGenerateCodeResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.party_code.has_value())
        j["partyCode"] = o.party_code.value();
}

struct PartyGetCodeResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> party_code{};
};

inline auto from_json(nlohmann::json const& j, PartyGetCodeResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("partyCode") && !j.at("partyCode").is_null() && j.at("partyCode").is_string())
        o.party_code = j.at("partyCode").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyGetCodeResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.party_code.has_value())
        j["partyCode"] = o.party_code.value();
}

struct PartyInfoResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes{};
    std::optional<std::string> invitation_token{};
    std::optional<std::vector<std::string>> invitees{};
    std::optional<std::string> leader{};
    std::optional<std::string> leader_id{};
    std::optional<std::vector<std::string>> members{};
    std::optional<std::string> party_id{};
    std::optional<int64_t> updated_at{};
};

inline auto from_json(nlohmann::json const& j, PartyInfoResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("custom_attributes") && !j.at("custom_attributes").is_null()) {
        auto const& v = j.at("custom_attributes");
        if (v.is_object()) {
            o.custom_attributes = v.get<std::map<std::string, nlohmann::json>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.custom_attributes = parsed.get<std::map<std::string, nlohmann::json>>();
        }
    }
    if (j.contains("invitationToken") && !j.at("invitationToken").is_null() && j.at("invitationToken").is_string())
        o.invitation_token = j.at("invitationToken").get<std::string>();
    if (j.contains("invitees") && !j.at("invitees").is_null())
        o.invitees = parse_string_list(j.at("invitees"));
    if (j.contains("leader") && !j.at("leader").is_null() && j.at("leader").is_string())
        o.leader = j.at("leader").get<std::string>();
    if (j.contains("leaderID") && !j.at("leaderID").is_null() && j.at("leaderID").is_string())
        o.leader_id = j.at("leaderID").get<std::string>();
    if (j.contains("members") && !j.at("members").is_null())
        o.members = parse_string_list(j.at("members"));
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = ::accelbyte::ws_json::read_int<int64_t>(j.at("updatedAt"));
}

inline auto to_json(nlohmann::json& j, PartyInfoResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.custom_attributes.has_value())
        j["custom_attributes"] = o.custom_attributes.value();
    if (o.invitation_token.has_value())
        j["invitationToken"] = o.invitation_token.value();
    if (o.invitees.has_value())
        j["invitees"] = o.invitees.value();
    if (o.leader.has_value())
        j["leader"] = o.leader.value();
    if (o.leader_id.has_value())
        j["leaderID"] = o.leader_id.value();
    if (o.members.has_value())
        j["members"] = o.members.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}

struct PartyInviteResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> invitee_id{};
    std::optional<bool> invitee_is_connected{};
};

inline auto from_json(nlohmann::json const& j, PartyInviteResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("inviteeID") && !j.at("inviteeID").is_null() && j.at("inviteeID").is_string())
        o.invitee_id = j.at("inviteeID").get<std::string>();
    if (j.contains("inviteeIsConnected") && !j.at("inviteeIsConnected").is_null())
        o.invitee_is_connected = ::accelbyte::ws_json::read_bool(j.at("inviteeIsConnected"));
}

inline auto to_json(nlohmann::json& j, PartyInviteResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.invitee_id.has_value())
        j["inviteeID"] = o.invitee_id.value();
    if (o.invitee_is_connected.has_value())
        j["inviteeIsConnected"] = o.invitee_is_connected.value();
}

struct PartyJoinResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> invitation_token{};
    std::optional<std::vector<std::string>> invitees{};
    std::optional<std::string> leader{};
    std::optional<std::string> leader_id{};
    std::optional<std::vector<std::string>> members{};
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyJoinResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("invitationToken") && !j.at("invitationToken").is_null() && j.at("invitationToken").is_string())
        o.invitation_token = j.at("invitationToken").get<std::string>();
    if (j.contains("invitees") && !j.at("invitees").is_null())
        o.invitees = parse_string_list(j.at("invitees"));
    if (j.contains("leader") && !j.at("leader").is_null() && j.at("leader").is_string())
        o.leader = j.at("leader").get<std::string>();
    if (j.contains("leaderID") && !j.at("leaderID").is_null() && j.at("leaderID").is_string())
        o.leader_id = j.at("leaderID").get<std::string>();
    if (j.contains("members") && !j.at("members").is_null())
        o.members = parse_string_list(j.at("members"));
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyJoinResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.invitation_token.has_value())
        j["invitationToken"] = o.invitation_token.value();
    if (o.invitees.has_value())
        j["invitees"] = o.invitees.value();
    if (o.leader.has_value())
        j["leader"] = o.leader.value();
    if (o.leader_id.has_value())
        j["leaderID"] = o.leader_id.value();
    if (o.members.has_value())
        j["members"] = o.members.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
}

struct PartyJoinViaCodeResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> invitation_token{};
    std::optional<std::vector<std::string>> invitees{};
    std::optional<std::string> leader{};
    std::optional<std::string> leader_id{};
    std::optional<std::vector<std::string>> members{};
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyJoinViaCodeResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("invitationToken") && !j.at("invitationToken").is_null() && j.at("invitationToken").is_string())
        o.invitation_token = j.at("invitationToken").get<std::string>();
    if (j.contains("invitees") && !j.at("invitees").is_null())
        o.invitees = parse_string_list(j.at("invitees"));
    if (j.contains("leader") && !j.at("leader").is_null() && j.at("leader").is_string())
        o.leader = j.at("leader").get<std::string>();
    if (j.contains("leaderID") && !j.at("leaderID").is_null() && j.at("leaderID").is_string())
        o.leader_id = j.at("leaderID").get<std::string>();
    if (j.contains("members") && !j.at("members").is_null())
        o.members = parse_string_list(j.at("members"));
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyJoinViaCodeResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.invitation_token.has_value())
        j["invitationToken"] = o.invitation_token.value();
    if (o.invitees.has_value())
        j["invitees"] = o.invitees.value();
    if (o.leader.has_value())
        j["leader"] = o.leader.value();
    if (o.leader_id.has_value())
        j["leaderID"] = o.leader_id.value();
    if (o.members.has_value())
        j["members"] = o.members.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
}

struct PartyKickResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, PartyKickResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("userID") && !j.at("userID").is_null() && j.at("userID").is_string())
        o.user_id = j.at("userID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyKickResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
}

struct PartyLeaveResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, PartyLeaveResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, PartyLeaveResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct PartyPromoteLeaderResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> invitation_token{};
    std::optional<std::vector<std::string>> invitees{};
    std::optional<std::string> leader{};
    std::optional<std::string> leader_id{};
    std::optional<std::vector<std::string>> members{};
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyPromoteLeaderResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("invitationToken") && !j.at("invitationToken").is_null() && j.at("invitationToken").is_string())
        o.invitation_token = j.at("invitationToken").get<std::string>();
    if (j.contains("invitees") && !j.at("invitees").is_null())
        o.invitees = parse_string_list(j.at("invitees"));
    if (j.contains("leader") && !j.at("leader").is_null() && j.at("leader").is_string())
        o.leader = j.at("leader").get<std::string>();
    if (j.contains("leaderID") && !j.at("leaderID").is_null() && j.at("leaderID").is_string())
        o.leader_id = j.at("leaderID").get<std::string>();
    if (j.contains("members") && !j.at("members").is_null())
        o.members = parse_string_list(j.at("members"));
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyPromoteLeaderResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.invitation_token.has_value())
        j["invitationToken"] = o.invitation_token.value();
    if (o.invitees.has_value())
        j["invitees"] = o.invitees.value();
    if (o.leader.has_value())
        j["leader"] = o.leader.value();
    if (o.leader_id.has_value())
        j["leaderID"] = o.leader_id.value();
    if (o.members.has_value())
        j["members"] = o.members.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
}

struct PartyRejectResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyRejectResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyRejectResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
}

struct PartySendNotifResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, PartySendNotifResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, PartySendNotifResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct PersonalChatHistoryResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> chat{};
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, PersonalChatHistoryResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("chat") && !j.at("chat").is_null() && j.at("chat").is_string())
        o.chat = j.at("chat").get<std::string>();
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PersonalChatHistoryResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.chat.has_value())
        j["chat"] = o.chat.value();
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct PersonalChatResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, PersonalChatResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, PersonalChatResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct RefreshTokenResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, RefreshTokenResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, RefreshTokenResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct RejectFriendsResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, RejectFriendsResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RejectFriendsResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct RequestFriendsByPublicIDResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, RequestFriendsByPublicIDResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RequestFriendsByPublicIDResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct RequestFriendsResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, RequestFriendsResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RequestFriendsResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct SendChannelChatResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, SendChannelChatResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, SendChannelChatResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct SetReadyConsentResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, SetReadyConsentResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, SetReadyConsentResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct SetRejectConsentResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, SetRejectConsentResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, SetRejectConsentResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct SetSessionAttributeResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, SetSessionAttributeResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, SetSessionAttributeResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct SetUserStatusResponse {
    int32_t code{0};
    int64_t id{0};
};

inline auto from_json(nlohmann::json const& j, SetUserStatusResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
}

inline auto to_json(nlohmann::json& j, SetUserStatusResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
}

struct StartMatchmakingResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> ticket_id{};
    std::optional<std::string> message{};
};

inline auto from_json(nlohmann::json const& j, StartMatchmakingResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("ticketId") && !j.at("ticketId").is_null() && j.at("ticketId").is_string())
        o.ticket_id = j.at("ticketId").get<std::string>();
    if (j.contains("message") && !j.at("message").is_null() && j.at("message").is_string())
        o.message = j.at("message").get<std::string>();
}

inline auto to_json(nlohmann::json& j, StartMatchmakingResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.ticket_id.has_value())
        j["ticketId"] = o.ticket_id.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
}

struct UnblockPlayerResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> namespace_{};
    std::optional<std::string> unblocked_user_id{};
};

inline auto from_json(nlohmann::json const& j, UnblockPlayerResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("unblockedUserId") && !j.at("unblockedUserId").is_null() && j.at("unblockedUserId").is_string())
        o.unblocked_user_id = j.at("unblockedUserId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UnblockPlayerResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.unblocked_user_id.has_value())
        j["unblockedUserId"] = o.unblocked_user_id.value();
}

struct UnfriendResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, UnfriendResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UnfriendResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct UserMetricResponse {
    int32_t code{0};
    int64_t id{0};
    std::optional<int64_t> player_count{};
};

inline auto from_json(nlohmann::json const& j, UserMetricResponse& o) -> void
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("playerCount") && !j.at("playerCount").is_null()) {
        auto const& v = j.at("playerCount");
        if (v.is_number())
            o.player_count = v.get<int64_t>();
        else if (v.is_string()) {
            try {
                o.player_count = static_cast<int64_t>(std::stoll(v.get<std::string>()));
            } catch (...) {
            }
        }
    }
}

inline auto to_json(nlohmann::json& j, UserMetricResponse const& o) -> void
{
    j = nlohmann::json::object();
    j["code"] = o.code;
    j["id"] = o.id;
    if (o.player_count.has_value())
        j["playerCount"] = o.player_count.value();
}

// ── Notification types ────────────────────────────────────────────────────────

struct AcceptFriendsNotif {
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, AcceptFriendsNotif& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, AcceptFriendsNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct BlockPlayerNotif {
    std::optional<std::string> blocked_user_id{};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, BlockPlayerNotif& o) -> void
{
    if (j.contains("blockedUserId") && !j.at("blockedUserId").is_null() && j.at("blockedUserId").is_string())
        o.blocked_user_id = j.at("blockedUserId").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null() && j.at("userId").is_string())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, BlockPlayerNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.blocked_user_id.has_value())
        j["blockedUserId"] = o.blocked_user_id.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct CancelFriendsNotif {
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, CancelFriendsNotif& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null() && j.at("userId").is_string())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, CancelFriendsNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct ChannelChatNotif {
    std::optional<std::string> channel_slug{};
    std::optional<std::string> from{};
    std::optional<std::string> payload{};
    std::optional<std::string> sent_at{};
};

inline auto from_json(nlohmann::json const& j, ChannelChatNotif& o) -> void
{
    if (j.contains("channelSlug") && !j.at("channelSlug").is_null() && j.at("channelSlug").is_string())
        o.channel_slug = j.at("channelSlug").get<std::string>();
    if (j.contains("from") && !j.at("from").is_null() && j.at("from").is_string())
        o.from = j.at("from").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("sentAt") && !j.at("sentAt").is_null() && j.at("sentAt").is_string())
        o.sent_at = j.at("sentAt").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ChannelChatNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.channel_slug.has_value())
        j["channelSlug"] = o.channel_slug.value();
    if (o.from.has_value())
        j["from"] = o.from.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
    if (o.sent_at.has_value())
        j["sentAt"] = o.sent_at.value();
}

struct ConnectNotif {
    std::optional<std::string> lobby_session_id{};
    std::optional<std::string> login_type{};
    std::optional<int64_t> reconnect_from_code{};
    std::optional<int64_t> sequence_id{};
    std::optional<int64_t> sequence_number{};
};

inline auto from_json(nlohmann::json const& j, ConnectNotif& o) -> void
{
    if (j.contains("lobbySessionID") && !j.at("lobbySessionID").is_null() && j.at("lobbySessionID").is_string())
        o.lobby_session_id = j.at("lobbySessionID").get<std::string>();
    if (j.contains("loginType") && !j.at("loginType").is_null() && j.at("loginType").is_string())
        o.login_type = j.at("loginType").get<std::string>();
    if (j.contains("reconnectFromCode") && !j.at("reconnectFromCode").is_null())
        o.reconnect_from_code = ::accelbyte::ws_json::read_int<int64_t>(j.at("reconnectFromCode"));
    if (j.contains("sequenceID") && !j.at("sequenceID").is_null())
        o.sequence_id = ::accelbyte::ws_json::read_int<int64_t>(j.at("sequenceID"));
    if (j.contains("sequenceNumber") && !j.at("sequenceNumber").is_null())
        o.sequence_number = ::accelbyte::ws_json::read_int<int64_t>(j.at("sequenceNumber"));
}

inline auto to_json(nlohmann::json& j, ConnectNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.lobby_session_id.has_value())
        j["lobbySessionID"] = o.lobby_session_id.value();
    if (o.login_type.has_value())
        j["loginType"] = o.login_type.value();
    if (o.reconnect_from_code.has_value())
        j["reconnectFromCode"] = o.reconnect_from_code.value();
    if (o.sequence_id.has_value())
        j["sequenceID"] = o.sequence_id.value();
    if (o.sequence_number.has_value())
        j["sequenceNumber"] = o.sequence_number.value();
}

struct DisconnectNotif {
    std::optional<std::string> connection_id{};
    std::optional<std::string> namespace_{};
};

inline auto from_json(nlohmann::json const& j, DisconnectNotif& o) -> void
{
    if (j.contains("connectionId") && !j.at("connectionId").is_null() && j.at("connectionId").is_string())
        o.connection_id = j.at("connectionId").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
}

inline auto to_json(nlohmann::json& j, DisconnectNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.connection_id.has_value())
        j["connectionId"] = o.connection_id.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
}

struct DsNotif {
    std::optional<std::vector<std::string>> alternate_i_ps{};
    std::optional<std::string> custom_attribute{};
    std::optional<std::string> deployment{};
    std::optional<std::string> server_version{};
    std::optional<std::string> image_version{};
    std::optional<std::string> ip{};
    std::optional<bool> is_ok{};
    std::optional<bool> is_override_game_version{};
    std::optional<std::string> last_update{};
    std::optional<std::string> match_id{};
    std::optional<std::string> message{};
    std::optional<std::string> namespace_{};
    std::optional<std::string> pod_name{};
    std::optional<int64_t> port{};
    std::optional<std::map<std::string, int64_t>> ports{};
    std::optional<std::string> protocol{};
    std::optional<std::string> provider{};
    std::optional<std::string> region{};
    std::optional<std::string> session_id{};
    std::optional<std::string> status{};
};

inline auto from_json(nlohmann::json const& j, DsNotif& o) -> void
{
    if (j.contains("alternateIPs") && !j.at("alternateIPs").is_null())
        o.alternate_i_ps = parse_string_list(j.at("alternateIPs"));
    if (j.contains("customAttribute") && !j.at("customAttribute").is_null() && j.at("customAttribute").is_string())
        o.custom_attribute = j.at("customAttribute").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null() && j.at("deployment").is_string())
        o.deployment = j.at("deployment").get<std::string>();
    if (j.contains("serverVersion") && !j.at("serverVersion").is_null() && j.at("serverVersion").is_string())
        o.server_version = j.at("serverVersion").get<std::string>();
    if (j.contains("imageVersion") && !j.at("imageVersion").is_null() && j.at("imageVersion").is_string())
        o.image_version = j.at("imageVersion").get<std::string>();
    if (j.contains("ip") && !j.at("ip").is_null() && j.at("ip").is_string())
        o.ip = j.at("ip").get<std::string>();
    if (j.contains("isOK") && !j.at("isOK").is_null())
        o.is_ok = ::accelbyte::ws_json::read_bool(j.at("isOK"));
    if (j.contains("isOverrideGameVersion") && !j.at("isOverrideGameVersion").is_null())
        o.is_override_game_version = ::accelbyte::ws_json::read_bool(j.at("isOverrideGameVersion"));
    if (j.contains("lastUpdate") && !j.at("lastUpdate").is_null() && j.at("lastUpdate").is_string())
        o.last_update = j.at("lastUpdate").get<std::string>();
    if (j.contains("matchId") && !j.at("matchId").is_null() && j.at("matchId").is_string())
        o.match_id = j.at("matchId").get<std::string>();
    if (j.contains("message") && !j.at("message").is_null() && j.at("message").is_string())
        o.message = j.at("message").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("podName") && !j.at("podName").is_null() && j.at("podName").is_string())
        o.pod_name = j.at("podName").get<std::string>();
    if (j.contains("port") && !j.at("port").is_null())
        o.port = ::accelbyte::ws_json::read_int<int64_t>(j.at("port"));
    if (j.contains("ports") && !j.at("ports").is_null()) {
        auto const& v = j.at("ports");
        if (v.is_object()) {
            o.ports = v.get<std::map<std::string, int64_t>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.ports = parsed.get<std::map<std::string, int64_t>>();
        }
    }
    if (j.contains("protocol") && !j.at("protocol").is_null() && j.at("protocol").is_string())
        o.protocol = j.at("protocol").get<std::string>();
    if (j.contains("provider") && !j.at("provider").is_null() && j.at("provider").is_string())
        o.provider = j.at("provider").get<std::string>();
    if (j.contains("region") && !j.at("region").is_null() && j.at("region").is_string())
        o.region = j.at("region").get<std::string>();
    if (j.contains("sessionId") && !j.at("sessionId").is_null() && j.at("sessionId").is_string())
        o.session_id = j.at("sessionId").get<std::string>();
    if (j.contains("status") && !j.at("status").is_null() && j.at("status").is_string())
        o.status = j.at("status").get<std::string>();
}

inline auto to_json(nlohmann::json& j, DsNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.alternate_i_ps.has_value())
        j["alternateIPs"] = o.alternate_i_ps.value();
    if (o.custom_attribute.has_value())
        j["customAttribute"] = o.custom_attribute.value();
    if (o.deployment.has_value())
        j["deployment"] = o.deployment.value();
    if (o.server_version.has_value())
        j["serverVersion"] = o.server_version.value();
    if (o.image_version.has_value())
        j["imageVersion"] = o.image_version.value();
    if (o.ip.has_value())
        j["ip"] = o.ip.value();
    if (o.is_ok.has_value())
        j["isOK"] = o.is_ok.value();
    if (o.is_override_game_version.has_value())
        j["isOverrideGameVersion"] = o.is_override_game_version.value();
    if (o.last_update.has_value())
        j["lastUpdate"] = o.last_update.value();
    if (o.match_id.has_value())
        j["matchId"] = o.match_id.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.pod_name.has_value())
        j["podName"] = o.pod_name.value();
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
        j["sessionId"] = o.session_id.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
}

struct ErrorNotif {
    std::optional<std::string> message{};
    std::optional<std::string> request_type{};
};

inline auto from_json(nlohmann::json const& j, ErrorNotif& o) -> void
{
    if (j.contains("message") && !j.at("message").is_null() && j.at("message").is_string())
        o.message = j.at("message").get<std::string>();
    if (j.contains("requestType") && !j.at("requestType").is_null() && j.at("requestType").is_string())
        o.request_type = j.at("requestType").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ErrorNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.request_type.has_value())
        j["requestType"] = o.request_type.value();
}

struct Heartbeat {
};

inline auto from_json(nlohmann::json const& j, Heartbeat& o) -> void
{
}

inline auto to_json(nlohmann::json& j, Heartbeat const& o) -> void
{
    j = nlohmann::json::object();
}

struct MatchmakingNotif {
    std::optional<std::vector<std::string>> counter_party_member{};
    std::optional<std::string> match_id{};
    std::optional<std::string> message{};
    std::optional<std::vector<std::string>> party_member{};
    std::optional<int64_t> duration{};
    std::optional<std::string> status{};
    std::optional<std::string> ticket_id{};
    std::optional<std::string> game_mode{};
    std::optional<std::string> deployment{};
    std::optional<std::string> client_version{};
    std::optional<bool> joinable{};
    std::optional<std::map<std::string, nlohmann::json>> matching_allies{};
    std::optional<std::string> region{};
    std::optional<int64_t> error_code{};
};

inline auto from_json(nlohmann::json const& j, MatchmakingNotif& o) -> void
{
    if (j.contains("counterPartyMember") && !j.at("counterPartyMember").is_null())
        o.counter_party_member = parse_string_list(j.at("counterPartyMember"));
    if (j.contains("matchId") && !j.at("matchId").is_null() && j.at("matchId").is_string())
        o.match_id = j.at("matchId").get<std::string>();
    if (j.contains("message") && !j.at("message").is_null() && j.at("message").is_string())
        o.message = j.at("message").get<std::string>();
    if (j.contains("partyMember") && !j.at("partyMember").is_null())
        o.party_member = parse_string_list(j.at("partyMember"));
    if (j.contains("duration") && !j.at("duration").is_null())
        o.duration = ::accelbyte::ws_json::read_int<int64_t>(j.at("duration"));
    if (j.contains("status") && !j.at("status").is_null() && j.at("status").is_string())
        o.status = j.at("status").get<std::string>();
    if (j.contains("ticketId") && !j.at("ticketId").is_null() && j.at("ticketId").is_string())
        o.ticket_id = j.at("ticketId").get<std::string>();
    if (j.contains("gameMode") && !j.at("gameMode").is_null() && j.at("gameMode").is_string())
        o.game_mode = j.at("gameMode").get<std::string>();
    if (j.contains("deployment") && !j.at("deployment").is_null() && j.at("deployment").is_string())
        o.deployment = j.at("deployment").get<std::string>();
    if (j.contains("clientVersion") && !j.at("clientVersion").is_null() && j.at("clientVersion").is_string())
        o.client_version = j.at("clientVersion").get<std::string>();
    if (j.contains("joinable") && !j.at("joinable").is_null())
        o.joinable = ::accelbyte::ws_json::read_bool(j.at("joinable"));
    if (j.contains("matchingAllies") && !j.at("matchingAllies").is_null()) {
        auto const& v = j.at("matchingAllies");
        if (v.is_object()) {
            o.matching_allies = v.get<std::map<std::string, nlohmann::json>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.matching_allies = parsed.get<std::map<std::string, nlohmann::json>>();
        }
    }
    if (j.contains("region") && !j.at("region").is_null() && j.at("region").is_string())
        o.region = j.at("region").get<std::string>();
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        o.error_code = ::accelbyte::ws_json::read_int<int64_t>(j.at("errorCode"));
}

inline auto to_json(nlohmann::json& j, MatchmakingNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.counter_party_member.has_value())
        j["counterPartyMember"] = o.counter_party_member.value();
    if (o.match_id.has_value())
        j["matchId"] = o.match_id.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.party_member.has_value())
        j["partyMember"] = o.party_member.value();
    if (o.duration.has_value())
        j["duration"] = o.duration.value();
    if (o.status.has_value())
        j["status"] = o.status.value();
    if (o.ticket_id.has_value())
        j["ticketId"] = o.ticket_id.value();
    if (o.game_mode.has_value())
        j["gameMode"] = o.game_mode.value();
    if (o.deployment.has_value())
        j["deployment"] = o.deployment.value();
    if (o.client_version.has_value())
        j["clientVersion"] = o.client_version.value();
    if (o.joinable.has_value())
        j["joinable"] = o.joinable.value();
    if (o.matching_allies.has_value())
        j["matchingAllies"] = o.matching_allies.value();
    if (o.region.has_value())
        j["region"] = o.region.value();
    if (o.error_code.has_value())
        j["errorCode"] = o.error_code.value();
}

struct MessageNotif {
    std::optional<std::string> from{};
    std::optional<std::string> payload{};
    std::optional<std::string> sent_at{};
    std::optional<int64_t> sequence_id{};
    std::optional<int64_t> sequence_number{};
    std::optional<std::string> to{};
    std::optional<std::string> topic{};
};

inline auto from_json(nlohmann::json const& j, MessageNotif& o) -> void
{
    if (j.contains("from") && !j.at("from").is_null() && j.at("from").is_string())
        o.from = j.at("from").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("sentAt") && !j.at("sentAt").is_null() && j.at("sentAt").is_string())
        o.sent_at = j.at("sentAt").get<std::string>();
    if (j.contains("sequenceID") && !j.at("sequenceID").is_null())
        o.sequence_id = ::accelbyte::ws_json::read_int<int64_t>(j.at("sequenceID"));
    if (j.contains("sequenceNumber") && !j.at("sequenceNumber").is_null())
        o.sequence_number = ::accelbyte::ws_json::read_int<int64_t>(j.at("sequenceNumber"));
    if (j.contains("to") && !j.at("to").is_null() && j.at("to").is_string())
        o.to = j.at("to").get<std::string>();
    if (j.contains("topic") && !j.at("topic").is_null() && j.at("topic").is_string())
        o.topic = j.at("topic").get<std::string>();
}

inline auto to_json(nlohmann::json& j, MessageNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.from.has_value())
        j["from"] = o.from.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
    if (o.sent_at.has_value())
        j["sentAt"] = o.sent_at.value();
    if (o.sequence_id.has_value())
        j["sequenceID"] = o.sequence_id.value();
    if (o.sequence_number.has_value())
        j["sequenceNumber"] = o.sequence_number.value();
    if (o.to.has_value())
        j["to"] = o.to.value();
    if (o.topic.has_value())
        j["topic"] = o.topic.value();
}

struct MessageSessionNotif {
    std::optional<std::string> from{};
    std::optional<std::string> payload{};
    std::optional<std::string> sent_at{};
    std::optional<std::string> to{};
    std::optional<std::string> topic{};
    std::optional<int64_t> sequence_id{};
    std::optional<int64_t> sequence_number{};
};

inline auto from_json(nlohmann::json const& j, MessageSessionNotif& o) -> void
{
    if (j.contains("from") && !j.at("from").is_null() && j.at("from").is_string())
        o.from = j.at("from").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("sentAt") && !j.at("sentAt").is_null() && j.at("sentAt").is_string())
        o.sent_at = j.at("sentAt").get<std::string>();
    if (j.contains("to") && !j.at("to").is_null() && j.at("to").is_string())
        o.to = j.at("to").get<std::string>();
    if (j.contains("topic") && !j.at("topic").is_null() && j.at("topic").is_string())
        o.topic = j.at("topic").get<std::string>();
    if (j.contains("sequenceID") && !j.at("sequenceID").is_null())
        o.sequence_id = ::accelbyte::ws_json::read_int<int64_t>(j.at("sequenceID"));
    if (j.contains("sequenceNumber") && !j.at("sequenceNumber").is_null())
        o.sequence_number = ::accelbyte::ws_json::read_int<int64_t>(j.at("sequenceNumber"));
}

inline auto to_json(nlohmann::json& j, MessageSessionNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.from.has_value())
        j["from"] = o.from.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
    if (o.sent_at.has_value())
        j["sentAt"] = o.sent_at.value();
    if (o.to.has_value())
        j["to"] = o.to.value();
    if (o.topic.has_value())
        j["topic"] = o.topic.value();
    if (o.sequence_id.has_value())
        j["sequenceID"] = o.sequence_id.value();
    if (o.sequence_number.has_value())
        j["sequenceNumber"] = o.sequence_number.value();
}

struct PartyChatNotif {
    std::optional<std::string> from{};
    std::optional<std::string> payload{};
    std::optional<std::string> received_at{};
    std::optional<std::string> to{};
};

inline auto from_json(nlohmann::json const& j, PartyChatNotif& o) -> void
{
    if (j.contains("from") && !j.at("from").is_null() && j.at("from").is_string())
        o.from = j.at("from").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("receivedAt") && !j.at("receivedAt").is_null() && j.at("receivedAt").is_string())
        o.received_at = j.at("receivedAt").get<std::string>();
    if (j.contains("to") && !j.at("to").is_null() && j.at("to").is_string())
        o.to = j.at("to").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyChatNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.from.has_value())
        j["from"] = o.from.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
    if (o.received_at.has_value())
        j["receivedAt"] = o.received_at.value();
    if (o.to.has_value())
        j["to"] = o.to.value();
}

struct PartyConnectNotif {
    std::optional<std::string> user_id{};
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyConnectNotif& o) -> void
{
    if (j.contains("userID") && !j.at("userID").is_null() && j.at("userID").is_string())
        o.user_id = j.at("userID").get<std::string>();
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyConnectNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
}

struct PartyDataUpdateNotif {
    std::optional<std::map<std::string, nlohmann::json>> custom_attribute{};
    std::optional<std::vector<std::string>> invitees{};
    std::optional<std::string> leader{};
    std::optional<std::vector<std::string>> members{};
    std::optional<std::string> namespace_{};
    std::optional<std::string> party_id{};
    std::optional<int64_t> updated_at{};
};

inline auto from_json(nlohmann::json const& j, PartyDataUpdateNotif& o) -> void
{
    if (j.contains("custom_attribute") && !j.at("custom_attribute").is_null()) {
        auto const& v = j.at("custom_attribute");
        if (v.is_object()) {
            o.custom_attribute = v.get<std::map<std::string, nlohmann::json>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.custom_attribute = parsed.get<std::map<std::string, nlohmann::json>>();
        }
    }
    if (j.contains("invitees") && !j.at("invitees").is_null())
        o.invitees = parse_string_list(j.at("invitees"));
    if (j.contains("leader") && !j.at("leader").is_null() && j.at("leader").is_string())
        o.leader = j.at("leader").get<std::string>();
    if (j.contains("members") && !j.at("members").is_null())
        o.members = parse_string_list(j.at("members"));
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("partyId") && !j.at("partyId").is_null() && j.at("partyId").is_string())
        o.party_id = j.at("partyId").get<std::string>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        o.updated_at = ::accelbyte::ws_json::read_int<int64_t>(j.at("updatedAt"));
}

inline auto to_json(nlohmann::json& j, PartyDataUpdateNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.custom_attribute.has_value())
        j["custom_attribute"] = o.custom_attribute.value();
    if (o.invitees.has_value())
        j["invitees"] = o.invitees.value();
    if (o.leader.has_value())
        j["leader"] = o.leader.value();
    if (o.members.has_value())
        j["members"] = o.members.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.party_id.has_value())
        j["partyId"] = o.party_id.value();
    if (o.updated_at.has_value())
        j["updatedAt"] = o.updated_at.value();
}

struct PartyDisconnectNotif {
    std::optional<std::string> user_id{};
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyDisconnectNotif& o) -> void
{
    if (j.contains("userID") && !j.at("userID").is_null() && j.at("userID").is_string())
        o.user_id = j.at("userID").get<std::string>();
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyDisconnectNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
}

struct PartyGetInvitedNotif {
    std::optional<std::string> from{};
    std::optional<std::string> invitation_token{};
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyGetInvitedNotif& o) -> void
{
    if (j.contains("from") && !j.at("from").is_null() && j.at("from").is_string())
        o.from = j.at("from").get<std::string>();
    if (j.contains("invitationToken") && !j.at("invitationToken").is_null() && j.at("invitationToken").is_string())
        o.invitation_token = j.at("invitationToken").get<std::string>();
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyGetInvitedNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.from.has_value())
        j["from"] = o.from.value();
    if (o.invitation_token.has_value())
        j["invitationToken"] = o.invitation_token.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
}

struct PartyInviteNotif {
    std::optional<std::string> invitee_id{};
    std::optional<std::string> inviter_id{};
    std::optional<bool> invitee_is_connected{};
};

inline auto from_json(nlohmann::json const& j, PartyInviteNotif& o) -> void
{
    if (j.contains("inviteeID") && !j.at("inviteeID").is_null() && j.at("inviteeID").is_string())
        o.invitee_id = j.at("inviteeID").get<std::string>();
    if (j.contains("inviterID") && !j.at("inviterID").is_null() && j.at("inviterID").is_string())
        o.inviter_id = j.at("inviterID").get<std::string>();
    if (j.contains("inviteeIsConnected") && !j.at("inviteeIsConnected").is_null())
        o.invitee_is_connected = ::accelbyte::ws_json::read_bool(j.at("inviteeIsConnected"));
}

inline auto to_json(nlohmann::json& j, PartyInviteNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.invitee_id.has_value())
        j["inviteeID"] = o.invitee_id.value();
    if (o.inviter_id.has_value())
        j["inviterID"] = o.inviter_id.value();
    if (o.invitee_is_connected.has_value())
        j["inviteeIsConnected"] = o.invitee_is_connected.value();
}

struct PartyJoinNotif {
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, PartyJoinNotif& o) -> void
{
    if (j.contains("userID") && !j.at("userID").is_null() && j.at("userID").is_string())
        o.user_id = j.at("userID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyJoinNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
}

struct PartyKickNotif {
    std::optional<std::string> leader_id{};
    std::optional<std::string> party_id{};
    std::optional<std::string> user_id{};
    std::optional<std::string> leader{};
};

inline auto from_json(nlohmann::json const& j, PartyKickNotif& o) -> void
{
    if (j.contains("leaderID") && !j.at("leaderID").is_null() && j.at("leaderID").is_string())
        o.leader_id = j.at("leaderID").get<std::string>();
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
    if (j.contains("userID") && !j.at("userID").is_null() && j.at("userID").is_string())
        o.user_id = j.at("userID").get<std::string>();
    if (j.contains("leader") && !j.at("leader").is_null() && j.at("leader").is_string())
        o.leader = j.at("leader").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyKickNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.leader_id.has_value())
        j["leaderID"] = o.leader_id.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
    if (o.leader.has_value())
        j["leader"] = o.leader.value();
}

struct PartyLeaveNotif {
    std::optional<std::string> leader_id{};
    std::optional<std::string> user_id{};
    std::optional<std::string> leader{};
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, PartyLeaveNotif& o) -> void
{
    if (j.contains("leaderID") && !j.at("leaderID").is_null() && j.at("leaderID").is_string())
        o.leader_id = j.at("leaderID").get<std::string>();
    if (j.contains("userID") && !j.at("userID").is_null() && j.at("userID").is_string())
        o.user_id = j.at("userID").get<std::string>();
    if (j.contains("leader") && !j.at("leader").is_null() && j.at("leader").is_string())
        o.leader = j.at("leader").get<std::string>();
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyLeaveNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.leader_id.has_value())
        j["leaderID"] = o.leader_id.value();
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
    if (o.leader.has_value())
        j["leader"] = o.leader.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
}

struct PartyNotif {
    std::optional<std::string> sender{};
    std::optional<std::string> topic{};
    std::optional<std::string> payload{};
};

inline auto from_json(nlohmann::json const& j, PartyNotif& o) -> void
{
    if (j.contains("sender") && !j.at("sender").is_null() && j.at("sender").is_string())
        o.sender = j.at("sender").get<std::string>();
    if (j.contains("topic") && !j.at("topic").is_null() && j.at("topic").is_string())
        o.topic = j.at("topic").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.sender.has_value())
        j["sender"] = o.sender.value();
    if (o.topic.has_value())
        j["topic"] = o.topic.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
}

struct PartyRejectNotif {
    std::optional<std::string> leader_id{};
    std::optional<std::string> party_id{};
    std::optional<std::string> user_id{};
    std::optional<std::string> leader{};
};

inline auto from_json(nlohmann::json const& j, PartyRejectNotif& o) -> void
{
    if (j.contains("leaderID") && !j.at("leaderID").is_null() && j.at("leaderID").is_string())
        o.leader_id = j.at("leaderID").get<std::string>();
    if (j.contains("partyID") && !j.at("partyID").is_null() && j.at("partyID").is_string())
        o.party_id = j.at("partyID").get<std::string>();
    if (j.contains("userID") && !j.at("userID").is_null() && j.at("userID").is_string())
        o.user_id = j.at("userID").get<std::string>();
    if (j.contains("leader") && !j.at("leader").is_null() && j.at("leader").is_string())
        o.leader = j.at("leader").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PartyRejectNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.leader_id.has_value())
        j["leaderID"] = o.leader_id.value();
    if (o.party_id.has_value())
        j["partyID"] = o.party_id.value();
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
    if (o.leader.has_value())
        j["leader"] = o.leader.value();
}

struct PersonalChatNotif {
    std::optional<std::string> from{};
    std::optional<std::string> payload{};
    std::optional<std::string> received_at{};
    std::optional<std::string> to{};
};

inline auto from_json(nlohmann::json const& j, PersonalChatNotif& o) -> void
{
    if (j.contains("from") && !j.at("from").is_null() && j.at("from").is_string())
        o.from = j.at("from").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null() && j.at("payload").is_string())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("receivedAt") && !j.at("receivedAt").is_null() && j.at("receivedAt").is_string())
        o.received_at = j.at("receivedAt").get<std::string>();
    if (j.contains("to") && !j.at("to").is_null() && j.at("to").is_string())
        o.to = j.at("to").get<std::string>();
}

inline auto to_json(nlohmann::json& j, PersonalChatNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.from.has_value())
        j["from"] = o.from.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
    if (o.received_at.has_value())
        j["receivedAt"] = o.received_at.value();
    if (o.to.has_value())
        j["to"] = o.to.value();
}

struct RejectFriendsNotif {
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, RejectFriendsNotif& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null() && j.at("userId").is_string())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RejectFriendsNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct RematchmakingNotif {
    std::optional<int64_t> ban_duration{};
};

inline auto from_json(nlohmann::json const& j, RematchmakingNotif& o) -> void
{
    if (j.contains("banDuration") && !j.at("banDuration").is_null())
        o.ban_duration = ::accelbyte::ws_json::read_int<int64_t>(j.at("banDuration"));
}

inline auto to_json(nlohmann::json& j, RematchmakingNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.ban_duration.has_value())
        j["banDuration"] = o.ban_duration.value();
}

struct RequestFriendsNotif {
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, RequestFriendsNotif& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, RequestFriendsNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct SetReadyConsentNotif {
    std::optional<std::string> match_id{};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, SetReadyConsentNotif& o) -> void
{
    if (j.contains("matchId") && !j.at("matchId").is_null() && j.at("matchId").is_string())
        o.match_id = j.at("matchId").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null() && j.at("userId").is_string())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SetReadyConsentNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.match_id.has_value())
        j["matchId"] = o.match_id.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct SetRejectConsentNotif {
    std::optional<std::string> match_id{};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, SetRejectConsentNotif& o) -> void
{
    if (j.contains("matchId") && !j.at("matchId").is_null() && j.at("matchId").is_string())
        o.match_id = j.at("matchId").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null() && j.at("userId").is_string())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SetRejectConsentNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.match_id.has_value())
        j["matchId"] = o.match_id.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct ShutdownNotif {
    std::optional<std::string> message{};
};

inline auto from_json(nlohmann::json const& j, ShutdownNotif& o) -> void
{
    if (j.contains("message") && !j.at("message").is_null() && j.at("message").is_string())
        o.message = j.at("message").get<std::string>();
}

inline auto to_json(nlohmann::json& j, ShutdownNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.message.has_value())
        j["message"] = o.message.value();
}

struct SignalingP2PNotif {
    std::optional<std::string> destination_id{};
    std::optional<std::string> message{};
};

inline auto from_json(nlohmann::json const& j, SignalingP2PNotif& o) -> void
{
    if (j.contains("destinationId") && !j.at("destinationId").is_null() && j.at("destinationId").is_string())
        o.destination_id = j.at("destinationId").get<std::string>();
    if (j.contains("message") && !j.at("message").is_null() && j.at("message").is_string())
        o.message = j.at("message").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SignalingP2PNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.destination_id.has_value())
        j["destinationId"] = o.destination_id.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
}

struct SystemComponentsStatus {
    std::optional<std::map<std::string, bool>> components{};
};

inline auto from_json(nlohmann::json const& j, SystemComponentsStatus& o) -> void
{
    if (j.contains("components") && !j.at("components").is_null()) {
        auto const& v = j.at("components");
        if (v.is_object()) {
            o.components = v.get<std::map<std::string, bool>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.components = parsed.get<std::map<std::string, bool>>();
        }
    }
}

inline auto to_json(nlohmann::json& j, SystemComponentsStatus const& o) -> void
{
    j = nlohmann::json::object();
    if (o.components.has_value())
        j["components"] = o.components.value();
}

struct UnblockPlayerNotif {
    std::optional<std::string> unblocked_user_id{};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, UnblockPlayerNotif& o) -> void
{
    if (j.contains("unblockedUserId") && !j.at("unblockedUserId").is_null() && j.at("unblockedUserId").is_string())
        o.unblocked_user_id = j.at("unblockedUserId").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null() && j.at("userId").is_string())
        o.user_id = j.at("userId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UnblockPlayerNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.unblocked_user_id.has_value())
        j["unblockedUserId"] = o.unblocked_user_id.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}

struct UnfriendNotif {
    std::optional<std::string> friend_id{};
};

inline auto from_json(nlohmann::json const& j, UnfriendNotif& o) -> void
{
    if (j.contains("friendId") && !j.at("friendId").is_null() && j.at("friendId").is_string())
        o.friend_id = j.at("friendId").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UnfriendNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
}

struct UserBannedNotification {
    std::optional<std::string> user_id{};
    std::optional<std::string> namespace_{};
    std::optional<std::string> ban{};
    std::optional<std::string> reason{};
    std::optional<std::string> end_date{};
    std::optional<bool> enable{};
};

inline auto from_json(nlohmann::json const& j, UserBannedNotification& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null() && j.at("userId").is_string())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("namespace") && !j.at("namespace").is_null() && j.at("namespace").is_string())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("ban") && !j.at("ban").is_null() && j.at("ban").is_string())
        o.ban = j.at("ban").get<std::string>();
    if (j.contains("reason") && !j.at("reason").is_null() && j.at("reason").is_string())
        o.reason = j.at("reason").get<std::string>();
    if (j.contains("endDate") && !j.at("endDate").is_null() && j.at("endDate").is_string())
        o.end_date = j.at("endDate").get<std::string>();
    if (j.contains("enable") && !j.at("enable").is_null())
        o.enable = ::accelbyte::ws_json::read_bool(j.at("enable"));
}

inline auto to_json(nlohmann::json& j, UserBannedNotification const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.ban.has_value())
        j["ban"] = o.ban.value();
    if (o.reason.has_value())
        j["reason"] = o.reason.value();
    if (o.end_date.has_value())
        j["endDate"] = o.end_date.value();
    if (o.enable.has_value())
        j["enable"] = o.enable.value();
}

struct UserStatusNotif {
    std::optional<std::string> activity{};
    std::optional<std::string> availability{};
    std::optional<std::string> last_seen_at{};
    std::optional<std::string> platform{};
    std::optional<std::string> user_id{};
};

inline auto from_json(nlohmann::json const& j, UserStatusNotif& o) -> void
{
    if (j.contains("activity") && !j.at("activity").is_null() && j.at("activity").is_string())
        o.activity = j.at("activity").get<std::string>();
    if (j.contains("availability") && !j.at("availability").is_null() && j.at("availability").is_string())
        o.availability = j.at("availability").get<std::string>();
    if (j.contains("lastSeenAt") && !j.at("lastSeenAt").is_null() && j.at("lastSeenAt").is_string())
        o.last_seen_at = j.at("lastSeenAt").get<std::string>();
    if (j.contains("platform") && !j.at("platform").is_null() && j.at("platform").is_string())
        o.platform = j.at("platform").get<std::string>();
    if (j.contains("userID") && !j.at("userID").is_null() && j.at("userID").is_string())
        o.user_id = j.at("userID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, UserStatusNotif const& o) -> void
{
    j = nlohmann::json::object();
    if (o.activity.has_value())
        j["activity"] = o.activity.value();
    if (o.availability.has_value())
        j["availability"] = o.availability.value();
    if (o.last_seen_at.has_value())
        j["lastSeenAt"] = o.last_seen_at.value();
    if (o.platform.has_value())
        j["platform"] = o.platform.value();
    if (o.user_id.has_value())
        j["userID"] = o.user_id.value();
}

struct UserUnbannedNotification {
    std::optional<std::string> user_id{};
    std::optional<std::string> ban{};
    std::optional<std::string> reason{};
    std::optional<std::string> end_date{};
    std::optional<bool> enable{};
};

inline auto from_json(nlohmann::json const& j, UserUnbannedNotification& o) -> void
{
    if (j.contains("userId") && !j.at("userId").is_null() && j.at("userId").is_string())
        o.user_id = j.at("userId").get<std::string>();
    if (j.contains("ban") && !j.at("ban").is_null() && j.at("ban").is_string())
        o.ban = j.at("ban").get<std::string>();
    if (j.contains("reason") && !j.at("reason").is_null() && j.at("reason").is_string())
        o.reason = j.at("reason").get<std::string>();
    if (j.contains("endDate") && !j.at("endDate").is_null() && j.at("endDate").is_string())
        o.end_date = j.at("endDate").get<std::string>();
    if (j.contains("enable") && !j.at("enable").is_null())
        o.enable = ::accelbyte::ws_json::read_bool(j.at("enable"));
}

inline auto to_json(nlohmann::json& j, UserUnbannedNotification const& o) -> void
{
    j = nlohmann::json::object();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
    if (o.ban.has_value())
        j["ban"] = o.ban.value();
    if (o.reason.has_value())
        j["reason"] = o.reason.value();
    if (o.end_date.has_value())
        j["endDate"] = o.end_date.value();
    if (o.enable.has_value())
        j["enable"] = o.enable.value();
}

struct SessionV2PartyInvited {
    std::optional<std::string> party_id{};
    std::optional<std::string> sender_id{};
    std::optional<std::string> code{};
    std::optional<std::string> expired_at{};
    std::optional<std::map<std::string, std::string>> metadata{};
};

inline auto from_json(nlohmann::json const& j, SessionV2PartyInvited& o) -> void
{
    if (j.contains("PartyID") && !j.at("PartyID").is_null() && j.at("PartyID").is_string())
        o.party_id = j.at("PartyID").get<std::string>();
    if (j.contains("SenderID") && !j.at("SenderID").is_null() && j.at("SenderID").is_string())
        o.sender_id = j.at("SenderID").get<std::string>();
    if (j.contains("Code") && !j.at("Code").is_null() && j.at("Code").is_string())
        o.code = j.at("Code").get<std::string>();
    if (j.contains("ExpiredAt") && !j.at("ExpiredAt").is_null() && j.at("ExpiredAt").is_string())
        o.expired_at = j.at("ExpiredAt").get<std::string>();
    if (j.contains("Metadata") && !j.at("Metadata").is_null()) {
        auto const& v = j.at("Metadata");
        if (v.is_object()) {
            o.metadata = v.get<std::map<std::string, std::string>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.metadata = parsed.get<std::map<std::string, std::string>>();
        }
    }
}

inline auto to_json(nlohmann::json& j, SessionV2PartyInvited const& o) -> void
{
    j = nlohmann::json::object();
    if (o.party_id.has_value())
        j["PartyID"] = o.party_id.value();
    if (o.sender_id.has_value())
        j["SenderID"] = o.sender_id.value();
    if (o.code.has_value())
        j["Code"] = o.code.value();
    if (o.expired_at.has_value())
        j["ExpiredAt"] = o.expired_at.value();
    if (o.metadata.has_value())
        j["Metadata"] = o.metadata.value();
}

struct SessionV2PartyJoined {
    std::optional<std::string> party_id{};
    std::optional<std::vector<SessionV2MemberData>> members{};
};

inline auto from_json(nlohmann::json const& j, SessionV2PartyJoined& o) -> void
{
    if (j.contains("PartyID") && !j.at("PartyID").is_null() && j.at("PartyID").is_string())
        o.party_id = j.at("PartyID").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionV2MemberData>>();
}

inline auto to_json(nlohmann::json& j, SessionV2PartyJoined const& o) -> void
{
    j = nlohmann::json::object();
    if (o.party_id.has_value())
        j["PartyID"] = o.party_id.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
}

struct SessionV2PartyMembersChanged {
    std::optional<std::string> joiner_id{};
    std::optional<std::string> leader_id{};
    std::optional<std::vector<SessionV2MemberData>> members{};
};

inline auto from_json(nlohmann::json const& j, SessionV2PartyMembersChanged& o) -> void
{
    if (j.contains("JoinerID") && !j.at("JoinerID").is_null() && j.at("JoinerID").is_string())
        o.joiner_id = j.at("JoinerID").get<std::string>();
    if (j.contains("LeaderID") && !j.at("LeaderID").is_null() && j.at("LeaderID").is_string())
        o.leader_id = j.at("LeaderID").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionV2MemberData>>();
}

inline auto to_json(nlohmann::json& j, SessionV2PartyMembersChanged const& o) -> void
{
    j = nlohmann::json::object();
    if (o.joiner_id.has_value())
        j["JoinerID"] = o.joiner_id.value();
    if (o.leader_id.has_value())
        j["LeaderID"] = o.leader_id.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
}

struct SessionV2PartyRejected {
    std::optional<std::string> party_id{};
    std::optional<std::string> rejected_id{};
    std::optional<std::vector<SessionV2MemberData>> members{};
};

inline auto from_json(nlohmann::json const& j, SessionV2PartyRejected& o) -> void
{
    if (j.contains("PartyID") && !j.at("PartyID").is_null() && j.at("PartyID").is_string())
        o.party_id = j.at("PartyID").get<std::string>();
    if (j.contains("RejectedID") && !j.at("RejectedID").is_null() && j.at("RejectedID").is_string())
        o.rejected_id = j.at("RejectedID").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionV2MemberData>>();
}

inline auto to_json(nlohmann::json& j, SessionV2PartyRejected const& o) -> void
{
    j = nlohmann::json::object();
    if (o.party_id.has_value())
        j["PartyID"] = o.party_id.value();
    if (o.rejected_id.has_value())
        j["RejectedID"] = o.rejected_id.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
}

struct SessionV2PartyCancelled {
    std::optional<std::string> party_id{};
    std::optional<std::vector<std::string>> cancelled_user_i_ds{};
    std::optional<std::vector<SessionV2MemberData>> members{};
};

inline auto from_json(nlohmann::json const& j, SessionV2PartyCancelled& o) -> void
{
    if (j.contains("PartyID") && !j.at("PartyID").is_null() && j.at("PartyID").is_string())
        o.party_id = j.at("PartyID").get<std::string>();
    if (j.contains("CancelledUserIDs") && !j.at("CancelledUserIDs").is_null())
        o.cancelled_user_i_ds = parse_string_list(j.at("CancelledUserIDs"));
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionV2MemberData>>();
}

inline auto to_json(nlohmann::json& j, SessionV2PartyCancelled const& o) -> void
{
    j = nlohmann::json::object();
    if (o.party_id.has_value())
        j["PartyID"] = o.party_id.value();
    if (o.cancelled_user_i_ds.has_value())
        j["CancelledUserIDs"] = o.cancelled_user_i_ds.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
}

struct SessionV2PartyKicked {
    std::optional<std::string> party_id{};
};

inline auto from_json(nlohmann::json const& j, SessionV2PartyKicked& o) -> void
{
    if (j.contains("PartyID") && !j.at("PartyID").is_null() && j.at("PartyID").is_string())
        o.party_id = j.at("PartyID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SessionV2PartyKicked const& o) -> void
{
    j = nlohmann::json::object();
    if (o.party_id.has_value())
        j["PartyID"] = o.party_id.value();
}

struct SessionV2PartyUpdated {
    std::optional<std::string> id{};
    std::optional<std::string> namespace_{};
    std::optional<std::string> leader_id{};
    std::optional<std::string> configuration_name{};
    std::optional<std::string> created_by{};
    std::optional<std::vector<SessionV2MemberData>> members{};
    std::optional<std::map<std::string, nlohmann::json>> attributes{};
    std::optional<std::string> created_at{};
    std::optional<std::string> updated_at{};
    std::optional<int32_t> version{};
};

inline auto from_json(nlohmann::json const& j, SessionV2PartyUpdated& o) -> void
{
    if (j.contains("ID") && !j.at("ID").is_null() && j.at("ID").is_string())
        o.id = j.at("ID").get<std::string>();
    if (j.contains("Namespace") && !j.at("Namespace").is_null() && j.at("Namespace").is_string())
        o.namespace_ = j.at("Namespace").get<std::string>();
    if (j.contains("LeaderID") && !j.at("LeaderID").is_null() && j.at("LeaderID").is_string())
        o.leader_id = j.at("LeaderID").get<std::string>();
    if (j.contains("ConfigurationName") && !j.at("ConfigurationName").is_null() && j.at("ConfigurationName").is_string())
        o.configuration_name = j.at("ConfigurationName").get<std::string>();
    if (j.contains("CreatedBy") && !j.at("CreatedBy").is_null() && j.at("CreatedBy").is_string())
        o.created_by = j.at("CreatedBy").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionV2MemberData>>();
    if (j.contains("Attributes") && !j.at("Attributes").is_null()) {
        auto const& v = j.at("Attributes");
        if (v.is_object()) {
            o.attributes = v.get<std::map<std::string, nlohmann::json>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.attributes = parsed.get<std::map<std::string, nlohmann::json>>();
        }
    }
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null() && j.at("CreatedAt").is_string())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null() && j.at("UpdatedAt").is_string())
        o.updated_at = j.at("UpdatedAt").get<std::string>();
    if (j.contains("Version") && !j.at("Version").is_null())
        o.version = ::accelbyte::ws_json::read_int<int32_t>(j.at("Version"));
}

inline auto to_json(nlohmann::json& j, SessionV2PartyUpdated const& o) -> void
{
    j = nlohmann::json::object();
    if (o.id.has_value())
        j["ID"] = o.id.value();
    if (o.namespace_.has_value())
        j["Namespace"] = o.namespace_.value();
    if (o.leader_id.has_value())
        j["LeaderID"] = o.leader_id.value();
    if (o.configuration_name.has_value())
        j["ConfigurationName"] = o.configuration_name.value();
    if (o.created_by.has_value())
        j["CreatedBy"] = o.created_by.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
    if (o.attributes.has_value())
        j["Attributes"] = o.attributes.value();
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.updated_at.has_value())
        j["UpdatedAt"] = o.updated_at.value();
    if (o.version.has_value())
        j["Version"] = o.version.value();
}

struct SessionV2GameInvited {
    std::optional<std::string> session_id{};
    std::optional<std::string> sender_id{};
    std::optional<std::string> expired_at{};
    std::optional<std::map<std::string, std::string>> metadata{};
};

inline auto from_json(nlohmann::json const& j, SessionV2GameInvited& o) -> void
{
    if (j.contains("SessionID") && !j.at("SessionID").is_null() && j.at("SessionID").is_string())
        o.session_id = j.at("SessionID").get<std::string>();
    if (j.contains("SenderID") && !j.at("SenderID").is_null() && j.at("SenderID").is_string())
        o.sender_id = j.at("SenderID").get<std::string>();
    if (j.contains("ExpiredAt") && !j.at("ExpiredAt").is_null() && j.at("ExpiredAt").is_string())
        o.expired_at = j.at("ExpiredAt").get<std::string>();
    if (j.contains("Metadata") && !j.at("Metadata").is_null()) {
        auto const& v = j.at("Metadata");
        if (v.is_object()) {
            o.metadata = v.get<std::map<std::string, std::string>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.metadata = parsed.get<std::map<std::string, std::string>>();
        }
    }
}

inline auto to_json(nlohmann::json& j, SessionV2GameInvited const& o) -> void
{
    j = nlohmann::json::object();
    if (o.session_id.has_value())
        j["SessionID"] = o.session_id.value();
    if (o.sender_id.has_value())
        j["SenderID"] = o.sender_id.value();
    if (o.expired_at.has_value())
        j["ExpiredAt"] = o.expired_at.value();
    if (o.metadata.has_value())
        j["Metadata"] = o.metadata.value();
}

struct SessionV2GameJoined {
    std::optional<std::string> session_id{};
    std::optional<std::vector<SessionV2MemberData>> members{};
};

inline auto from_json(nlohmann::json const& j, SessionV2GameJoined& o) -> void
{
    if (j.contains("SessionID") && !j.at("SessionID").is_null() && j.at("SessionID").is_string())
        o.session_id = j.at("SessionID").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionV2MemberData>>();
}

inline auto to_json(nlohmann::json& j, SessionV2GameJoined const& o) -> void
{
    j = nlohmann::json::object();
    if (o.session_id.has_value())
        j["SessionID"] = o.session_id.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
}

struct SessionV2GameKicked {
    std::optional<std::string> session_id{};
};

inline auto from_json(nlohmann::json const& j, SessionV2GameKicked& o) -> void
{
    if (j.contains("SessionID") && !j.at("SessionID").is_null() && j.at("SessionID").is_string())
        o.session_id = j.at("SessionID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SessionV2GameKicked const& o) -> void
{
    j = nlohmann::json::object();
    if (o.session_id.has_value())
        j["SessionID"] = o.session_id.value();
}

struct SessionV2GameRejected {
    std::optional<std::string> session_id{};
    std::optional<std::string> rejected_id{};
    std::optional<std::vector<SessionV2MemberData>> members{};
};

inline auto from_json(nlohmann::json const& j, SessionV2GameRejected& o) -> void
{
    if (j.contains("SessionID") && !j.at("SessionID").is_null() && j.at("SessionID").is_string())
        o.session_id = j.at("SessionID").get<std::string>();
    if (j.contains("RejectedID") && !j.at("RejectedID").is_null() && j.at("RejectedID").is_string())
        o.rejected_id = j.at("RejectedID").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionV2MemberData>>();
}

inline auto to_json(nlohmann::json& j, SessionV2GameRejected const& o) -> void
{
    j = nlohmann::json::object();
    if (o.session_id.has_value())
        j["SessionID"] = o.session_id.value();
    if (o.rejected_id.has_value())
        j["RejectedID"] = o.rejected_id.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
}

struct SessionV2GameMembersChanged {
    std::optional<std::string> joiner_id{};
    std::optional<std::string> leader_id{};
    std::optional<std::vector<SessionV2MemberData>> members{};
};

inline auto from_json(nlohmann::json const& j, SessionV2GameMembersChanged& o) -> void
{
    if (j.contains("JoinerID") && !j.at("JoinerID").is_null() && j.at("JoinerID").is_string())
        o.joiner_id = j.at("JoinerID").get<std::string>();
    if (j.contains("LeaderID") && !j.at("LeaderID").is_null() && j.at("LeaderID").is_string())
        o.leader_id = j.at("LeaderID").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionV2MemberData>>();
}

inline auto to_json(nlohmann::json& j, SessionV2GameMembersChanged const& o) -> void
{
    j = nlohmann::json::object();
    if (o.joiner_id.has_value())
        j["JoinerID"] = o.joiner_id.value();
    if (o.leader_id.has_value())
        j["LeaderID"] = o.leader_id.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
}

struct SessionV2GameUpdated {
    std::optional<std::string> id{};
    std::optional<std::string> namespace_{};
    std::optional<std::string> leader_id{};
    std::optional<std::vector<SessionV2MemberData>> members{};
    std::optional<std::map<std::string, nlohmann::json>> attributes{};
    std::optional<std::string> created_at{};
    std::optional<std::string> updated_at{};
    std::optional<int32_t> version{};
};

inline auto from_json(nlohmann::json const& j, SessionV2GameUpdated& o) -> void
{
    if (j.contains("ID") && !j.at("ID").is_null() && j.at("ID").is_string())
        o.id = j.at("ID").get<std::string>();
    if (j.contains("Namespace") && !j.at("Namespace").is_null() && j.at("Namespace").is_string())
        o.namespace_ = j.at("Namespace").get<std::string>();
    if (j.contains("LeaderID") && !j.at("LeaderID").is_null() && j.at("LeaderID").is_string())
        o.leader_id = j.at("LeaderID").get<std::string>();
    if (j.contains("Members") && !j.at("Members").is_null())
        o.members = j.at("Members").get<std::vector<SessionV2MemberData>>();
    if (j.contains("Attributes") && !j.at("Attributes").is_null()) {
        auto const& v = j.at("Attributes");
        if (v.is_object()) {
            o.attributes = v.get<std::map<std::string, nlohmann::json>>();
        } else if (v.is_string()) {
            auto const parsed = nlohmann::json::parse(v.get<std::string>(), nullptr, false);
            if (parsed.is_object())
                o.attributes = parsed.get<std::map<std::string, nlohmann::json>>();
        }
    }
    if (j.contains("CreatedAt") && !j.at("CreatedAt").is_null() && j.at("CreatedAt").is_string())
        o.created_at = j.at("CreatedAt").get<std::string>();
    if (j.contains("UpdatedAt") && !j.at("UpdatedAt").is_null() && j.at("UpdatedAt").is_string())
        o.updated_at = j.at("UpdatedAt").get<std::string>();
    if (j.contains("Version") && !j.at("Version").is_null())
        o.version = ::accelbyte::ws_json::read_int<int32_t>(j.at("Version"));
}

inline auto to_json(nlohmann::json& j, SessionV2GameUpdated const& o) -> void
{
    j = nlohmann::json::object();
    if (o.id.has_value())
        j["ID"] = o.id.value();
    if (o.namespace_.has_value())
        j["Namespace"] = o.namespace_.value();
    if (o.leader_id.has_value())
        j["LeaderID"] = o.leader_id.value();
    if (o.members.has_value())
        j["Members"] = o.members.value();
    if (o.attributes.has_value())
        j["Attributes"] = o.attributes.value();
    if (o.created_at.has_value())
        j["CreatedAt"] = o.created_at.value();
    if (o.updated_at.has_value())
        j["UpdatedAt"] = o.updated_at.value();
    if (o.version.has_value())
        j["Version"] = o.version.value();
}

struct SessionV2GameEnded {
    std::optional<std::string> session_id{};
};

inline auto from_json(nlohmann::json const& j, SessionV2GameEnded& o) -> void
{
    if (j.contains("SessionID") && !j.at("SessionID").is_null() && j.at("SessionID").is_string())
        o.session_id = j.at("SessionID").get<std::string>();
}

inline auto to_json(nlohmann::json& j, SessionV2GameEnded const& o) -> void
{
    j = nlohmann::json::object();
    if (o.session_id.has_value())
        j["SessionID"] = o.session_id.value();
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

class LobbyWsService {
public:
    explicit LobbyWsService(
        IWebSocketConnection& conn,
        IAccelByteInstance* sdk = nullptr);

    LobbyWsService(LobbyWsService const&) = delete;
    auto operator=(LobbyWsService const&) -> LobbyWsService& = delete;
    LobbyWsService(LobbyWsService&&) = delete;
    auto operator=(LobbyWsService&&) -> LobbyWsService& = delete;
    ~LobbyWsService();

    auto connect(std::unordered_map<std::string, std::string> const& extra_headers = {}) -> void;
    auto disconnect() -> void;
    // The session id the connect header carries: set by with_*(), or issued by the server.
    [[nodiscard]] auto session_id() const -> std::string;

    // ── Notification buses (pub-sub) ─────────────────────────────────────────
    EventBus<Expected<AcceptFriendsNotif, WsError>> on_accept_friends_notif;
    EventBus<Expected<BlockPlayerNotif, WsError>> on_block_player_notif;
    EventBus<Expected<CancelFriendsNotif, WsError>> on_cancel_friends_notif;
    EventBus<Expected<ChannelChatNotif, WsError>> on_channel_chat_notif;
    EventBus<Expected<ConnectNotif, WsError>> on_connect_notif;
    EventBus<Expected<DisconnectNotif, WsError>> on_disconnect_notif;
    EventBus<Expected<DsNotif, WsError>> on_ds_notif;
    EventBus<Expected<ErrorNotif, WsError>> on_error_notif;
    EventBus<Expected<Heartbeat, WsError>> on_heartbeat;
    EventBus<Expected<MatchmakingNotif, WsError>> on_matchmaking_notif;
    EventBus<Expected<MessageNotif, WsError>> on_message_notif;
    EventBus<Expected<MessageSessionNotif, WsError>> on_message_session_notif;
    EventBus<Expected<PartyChatNotif, WsError>> on_party_chat_notif;
    EventBus<Expected<PartyConnectNotif, WsError>> on_party_connect_notif;
    EventBus<Expected<PartyDataUpdateNotif, WsError>> on_party_data_update_notif;
    EventBus<Expected<PartyDisconnectNotif, WsError>> on_party_disconnect_notif;
    EventBus<Expected<PartyGetInvitedNotif, WsError>> on_party_get_invited_notif;
    EventBus<Expected<PartyInviteNotif, WsError>> on_party_invite_notif;
    EventBus<Expected<PartyJoinNotif, WsError>> on_party_join_notif;
    EventBus<Expected<PartyKickNotif, WsError>> on_party_kick_notif;
    EventBus<Expected<PartyLeaveNotif, WsError>> on_party_leave_notif;
    EventBus<Expected<PartyNotif, WsError>> on_party_notif;
    EventBus<Expected<PartyRejectNotif, WsError>> on_party_reject_notif;
    EventBus<Expected<PersonalChatNotif, WsError>> on_personal_chat_notif;
    EventBus<Expected<RejectFriendsNotif, WsError>> on_reject_friends_notif;
    EventBus<Expected<RematchmakingNotif, WsError>> on_rematchmaking_notif;
    EventBus<Expected<RequestFriendsNotif, WsError>> on_request_friends_notif;
    EventBus<Expected<SetReadyConsentNotif, WsError>> on_set_ready_consent_notif;
    EventBus<Expected<SetRejectConsentNotif, WsError>> on_set_reject_consent_notif;
    EventBus<Expected<ShutdownNotif, WsError>> on_shutdown_notif;
    EventBus<Expected<SignalingP2PNotif, WsError>> on_signaling_p2p_notif;
    EventBus<Expected<SystemComponentsStatus, WsError>> on_system_components_status;
    EventBus<Expected<UnblockPlayerNotif, WsError>> on_unblock_player_notif;
    EventBus<Expected<UnfriendNotif, WsError>> on_unfriend_notif;
    EventBus<Expected<UserBannedNotification, WsError>> on_user_banned_notification;
    EventBus<Expected<UserStatusNotif, WsError>> on_user_status_notif;
    EventBus<Expected<UserUnbannedNotification, WsError>> on_user_unbanned_notification;
    EventBus<Expected<SessionV2PartyInvited, WsError>> on_session_v2_party_invited;
    EventBus<Expected<SessionV2PartyJoined, WsError>> on_session_v2_party_joined;
    EventBus<Expected<SessionV2PartyMembersChanged, WsError>> on_session_v2_party_members_changed;
    EventBus<Expected<SessionV2PartyRejected, WsError>> on_session_v2_party_rejected;
    EventBus<Expected<SessionV2PartyCancelled, WsError>> on_session_v2_party_cancelled;
    EventBus<Expected<SessionV2PartyKicked, WsError>> on_session_v2_party_kicked;
    EventBus<Expected<SessionV2PartyUpdated, WsError>> on_session_v2_party_updated;
    EventBus<Expected<SessionV2GameInvited, WsError>> on_session_v2_game_invited;
    EventBus<Expected<SessionV2GameJoined, WsError>> on_session_v2_game_joined;
    EventBus<Expected<SessionV2GameKicked, WsError>> on_session_v2_game_kicked;
    EventBus<Expected<SessionV2GameRejected, WsError>> on_session_v2_game_rejected;
    EventBus<Expected<SessionV2GameMembersChanged, WsError>> on_session_v2_game_members_changed;
    EventBus<Expected<SessionV2GameUpdated, WsError>> on_session_v2_game_updated;
    EventBus<Expected<SessionV2GameEnded, WsError>> on_session_v2_game_ended;

    // ── Request methods (future-based) ───────────────────────────────────────
    [[nodiscard]] auto send_accept_friends(AcceptFriendsRequest const& req) -> std::future<AcceptFriendsResponse>;
    [[nodiscard]] auto send_block_player(BlockPlayerRequest const& req) -> std::future<BlockPlayerResponse>;
    [[nodiscard]] auto send_cancel_friends(CancelFriendsRequest const& req) -> std::future<CancelFriendsResponse>;
    [[nodiscard]] auto send_cancel_matchmaking(CancelMatchmakingRequest const& req) -> std::future<CancelMatchmakingResponse>;
    [[nodiscard]] auto send_change_region(ChangeRegionRequest const& req) -> std::future<ChangeRegionResponse>;
    [[nodiscard]] auto send_clear_party_matchmaking(ClearPartyMatchmakingRequest const& req) -> std::future<ClearMatchmakingResponse>;
    [[nodiscard]] auto send_create_ds(CreateDSRequest const& req) -> std::future<CreateDSResponse>;
    [[nodiscard]] auto send_friends_status() -> std::future<FriendsStatusResponse>;
    [[nodiscard]] auto send_get_all_session_attribute() -> std::future<GetAllSessionAttributeResponse>;
    [[nodiscard]] auto send_get_blocked_player() -> std::future<GetBlockedPlayerResponse>;
    [[nodiscard]] auto send_get_friendship_status(GetFriendshipStatusRequest const& req) -> std::future<GetFriendshipStatusResponse>;
    [[nodiscard]] auto send_get_session_attribute(GetSessionAttributeRequest const& req) -> std::future<GetSessionAttributeResponse>;
    [[nodiscard]] auto send_join_default_channel() -> std::future<JoinDefaultChannelResponse>;
    [[nodiscard]] auto send_list_incoming_friends() -> std::future<ListIncomingFriendsResponse>;
    [[nodiscard]] auto send_list_incoming_friends_with_time() -> std::future<ListIncomingFriendsWithTimeResponse>;
    [[nodiscard]] auto send_list_of_friends() -> std::future<ListOfFriendsResponse>;
    [[nodiscard]] auto send_list_outgoing_friends() -> std::future<ListOutgoingFriendsResponse>;
    [[nodiscard]] auto send_list_outgoing_friends_with_time() -> std::future<ListOutgoingFriendsWithTimeResponse>;
    [[nodiscard]] auto send_offline_notification() -> std::future<OfflineNotificationResponse>;
    [[nodiscard]] auto send_party_chat(PartyChatRequest const& req) -> std::future<PartyChatResponse>;
    [[nodiscard]] auto send_party_create() -> std::future<PartyCreateResponse>;
    [[nodiscard]] auto send_party_delete_code() -> std::future<PartyDeleteCodeResponse>;
    [[nodiscard]] auto send_party_generate_code() -> std::future<PartyGenerateCodeResponse>;
    [[nodiscard]] auto send_party_get_code() -> std::future<PartyGetCodeResponse>;
    [[nodiscard]] auto send_party_info() -> std::future<PartyInfoResponse>;
    [[nodiscard]] auto send_party_invite(PartyInviteRequest const& req) -> std::future<PartyInviteResponse>;
    [[nodiscard]] auto send_party_join(PartyJoinRequest const& req) -> std::future<PartyJoinResponse>;
    [[nodiscard]] auto send_party_join_via_code(PartyJoinViaCodeRequest const& req) -> std::future<PartyJoinViaCodeResponse>;
    [[nodiscard]] auto send_party_kick(PartyKickRequest const& req) -> std::future<PartyKickResponse>;
    [[nodiscard]] auto send_party_leave(PartyLeaveRequest const& req) -> std::future<PartyLeaveResponse>;
    [[nodiscard]] auto send_party_promote_leader(PartyPromoteLeaderRequest const& req) -> std::future<PartyPromoteLeaderResponse>;
    [[nodiscard]] auto send_party_reject(PartyRejectRequest const& req) -> std::future<PartyRejectResponse>;
    [[nodiscard]] auto send_party_send_notif(PartySendNotifRequest const& req) -> std::future<PartySendNotifResponse>;
    [[nodiscard]] auto send_personal_chat_history(PersonalChatHistoryRequest const& req) -> std::future<PersonalChatHistoryResponse>;
    [[nodiscard]] auto send_personal_chat(PersonalChatRequest const& req) -> std::future<PersonalChatResponse>;
    [[nodiscard]] auto send_refresh_token(RefreshTokenRequest const& req) -> std::future<RefreshTokenResponse>;
    [[nodiscard]] auto send_reject_friends(RejectFriendsRequest const& req) -> std::future<RejectFriendsResponse>;
    [[nodiscard]] auto send_request_friends_by_public_id(RequestFriendsByPublicIDRequest const& req) -> std::future<RequestFriendsByPublicIDResponse>;
    [[nodiscard]] auto send_request_friends(RequestFriendsRequest const& req) -> std::future<RequestFriendsResponse>;
    [[nodiscard]] auto send_send_channel_chat(SendChannelChatRequest const& req) -> std::future<SendChannelChatResponse>;
    [[nodiscard]] auto send_set_ready_consent(SetReadyConsentRequest const& req) -> std::future<SetReadyConsentResponse>;
    [[nodiscard]] auto send_set_reject_consent(SetRejectConsentRequest const& req) -> std::future<SetRejectConsentResponse>;
    [[nodiscard]] auto send_set_session_attribute(SetSessionAttributeRequest const& req) -> std::future<SetSessionAttributeResponse>;
    [[nodiscard]] auto send_set_user_status(SetUserStatusRequest const& req) -> std::future<SetUserStatusResponse>;
    [[nodiscard]] auto send_start_matchmaking(StartMatchmakingRequest const& req) -> std::future<StartMatchmakingResponse>;
    [[nodiscard]] auto send_unblock_player(UnblockPlayerRequest const& req) -> std::future<UnblockPlayerResponse>;
    [[nodiscard]] auto send_unfriend(UnfriendRequest const& req) -> std::future<UnfriendResponse>;
    [[nodiscard]] auto send_user_metric() -> std::future<UserMetricResponse>;
    [[nodiscard]] auto send_client_reset(ClientResetRequest const& req) -> std::future<WsVoidResponse>;
    [[nodiscard]] auto send_list_online_friends() -> std::future<WsVoidResponse>;

private:
    auto dispatch(std::string const& raw) -> void;

    // Never blocks: the returned future settles later (response, timeout, or service teardown).
    template <typename ResponseT>
    [[nodiscard]] auto send_request(
        std::string const& msg_type,
        std::unordered_map<std::string, std::string> fields) -> std::future<ResponseT>;

    [[nodiscard]] auto build_ws_url() const -> std::string;

    IWebSocketConnection& conn_;
    IAccelByteInstance* sdk_{nullptr};

    mutable std::mutex session_mu_{};
    std::string session_id_{};

    std::mutex pending_mu_{};
    std::unordered_map<int64_t, PendingRequest> pending_{};
    std::atomic<int64_t> next_id_{1};
};

// ── send_request inline template ────────────────────────────────────────────

template <typename ResponseT>
auto LobbyWsService::send_request(
    std::string const& msg_type,
    std::unordered_map<std::string, std::string> fields) -> std::future<ResponseT>
{
    auto const id = next_id_.fetch_add(1, std::memory_order_relaxed);

    auto [pending, result_future] = PendingRequest::create<ResponseT>(
        std::chrono::seconds{10}, msg_type + " timed out");
    {
        std::lock_guard<std::mutex> lk{pending_mu_};
        // Entries that timed out are never answered: drop them here.
        for (auto it = pending_.begin(); it != pending_.end();) {
            it = it->second.is_settled() ? pending_.erase(it) : std::next(it);
        }
        pending_.emplace(id, std::move(pending));
    }

    accelbyte::AwesomeMessage out;
    out.type = msg_type;
    out.id = id;
    out.fields = std::move(fields);
    static_cast<void>(conn_.send(awesome_format::encode(out)));

    return std::move(result_future);
}

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_SDK_LOBBY_LOBBY_WS_SERVICE_H_