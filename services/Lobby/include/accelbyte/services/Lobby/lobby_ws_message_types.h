// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

#ifndef ACCELBYTE_SDK_LOBBY_LOBBY_WS_MESSAGE_TYPES_H_
#define ACCELBYTE_SDK_LOBBY_LOBBY_WS_MESSAGE_TYPES_H_

// STL
#include <string>

namespace accelbyte::lobby {

/// Wire-string constants for Lobby WebSocket messages.
struct LobbyMsgTypes {
    // Requests (client → server)
    static constexpr char const* k_accept_friends_request = "acceptFriendsRequest";
    static constexpr char const* k_block_player_request = "blockPlayerRequest";
    static constexpr char const* k_cancel_friends_request = "cancelFriendsRequest";
    static constexpr char const* k_cancel_matchmaking_request = "cancelMatchmakingRequest";
    static constexpr char const* k_change_region_request = "changeRegionRequest";
    static constexpr char const* k_clear_party_matchmaking_request = "clearPartyMatchmakingRequest";
    static constexpr char const* k_create_ds_request = "createDSRequest";
    static constexpr char const* k_friends_status_request = "friendsStatusRequest";
    static constexpr char const* k_get_all_session_attribute_request = "getAllSessionAttributeRequest";
    static constexpr char const* k_get_blocked_player_request = "getBlockedPlayerRequest";
    static constexpr char const* k_get_friendship_status_request = "getFriendshipStatusRequest";
    static constexpr char const* k_get_session_attribute_request = "getSessionAttributeRequest";
    static constexpr char const* k_join_default_channel_request = "joinDefaultChannelRequest";
    static constexpr char const* k_list_incoming_friends_request = "listIncomingFriendsRequest";
    static constexpr char const* k_list_incoming_friends_with_time_request = "listIncomingFriendsWithTimeRequest";
    static constexpr char const* k_list_of_friends_request = "listOfFriendsRequest";
    static constexpr char const* k_list_outgoing_friends_request = "listOutgoingFriendsRequest";
    static constexpr char const* k_list_outgoing_friends_with_time_request = "listOutgoingFriendsWithTimeRequest";
    static constexpr char const* k_offline_notification_request = "offlineNotificationRequest";
    static constexpr char const* k_party_chat_request = "partyChatRequest";
    static constexpr char const* k_party_create_request = "partyCreateRequest";
    static constexpr char const* k_party_delete_code_request = "partyDeleteCodeRequest";
    static constexpr char const* k_party_generate_code_request = "partyGenerateCodeRequest";
    static constexpr char const* k_party_get_code_request = "partyGetCodeRequest";
    static constexpr char const* k_party_info_request = "partyInfoRequest";
    static constexpr char const* k_party_invite_request = "partyInviteRequest";
    static constexpr char const* k_party_join_request = "partyJoinRequest";
    static constexpr char const* k_party_join_via_code_request = "partyJoinViaCodeRequest";
    static constexpr char const* k_party_kick_request = "partyKickRequest";
    static constexpr char const* k_party_leave_request = "partyLeaveRequest";
    static constexpr char const* k_party_promote_leader_request = "partyPromoteLeaderRequest";
    static constexpr char const* k_party_reject_request = "partyRejectRequest";
    static constexpr char const* k_party_send_notif_request = "partySendNotifRequest";
    static constexpr char const* k_personal_chat_history_request = "personalChatHistoryRequest";
    static constexpr char const* k_personal_chat_request = "personalChatRequest";
    static constexpr char const* k_refresh_token_request = "refreshTokenRequest";
    static constexpr char const* k_reject_friends_request = "rejectFriendsRequest";
    static constexpr char const* k_request_friends_by_public_id_request = "requestFriendsByPublicIDRequest";
    static constexpr char const* k_request_friends_request = "requestFriendsRequest";
    static constexpr char const* k_send_channel_chat_request = "sendChannelChatRequest";
    static constexpr char const* k_set_ready_consent_request = "setReadyConsentRequest";
    static constexpr char const* k_set_reject_consent_request = "setRejectConsentRequest";
    static constexpr char const* k_set_session_attribute_request = "setSessionAttributeRequest";
    static constexpr char const* k_set_user_status_request = "setUserStatusRequest";
    static constexpr char const* k_start_matchmaking_request = "startMatchmakingRequest";
    static constexpr char const* k_unblock_player_request = "unblockPlayerRequest";
    static constexpr char const* k_unfriend_request = "unfriendRequest";
    static constexpr char const* k_user_metric_request = "userMetricRequest";
    static constexpr char const* k_client_reset_request = "clientResetRequest";
    static constexpr char const* k_list_online_friends_request = "listOnlineFriendsRequest";

    // Responses (server → client, correlated by id)
    static constexpr char const* k_accept_friends_response = "acceptFriendsResponse";
    static constexpr char const* k_block_player_response = "blockPlayerResponse";
    static constexpr char const* k_cancel_friends_response = "cancelFriendsResponse";
    static constexpr char const* k_cancel_matchmaking_response = "cancelMatchmakingResponse";
    static constexpr char const* k_change_region_response = "changeRegionResponse";
    static constexpr char const* k_clear_matchmaking_response = "clearMatchmakingResponse";
    static constexpr char const* k_create_ds_response = "createDSResponse";
    static constexpr char const* k_friends_status_response = "friendsStatusResponse";
    static constexpr char const* k_get_all_session_attribute_response = "getAllSessionAttributeResponse";
    static constexpr char const* k_get_blocked_player_response = "getBlockedPlayerResponse";
    static constexpr char const* k_get_friendship_status_response = "getFriendshipStatusResponse";
    static constexpr char const* k_get_session_attribute_response = "getSessionAttributeResponse";
    static constexpr char const* k_join_default_channel_response = "joinDefaultChannelResponse";
    static constexpr char const* k_list_incoming_friends_response = "listIncomingFriendsResponse";
    static constexpr char const* k_list_incoming_friends_with_time_response = "listIncomingFriendsWithTimeResponse";
    static constexpr char const* k_list_of_friends_response = "listOfFriendsResponse";
    static constexpr char const* k_list_outgoing_friends_response = "listOutgoingFriendsResponse";
    static constexpr char const* k_list_outgoing_friends_with_time_response = "listOutgoingFriendsWithTimeResponse";
    static constexpr char const* k_offline_notification_response = "offlineNotificationResponse";
    static constexpr char const* k_party_chat_response = "partyChatResponse";
    static constexpr char const* k_party_create_response = "partyCreateResponse";
    static constexpr char const* k_party_delete_code_response = "partyDeleteCodeResponse";
    static constexpr char const* k_party_generate_code_response = "partyGenerateCodeResponse";
    static constexpr char const* k_party_get_code_response = "partyGetCodeResponse";
    static constexpr char const* k_party_info_response = "partyInfoResponse";
    static constexpr char const* k_party_invite_response = "partyInviteResponse";
    static constexpr char const* k_party_join_response = "partyJoinResponse";
    static constexpr char const* k_party_join_via_code_response = "partyJoinViaCodeResponse";
    static constexpr char const* k_party_kick_response = "partyKickResponse";
    static constexpr char const* k_party_leave_response = "partyLeaveResponse";
    static constexpr char const* k_party_promote_leader_response = "partyPromoteLeaderResponse";
    static constexpr char const* k_party_reject_response = "partyRejectResponse";
    static constexpr char const* k_party_send_notif_response = "partySendNotifResponse";
    static constexpr char const* k_personal_chat_history_response = "personalChatHistoryResponse";
    static constexpr char const* k_personal_chat_response = "personalChatResponse";
    static constexpr char const* k_refresh_token_response = "refreshTokenResponse";
    static constexpr char const* k_reject_friends_response = "rejectFriendsResponse";
    static constexpr char const* k_request_friends_by_public_id_response = "requestFriendsByPublicIDResponse";
    static constexpr char const* k_request_friends_response = "requestFriendsResponse";
    static constexpr char const* k_send_channel_chat_response = "sendChannelChatResponse";
    static constexpr char const* k_set_ready_consent_response = "setReadyConsentResponse";
    static constexpr char const* k_set_reject_consent_response = "setRejectConsentResponse";
    static constexpr char const* k_set_session_attribute_response = "setSessionAttributeResponse";
    static constexpr char const* k_set_user_status_response = "setUserStatusResponse";
    static constexpr char const* k_start_matchmaking_response = "startMatchmakingResponse";
    static constexpr char const* k_unblock_player_response = "unblockPlayerResponse";
    static constexpr char const* k_unfriend_response = "unfriendResponse";
    static constexpr char const* k_user_metric_response = "userMetricResponse";

    // Notifications (server → client, unsolicited)
    static constexpr char const* k_accept_friends_notif = "acceptFriendsNotif";
    static constexpr char const* k_block_player_notif = "blockPlayerNotif";
    static constexpr char const* k_cancel_friends_notif = "cancelFriendsNotif";
    static constexpr char const* k_channel_chat_notif = "channelChatNotif";
    static constexpr char const* k_connect_notif = "connectNotif";
    static constexpr char const* k_disconnect_notif = "disconnectNotif";
    static constexpr char const* k_ds_notif = "dsNotif";
    static constexpr char const* k_error_notif = "errorNotif";
    static constexpr char const* k_heartbeat = "heartbeat";
    static constexpr char const* k_matchmaking_notif = "matchmakingNotif";
    static constexpr char const* k_message_notif = "messageNotif";
    static constexpr char const* k_message_session_notif = "messageSessionNotif";
    static constexpr char const* k_party_chat_notif = "partyChatNotif";
    static constexpr char const* k_party_connect_notif = "partyConnectNotif";
    static constexpr char const* k_party_data_update_notif = "partyDataUpdateNotif";
    static constexpr char const* k_party_disconnect_notif = "partyDisconnectNotif";
    static constexpr char const* k_party_get_invited_notif = "partyGetInvitedNotif";
    static constexpr char const* k_party_invite_notif = "partyInviteNotif";
    static constexpr char const* k_party_join_notif = "partyJoinNotif";
    static constexpr char const* k_party_kick_notif = "partyKickNotif";
    static constexpr char const* k_party_leave_notif = "partyLeaveNotif";
    static constexpr char const* k_party_notif = "partyNotif";
    static constexpr char const* k_party_reject_notif = "partyRejectNotif";
    static constexpr char const* k_personal_chat_notif = "personalChatNotif";
    static constexpr char const* k_reject_friends_notif = "rejectFriendsNotif";
    static constexpr char const* k_rematchmaking_notif = "rematchmakingNotif";
    static constexpr char const* k_request_friends_notif = "requestFriendsNotif";
    static constexpr char const* k_set_ready_consent_notif = "setReadyConsentNotif";
    static constexpr char const* k_set_reject_consent_notif = "setRejectConsentNotif";
    static constexpr char const* k_shutdown_notif = "shutdownNotif";
    static constexpr char const* k_signaling_p2p_notif = "signalingP2PNotif";
    static constexpr char const* k_system_components_status = "systemComponentsStatus";
    static constexpr char const* k_unblock_player_notif = "unblockPlayerNotif";
    static constexpr char const* k_unfriend_notif = "unfriendNotif";
    static constexpr char const* k_user_banned_notification = "userBannedNotification";
    static constexpr char const* k_user_status_notif = "userStatusNotif";
    static constexpr char const* k_user_unbanned_notification = "userUnbannedNotification";
    static constexpr char const* k_session_v2_party_invited = "OnPartyInvited";
    static constexpr char const* k_session_v2_party_joined = "OnPartyJoined";
    static constexpr char const* k_session_v2_party_members_changed = "OnPartyMembersChanged";
    static constexpr char const* k_session_v2_party_rejected = "OnPartyRejected";
    static constexpr char const* k_session_v2_party_cancelled = "OnPartyCancelled";
    static constexpr char const* k_session_v2_party_kicked = "OnPartyKicked";
    static constexpr char const* k_session_v2_party_updated = "OnPartyUpdated";
    static constexpr char const* k_session_v2_game_invited = "OnSessionInvited";
    static constexpr char const* k_session_v2_game_joined = "OnSessionJoined";
    static constexpr char const* k_session_v2_game_kicked = "OnSessionKicked";
    static constexpr char const* k_session_v2_game_rejected = "OnSessionRejected";
    static constexpr char const* k_session_v2_game_members_changed = "OnSessionMembersChanged";
    static constexpr char const* k_session_v2_game_updated = "OnGameSessionUpdated";
    static constexpr char const* k_session_v2_game_ended = "OnSessionEnded";
    static constexpr char const* k_online_friends = "onlineFriends";

    // Unclassified
    static constexpr char const* k_exit_all_channel = "exitAllChannel";
    static constexpr char const* k_session_v2_member_data = "sessionV2MemberData";
};

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_SDK_LOBBY_LOBBY_WS_MESSAGE_TYPES_H_