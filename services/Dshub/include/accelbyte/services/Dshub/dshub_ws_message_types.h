// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

#ifndef ACCELBYTE_SDK_DSHUB_DSHUB_WS_MESSAGE_TYPES_H_
#define ACCELBYTE_SDK_DSHUB_DSHUB_WS_MESSAGE_TYPES_H_

// STL
#include <string>

namespace accelbyte::dshub {

/// Wire-string constants for Dshub WebSocket messages.
struct DshubMsgTypes {
    // Requests (client → server)

    // Responses (server → client, correlated by id)

    // Notifications (server → client, unsolicited)
    static constexpr char const* k_connected_notif = "DSHUB_CONNECTED";
    static constexpr char const* k_disconnected_notif = "DSHUB_DISCONNECTED";
    static constexpr char const* k_server_claimed_notif = "serverClaimed";
    static constexpr char const* k_backfill_proposal_notif = "BACKFILL_PROPOSAL";
    static constexpr char const* k_session_member_changed_notif = "SESSION_MEMBER_CHANGED";
    static constexpr char const* k_session_ended_notif = "SESSION_ENDED_NOTIF";
    static constexpr char const* k_session_server_secret_notif = "SESSION_SERVER_SECRET";
    static constexpr char const* k_backfill_ticket_expire_notif = "BACKFILL_TICKET_EXPIRE";

    // Unclassified
    static constexpr char const* k_matching_ally = "matchingAlly";
    static constexpr char const* k_matching_party = "matchingParty";
    static constexpr char const* k_matching_party_member = "matchingPartyMember";
    static constexpr char const* k_proposed_team = "proposedTeam";
    static constexpr char const* k_backfill_ticket = "backfillTicket";
    static constexpr char const* k_backfill_ticket_player = "backfillTicketPlayer";
    static constexpr char const* k_session_member = "sessionMember";
    static constexpr char const* k_session_team = "sessionTeam";
    static constexpr char const* k_session_ds_information = "sessionDSInformation";
    static constexpr char const* k_session_server = "sessionServer";
    static constexpr char const* k_session_configuration = "sessionConfiguration";
};

} // namespace accelbyte::dshub

#endif // !ACCELBYTE_SDK_DSHUB_DSHUB_WS_MESSAGE_TYPES_H_