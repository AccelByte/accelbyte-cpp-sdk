// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOBBY_MODELS_H_
#define ACCELBYTE_LOBBY_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::lobby::models {

/// Presence record for a single user, including current availability, activity, platform, and last seen time.
struct HandlersUserPresence {
    /// User-defined activity string, such as the current in-game activity or status text.
    std::string activity;
    /// Availability status of the user, such as online, offline, away, busy, or invisible.
    std::string availability;
    /// Timestamp when the user was last seen online. Format: ISO 8601.
    std::string last_seen_at;
    /// Namespace the user belongs to.
    std::string namespace_;
    /// Platform the user is currently active on, such as steam, psn, or xbox.
    std::string platform;
    /// Unique identifier for the user.
    std::string user_id;
};
/// Declares a loggable application message with its code, section, service, and attribute metadata.
struct LogAppMessageDeclaration {
    /// List of attribute keys associated with this message.
    std::vector<std::string> attributes;
    /// Code identifying this message type.
    std::string code;
    /// Human-readable name for the message code.
    std::string code_name;
    /// Application section that emits this message.
    std::string section;
    /// Service name that emits this message.
    std::string service;
    /// Message text template.
    std::string text;
};
/// Log configuration for the service, controlling log level, database log level, slow query threshold, and socket logging.
struct LogconfigConfiguration {
    /// Log level for the application.
    std::optional<std::string> log_level;
    /// Log level for database queries.
    std::optional<std::string> log_level_db;
    /// Threshold in milliseconds above which the system marks database queries as slow.
    std::optional<int64_t> slow_query_threshold;
    /// Whether socket-level logging is active.
    std::optional<bool> socket_log_enabled;
};
/// List of friend user IDs for a bulk friend operation.
struct ModelBulkFriendsRequest {
    /// User IDs of the friends to add or remove in bulk.
    std::vector<std::string> friend_ids;
};
/// Result of a bulk friend operation indicating how many records the operation affected.
struct ModelBulkFriendsResponse {
    /// Number of friend records created or deleted.
    int32_t rows_affected;
};
/// Request to send a freeform notification message to a list of users.
struct ModelBulkUsersFreeFormNotificationRequest {
    /// Free form message
    std::string message;
    /// Topic name used to target the notification.
    std::string topic_name;
    /// User IDs of the notification recipients.
    std::vector<std::string> user_ids;
};
/// Request to create a new notification template with content, language, and identifier.
struct ModelCreateTemplateRequest {
    /// Template content, use handle bar {{key}} for replaceable context
    std::string template_content;
    /// Template language, follows IETF BCP 47 standard
    std::string template_language;
    /// Template identifier; accepts only alphabetic characters and hyphens.
    std::string template_slug;
};
/// Request to create a new notification topic with a name and description.
struct ModelCreateTopicRequest {
    /// Topic description
    std::string description;
    /// Topic name, should be alphabets, no special char except underscore, uppercase and no spacing
    std::string topic;
};
/// Request to create a new notification topic with a name and description.
struct ModelCreateTopicRequestV1 {
    /// Topic description
    std::string description;
    /// Topic name, should be alphabets, no special char except underscore, uppercase and no spacing
    std::string topic_name;
};
/// Request to send a freeform notification to all connected users in a namespace.
struct ModelFreeFormNotificationRequest {
    /// Free form message
    std::string message;
    /// Topic name used to target the notification.
    std::string topic;
};
/// Request to send a freeform notification to all connected users in a namespace.
struct ModelFreeFormNotificationRequestV1 {
    /// Free form message
    std::string message;
    /// Topic name used to target the notification.
    std::string topic_name;
};
/// Friend record linking a user to their platform identifier.
struct ModelFriendWithPlatform {
    /// Third-party platform identifier.
    std::string platform_id;
    /// AccelByte user ID of the friend.
    std::string user_id;
};
/// Friendship connection record linking a friend to the subject user.
struct ModelFriendshipConnection {
    /// AccelByte user ID of the friend.
    std::string friend_id;
    /// AccelByte user ID of the subject (the user who has the friend).
    std::string subject_id;
};
/// Incoming friend request record with the requester's user ID and request timestamp.
struct ModelIncomingFriendsWithTimeData {
    /// AccelByte user ID of the user who sent the friend request.
    std::string friend_id;
    /// Timestamp when the sender submitted the friend request. Format: ISO 8601.
    std::string requested_at;
};
/// Request to sync native platform friends with AccelByte friends.
struct ModelNativeFriendRequest {
    /// Whether the sync runs at login.
    bool is_login;
    /// Third-party platform identifier.
    std::string platform_id;
    /// Access token from the native platform used to retrieve the friend list.
    std::optional<std::string> platform_token;
    /// PlayStation Network environment. Required for PSN platforms; use prod for production or np for the test environment.
    std::optional<std::string> psn_env;
    /// Whether to remove AccelByte friends who are no longer friends on the native platform.
    std::optional<bool> sync_deleted_friend;
};
/// Result of a native platform friend sync operation for a single platform.
struct ModelNativeFriendSyncResponse {
    /// Detail about the sync result, such as an error message.
    std::optional<std::string> detail;
    /// Third-party platform identifier.
    std::string platform_id;
    /// Status of the sync operation.
    std::string status;
};
/// Request to sync native platform blocked users with AccelByte.
struct ModelNativeUserBlockRequest {
    /// Third-party platform identifier.
    std::string platform_id;
    /// PlayStation Network environment. Required for PSN platforms; use prod for production or np for the test environment.
    std::optional<std::string> psn_env;
};
/// Result of a native platform blocked user sync operation for a single platform.
struct ModelNativeUserBlockResponse {
    /// Detail about the block result, such as an error message.
    std::optional<std::string> detail;
    /// Third-party platform identifier.
    std::string platform_id;
    /// Status of the blocked user sync operation.
    std::string status;
};
/// Notification message delivered to a user or party.
struct ModelNotification {
    /// Sender's user ID or service identifier.
    std::optional<std::string> from;
    /// Notification content as a JSON-encoded string.
    std::optional<std::string> payload;
    /// Timestamp when the service sent the notification, in milliseconds since epoch.
    std::optional<int64_t> sent_at_ms;
    /// Recipient's user ID.
    std::optional<std::string> to;
    /// Topic name associated with this notification.
    std::optional<std::string> topic;
    /// Notification type identifier.
    std::string type;
};
/// Notification record with metadata for tracking and display.
struct ModelNotificationResponse {
    /// Sender's user ID or service identifier.
    std::optional<std::string> from;
    /// Unique identifier for the notification.
    std::optional<std::string> id;
    /// Lobby session ID associated with this notification.
    std::optional<std::string> lobby_session_id;
    /// Login category of the session that received the notification.
    std::optional<std::string> login_type;
    /// Notification content as a JSON-encoded string.
    std::optional<std::string> payload;
    /// Disconnect code that triggered a reconnect, if applicable.
    std::optional<int32_t> reconnect_from_code;
    /// Timestamp when the service sent the notification. Format: ISO 8601.
    std::optional<std::string> sent_at;
    /// Unique sequence identifier for deduplication and ordering.
    int32_t sequence_id;
    /// Incremental sequence number within the current session.
    int32_t sequence_number;
    /// Recipient's user ID.
    std::optional<std::string> to;
    /// Topic name associated with this notification.
    std::optional<std::string> topic;
    /// Notification type identifier.
    std::string type;
};
/// Notification topic record with its name, namespace, and description.
struct ModelNotificationTopicResponse {
    /// Timestamp when the system created the topic, in seconds since epoch.
    int64_t created_at;
    std::string description;
    /// Namespace the topic belongs to.
    std::string namespace_;
    /// Topic name, should be alphabets, no special char except underscore, uppercase and no spacing
    std::string topic;
};
/// Notification topic record with its name, namespace, and description.
struct ModelNotificationTopicResponseV1 {
    /// Timestamp when the system created the topic, in seconds since epoch.
    int64_t created_at;
    std::string description;
    /// Namespace the topic belongs to.
    std::string namespace_;
    /// Topic name, should be alphabets, no special char except underscore, uppercase and no spacing
    std::string topic_name;
};
/// Request to send a templated notification to a party or user.
struct ModelNotificationWithTemplateRequest {
    /// Key-value map providing values for each template variable in the template.
    std::map<std::string, std::string> template_context;
    /// Language code of the template localization to use, following IETF BCP 47.
    std::string template_language;
    /// Identifier of the template to use. Publish the template before use.
    std::string template_slug;
    /// Topic name used to target the notification.
    std::string topic;
};
/// Request to send a templated notification to a party or user.
struct ModelNotificationWithTemplateRequestV1 {
    /// Key-value map providing values for each template variable in the template.
    std::map<std::string, std::string> template_context;
    /// Language code of the template localization to use, following IETF BCP 47.
    std::string template_language;
    /// Identifier of the template to use. Publish the template before use.
    std::string template_slug;
    /// Topic name used to target the notification.
    std::string topic_name;
};
/// Outgoing friend request record with the recipient's user ID and request timestamp.
struct ModelOutgoingFriendsWithTimeData {
    /// AccelByte user ID of the user who received the friend request.
    std::string friend_id;
    /// Timestamp when the user sent the friend request. Format: ISO 8601.
    std::string requested_at;
};
/// Pagination cursor URLs for navigating result sets.
struct ModelPagination {
    /// URL for the first page of results.
    std::string first;
    /// URL for the last page of results.
    std::string last;
    /// URL for the next page of results.
    std::string next;
    /// URL for the previous page of results.
    std::string previous;
};
/// Request to query presence status for a list of users.
struct ModelRequestUserPresence {
    /// AccelByte user IDs to query presence for.
    std::optional<std::vector<std::string>> user_i_ds;
};
/// Draft and published content versions of a notification template localization.
struct ModelTemplateContent {
    /// Draft content of the template, not yet published.
    std::string draft;
    /// Published content of the template currently in use.
    std::string published;
};
/// Request to update the content of a notification template localization.
struct ModelUpdateTemplateRequest {
    /// New template content, using handlebar syntax for dynamic values.
    std::string template_content;
};
/// Request to update the description of a notification topic.
struct ModelUpdateTopicRequest {
    /// Topic description
    std::string description;
};
/// Request to accept a pending incoming friend request.
struct ModelUserAcceptFriendRequest {
    /// AccelByte user ID of the user whose friend request to accept.
    std::string friend_id;
};
/// Request to cancel a pending outgoing friend request.
struct ModelUserCancelFriendRequest {
    /// AccelByte user ID of the user whose friend request to cancel.
    std::string friend_id;
};
/// Friendship status between the current user and another user.
struct ModelUserGetFriendshipStatusResponse {
    /// Numeric code representing the friendship status.
    int32_t code;
    /// Human-readable label for the friendship status, such as friend, outgoing, or incoming.
    std::string name;
};
/// Platform information for a user on a third-party platform.
struct ModelUserPlatformInfo {
    /// Display name of the user on the platform.
    std::string platform_display_name;
    /// Name of the third-party platform.
    std::string platform_name;
    /// User identifier on the third-party platform.
    std::string platform_user_id;
};
/// Request to reject a pending incoming friend request.
struct ModelUserRejectFriendRequest {
    /// AccelByte user ID of the user whose friend request to reject.
    std::string friend_id;
};
/// Request to send a friend request to another user.
struct ModelUserRequestFriendRequest {
    /// AccelByte user ID of the user to send a friend request to.
    std::optional<std::string> friend_id;
    /// Public ID of the user to send a friend request to. Used as an alternative to friendId.
    std::optional<std::string> friend_public_id;
    /// Optional key-value metadata attached to the friend request.
    std::optional<std::map<std::string, std::string>> metadata;
};
/// Request to remove an existing friend.
struct ModelUserUnfriendRequest {
    /// AccelByte user ID of the friend to remove.
    std::string friend_id;
};
/// Request to block a player by user ID.
struct ModelsBlockPlayerRequest {
    /// AccelByte user ID of the player to block.
    std::string blocked_user_id;
};
/// Record of a player who has blocked the current user.
struct ModelsBlockedByPlayerData {
    /// Timestamp when the block took effect. Format: ISO 8601.
    std::string blocked_at;
    /// AccelByte user ID of the player who blocked the current user.
    std::string user_id;
};
/// Record of a player that the current user has blocked.
struct ModelsBlockedPlayerData {
    /// Timestamp when the block took effect. Format: ISO 8601.
    std::string blocked_at;
    /// AccelByte user ID of the blocked player.
    std::string blocked_user_id;
};
/// Lobby service configuration for a namespace, controlling connection behavior, rate limits, party settings, and feature flags.
struct ModelsConfig {
    /// Whether users who are not connected to the lobby can receive party invitations.
    std::optional<bool> allow_invite_non_connected_user;
    /// Whether users can join a party while matchmaking is in progress.
    std::optional<bool> allow_join_party_during_matchmaking;
    /// Whether users are automatically removed from their party when they disconnect.
    std::optional<bool> auto_kick_on_disconnect;
    /// Delay in milliseconds before the server removes a disconnected user from their party.
    std::optional<int64_t> auto_kick_on_disconnect_delay;
    /// Whether the server cancels matchmaking tickets when the user disconnects.
    std::optional<bool> cancel_ticket_on_disconnect;
    /// Number of chat messages allowed in a burst before rate limiting applies.
    std::optional<int32_t> chat_rate_limit_burst;
    /// Duration in nanoseconds for measuring the chat rate limit burst.
    std::optional<int64_t> chat_rate_limit_duration;
    /// Number of concurrent connected users allowed for this namespace.
    std::optional<int32_t> concurrent_users_limit;
    /// Whether joining a party disables party invitations.
    std::optional<bool> disable_invitation_on_join_party;
    /// Whether the server retains the old socket connection when a user reconnects instead of removing it.
    std::optional<bool> disable_remove_socket_old_connection;
    /// Whether in-lobby chat is active for this namespace.
    std::optional<bool> enable_chat;
    /// Whether users must pass entitlement verification before connecting to the lobby.
    std::optional<bool> entitlement_check;
    /// Item ID of the entitlement users must hold when entitlement check is active.
    std::optional<std::string> entitlement_item_id;
    /// Number of general lobby requests allowed in a burst before rate limiting applies.
    std::optional<int32_t> general_rate_limit_burst;
    /// Duration in nanoseconds for measuring the general rate limit burst.
    std::optional<int64_t> general_rate_limit_duration;
    /// Whether the user's presence activity persists after disconnecting.
    std::optional<bool> keep_presence_activity_on_disconnect;
    /// Time in seconds to wait for a dedicated server to become available.
    int64_t max_ds_wait_time;
    /// Number of friends a user can have in this namespace.
    std::optional<int32_t> max_friends_limit;
    /// Number of members allowed in a party.
    std::optional<int32_t> max_party_member;
    /// Namespace this configuration applies to.
    std::optional<std::string> namespace_;
    /// Whether profanity filtering is active for chat messages.
    std::optional<bool> profanity_filter;
    /// Timeout in seconds for players to confirm readiness before the server cancels the match.
    std::optional<int64_t> ready_consent_timeout;
    /// Size in bytes of request metadata attached to matchmaking tickets.
    std::optional<int32_t> request_metadata_max_size;
    /// Delay in seconds before a disconnected user's session is fully unregistered.
    int64_t unregister_delay;
    std::optional<int64_t> ws_read_timeout;
};
/// Request to create or update the lobby service configuration for a namespace.
struct ModelsConfigReq {
    /// Whether users who are not connected to the lobby can receive party invitations.
    std::optional<bool> allow_invite_non_connected_user;
    /// Whether users can join a party while matchmaking is in progress.
    std::optional<bool> allow_join_party_during_matchmaking;
    /// Whether users are automatically removed from their party when they disconnect.
    std::optional<bool> auto_kick_on_disconnect;
    /// Delay in milliseconds before the server removes a disconnected user from their party.
    std::optional<int64_t> auto_kick_on_disconnect_delay;
    /// Whether the server cancels matchmaking tickets when the user disconnects.
    std::optional<bool> cancel_ticket_on_disconnect;
    /// Number of chat messages allowed in a burst before rate limiting applies.
    std::optional<int32_t> chat_rate_limit_burst;
    /// Duration in nanoseconds for measuring the chat rate limit burst.
    std::optional<int64_t> chat_rate_limit_duration;
    /// Number of concurrent connected users allowed for this namespace.
    std::optional<int32_t> concurrent_users_limit;
    /// Whether joining a party disables party invitations.
    std::optional<bool> disable_invitation_on_join_party;
    /// Whether in-lobby chat is active for this namespace.
    std::optional<bool> enable_chat;
    /// Whether users must pass entitlement verification before connecting to the lobby.
    std::optional<bool> entitlement_check;
    /// Item ID of the entitlement users must hold when entitlement check is active.
    std::optional<std::string> entitlement_item_id;
    /// Number of general lobby requests allowed in a burst before rate limiting applies.
    std::optional<int32_t> general_rate_limit_burst;
    /// Duration in nanoseconds for measuring the general rate limit burst.
    std::optional<int64_t> general_rate_limit_duration;
    /// Whether the user's presence activity persists after disconnecting.
    std::optional<bool> keep_presence_activity_on_disconnect;
    /// Time in seconds to wait for a dedicated server to become available.
    std::optional<int64_t> max_ds_wait_time;
    /// Number of friends a user can have in this namespace.
    std::optional<int32_t> max_friends_limit;
    /// Number of members allowed in a party.
    std::optional<int32_t> max_party_member;
    /// Whether profanity filtering is active for chat messages.
    std::optional<bool> profanity_filter;
    /// Timeout in seconds for players to confirm readiness before the server cancels the match.
    std::optional<int64_t> ready_consent_timeout;
    /// Size in bytes of request metadata attached to matchmaking tickets.
    std::optional<int32_t> request_metadata_max_size;
    /// Delay in seconds before a disconnected user's session is fully unregistered.
    std::optional<int64_t> unregister_delay;
    std::optional<int64_t> ws_read_timeout;
};
/// Request to retrieve blocked player lists for users in bulk.
struct ModelsGetBulkAllPlayerBlockedUsersRequest {
    /// AccelByte user IDs to retrieve blocked player lists for.
    std::vector<std::string> list_blocked_user_id;
};
/// Current number of players connected to the lobby.
struct ModelsGetLobbyCcuResponse {
    /// Number of players currently connected to the lobby.
    int32_t count_current_users;
};
/// Result of a configuration import operation, categorizing each namespace config by outcome.
struct ModelsImportConfigResponse {
    /// Namespace names whose configuration import failed due to errors.
    std::vector<std::string> failed_configs;
    /// Namespace names the importer skipped because the configurations had no changes.
    std::vector<std::string> ignored_configs;
    /// Namespace names for which the importer created new configurations.
    std::vector<std::string> new_configs;
    /// Namespace names whose existing configurations the importer replaced.
    std::vector<std::string> replaced_configs;
};
/// Request to block players in a single operation.
struct ModelsListBlockedPlayerRequest {
    /// AccelByte user IDs of the players to block.
    std::vector<std::string> list_blocked_user_id;
};
/// Request to unblock players in a single operation.
struct ModelsListUnblockPlayerRequest {
    /// AccelByte user IDs of the players to unblock.
    std::vector<std::string> list_unblock_user_id;
};
/// Request to unblock a blocked player.
struct ModelsUnblockPlayerRequest {
    /// AccelByte user ID of the player to unblock.
    std::string user_id;
};
/// Standard error response containing an error code and message.
struct ResponseError {
    /// Numeric error code identifying the specific error condition.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
};
/// Standard error response containing an error code and message.
struct RestapiErrorResponse {
    /// Numeric error code identifying the specific error condition.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
};
/// Standard error response containing an error code and message.
struct RestapiErrorResponseBody {
    /// Numeric error code identifying the specific error condition.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
};
/// Aggregated presence counts by availability status and individual presence records for a set of queried users.
struct HandlersGetUsersPresenceResponse {
    /// Number of users with away availability status.
    int32_t away;
    /// Number of users with busy availability status.
    int32_t busy;
    /// Individual presence records for each queried user.
    std::vector<models::HandlersUserPresence> data;
    /// Number of users with invisible availability status.
    int32_t invisible;
    /// Number of users with offline availability status.
    int32_t offline;
    /// Number of users with online availability status.
    int32_t online;
};
/// List of notification messages.
struct ModelNotificationsResponse {
    /// Notification records.
    std::vector<models::ModelNotification> data;
};
/// Paginated list of notification topics in a namespace.
struct ModelTopicByNamespacesResponse {
    /// URL for the first page of results.
    std::string first;
    /// URL for the last page of results.
    std::string last;
    /// URL for the next page of results.
    std::string next;
    /// URL for the previous page of results.
    std::string previous;
    /// List of notification topic records.
    std::vector<models::ModelNotificationTopicResponse> topics;
};
/// Paginated list of friendship connections for a user.
struct ModelFriendshipConnectionResponse {
    /// List of friendship connection records.
    std::vector<models::ModelFriendshipConnection> data;
    models::ModelPagination paging;
};
/// Paginated list of notification topics in a namespace.
struct ModelGetAllNotificationTopicsResponse {
    /// List of notification topic records.
    std::vector<models::ModelNotificationTopicResponseV1> data;
    models::ModelPagination paging;
};
/// Paginated list of a user's friends, including platform information and friendship timestamps.
struct ModelGetFriendsResponse {
    /// AccelByte user IDs of the friends.
    std::vector<std::string> friend_i_ds;
    /// Friend records including platform information.
    std::optional<std::vector<models::ModelFriendWithPlatform>> friends;
    /// Timestamps indicating when each friendship began. Format: ISO 8601.
    std::vector<nlohmann::json> friends_since_times;
    models::ModelPagination paging;
};
/// Paginated list of a user's friends, including platform information.
struct ModelGetUserFriendsResponse {
    /// AccelByte user IDs of the friends.
    std::vector<std::string> friend_i_ds;
    /// Friend records including platform information.
    std::optional<std::vector<models::ModelFriendWithPlatform>> friends;
    models::ModelPagination paging;
};
/// Paginated list of pending incoming friend requests for the current user.
struct ModelGetUserIncomingFriendsResponse {
    /// AccelByte user IDs of users who sent friend requests.
    std::vector<std::string> friend_i_ds;
    models::ModelPagination paging;
};
/// Paginated list of a user's pending outgoing friend requests.
struct ModelGetUserOutgoingFriendsResponse {
    /// AccelByte user IDs of users who received friend requests.
    std::vector<std::string> friend_i_ds;
    models::ModelPagination paging;
};
/// Paginated list of incoming friend requests with request timestamps.
struct ModelLoadIncomingFriendsWithTimeResponse {
    /// List of incoming friend request records.
    std::vector<models::ModelIncomingFriendsWithTimeData> data;
    models::ModelPagination paging;
};
/// Paginated list of outgoing friend requests with request timestamps.
struct ModelLoadOutgoingFriendsWithTimeResponse {
    /// List of outgoing friend request records.
    std::vector<models::ModelOutgoingFriendsWithTimeData> data;
    models::ModelPagination paging;
};
/// Notification template localization record for a specific language, including draft and publish timestamps.
struct ModelLocalization {
    /// Timestamp when the template localization was last saved as a draft. Format: ISO 8601.
    std::string last_draft_at;
    /// Timestamp when the template localization was last published. Format: ISO 8601.
    std::string last_published_at;
    models::ModelTemplateContent template_content;
    /// Language code for this localization, following IETF BCP 47.
    std::string template_language;
};
/// User profile with display information and linked platform accounts.
struct ModelUserWithPlatformInfo {
    /// URL of the user's avatar image.
    std::string avatar_url;
    /// User-facing display name.
    std::string display_name;
    /// List of linked third-party platform accounts.
    std::vector<models::ModelUserPlatformInfo> platform_infos;
    /// AccelByte user ID.
    std::string user_id;
    /// Unique username for the user.
    std::optional<std::string> username;
};
/// List of players who have blocked the specified user.
struct ModelsGetAllPlayerBlockedByUsersResponse {
    /// Records of players who have blocked this user.
    std::vector<models::ModelsBlockedByPlayerData> data;
};
/// List of players blocked by the specified user.
struct ModelsGetAllPlayerBlockedUsersResponse {
    /// Records of players blocked by this user.
    std::vector<models::ModelsBlockedPlayerData> data;
};
/// Map of user IDs to their respective blocked player lists.
struct ModelsGetBulkAllPlayerBlockedUsersResponse {
    /// Map of user ID to list of blocked player records.
    std::map<std::string, nlohmann::json> data;
};
/// List of lobby service configurations across namespaces.
struct ModelsConfigList {
    /// Lobby configuration records.
    std::vector<models::ModelsConfig> configs;
};
/// Paginated list of notification template localizations for a given template slug.
struct ModelGetAllNotificationTemplateSlugResp {
    /// List of template localization records.
    std::vector<models::ModelLocalization> data;
    models::ModelPagination paging;
};
/// Notification template with its localizations grouped by slug.
struct ModelNotificationTemplateResponse {
    /// List of localizations for this template, one per language.
    std::vector<models::ModelLocalization> template_localizations;
    /// Unique identifier for the template.
    std::string template_slug;
};
/// List of friends with their associated platform information.
struct ModelListBulkUserPlatformsResponse {
    /// Friend records including platform information.
    std::vector<models::ModelUserWithPlatformInfo> data;
};

inline void from_json(nlohmann::json const& j, HandlersUserPresence& o)
{
    if (j.contains("activity") && !j.at("activity").is_null())
        j.at("activity").get_to(o.activity);
    if (j.contains("availability") && !j.at("availability").is_null())
        j.at("availability").get_to(o.availability);
    if (j.contains("lastSeenAt") && !j.at("lastSeenAt").is_null())
        j.at("lastSeenAt").get_to(o.last_seen_at);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("platform") && !j.at("platform").is_null())
        j.at("platform").get_to(o.platform);
    if (j.contains("userID") && !j.at("userID").is_null())
        j.at("userID").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, HandlersUserPresence const& o)
{
    j = nlohmann::json{
        {"activity", o.activity},
        {"availability", o.availability},
        {"lastSeenAt", o.last_seen_at},
        {"namespace", o.namespace_},
        {"platform", o.platform},
        {"userID", o.user_id}};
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
inline void from_json(nlohmann::json const& j, LogconfigConfiguration& o)
{
    if (j.contains("logLevel") && !j.at("logLevel").is_null())
        o.log_level = j.at("logLevel").get<std::string>();
    if (j.contains("logLevelDB") && !j.at("logLevelDB").is_null())
        o.log_level_db = j.at("logLevelDB").get<std::string>();
    if (j.contains("slowQueryThreshold") && !j.at("slowQueryThreshold").is_null())
        o.slow_query_threshold = j.at("slowQueryThreshold").get<int64_t>();
    if (j.contains("socketLogEnabled") && !j.at("socketLogEnabled").is_null())
        o.socket_log_enabled = j.at("socketLogEnabled").get<bool>();
}
inline void to_json(nlohmann::json& j, LogconfigConfiguration const& o)
{
    j = nlohmann::json{};
    if (o.log_level.has_value())
        j["logLevel"] = o.log_level.value();
    if (o.log_level_db.has_value())
        j["logLevelDB"] = o.log_level_db.value();
    if (o.slow_query_threshold.has_value())
        j["slowQueryThreshold"] = o.slow_query_threshold.value();
    if (o.socket_log_enabled.has_value())
        j["socketLogEnabled"] = o.socket_log_enabled.value();
}
inline void from_json(nlohmann::json const& j, ModelBulkFriendsRequest& o)
{
    if (j.contains("friendIds") && !j.at("friendIds").is_null())
        j.at("friendIds").get_to(o.friend_ids);
}
inline void to_json(nlohmann::json& j, ModelBulkFriendsRequest const& o)
{
    j = nlohmann::json{
        {"friendIds", o.friend_ids}};
}
inline void from_json(nlohmann::json const& j, ModelBulkFriendsResponse& o)
{
    if (j.contains("rowsAffected") && !j.at("rowsAffected").is_null())
        j.at("rowsAffected").get_to(o.rows_affected);
}
inline void to_json(nlohmann::json& j, ModelBulkFriendsResponse const& o)
{
    j = nlohmann::json{
        {"rowsAffected", o.rows_affected}};
}
inline void from_json(nlohmann::json const& j, ModelBulkUsersFreeFormNotificationRequest& o)
{
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("topicName") && !j.at("topicName").is_null())
        j.at("topicName").get_to(o.topic_name);
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelBulkUsersFreeFormNotificationRequest const& o)
{
    j = nlohmann::json{
        {"message", o.message},
        {"topicName", o.topic_name},
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelCreateTemplateRequest& o)
{
    if (j.contains("templateContent") && !j.at("templateContent").is_null())
        j.at("templateContent").get_to(o.template_content);
    if (j.contains("templateLanguage") && !j.at("templateLanguage").is_null())
        j.at("templateLanguage").get_to(o.template_language);
    if (j.contains("templateSlug") && !j.at("templateSlug").is_null())
        j.at("templateSlug").get_to(o.template_slug);
}
inline void to_json(nlohmann::json& j, ModelCreateTemplateRequest const& o)
{
    j = nlohmann::json{
        {"templateContent", o.template_content},
        {"templateLanguage", o.template_language},
        {"templateSlug", o.template_slug}};
}
inline void from_json(nlohmann::json const& j, ModelCreateTopicRequest& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("topic") && !j.at("topic").is_null())
        j.at("topic").get_to(o.topic);
}
inline void to_json(nlohmann::json& j, ModelCreateTopicRequest const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"topic", o.topic}};
}
inline void from_json(nlohmann::json const& j, ModelCreateTopicRequestV1& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("topicName") && !j.at("topicName").is_null())
        j.at("topicName").get_to(o.topic_name);
}
inline void to_json(nlohmann::json& j, ModelCreateTopicRequestV1 const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"topicName", o.topic_name}};
}
inline void from_json(nlohmann::json const& j, ModelFreeFormNotificationRequest& o)
{
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("topic") && !j.at("topic").is_null())
        j.at("topic").get_to(o.topic);
}
inline void to_json(nlohmann::json& j, ModelFreeFormNotificationRequest const& o)
{
    j = nlohmann::json{
        {"message", o.message},
        {"topic", o.topic}};
}
inline void from_json(nlohmann::json const& j, ModelFreeFormNotificationRequestV1& o)
{
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("topicName") && !j.at("topicName").is_null())
        j.at("topicName").get_to(o.topic_name);
}
inline void to_json(nlohmann::json& j, ModelFreeFormNotificationRequestV1 const& o)
{
    j = nlohmann::json{
        {"message", o.message},
        {"topicName", o.topic_name}};
}
inline void from_json(nlohmann::json const& j, ModelFriendWithPlatform& o)
{
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelFriendWithPlatform const& o)
{
    j = nlohmann::json{
        {"platformId", o.platform_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelFriendshipConnection& o)
{
    if (j.contains("friendId") && !j.at("friendId").is_null())
        j.at("friendId").get_to(o.friend_id);
    if (j.contains("subjectId") && !j.at("subjectId").is_null())
        j.at("subjectId").get_to(o.subject_id);
}
inline void to_json(nlohmann::json& j, ModelFriendshipConnection const& o)
{
    j = nlohmann::json{
        {"friendId", o.friend_id},
        {"subjectId", o.subject_id}};
}
inline void from_json(nlohmann::json const& j, ModelIncomingFriendsWithTimeData& o)
{
    if (j.contains("friendId") && !j.at("friendId").is_null())
        j.at("friendId").get_to(o.friend_id);
    if (j.contains("requestedAt") && !j.at("requestedAt").is_null())
        j.at("requestedAt").get_to(o.requested_at);
}
inline void to_json(nlohmann::json& j, ModelIncomingFriendsWithTimeData const& o)
{
    j = nlohmann::json{
        {"friendId", o.friend_id},
        {"requestedAt", o.requested_at}};
}
inline void from_json(nlohmann::json const& j, ModelNativeFriendRequest& o)
{
    if (j.contains("isLogin") && !j.at("isLogin").is_null())
        j.at("isLogin").get_to(o.is_login);
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("platformToken") && !j.at("platformToken").is_null())
        o.platform_token = j.at("platformToken").get<std::string>();
    if (j.contains("psnEnv") && !j.at("psnEnv").is_null())
        o.psn_env = j.at("psnEnv").get<std::string>();
    if (j.contains("syncDeletedFriend") && !j.at("syncDeletedFriend").is_null())
        o.sync_deleted_friend = j.at("syncDeletedFriend").get<bool>();
}
inline void to_json(nlohmann::json& j, ModelNativeFriendRequest const& o)
{
    j = nlohmann::json{
        {"isLogin", o.is_login},
        {"platformId", o.platform_id}};
    if (o.platform_token.has_value())
        j["platformToken"] = o.platform_token.value();
    if (o.psn_env.has_value())
        j["psnEnv"] = o.psn_env.value();
    if (o.sync_deleted_friend.has_value())
        j["syncDeletedFriend"] = o.sync_deleted_friend.value();
}
inline void from_json(nlohmann::json const& j, ModelNativeFriendSyncResponse& o)
{
    if (j.contains("detail") && !j.at("detail").is_null())
        o.detail = j.at("detail").get<std::string>();
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelNativeFriendSyncResponse const& o)
{
    j = nlohmann::json{
        {"platformId", o.platform_id},
        {"status", o.status}};
    if (o.detail.has_value())
        j["detail"] = o.detail.value();
}
inline void from_json(nlohmann::json const& j, ModelNativeUserBlockRequest& o)
{
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("psnEnv") && !j.at("psnEnv").is_null())
        o.psn_env = j.at("psnEnv").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelNativeUserBlockRequest const& o)
{
    j = nlohmann::json{
        {"platformId", o.platform_id}};
    if (o.psn_env.has_value())
        j["psnEnv"] = o.psn_env.value();
}
inline void from_json(nlohmann::json const& j, ModelNativeUserBlockResponse& o)
{
    if (j.contains("detail") && !j.at("detail").is_null())
        o.detail = j.at("detail").get<std::string>();
    if (j.contains("platformId") && !j.at("platformId").is_null())
        j.at("platformId").get_to(o.platform_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
}
inline void to_json(nlohmann::json& j, ModelNativeUserBlockResponse const& o)
{
    j = nlohmann::json{
        {"platformId", o.platform_id},
        {"status", o.status}};
    if (o.detail.has_value())
        j["detail"] = o.detail.value();
}
inline void from_json(nlohmann::json const& j, ModelNotification& o)
{
    if (j.contains("from") && !j.at("from").is_null())
        o.from = j.at("from").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("sentAtMs") && !j.at("sentAtMs").is_null())
        o.sent_at_ms = j.at("sentAtMs").get<int64_t>();
    if (j.contains("to") && !j.at("to").is_null())
        o.to = j.at("to").get<std::string>();
    if (j.contains("topic") && !j.at("topic").is_null())
        o.topic = j.at("topic").get<std::string>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelNotification const& o)
{
    j = nlohmann::json{
        {"type", o.type}};
    if (o.from.has_value())
        j["from"] = o.from.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
    if (o.sent_at_ms.has_value())
        j["sentAtMs"] = o.sent_at_ms.value();
    if (o.to.has_value())
        j["to"] = o.to.value();
    if (o.topic.has_value())
        j["topic"] = o.topic.value();
}
inline void from_json(nlohmann::json const& j, ModelNotificationResponse& o)
{
    if (j.contains("from") && !j.at("from").is_null())
        o.from = j.at("from").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        o.id = j.at("id").get<std::string>();
    if (j.contains("lobbySessionID") && !j.at("lobbySessionID").is_null())
        o.lobby_session_id = j.at("lobbySessionID").get<std::string>();
    if (j.contains("loginType") && !j.at("loginType").is_null())
        o.login_type = j.at("loginType").get<std::string>();
    if (j.contains("payload") && !j.at("payload").is_null())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("reconnectFromCode") && !j.at("reconnectFromCode").is_null())
        o.reconnect_from_code = j.at("reconnectFromCode").get<int32_t>();
    if (j.contains("sentAt") && !j.at("sentAt").is_null())
        o.sent_at = j.at("sentAt").get<std::string>();
    if (j.contains("sequenceID") && !j.at("sequenceID").is_null())
        j.at("sequenceID").get_to(o.sequence_id);
    if (j.contains("sequenceNumber") && !j.at("sequenceNumber").is_null())
        j.at("sequenceNumber").get_to(o.sequence_number);
    if (j.contains("to") && !j.at("to").is_null())
        o.to = j.at("to").get<std::string>();
    if (j.contains("topic") && !j.at("topic").is_null())
        o.topic = j.at("topic").get<std::string>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelNotificationResponse const& o)
{
    j = nlohmann::json{
        {"sequenceID", o.sequence_id},
        {"sequenceNumber", o.sequence_number},
        {"type", o.type}};
    if (o.from.has_value())
        j["from"] = o.from.value();
    if (o.id.has_value())
        j["id"] = o.id.value();
    if (o.lobby_session_id.has_value())
        j["lobbySessionID"] = o.lobby_session_id.value();
    if (o.login_type.has_value())
        j["loginType"] = o.login_type.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
    if (o.reconnect_from_code.has_value())
        j["reconnectFromCode"] = o.reconnect_from_code.value();
    if (o.sent_at.has_value())
        j["sentAt"] = o.sent_at.value();
    if (o.to.has_value())
        j["to"] = o.to.value();
    if (o.topic.has_value())
        j["topic"] = o.topic.value();
}
inline void from_json(nlohmann::json const& j, ModelNotificationTopicResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("topic") && !j.at("topic").is_null())
        j.at("topic").get_to(o.topic);
}
inline void to_json(nlohmann::json& j, ModelNotificationTopicResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"description", o.description},
        {"namespace", o.namespace_},
        {"topic", o.topic}};
}
inline void from_json(nlohmann::json const& j, ModelNotificationTopicResponseV1& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("topicName") && !j.at("topicName").is_null())
        j.at("topicName").get_to(o.topic_name);
}
inline void to_json(nlohmann::json& j, ModelNotificationTopicResponseV1 const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"description", o.description},
        {"namespace", o.namespace_},
        {"topicName", o.topic_name}};
}
inline void from_json(nlohmann::json const& j, ModelNotificationWithTemplateRequest& o)
{
    if (j.contains("templateContext") && !j.at("templateContext").is_null())
        j.at("templateContext").get_to(o.template_context);
    if (j.contains("templateLanguage") && !j.at("templateLanguage").is_null())
        j.at("templateLanguage").get_to(o.template_language);
    if (j.contains("templateSlug") && !j.at("templateSlug").is_null())
        j.at("templateSlug").get_to(o.template_slug);
    if (j.contains("topic") && !j.at("topic").is_null())
        j.at("topic").get_to(o.topic);
}
inline void to_json(nlohmann::json& j, ModelNotificationWithTemplateRequest const& o)
{
    j = nlohmann::json{
        {"templateContext", o.template_context},
        {"templateLanguage", o.template_language},
        {"templateSlug", o.template_slug},
        {"topic", o.topic}};
}
inline void from_json(nlohmann::json const& j, ModelNotificationWithTemplateRequestV1& o)
{
    if (j.contains("templateContext") && !j.at("templateContext").is_null())
        j.at("templateContext").get_to(o.template_context);
    if (j.contains("templateLanguage") && !j.at("templateLanguage").is_null())
        j.at("templateLanguage").get_to(o.template_language);
    if (j.contains("templateSlug") && !j.at("templateSlug").is_null())
        j.at("templateSlug").get_to(o.template_slug);
    if (j.contains("topicName") && !j.at("topicName").is_null())
        j.at("topicName").get_to(o.topic_name);
}
inline void to_json(nlohmann::json& j, ModelNotificationWithTemplateRequestV1 const& o)
{
    j = nlohmann::json{
        {"templateContext", o.template_context},
        {"templateLanguage", o.template_language},
        {"templateSlug", o.template_slug},
        {"topicName", o.topic_name}};
}
inline void from_json(nlohmann::json const& j, ModelOutgoingFriendsWithTimeData& o)
{
    if (j.contains("friendId") && !j.at("friendId").is_null())
        j.at("friendId").get_to(o.friend_id);
    if (j.contains("requestedAt") && !j.at("requestedAt").is_null())
        j.at("requestedAt").get_to(o.requested_at);
}
inline void to_json(nlohmann::json& j, ModelOutgoingFriendsWithTimeData const& o)
{
    j = nlohmann::json{
        {"friendId", o.friend_id},
        {"requestedAt", o.requested_at}};
}
inline void from_json(nlohmann::json const& j, ModelPagination& o)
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
inline void to_json(nlohmann::json& j, ModelPagination const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelRequestUserPresence& o)
{
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        o.user_i_ds = j.at("userIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelRequestUserPresence const& o)
{
    j = nlohmann::json{};
    if (o.user_i_ds.has_value())
        j["userIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ModelTemplateContent& o)
{
    if (j.contains("draft") && !j.at("draft").is_null())
        j.at("draft").get_to(o.draft);
    if (j.contains("published") && !j.at("published").is_null())
        j.at("published").get_to(o.published);
}
inline void to_json(nlohmann::json& j, ModelTemplateContent const& o)
{
    j = nlohmann::json{
        {"draft", o.draft},
        {"published", o.published}};
}
inline void from_json(nlohmann::json const& j, ModelUpdateTemplateRequest& o)
{
    if (j.contains("templateContent") && !j.at("templateContent").is_null())
        j.at("templateContent").get_to(o.template_content);
}
inline void to_json(nlohmann::json& j, ModelUpdateTemplateRequest const& o)
{
    j = nlohmann::json{
        {"templateContent", o.template_content}};
}
inline void from_json(nlohmann::json const& j, ModelUpdateTopicRequest& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
}
inline void to_json(nlohmann::json& j, ModelUpdateTopicRequest const& o)
{
    j = nlohmann::json{
        {"description", o.description}};
}
inline void from_json(nlohmann::json const& j, ModelUserAcceptFriendRequest& o)
{
    if (j.contains("friendId") && !j.at("friendId").is_null())
        j.at("friendId").get_to(o.friend_id);
}
inline void to_json(nlohmann::json& j, ModelUserAcceptFriendRequest const& o)
{
    j = nlohmann::json{
        {"friendId", o.friend_id}};
}
inline void from_json(nlohmann::json const& j, ModelUserCancelFriendRequest& o)
{
    if (j.contains("friendId") && !j.at("friendId").is_null())
        j.at("friendId").get_to(o.friend_id);
}
inline void to_json(nlohmann::json& j, ModelUserCancelFriendRequest const& o)
{
    j = nlohmann::json{
        {"friendId", o.friend_id}};
}
inline void from_json(nlohmann::json const& j, ModelUserGetFriendshipStatusResponse& o)
{
    if (j.contains("code") && !j.at("code").is_null())
        j.at("code").get_to(o.code);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelUserGetFriendshipStatusResponse const& o)
{
    j = nlohmann::json{
        {"code", o.code},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelUserPlatformInfo& o)
{
    if (j.contains("platformDisplayName") && !j.at("platformDisplayName").is_null())
        j.at("platformDisplayName").get_to(o.platform_display_name);
    if (j.contains("platformName") && !j.at("platformName").is_null())
        j.at("platformName").get_to(o.platform_name);
    if (j.contains("platformUserId") && !j.at("platformUserId").is_null())
        j.at("platformUserId").get_to(o.platform_user_id);
}
inline void to_json(nlohmann::json& j, ModelUserPlatformInfo const& o)
{
    j = nlohmann::json{
        {"platformDisplayName", o.platform_display_name},
        {"platformName", o.platform_name},
        {"platformUserId", o.platform_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelUserRejectFriendRequest& o)
{
    if (j.contains("friendId") && !j.at("friendId").is_null())
        j.at("friendId").get_to(o.friend_id);
}
inline void to_json(nlohmann::json& j, ModelUserRejectFriendRequest const& o)
{
    j = nlohmann::json{
        {"friendId", o.friend_id}};
}
inline void from_json(nlohmann::json const& j, ModelUserRequestFriendRequest& o)
{
    if (j.contains("friendId") && !j.at("friendId").is_null())
        o.friend_id = j.at("friendId").get<std::string>();
    if (j.contains("friendPublicId") && !j.at("friendPublicId").is_null())
        o.friend_public_id = j.at("friendPublicId").get<std::string>();
    if (j.contains("metadata") && !j.at("metadata").is_null())
        o.metadata = j.at("metadata").get<std::map<std::string, std::string>>();
}
inline void to_json(nlohmann::json& j, ModelUserRequestFriendRequest const& o)
{
    j = nlohmann::json{};
    if (o.friend_id.has_value())
        j["friendId"] = o.friend_id.value();
    if (o.friend_public_id.has_value())
        j["friendPublicId"] = o.friend_public_id.value();
    if (o.metadata.has_value())
        j["metadata"] = o.metadata.value();
}
inline void from_json(nlohmann::json const& j, ModelUserUnfriendRequest& o)
{
    if (j.contains("friendId") && !j.at("friendId").is_null())
        j.at("friendId").get_to(o.friend_id);
}
inline void to_json(nlohmann::json& j, ModelUserUnfriendRequest const& o)
{
    j = nlohmann::json{
        {"friendId", o.friend_id}};
}
inline void from_json(nlohmann::json const& j, ModelsBlockPlayerRequest& o)
{
    if (j.contains("blockedUserId") && !j.at("blockedUserId").is_null())
        j.at("blockedUserId").get_to(o.blocked_user_id);
}
inline void to_json(nlohmann::json& j, ModelsBlockPlayerRequest const& o)
{
    j = nlohmann::json{
        {"blockedUserId", o.blocked_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsBlockedByPlayerData& o)
{
    if (j.contains("blockedAt") && !j.at("blockedAt").is_null())
        j.at("blockedAt").get_to(o.blocked_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsBlockedByPlayerData const& o)
{
    j = nlohmann::json{
        {"blockedAt", o.blocked_at},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsBlockedPlayerData& o)
{
    if (j.contains("blockedAt") && !j.at("blockedAt").is_null())
        j.at("blockedAt").get_to(o.blocked_at);
    if (j.contains("blockedUserId") && !j.at("blockedUserId").is_null())
        j.at("blockedUserId").get_to(o.blocked_user_id);
}
inline void to_json(nlohmann::json& j, ModelsBlockedPlayerData const& o)
{
    j = nlohmann::json{
        {"blockedAt", o.blocked_at},
        {"blockedUserId", o.blocked_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsConfig& o)
{
    if (j.contains("allowInviteNonConnectedUser") && !j.at("allowInviteNonConnectedUser").is_null())
        o.allow_invite_non_connected_user = j.at("allowInviteNonConnectedUser").get<bool>();
    if (j.contains("allowJoinPartyDuringMatchmaking") && !j.at("allowJoinPartyDuringMatchmaking").is_null())
        o.allow_join_party_during_matchmaking = j.at("allowJoinPartyDuringMatchmaking").get<bool>();
    if (j.contains("autoKickOnDisconnect") && !j.at("autoKickOnDisconnect").is_null())
        o.auto_kick_on_disconnect = j.at("autoKickOnDisconnect").get<bool>();
    if (j.contains("autoKickOnDisconnectDelay") && !j.at("autoKickOnDisconnectDelay").is_null())
        o.auto_kick_on_disconnect_delay = j.at("autoKickOnDisconnectDelay").get<int64_t>();
    if (j.contains("cancelTicketOnDisconnect") && !j.at("cancelTicketOnDisconnect").is_null())
        o.cancel_ticket_on_disconnect = j.at("cancelTicketOnDisconnect").get<bool>();
    if (j.contains("chatRateLimitBurst") && !j.at("chatRateLimitBurst").is_null())
        o.chat_rate_limit_burst = j.at("chatRateLimitBurst").get<int32_t>();
    if (j.contains("chatRateLimitDuration") && !j.at("chatRateLimitDuration").is_null())
        o.chat_rate_limit_duration = j.at("chatRateLimitDuration").get<int64_t>();
    if (j.contains("concurrentUsersLimit") && !j.at("concurrentUsersLimit").is_null())
        o.concurrent_users_limit = j.at("concurrentUsersLimit").get<int32_t>();
    if (j.contains("disableInvitationOnJoinParty") && !j.at("disableInvitationOnJoinParty").is_null())
        o.disable_invitation_on_join_party = j.at("disableInvitationOnJoinParty").get<bool>();
    if (j.contains("disableRemoveSocketOldConnection") && !j.at("disableRemoveSocketOldConnection").is_null())
        o.disable_remove_socket_old_connection = j.at("disableRemoveSocketOldConnection").get<bool>();
    if (j.contains("enableChat") && !j.at("enableChat").is_null())
        o.enable_chat = j.at("enableChat").get<bool>();
    if (j.contains("entitlementCheck") && !j.at("entitlementCheck").is_null())
        o.entitlement_check = j.at("entitlementCheck").get<bool>();
    if (j.contains("entitlementItemID") && !j.at("entitlementItemID").is_null())
        o.entitlement_item_id = j.at("entitlementItemID").get<std::string>();
    if (j.contains("generalRateLimitBurst") && !j.at("generalRateLimitBurst").is_null())
        o.general_rate_limit_burst = j.at("generalRateLimitBurst").get<int32_t>();
    if (j.contains("generalRateLimitDuration") && !j.at("generalRateLimitDuration").is_null())
        o.general_rate_limit_duration = j.at("generalRateLimitDuration").get<int64_t>();
    if (j.contains("keepPresenceActivityOnDisconnect") && !j.at("keepPresenceActivityOnDisconnect").is_null())
        o.keep_presence_activity_on_disconnect = j.at("keepPresenceActivityOnDisconnect").get<bool>();
    if (j.contains("maxDSWaitTime") && !j.at("maxDSWaitTime").is_null())
        j.at("maxDSWaitTime").get_to(o.max_ds_wait_time);
    if (j.contains("maxFriendsLimit") && !j.at("maxFriendsLimit").is_null())
        o.max_friends_limit = j.at("maxFriendsLimit").get<int32_t>();
    if (j.contains("maxPartyMember") && !j.at("maxPartyMember").is_null())
        o.max_party_member = j.at("maxPartyMember").get<int32_t>();
    if (j.contains("namespace") && !j.at("namespace").is_null())
        o.namespace_ = j.at("namespace").get<std::string>();
    if (j.contains("profanityFilter") && !j.at("profanityFilter").is_null())
        o.profanity_filter = j.at("profanityFilter").get<bool>();
    if (j.contains("readyConsentTimeout") && !j.at("readyConsentTimeout").is_null())
        o.ready_consent_timeout = j.at("readyConsentTimeout").get<int64_t>();
    if (j.contains("requestMetadataMaxSize") && !j.at("requestMetadataMaxSize").is_null())
        o.request_metadata_max_size = j.at("requestMetadataMaxSize").get<int32_t>();
    if (j.contains("unregisterDelay") && !j.at("unregisterDelay").is_null())
        j.at("unregisterDelay").get_to(o.unregister_delay);
    if (j.contains("wsReadTimeout") && !j.at("wsReadTimeout").is_null())
        o.ws_read_timeout = j.at("wsReadTimeout").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ModelsConfig const& o)
{
    j = nlohmann::json{
        {"maxDSWaitTime", o.max_ds_wait_time},
        {"unregisterDelay", o.unregister_delay}};
    if (o.allow_invite_non_connected_user.has_value())
        j["allowInviteNonConnectedUser"] = o.allow_invite_non_connected_user.value();
    if (o.allow_join_party_during_matchmaking.has_value())
        j["allowJoinPartyDuringMatchmaking"] = o.allow_join_party_during_matchmaking.value();
    if (o.auto_kick_on_disconnect.has_value())
        j["autoKickOnDisconnect"] = o.auto_kick_on_disconnect.value();
    if (o.auto_kick_on_disconnect_delay.has_value())
        j["autoKickOnDisconnectDelay"] = o.auto_kick_on_disconnect_delay.value();
    if (o.cancel_ticket_on_disconnect.has_value())
        j["cancelTicketOnDisconnect"] = o.cancel_ticket_on_disconnect.value();
    if (o.chat_rate_limit_burst.has_value())
        j["chatRateLimitBurst"] = o.chat_rate_limit_burst.value();
    if (o.chat_rate_limit_duration.has_value())
        j["chatRateLimitDuration"] = o.chat_rate_limit_duration.value();
    if (o.concurrent_users_limit.has_value())
        j["concurrentUsersLimit"] = o.concurrent_users_limit.value();
    if (o.disable_invitation_on_join_party.has_value())
        j["disableInvitationOnJoinParty"] = o.disable_invitation_on_join_party.value();
    if (o.disable_remove_socket_old_connection.has_value())
        j["disableRemoveSocketOldConnection"] = o.disable_remove_socket_old_connection.value();
    if (o.enable_chat.has_value())
        j["enableChat"] = o.enable_chat.value();
    if (o.entitlement_check.has_value())
        j["entitlementCheck"] = o.entitlement_check.value();
    if (o.entitlement_item_id.has_value())
        j["entitlementItemID"] = o.entitlement_item_id.value();
    if (o.general_rate_limit_burst.has_value())
        j["generalRateLimitBurst"] = o.general_rate_limit_burst.value();
    if (o.general_rate_limit_duration.has_value())
        j["generalRateLimitDuration"] = o.general_rate_limit_duration.value();
    if (o.keep_presence_activity_on_disconnect.has_value())
        j["keepPresenceActivityOnDisconnect"] = o.keep_presence_activity_on_disconnect.value();
    if (o.max_friends_limit.has_value())
        j["maxFriendsLimit"] = o.max_friends_limit.value();
    if (o.max_party_member.has_value())
        j["maxPartyMember"] = o.max_party_member.value();
    if (o.namespace_.has_value())
        j["namespace"] = o.namespace_.value();
    if (o.profanity_filter.has_value())
        j["profanityFilter"] = o.profanity_filter.value();
    if (o.ready_consent_timeout.has_value())
        j["readyConsentTimeout"] = o.ready_consent_timeout.value();
    if (o.request_metadata_max_size.has_value())
        j["requestMetadataMaxSize"] = o.request_metadata_max_size.value();
    if (o.ws_read_timeout.has_value())
        j["wsReadTimeout"] = o.ws_read_timeout.value();
}
inline void from_json(nlohmann::json const& j, ModelsConfigReq& o)
{
    if (j.contains("allowInviteNonConnectedUser") && !j.at("allowInviteNonConnectedUser").is_null())
        o.allow_invite_non_connected_user = j.at("allowInviteNonConnectedUser").get<bool>();
    if (j.contains("allowJoinPartyDuringMatchmaking") && !j.at("allowJoinPartyDuringMatchmaking").is_null())
        o.allow_join_party_during_matchmaking = j.at("allowJoinPartyDuringMatchmaking").get<bool>();
    if (j.contains("autoKickOnDisconnect") && !j.at("autoKickOnDisconnect").is_null())
        o.auto_kick_on_disconnect = j.at("autoKickOnDisconnect").get<bool>();
    if (j.contains("autoKickOnDisconnectDelay") && !j.at("autoKickOnDisconnectDelay").is_null())
        o.auto_kick_on_disconnect_delay = j.at("autoKickOnDisconnectDelay").get<int64_t>();
    if (j.contains("cancelTicketOnDisconnect") && !j.at("cancelTicketOnDisconnect").is_null())
        o.cancel_ticket_on_disconnect = j.at("cancelTicketOnDisconnect").get<bool>();
    if (j.contains("chatRateLimitBurst") && !j.at("chatRateLimitBurst").is_null())
        o.chat_rate_limit_burst = j.at("chatRateLimitBurst").get<int32_t>();
    if (j.contains("chatRateLimitDuration") && !j.at("chatRateLimitDuration").is_null())
        o.chat_rate_limit_duration = j.at("chatRateLimitDuration").get<int64_t>();
    if (j.contains("concurrentUsersLimit") && !j.at("concurrentUsersLimit").is_null())
        o.concurrent_users_limit = j.at("concurrentUsersLimit").get<int32_t>();
    if (j.contains("disableInvitationOnJoinParty") && !j.at("disableInvitationOnJoinParty").is_null())
        o.disable_invitation_on_join_party = j.at("disableInvitationOnJoinParty").get<bool>();
    if (j.contains("enableChat") && !j.at("enableChat").is_null())
        o.enable_chat = j.at("enableChat").get<bool>();
    if (j.contains("entitlementCheck") && !j.at("entitlementCheck").is_null())
        o.entitlement_check = j.at("entitlementCheck").get<bool>();
    if (j.contains("entitlementItemID") && !j.at("entitlementItemID").is_null())
        o.entitlement_item_id = j.at("entitlementItemID").get<std::string>();
    if (j.contains("generalRateLimitBurst") && !j.at("generalRateLimitBurst").is_null())
        o.general_rate_limit_burst = j.at("generalRateLimitBurst").get<int32_t>();
    if (j.contains("generalRateLimitDuration") && !j.at("generalRateLimitDuration").is_null())
        o.general_rate_limit_duration = j.at("generalRateLimitDuration").get<int64_t>();
    if (j.contains("keepPresenceActivityOnDisconnect") && !j.at("keepPresenceActivityOnDisconnect").is_null())
        o.keep_presence_activity_on_disconnect = j.at("keepPresenceActivityOnDisconnect").get<bool>();
    if (j.contains("maxDSWaitTime") && !j.at("maxDSWaitTime").is_null())
        o.max_ds_wait_time = j.at("maxDSWaitTime").get<int64_t>();
    if (j.contains("maxFriendsLimit") && !j.at("maxFriendsLimit").is_null())
        o.max_friends_limit = j.at("maxFriendsLimit").get<int32_t>();
    if (j.contains("maxPartyMember") && !j.at("maxPartyMember").is_null())
        o.max_party_member = j.at("maxPartyMember").get<int32_t>();
    if (j.contains("profanityFilter") && !j.at("profanityFilter").is_null())
        o.profanity_filter = j.at("profanityFilter").get<bool>();
    if (j.contains("readyConsentTimeout") && !j.at("readyConsentTimeout").is_null())
        o.ready_consent_timeout = j.at("readyConsentTimeout").get<int64_t>();
    if (j.contains("requestMetadataMaxSize") && !j.at("requestMetadataMaxSize").is_null())
        o.request_metadata_max_size = j.at("requestMetadataMaxSize").get<int32_t>();
    if (j.contains("unregisterDelay") && !j.at("unregisterDelay").is_null())
        o.unregister_delay = j.at("unregisterDelay").get<int64_t>();
    if (j.contains("wsReadTimeout") && !j.at("wsReadTimeout").is_null())
        o.ws_read_timeout = j.at("wsReadTimeout").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ModelsConfigReq const& o)
{
    j = nlohmann::json{};
    if (o.allow_invite_non_connected_user.has_value())
        j["allowInviteNonConnectedUser"] = o.allow_invite_non_connected_user.value();
    if (o.allow_join_party_during_matchmaking.has_value())
        j["allowJoinPartyDuringMatchmaking"] = o.allow_join_party_during_matchmaking.value();
    if (o.auto_kick_on_disconnect.has_value())
        j["autoKickOnDisconnect"] = o.auto_kick_on_disconnect.value();
    if (o.auto_kick_on_disconnect_delay.has_value())
        j["autoKickOnDisconnectDelay"] = o.auto_kick_on_disconnect_delay.value();
    if (o.cancel_ticket_on_disconnect.has_value())
        j["cancelTicketOnDisconnect"] = o.cancel_ticket_on_disconnect.value();
    if (o.chat_rate_limit_burst.has_value())
        j["chatRateLimitBurst"] = o.chat_rate_limit_burst.value();
    if (o.chat_rate_limit_duration.has_value())
        j["chatRateLimitDuration"] = o.chat_rate_limit_duration.value();
    if (o.concurrent_users_limit.has_value())
        j["concurrentUsersLimit"] = o.concurrent_users_limit.value();
    if (o.disable_invitation_on_join_party.has_value())
        j["disableInvitationOnJoinParty"] = o.disable_invitation_on_join_party.value();
    if (o.enable_chat.has_value())
        j["enableChat"] = o.enable_chat.value();
    if (o.entitlement_check.has_value())
        j["entitlementCheck"] = o.entitlement_check.value();
    if (o.entitlement_item_id.has_value())
        j["entitlementItemID"] = o.entitlement_item_id.value();
    if (o.general_rate_limit_burst.has_value())
        j["generalRateLimitBurst"] = o.general_rate_limit_burst.value();
    if (o.general_rate_limit_duration.has_value())
        j["generalRateLimitDuration"] = o.general_rate_limit_duration.value();
    if (o.keep_presence_activity_on_disconnect.has_value())
        j["keepPresenceActivityOnDisconnect"] = o.keep_presence_activity_on_disconnect.value();
    if (o.max_ds_wait_time.has_value())
        j["maxDSWaitTime"] = o.max_ds_wait_time.value();
    if (o.max_friends_limit.has_value())
        j["maxFriendsLimit"] = o.max_friends_limit.value();
    if (o.max_party_member.has_value())
        j["maxPartyMember"] = o.max_party_member.value();
    if (o.profanity_filter.has_value())
        j["profanityFilter"] = o.profanity_filter.value();
    if (o.ready_consent_timeout.has_value())
        j["readyConsentTimeout"] = o.ready_consent_timeout.value();
    if (o.request_metadata_max_size.has_value())
        j["requestMetadataMaxSize"] = o.request_metadata_max_size.value();
    if (o.unregister_delay.has_value())
        j["unregisterDelay"] = o.unregister_delay.value();
    if (o.ws_read_timeout.has_value())
        j["wsReadTimeout"] = o.ws_read_timeout.value();
}
inline void from_json(nlohmann::json const& j, ModelsGetBulkAllPlayerBlockedUsersRequest& o)
{
    if (j.contains("listBlockedUserId") && !j.at("listBlockedUserId").is_null())
        j.at("listBlockedUserId").get_to(o.list_blocked_user_id);
}
inline void to_json(nlohmann::json& j, ModelsGetBulkAllPlayerBlockedUsersRequest const& o)
{
    j = nlohmann::json{
        {"listBlockedUserId", o.list_blocked_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsGetLobbyCcuResponse& o)
{
    if (j.contains("countCurrentUsers") && !j.at("countCurrentUsers").is_null())
        j.at("countCurrentUsers").get_to(o.count_current_users);
}
inline void to_json(nlohmann::json& j, ModelsGetLobbyCcuResponse const& o)
{
    j = nlohmann::json{
        {"countCurrentUsers", o.count_current_users}};
}
inline void from_json(nlohmann::json const& j, ModelsImportConfigResponse& o)
{
    if (j.contains("failedConfigs") && !j.at("failedConfigs").is_null())
        j.at("failedConfigs").get_to(o.failed_configs);
    if (j.contains("ignoredConfigs") && !j.at("ignoredConfigs").is_null())
        j.at("ignoredConfigs").get_to(o.ignored_configs);
    if (j.contains("newConfigs") && !j.at("newConfigs").is_null())
        j.at("newConfigs").get_to(o.new_configs);
    if (j.contains("replacedConfigs") && !j.at("replacedConfigs").is_null())
        j.at("replacedConfigs").get_to(o.replaced_configs);
}
inline void to_json(nlohmann::json& j, ModelsImportConfigResponse const& o)
{
    j = nlohmann::json{
        {"failedConfigs", o.failed_configs},
        {"ignoredConfigs", o.ignored_configs},
        {"newConfigs", o.new_configs},
        {"replacedConfigs", o.replaced_configs}};
}
inline void from_json(nlohmann::json const& j, ModelsListBlockedPlayerRequest& o)
{
    if (j.contains("listBlockedUserId") && !j.at("listBlockedUserId").is_null())
        j.at("listBlockedUserId").get_to(o.list_blocked_user_id);
}
inline void to_json(nlohmann::json& j, ModelsListBlockedPlayerRequest const& o)
{
    j = nlohmann::json{
        {"listBlockedUserId", o.list_blocked_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsListUnblockPlayerRequest& o)
{
    if (j.contains("listUnblockUserId") && !j.at("listUnblockUserId").is_null())
        j.at("listUnblockUserId").get_to(o.list_unblock_user_id);
}
inline void to_json(nlohmann::json& j, ModelsListUnblockPlayerRequest const& o)
{
    j = nlohmann::json{
        {"listUnblockUserId", o.list_unblock_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsUnblockPlayerRequest& o)
{
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUnblockPlayerRequest const& o)
{
    j = nlohmann::json{
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ResponseError& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, ResponseError const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, RestapiErrorResponse& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, RestapiErrorResponse const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, RestapiErrorResponseBody& o)
{
    if (j.contains("ErrorCode") && !j.at("ErrorCode").is_null())
        j.at("ErrorCode").get_to(o.error_code);
    if (j.contains("ErrorMessage") && !j.at("ErrorMessage").is_null())
        j.at("ErrorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, RestapiErrorResponseBody const& o)
{
    j = nlohmann::json{
        {"ErrorCode", o.error_code},
        {"ErrorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, HandlersGetUsersPresenceResponse& o)
{
    if (j.contains("away") && !j.at("away").is_null())
        j.at("away").get_to(o.away);
    if (j.contains("busy") && !j.at("busy").is_null())
        j.at("busy").get_to(o.busy);
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("invisible") && !j.at("invisible").is_null())
        j.at("invisible").get_to(o.invisible);
    if (j.contains("offline") && !j.at("offline").is_null())
        j.at("offline").get_to(o.offline);
    if (j.contains("online") && !j.at("online").is_null())
        j.at("online").get_to(o.online);
}
inline void to_json(nlohmann::json& j, HandlersGetUsersPresenceResponse const& o)
{
    j = nlohmann::json{
        {"away", o.away},
        {"busy", o.busy},
        {"data", o.data},
        {"invisible", o.invisible},
        {"offline", o.offline},
        {"online", o.online}};
}
inline void from_json(nlohmann::json const& j, ModelNotificationsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelNotificationsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelTopicByNamespacesResponse& o)
{
    if (j.contains("first") && !j.at("first").is_null())
        j.at("first").get_to(o.first);
    if (j.contains("last") && !j.at("last").is_null())
        j.at("last").get_to(o.last);
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
    if (j.contains("topics") && !j.at("topics").is_null())
        j.at("topics").get_to(o.topics);
}
inline void to_json(nlohmann::json& j, ModelTopicByNamespacesResponse const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous},
        {"topics", o.topics}};
}
inline void from_json(nlohmann::json const& j, ModelFriendshipConnectionResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelFriendshipConnectionResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelGetAllNotificationTopicsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelGetAllNotificationTopicsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelGetFriendsResponse& o)
{
    if (j.contains("friendIDs") && !j.at("friendIDs").is_null())
        j.at("friendIDs").get_to(o.friend_i_ds);
    if (j.contains("friends") && !j.at("friends").is_null())
        o.friends = j.at("friends").get<std::vector<models::ModelFriendWithPlatform>>();
    if (j.contains("friendsSinceTimes") && !j.at("friendsSinceTimes").is_null())
        j.at("friendsSinceTimes").get_to(o.friends_since_times);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelGetFriendsResponse const& o)
{
    j = nlohmann::json{
        {"friendIDs", o.friend_i_ds},
        {"friendsSinceTimes", o.friends_since_times},
        {"paging", o.paging}};
    if (o.friends.has_value())
        j["friends"] = o.friends.value();
}
inline void from_json(nlohmann::json const& j, ModelGetUserFriendsResponse& o)
{
    if (j.contains("friendIDs") && !j.at("friendIDs").is_null())
        j.at("friendIDs").get_to(o.friend_i_ds);
    if (j.contains("friends") && !j.at("friends").is_null())
        o.friends = j.at("friends").get<std::vector<models::ModelFriendWithPlatform>>();
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelGetUserFriendsResponse const& o)
{
    j = nlohmann::json{
        {"friendIDs", o.friend_i_ds},
        {"paging", o.paging}};
    if (o.friends.has_value())
        j["friends"] = o.friends.value();
}
inline void from_json(nlohmann::json const& j, ModelGetUserIncomingFriendsResponse& o)
{
    if (j.contains("friendIDs") && !j.at("friendIDs").is_null())
        j.at("friendIDs").get_to(o.friend_i_ds);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelGetUserIncomingFriendsResponse const& o)
{
    j = nlohmann::json{
        {"friendIDs", o.friend_i_ds},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelGetUserOutgoingFriendsResponse& o)
{
    if (j.contains("friendIDs") && !j.at("friendIDs").is_null())
        j.at("friendIDs").get_to(o.friend_i_ds);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelGetUserOutgoingFriendsResponse const& o)
{
    j = nlohmann::json{
        {"friendIDs", o.friend_i_ds},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelLoadIncomingFriendsWithTimeResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelLoadIncomingFriendsWithTimeResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelLoadOutgoingFriendsWithTimeResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelLoadOutgoingFriendsWithTimeResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelLocalization& o)
{
    if (j.contains("lastDraftAt") && !j.at("lastDraftAt").is_null())
        j.at("lastDraftAt").get_to(o.last_draft_at);
    if (j.contains("lastPublishedAt") && !j.at("lastPublishedAt").is_null())
        j.at("lastPublishedAt").get_to(o.last_published_at);
    if (j.contains("templateContent") && !j.at("templateContent").is_null())
        j.at("templateContent").get_to(o.template_content);
    if (j.contains("templateLanguage") && !j.at("templateLanguage").is_null())
        j.at("templateLanguage").get_to(o.template_language);
}
inline void to_json(nlohmann::json& j, ModelLocalization const& o)
{
    j = nlohmann::json{
        {"lastDraftAt", o.last_draft_at},
        {"lastPublishedAt", o.last_published_at},
        {"templateContent", o.template_content},
        {"templateLanguage", o.template_language}};
}
inline void from_json(nlohmann::json const& j, ModelUserWithPlatformInfo& o)
{
    if (j.contains("avatarUrl") && !j.at("avatarUrl").is_null())
        j.at("avatarUrl").get_to(o.avatar_url);
    if (j.contains("displayName") && !j.at("displayName").is_null())
        j.at("displayName").get_to(o.display_name);
    if (j.contains("platformInfos") && !j.at("platformInfos").is_null())
        j.at("platformInfos").get_to(o.platform_infos);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
    if (j.contains("username") && !j.at("username").is_null())
        o.username = j.at("username").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelUserWithPlatformInfo const& o)
{
    j = nlohmann::json{
        {"avatarUrl", o.avatar_url},
        {"displayName", o.display_name},
        {"platformInfos", o.platform_infos},
        {"userId", o.user_id}};
    if (o.username.has_value())
        j["username"] = o.username.value();
}
inline void from_json(nlohmann::json const& j, ModelsGetAllPlayerBlockedByUsersResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsGetAllPlayerBlockedByUsersResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsGetAllPlayerBlockedUsersResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsGetAllPlayerBlockedUsersResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsGetBulkAllPlayerBlockedUsersResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsGetBulkAllPlayerBlockedUsersResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsConfigList& o)
{
    if (j.contains("configs") && !j.at("configs").is_null())
        j.at("configs").get_to(o.configs);
}
inline void to_json(nlohmann::json& j, ModelsConfigList const& o)
{
    j = nlohmann::json{
        {"configs", o.configs}};
}
inline void from_json(nlohmann::json const& j, ModelGetAllNotificationTemplateSlugResp& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelGetAllNotificationTemplateSlugResp const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelNotificationTemplateResponse& o)
{
    if (j.contains("templateLocalizations") && !j.at("templateLocalizations").is_null())
        j.at("templateLocalizations").get_to(o.template_localizations);
    if (j.contains("templateSlug") && !j.at("templateSlug").is_null())
        j.at("templateSlug").get_to(o.template_slug);
}
inline void to_json(nlohmann::json& j, ModelNotificationTemplateResponse const& o)
{
    j = nlohmann::json{
        {"templateLocalizations", o.template_localizations},
        {"templateSlug", o.template_slug}};
}
inline void from_json(nlohmann::json const& j, ModelListBulkUserPlatformsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelListBulkUserPlatformsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}

} // namespace accelbyte::lobby::models

#endif // !ACCELBYTE_LOBBY_MODELS_H_