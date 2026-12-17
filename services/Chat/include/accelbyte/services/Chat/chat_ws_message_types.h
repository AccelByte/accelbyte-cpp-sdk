// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

#ifndef ACCELBYTE_SDK_CHAT_CHAT_WS_MESSAGE_TYPES_H_
#define ACCELBYTE_SDK_CHAT_CHAT_WS_MESSAGE_TYPES_H_

// STL
#include <string>

namespace accelbyte::chat {

/// Wire-string constants for Chat WebSocket messages.
struct ChatMsgTypes {
    // Requests (client → server)
    static constexpr char const* k_refresh_token_request = "actionRefreshToken";
    static constexpr char const* k_get_user_config_request = "actionGetUserConfig";
    static constexpr char const* k_set_user_config_request = "actionSetUserConfig";
    static constexpr char const* k_create_topic_request = "actionCreateTopic";
    static constexpr char const* k_join_topic_request = "actionJoinTopic";
    static constexpr char const* k_quit_topic_request = "actionQuitTopic";
    static constexpr char const* k_delete_topic_request = "actionDeleteTopic";
    static constexpr char const* k_query_group_topic_request = "actionQueryGroupTopic";
    static constexpr char const* k_query_personal_topic_request = "actionQueryPersonalTopic";
    static constexpr char const* k_query_topic_request = "actionQueryTopic";
    static constexpr char const* k_query_topic_by_id_request = "actionQueryTopicById";
    static constexpr char const* k_send_chat_request = "sendChat";
    static constexpr char const* k_query_chat_request = "queryChat";
    static constexpr char const* k_read_chat_request = "readChat";
    static constexpr char const* k_block_user_request = "actionBlockUser";
    static constexpr char const* k_unblock_user_request = "actionUnblockUser";
    static constexpr char const* k_query_system_message_request = "actionQuerySystemMessage";
    static constexpr char const* k_update_system_messages_request = "actionUpdateSystemMessages";
    static constexpr char const* k_delete_system_messages_request = "actionDeleteSystemMessages";
    static constexpr char const* k_get_system_message_stats_request = "actionGetSystemMessageStats";
    static constexpr char const* k_update_topic_request = "actionUpdateTopic";
    static constexpr char const* k_add_user_to_topic_request = "actionAddUserToTopic";
    static constexpr char const* k_remove_user_from_topic_request = "actionRemoveUserFromTopic";
    static constexpr char const* k_query_public_group_topic_request = "actionQueryPublicGroupTopic";
    static constexpr char const* k_sync_system_message_request = "actionSyncSystemMessage";
    static constexpr char const* k_disconnect_request = "actionDisconnect";

    // Responses (server → client, correlated by id)
    static constexpr char const* k_refresh_token_response = "actionRefreshToken";
    static constexpr char const* k_get_user_config_response = "actionGetUserConfig";
    static constexpr char const* k_set_user_config_response = "actionSetUserConfig";
    static constexpr char const* k_create_topic_response = "actionCreateTopic";
    static constexpr char const* k_join_topic_response = "actionJoinTopic";
    static constexpr char const* k_quit_topic_response = "actionQuitTopic";
    static constexpr char const* k_delete_topic_response = "actionDeleteTopic";
    static constexpr char const* k_query_group_topic_response = "actionQueryGroupTopic";
    static constexpr char const* k_query_personal_topic_response = "actionQueryPersonalTopic";
    static constexpr char const* k_query_topic_response = "actionQueryTopic";
    static constexpr char const* k_query_topic_by_id_response = "actionQueryTopicById";
    static constexpr char const* k_send_chat_response = "sendChat";
    static constexpr char const* k_query_chat_response = "queryChat";
    static constexpr char const* k_read_chat_response = "readChat";
    static constexpr char const* k_block_user_response = "actionBlockUser";
    static constexpr char const* k_unblock_user_response = "actionUnblockUser";
    static constexpr char const* k_query_system_message_response = "actionQuerySystemMessage";
    static constexpr char const* k_update_system_messages_response = "actionUpdateSystemMessages";
    static constexpr char const* k_delete_system_messages_response = "actionDeleteSystemMessages";
    static constexpr char const* k_get_system_message_stats_response = "actionGetSystemMessageStats";
    static constexpr char const* k_update_topic_response = "actionUpdateTopic";
    static constexpr char const* k_add_user_to_topic_response = "actionAddUserToTopic";
    static constexpr char const* k_remove_user_from_topic_response = "actionRemoveUserFromTopic";
    static constexpr char const* k_query_public_group_topic_response = "actionQueryPublicGroupTopic";
    static constexpr char const* k_sync_system_message_response = "actionSyncSystemMessage";
    static constexpr char const* k_disconnect_response = "actionDisconnect";

    // Notifications (server → client, unsolicited)
    static constexpr char const* k_connected_notif = "eventConnected";
    static constexpr char const* k_disconnected_notif = "eventDisconnected";
    static constexpr char const* k_added_to_topic_notif = "eventAddedToTopic";
    static constexpr char const* k_removed_from_topic_notif = "eventRemovedFromTopic";
    static constexpr char const* k_topic_deleted_notif = "eventTopicDeleted";
    static constexpr char const* k_new_chat_notif = "eventNewChat";
    static constexpr char const* k_read_chat_notif = "eventReadChat";
    static constexpr char const* k_ban_chat_notif = "eventBanChat";
    static constexpr char const* k_unban_chat_notif = "eventUnbanChat";
    static constexpr char const* k_topic_ban_chat_notif = "eventTopicBanChat";
    static constexpr char const* k_topic_unban_chat_notif = "eventTopicUnbanChat";
    static constexpr char const* k_topic_updated_notif = "eventTopicUpdated";
    static constexpr char const* k_user_muted_notif = "eventUserMuted";
    static constexpr char const* k_user_unmuted_notif = "eventUserUnmuted";
    static constexpr char const* k_new_system_message_notif = "eventNewSystemMessage";
    static constexpr char const* k_server_shutdown_notif = "eventServerShutdown";
};

} // namespace accelbyte::chat

#endif // !ACCELBYTE_SDK_CHAT_CHAT_WS_MESSAGE_TYPES_H_