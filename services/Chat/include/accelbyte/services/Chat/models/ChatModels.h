// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHAT_MODELS_H_
#define ACCELBYTE_CHAT_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::chat::models {

/// Parameters for adding a member to a topic.
struct ApiAddMemberParams {
    /// Whether the member has admin privileges in the topic. Defaults to false when not specified.
    bool is_admin;
};
/// Parameters for creating a namespace group topic.
struct ApiCreateNamespaceTopicParams {
    /// Human-readable description of the topic.
    std::string description;
    /// Display name of the topic.
    std::string name;
};
/// Parameters for creating a group chat topic.
struct ApiCreateTopicParams {
    /// List of user IDs to assign as topic admins.
    std::vector<std::string> admins;
    /// Human-readable description of the topic.
    std::string description;
    /// Whether this topic is a channel rather than a direct group. Defaults to false when not specified.
    bool is_channel;
    /// Whether users can join this topic freely. Defaults to false when not specified.
    bool is_joinable;
    /// List of user IDs to add as initial members.
    std::vector<std::string> members;
    /// Display name of the topic.
    std::string name;
    /// Maximum shards for this topic.
    std::optional<int32_t> shard_limit;
    /// Topic type. Valid values: PERSONAL, GROUP.
    std::string type;
};
/// Response returned after successfully creating a topic.
struct ApiCreateTopicResponse {
    /// Topic creation timestamp. Format: ISO 8601.
    int64_t created_at;
    /// Identifier of the user who created the topic.
    std::string created_by;
    /// Human-readable description of the topic.
    std::string description;
    /// Whether this topic is a channel.
    bool is_channel;
    /// Whether users can join this topic freely.
    bool is_joinable;
    /// Display name of the topic.
    std::string name;
    /// Namespace the topic belongs to.
    std::string namespace_;
    /// Unique identifier for the topic.
    std::string topic_id;
    /// Topic type.
    std::string type;
};
/// Request to mute a user in a topic.
struct ApiMuteUserRequest {
    /// Mute duration in seconds.
    int32_t duration;
    /// Unique identifier for the user to mute.
    std::string user_id;
};
/// A topic where the current user is muted.
struct ApiMutedTopicResponse {
    /// Timestamp when the mute expires. Format: ISO 8601.
    int64_t expiration_time;
    /// Remaining mute duration in seconds.
    int64_t remaining_time;
    /// Unique identifier for the topic.
    std::string topic_id;
};
/// Parameters for sending a system message to a topic.
struct ApiSendChatParams {
    /// Text content of the message.
    std::string message;
    std::vector<int64_t> metadata;
};
/// Request to unmute a user in a topic.
struct ApiUnmuteUserRequest {
    /// Unique identifier for the user to unmute.
    std::string user_id;
};
/// Parameters for updating a group chat topic.
struct ApiUpdateTopicParams {
    /// Updated description of the topic.
    std::string description;
    /// Whether users can join this topic freely. Defaults to false when not specified.
    bool is_joinable;
    /// Updated display name of the topic.
    std::string name;
};
/// Service log message declaration with code and categorisation metadata.
struct LogAppMessageDeclaration {
    /// Additional context attributes the log message carries.
    std::vector<std::string> attributes;
    /// Numeric code identifying the log message type.
    std::string code;
    /// Human-readable name for the log message code.
    std::string code_name;
    /// Log message section or module identifier.
    std::string section;
    /// Service name that generated this log message.
    std::string service;
    /// Human-readable log message text.
    std::string text;
};
/// Log configuration settings for the chat service.
struct LogconfigConfiguration {
    /// Whether access logging is active for internal operations.
    std::optional<bool> internal_access_log_enabled;
    /// Log level for the service. Valid values: trace, debug, info, warning, error, fatal, panic.
    std::optional<std::string> log_level;
    /// Log level for database queries. Valid values: trace, debug, info, warning, error, fatal, panic.
    std::optional<std::string> log_level_db;
    /// Threshold in nanoseconds above which the service logs database queries as slow.
    std::optional<int64_t> slow_query_threshold;
    /// Whether socket connection logging is active.
    std::optional<bool> socket_log_enabled;
};
/// Result of adding a user to a topic.
struct MessageActionAddUserToTopicResult {
    /// Whether the action was successfully processed.
    int64_t processed;
    /// Unique identifier for the topic.
    std::string topic_id;
    /// Unique identifier for the user.
    std::string user_id;
};
/// Result of deleting a topic.
struct MessageActionDeleteTopicResult {
    /// Whether the deletion was successfully processed.
    int64_t processed;
    /// Unique identifier for the deleted topic.
    std::string topic_id;
};
/// Parameters for banning members from a topic.
struct ModelsBanTopicMemberParam {
    /// List of user IDs to ban.
    std::vector<std::string> user_ids;
};
/// Result of banning members from a topic.
struct ModelsBanTopicMemberResult {
    /// User IDs of members banned from the topic.
    std::vector<std::string> user_ids;
};
/// Webhook hook configuration for an inbox category.
struct ModelsCategoryHook {
    /// Webhook driver type.
    std::optional<std::string> driver;
    /// Parameters for the webhook driver.
    std::optional<std::map<std::string, nlohmann::json>> params;
};
/// Details of a channel-type topic.
struct ModelsChannelTopicResponse {
    /// Topic creation timestamp. Format: ISO 8601.
    int64_t created_at;
    /// Identifier of the user who created the topic.
    std::string created_by;
    /// Human-readable description of the topic.
    std::string description;
    /// Whether users can join this topic freely.
    bool is_joinable;
    /// Maximum message throughput per minute.
    double message_per_minutes;
    /// Display name of the topic.
    std::string name;
    /// Namespace the topic belongs to.
    std::string namespace_;
    /// Maximum shards for this topic.
    int32_t shard_limit;
    /// Current number of shards used by this topic.
    int32_t shard_number;
    /// Unique identifier for the topic.
    std::string topic_id;
    /// Total number of members in this topic.
    int32_t total_member;
};
/// Summary statistics for channel-type topics.
struct ModelsChannelTopicSummaryResponse {
    /// Total number of channel topics.
    int32_t total_channel;
    /// Total number of shards across all channel topics.
    int32_t total_shard;
};
/// A single chat message within a topic.
struct ModelsChatMessageResponse {
    /// User ID of the message sender.
    std::string from;
    /// Unique identifier for the chat message.
    std::string id;
    /// Text content of the chat message.
    std::string message;
    std::optional<std::vector<int64_t>> metadata;
    /// Unix timestamp in milliseconds of when the user read the message.
    std::optional<int64_t> read_at;
    /// Unix timestamp in milliseconds of when the server received the message.
    std::optional<int64_t> received_at;
    /// Unique identifier of the topic this message belongs to.
    std::string topic_id;
};
/// A single message entry within a chat snapshot.
struct ModelsChatSnapshotMessage {
    /// Unique identifier for the chat message.
    std::string chat_id;
    /// Message creation timestamp. Format: ISO 8601.
    int64_t created_at;
    /// Text content of the chat message.
    std::string message;
    /// Unique identifier of the user who sent the message.
    std::string sender_id;
};
/// Chat service configuration for a namespace.
struct ModelsConfig {
    /// Maximum chat messages in a burst before rate limiting applies.
    int32_t chat_rate_limit_burst;
    /// Duration of the chat rate limit window in milliseconds.
    int64_t chat_rate_limit_duration;
    /// Maximum concurrent users in the namespace.
    int32_t concurrent_users_limit;
    /// Whether users can manually create topics in this namespace.
    std::optional<bool> enable_manual_topic_creation;
    /// Whether the profanity filter is active for this namespace.
    bool enable_profanity_filter;
    /// Name of the external profanity filter application.
    std::string filter_app_name;
    /// Configuration parameter passed to the external profanity filter.
    std::string filter_param;
    /// Profanity filter type.
    std::string filter_type;
    /// Maximum general requests in a burst before rate limiting applies.
    int32_t general_rate_limit_burst;
    /// Duration of the general rate limit window in milliseconds.
    int64_t general_rate_limit_duration;
    /// Namespace the configuration belongs to.
    std::string namespace_;
    /// Maximum user capacity per shard.
    int32_t shard_capacity_limit;
    /// Default number of shards created per topic.
    int32_t shard_default_limit;
    /// Maximum shards per topic.
    int32_t shard_hard_limit;
    /// Maximum messages a user may send before spam detection triggers.
    int32_t spam_chat_burst;
    /// Duration of the spam detection window in milliseconds.
    int64_t spam_chat_duration;
    /// Duration in milliseconds the service mutes a user after detecting spam.
    int64_t spam_mute_duration;
    /// Whether the service has loaded the default profanity dictionary for this namespace.
    std::optional<bool> default_dictionary_loaded;
    /// Whether clan chat is active for this namespace.
    std::optional<bool> enable_clan_chat;
    /// Whether the platform ID accompanies outgoing private messages.
    std::optional<bool> enable_pm_send_platform_id;
    /// Maximum characters per chat message.
    std::optional<int32_t> max_chat_message_length;
    std::optional<int32_t> max_chat_metadata_size;
    /// Whether the service uses the default profanity dictionary.
    std::optional<bool> use_default_dictionary;
};
/// Exported chat service configuration for a namespace.
struct ModelsConfigExport {
    /// Maximum chat messages in a burst before rate limiting applies.
    int32_t chat_rate_limit_burst;
    /// Duration of the chat rate limit window in milliseconds.
    int64_t chat_rate_limit_duration;
    /// Maximum concurrent users in the namespace.
    int32_t concurrent_users_limit;
    /// Whether clan chat is active for this namespace.
    std::optional<bool> enable_clan_chat;
    /// Whether users can manually create topics in this namespace.
    std::optional<bool> enable_manual_topic_creation;
    /// Whether the platform ID accompanies outgoing private messages.
    std::optional<bool> enable_pm_send_platform_id;
    /// Whether the profanity filter is active for this namespace.
    std::optional<bool> enable_profanity_filter;
    /// Name of the external profanity filter application.
    std::optional<std::string> filter_app_name;
    /// Configuration parameter passed to the external profanity filter.
    std::optional<std::string> filter_param;
    /// Profanity filter type.
    std::optional<std::string> filter_type;
    /// Maximum general requests in a burst before rate limiting applies.
    int32_t general_rate_limit_burst;
    /// Duration of the general rate limit window in milliseconds.
    int64_t general_rate_limit_duration;
    /// Namespace the configuration belongs to.
    std::string namespace_;
    /// Maximum user capacity per shard.
    std::optional<int32_t> shard_capacity_limit;
    /// Default number of shards created per topic.
    std::optional<int32_t> shard_default_limit;
    /// Maximum shards per topic.
    std::optional<int32_t> shard_hard_limit;
    /// Maximum messages a user may send before spam detection triggers.
    std::optional<int32_t> spam_chat_burst;
    /// Duration of the spam detection window in milliseconds.
    std::optional<int64_t> spam_chat_duration;
    /// Duration in milliseconds the service mutes a user after detecting spam.
    std::optional<int64_t> spam_mute_duration;
};
/// Chat service configuration for a namespace.
struct ModelsConfigResponse {
    /// Maximum chat messages in a burst before rate limiting applies.
    std::optional<int32_t> chat_rate_limit_burst;
    /// Duration of the chat rate limit window in milliseconds.
    std::optional<int64_t> chat_rate_limit_duration;
    /// Maximum concurrent users in the namespace.
    std::optional<int32_t> concurrent_users_limit;
    /// Whether clan chat is active for this namespace.
    std::optional<bool> enable_clan_chat;
    /// Whether users can manually create topics in this namespace.
    std::optional<bool> enable_manual_topic_creation;
    /// Whether the platform ID accompanies outgoing private messages.
    std::optional<bool> enable_pm_send_platform_id;
    /// Whether the profanity filter is active for this namespace.
    std::optional<bool> enable_profanity_filter;
    /// Name of the external profanity filter application.
    std::optional<std::string> filter_app_name;
    /// Configuration parameter passed to the external profanity filter.
    std::optional<std::string> filter_param;
    /// Profanity filter type.
    std::optional<std::string> filter_type;
    /// Maximum general requests in a burst before rate limiting applies.
    std::optional<int32_t> general_rate_limit_burst;
    /// Duration of the general rate limit window in milliseconds.
    std::optional<int64_t> general_rate_limit_duration;
    /// Maximum characters per chat message.
    std::optional<int32_t> max_chat_message_length;
    std::optional<int32_t> max_chat_metadata_size;
    /// Maximum user capacity per shard.
    std::optional<int32_t> shard_capacity_limit;
    /// Default number of shards created per topic.
    std::optional<int32_t> shard_default_limit;
    /// Maximum shards per topic.
    std::optional<int32_t> shard_hard_limit;
    /// Maximum messages a user may send before spam detection triggers.
    std::optional<int32_t> spam_chat_burst;
    /// Duration of the spam detection window in milliseconds.
    std::optional<int64_t> spam_chat_duration;
    /// Duration in milliseconds the service mutes a user after detecting spam.
    std::optional<int64_t> spam_mute_duration;
};
/// A profanity dictionary entry.
struct ModelsDictionary {
    /// Unique identifier for the dictionary entry.
    std::string id;
    /// Namespace the dictionary entry belongs to.
    std::string namespace_;
    /// Identifier of the parent dictionary entry, if this word is a variant.
    std::optional<std::string> parent_id;
    /// The profanity word or phrase.
    std::string word;
    /// Classification of the word within the profanity filter.
    std::string word_type;
};
/// A variant or child entry of a profanity dictionary word.
struct ModelsDictionaryChild {
    /// Unique identifier for the dictionary child entry.
    std::string id;
    /// The variant word or phrase.
    std::string word;
};
/// A single dictionary entry in the export, including its false-negative and false-positive variants.
struct ModelsDictionaryExportItem {
    /// List of words incorrectly excluded by the filter (false negatives).
    std::optional<std::vector<std::string>> false_negative;
    /// List of words incorrectly flagged by the filter (false positives).
    std::optional<std::vector<std::string>> false_positive;
    /// The profanity word or phrase.
    std::string word;
};
/// A group of profanity dictionary entries sharing a common word type.
struct ModelsDictionaryGroup {
    /// Number of dictionary entries in this group.
    int32_t count;
    /// Name of the word-type group.
    std::string name;
};
/// Request to add a single profanity dictionary entry.
struct ModelsDictionaryInsertRequest {
    /// List of words to mark as false negatives (incorrectly excluded by the filter).
    std::vector<std::string> false_negative;
    /// List of words to mark as false positives (incorrectly flagged by the filter).
    std::vector<std::string> false_positive;
    /// The profanity word or phrase to add.
    std::string word;
    /// Classification of the word within the profanity filter.
    std::string word_type;
};
/// Request to update an existing profanity dictionary entry.
struct ModelsDictionaryUpdateRequest {
    /// Updated list of words to mark as false negatives.
    std::vector<std::string> false_negative;
    /// Updated list of words to mark as false positives.
    std::vector<std::string> false_positive;
    /// Updated profanity word or phrase.
    std::string word;
    /// Updated classification of the word within the profanity filter.
    std::string word_type;
};
/// Summary of changes made during a profanity dictionary import.
struct ModelsDictionaryWordChanges {
    /// Words that were successfully added.
    std::vector<std::string> added;
    /// Words the importer could not process due to errors.
    std::vector<std::string> failed;
    /// Words skipped during import.
    std::vector<std::string> ignored;
    /// Words that replaced existing entries.
    std::vector<std::string> replaced;
    /// Words that were already present and unchanged.
    std::vector<std::string> unchanged;
};
/// A single inbox message record.
struct ModelsGetInboxMessagesResponseData {
    /// Inbox category the message belongs to.
    std::optional<std::string> category;
    /// Message creation timestamp. Format: ISO 8601.
    int64_t created_at;
    /// Timestamp when the message expires. Format: ISO 8601.
    int64_t expired_at;
    /// Unique identifier for the inbox message.
    std::string id;
    /// Message content object.
    std::optional<std::map<std::string, nlohmann::json>> message;
    /// Scope of the message delivery.
    std::string scope;
    /// Unique identifier of the user or system that sent the message.
    std::string sender_id;
    /// Delivery status of the inbox message.
    std::string status;
    /// Timestamp when the message was last updated. Format: ISO 8601.
    int64_t updated_at;
    /// List of user IDs targeted by this message.
    std::optional<std::vector<std::string>> user_ids;
};
/// List of Kafka topic names used by the inbox system.
struct ModelsGetListTopicKafkaResponse {
    /// List of Kafka topic names.
    std::vector<std::string> topic_name;
};
/// Result of a chat configuration import operation.
struct ModelsImportConfigResponse {
    /// Namespaces whose configuration failed to import.
    std::vector<std::string> failed_configs;
    /// Namespaces whose configuration the import skipped.
    std::vector<std::string> ignored_configs;
    /// Namespaces that received a new configuration.
    std::vector<std::string> new_configs;
    /// Namespaces whose existing configuration the import replaced.
    std::vector<std::string> replaced_configs;
};
using ModelsJSONSchemaType = nlohmann::json;
/// Request to send a chat message to a topic.
struct ModelsMessageRequest {
    /// Text content of the chat message.
    std::string message;
    /// Message creation Unix timestamp in milliseconds.
    std::optional<int64_t> timestamp;
    /// Unique identifier of the topic to send the message to.
    std::optional<std::string> topic_id;
    /// Topic type.
    std::optional<std::string> topic_type;
    /// AccelByte user ID of the message sender.
    std::optional<std::string> user_id;
};
/// Result of a message processing operation, including profanity filter attributes.
struct ModelsMessageResultWithAttributes {
    /// Action taken on the message by the profanity filter.
    std::string action;
    /// Additional attributes from the profanity filter.
    std::optional<std::map<std::string, nlohmann::json>> attributes;
    /// Words censored from the message.
    std::optional<std::vector<std::string>> cencored_words;
    /// List of profanity classifications applied to the message.
    std::optional<std::vector<std::string>> classifications;
    /// Message text after profanity filtering.
    std::string final_message;
    /// Unique identifier for the message.
    std::string id;
    /// Reference identifier linking this result to the original message request.
    std::optional<std::string> reference_id;
    /// Unix timestamp in milliseconds of message processing.
    int64_t timestamp;
};
/// Delivery statistics for an inbox message.
struct ModelsMessageStats {
    /// Unique identifier for the inbox message.
    std::string id;
    /// Number of users who have read the message.
    int32_t message_read;
    /// Number of users whose inbox contains this message.
    int32_t message_stored;
    /// Number of notifications sent for this message.
    int32_t notification_sent;
};
/// Pagination cursors for navigating result sets.
struct ModelsPagination {
    /// Cursor for forward pagination.
    std::string next;
    /// Cursor for backward pagination.
    std::string previous;
};
/// Request to ban one or more users from a topic.
struct ModelsPublicBanTopicMembersRequest {
    /// List of user IDs to ban from the topic.
    std::vector<std::string> user_i_ds;
};
/// Result of a topic member ban operation.
struct ModelsPublicBanTopicMembersResponse {
    /// List of user IDs that were successfully banned.
    std::vector<std::string> user_i_ds;
};
/// Publicly accessible chat configuration for a namespace.
struct ModelsPublicConfigResponse {
    /// Maximum chat messages in a burst before rate limiting applies.
    int32_t chat_rate_limit_burst;
    /// Duration of the chat rate limit window in milliseconds.
    int64_t chat_rate_limit_duration;
    /// Whether the platform ID accompanies outgoing private messages.
    std::optional<bool> enable_pm_send_platform_id;
    /// Maximum general requests in a burst before rate limiting applies.
    int32_t general_rate_limit_burst;
    /// Duration of the general rate limit window in milliseconds.
    int64_t general_rate_limit_duration;
    /// Maximum characters per chat message.
    int32_t max_chat_message_length;
    std::optional<int32_t> max_chat_metadata_size;
    /// Maximum messages a user may send before spam detection triggers.
    int32_t spam_chat_burst;
    /// Duration of the spam detection window in milliseconds.
    int64_t spam_chat_duration;
    /// Duration in milliseconds the service mutes a user after detecting spam.
    int64_t spam_mute_duration;
};
/// Request to unban one or more users from a topic.
struct ModelsPublicUnbanTopicMembersRequest {
    /// List of user IDs to unban from the topic.
    std::vector<std::string> user_i_ds;
};
/// Result of a topic member unban operation.
struct ModelsPublicUnbanTopicMembersResponse {
    /// List of user IDs that were successfully unbanned.
    std::vector<std::string> user_i_ds;
};
/// Request to create or save an inbox message for delivery.
struct ModelsSaveInboxMessageRequest {
    /// Inbox category the message belongs to.
    std::optional<std::string> category;
    /// Unix timestamp (milliseconds) when the message expires.
    int64_t expired_at;
    /// Message content object.
    std::map<std::string, nlohmann::json> message;
    /// Delivery scope of the message.
    std::string scope;
    /// Current status of the message.
    std::string status;
    /// List of user IDs to receive the message.
    std::vector<std::string> user_ids;
};
/// The saved inbox message record.
struct ModelsSaveInboxMessageResponse {
    /// Inbox category the message belongs to.
    std::optional<std::string> category;
    /// Unix timestamp (milliseconds) when the message expires.
    int64_t expired_at;
    /// Unique identifier for the inbox message.
    std::string id;
    /// Message content object.
    std::optional<std::map<std::string, nlohmann::json>> message;
    /// Delivery scope of the message.
    std::string scope;
    /// Current status of the message.
    std::string status;
    /// List of user IDs targeted by this message.
    std::optional<std::vector<std::string>> user_i_ds;
};
using ModelsSendInboxMessageRequest = nlohmann::json;
using ModelsSendInboxMessageResponse = nlohmann::json;
/// A single entry in the topic message log.
struct ModelsTopicLogItem {
    /// Log entry creation timestamp. Format: ISO 8601.
    int64_t created_at;
    /// Unique identifier for the log entry.
    std::string id;
    /// Text content of the logged message.
    std::string message;
    /// Unique identifier of the user who sent the message.
    std::string sender_id;
    /// Unique identifier of the topic this log entry belongs to.
    std::string topic_id;
    /// Log entry type.
    std::string type;
    /// AccelByte user ID associated with this log entry.
    std::string user_id;
};
/// Details of a single topic member.
struct ModelsTopicMemberResponse {
    /// Whether this member has admin privileges in the topic.
    bool is_admin;
    /// Whether this member is currently banned from the topic.
    bool is_banned;
    /// Identifier of the shard assigned to this member.
    std::string shard_id;
    /// AccelByte user ID of the topic member.
    std::string user_id;
};
/// Details of a chat topic.
struct ModelsTopicResponse {
    /// Topic creation timestamp. Format: ISO 8601.
    int64_t created_at;
    /// Identifier of the user who created the topic.
    std::string created_by;
    /// Unix timestamp (milliseconds) of the most recent message in this topic.
    int64_t last_message_at;
    /// Display name of the topic.
    std::string name;
    /// Namespace the topic belongs to.
    std::string namespace_;
    /// Unique identifier for the topic.
    std::string topic_id;
    /// Topic type.
    std::string type;
};
/// Parameters for unbanning members from a topic.
struct ModelsUnbanTopicMemberParam {
    /// List of user IDs to unban from the topic.
    std::vector<std::string> user_ids;
};
/// Result of a topic member unban operation.
struct ModelsUnbanTopicMemberResult {
    /// List of user IDs that were successfully unbanned.
    std::vector<std::string> user_ids;
};
/// Request to retract a sent inbox message from specific users.
struct ModelsUnsendInboxMessageRequest {
    /// User IDs to retract the message from.
    std::vector<std::string> user_ids;
};
using ModelsUnsendInboxMessageResponse = nlohmann::json;
/// Request to update an existing inbox message.
struct ModelsUpdateInboxMessageRequest {
    /// Updated Unix timestamp (milliseconds) when the message expires.
    int64_t expired_at;
    /// Updated message content object.
    std::map<std::string, nlohmann::json> message;
    /// Updated delivery scope of the message.
    std::string scope;
    /// Updated list of user IDs to receive the message.
    std::vector<std::string> user_ids;
};
/// A user's inbox record for a specific message.
struct ModelsUserInbox {
    /// Whether the user has marked this message to keep after expiry.
    bool keep;
    /// Unix timestamp (milliseconds) when the user read the message.
    int64_t read_at;
    /// AccelByte user ID of the inbox owner.
    std::string user_id;
};
/// A topic the user is or was a member of.
struct ModelsUsersTopic {
    /// Creation time (Unix timestamp).
    std::optional<int64_t> created_at;
    /// User ID of the creator.
    std::optional<std::string> created_by;
    /// Topic ID.
    std::optional<std::string> id;
    /// Time the user left the topic; 0 while the user is a member.
    std::optional<int64_t> left_at;
    /// Topic name.
    std::optional<std::string> name;
    /// Topic sub type.
    std::optional<std::string> sub_type;
    /// Topic type.
    std::optional<std::string> type;
};
/// Standard error response.
struct ResponseError {
    /// AccelByte error code identifying the specific error condition.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
};
/// Standard error response.
struct RestapiErrorResponseBody {
    /// AccelByte error code identifying the specific error condition.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
};
/// Membership record for a user within a topic.
struct TopicInfoMember {
    /// Unix timestamp (milliseconds) when the user left the topic.
    std::optional<int64_t> left_at;
    /// AccelByte user ID of the topic member.
    std::string user_id;
};
/// Request to add an inbox category.
struct ModelsAddInboxCategoryRequest {
    /// Whether this inbox category is active.
    bool enabled;
    /// Time in nanoseconds after which messages in this category expire (minimum 1s = 1000000000).
    int64_t expires_in;
    std::optional<models::ModelsCategoryHook> hook;
    /// JSON schema for validating message content in this category.
    std::optional<std::map<std::string, nlohmann::json>> json_schema;
    /// Display name of the inbox category.
    std::string name;
    /// Whether the service saves messages in this category to the inbox.
    bool save_inbox;
    /// Whether to send push notifications for messages in this category. Defaults to false when not specified.
    bool send_notification;
};
/// Response after adding an inbox category.
struct ModelsAddInboxCategoryResponse {
    /// Whether this inbox category is active.
    bool enabled;
    /// Time in nanoseconds after which messages in this category expire (minimum 1s = 1000000000).
    int64_t expires_in;
    std::optional<models::ModelsCategoryHook> hook;
    /// JSON schema for validating message content in this category.
    std::optional<std::map<std::string, nlohmann::json>> json_schema;
    /// Display name of the inbox category.
    std::string name;
    /// Whether the service saves messages in this category to the inbox.
    bool save_inbox;
    /// Whether the service sends push notifications for messages in this category.
    bool send_notification;
};
/// An inbox category configuration item.
struct ModelsGetInboxCategoriesResponseItem {
    /// Whether this inbox category is active.
    bool enabled;
    /// Duration in nanoseconds before inbox messages in this category expire (minimum 1s = 1000000000).
    int64_t expires_in;
    std::optional<models::ModelsCategoryHook> hook;
    /// JSON Schema definition for validating messages in this category.
    std::optional<std::map<std::string, nlohmann::json>> json_schema;
    /// Name of the inbox category.
    std::string name;
    /// Whether the service saves messages in this category to the user's inbox.
    bool save_inbox;
    /// Whether the service sends a notification when a message arrives in this category.
    bool send_notification;
};
/// Request to update an inbox category configuration.
struct ModelsUpdateInboxCategoryRequest {
    /// Whether this inbox category is active.
    bool enabled;
    /// Duration in nanoseconds before inbox messages in this category expire (minimum 1s = 1000000000).
    int64_t expires_in;
    models::ModelsCategoryHook hook;
    /// JSON Schema definition for validating messages in this category.
    std::optional<std::map<std::string, nlohmann::json>> json_schema;
    /// Whether the service saves messages in this category to the user's inbox.
    bool save_inbox;
    /// Whether the service sends a notification when a message arrives in this category.
    bool send_notification;
};
/// A snapshot of chat activity for a topic, including messages and member information.
struct ModelsChatSnapshots {
    /// Unique identifier for the chat message that anchors this snapshot.
    std::string chat_id;
    /// Snapshot creation timestamp. Format: ISO 8601.
    int64_t created_at;
    /// List of topic IDs the sender has joined.
    std::vector<std::string> joined_topics;
    /// List of messages captured in this snapshot.
    std::vector<models::ModelsChatSnapshotMessage> messages;
    /// Namespace the snapshot belongs to.
    std::string namespace_;
    /// Unique identifier of the user who sent the chat.
    std::string sender_id;
    /// Unique identifier for the moderation ticket associated with this snapshot.
    std::string ticket_id;
    /// Unique identifier for the topic this snapshot belongs to.
    std::string topic_id;
};
/// List of chat service configurations across namespaces.
struct ModelsConfigList {
    /// List of namespace configurations.
    std::vector<models::ModelsConfig> configs;
};
/// A profanity dictionary entry including its false-negative and false-positive variants.
struct ModelsDictionaryWithChildren {
    /// List of variant entries marked as false negatives.
    std::optional<std::vector<models::ModelsDictionaryChild>> false_negatives;
    /// List of variant entries marked as false positives.
    std::optional<std::vector<models::ModelsDictionaryChild>> false_positives;
    /// Unique identifier for the dictionary entry.
    std::string id;
    /// Namespace the dictionary entry belongs to.
    std::string namespace_;
    /// Identifier of the parent dictionary entry, if this word is a variant.
    std::optional<std::string> parent_id;
    /// The profanity word or phrase.
    std::string word;
    /// Classification of the word within the profanity filter.
    std::string word_type;
};
/// Exported profanity dictionary data.
struct ModelsDictionaryExport {
    /// List of exported dictionary entries.
    std::vector<models::ModelsDictionaryExportItem> dictionaries;
};
/// Request to add profanity dictionary entries in bulk.
struct ModelsDictionaryInsertBulkRequest {
    /// List of dictionary entries to insert.
    std::vector<models::ModelsDictionaryInsertRequest> dictionaries;
};
/// Result of a profanity dictionary import operation, listing word changes.
struct ModelsDictionaryImportResult {
    models::ModelsDictionaryWordChanges words;
};
/// Paginated list of inbox messages.
struct ModelsGetInboxMessagesResponse {
    /// List of inbox messages.
    std::vector<models::ModelsGetInboxMessagesResponseData> data;
    /// Cursor for forward pagination.
    std::string next;
    /// Cursor for backward pagination.
    std::string previous;
};
/// Statistics for a user's inbox messages.
struct ModelsGetInboxStatsResponse {
    /// List of inbox statistics entries.
    std::vector<models::ModelsMessageStats> data;
};
/// Paginated list of channel-type topics.
struct ModelsChannelTopicWithPaginationResponse {
    /// List of channel topics.
    std::vector<models::ModelsChannelTopicResponse> data;
    models::ModelsPagination paging;
    /// Total number of channel topics matching the query.
    int32_t total_data;
};
/// Paginated list of chat messages.
struct ModelsChatMessageWithPaginationResponse {
    /// List of chat messages.
    std::vector<models::ModelsChatMessageResponse> data;
    models::ModelsPagination paging;
    /// Total number of messages matching the query.
    int32_t total_data;
};
/// Paginated list of topic log entries.
struct ModelsTopicLogWithPaginationResponse {
    /// List of topic log entries.
    std::vector<models::ModelsTopicLogItem> data;
    models::ModelsPagination paging;
};
/// Paginated list of topic members.
struct ModelsTopicMemberWithPaginationResponse {
    /// List of topic members.
    std::vector<models::ModelsTopicMemberResponse> data;
    models::ModelsPagination paging;
    /// Total number of members in the topic.
    int32_t total_data;
};
/// Paginated list of users who received an inbox message.
struct ModelsGetInboxUsersResponse {
    /// List of user inbox records.
    std::vector<models::ModelsUserInbox> data;
    /// Cursor for forward pagination.
    std::string next;
    /// Cursor for backward pagination.
    std::string previous;
};
/// Information about a chat topic.
struct ModelsTopicInfo {
    /// Topic creation timestamp. Format: ISO 8601.
    int64_t created_at;
    /// Topic deletion timestamp, if applicable. Format: ISO 8601.
    std::optional<int64_t> deleted_at;
    /// Unique identifier for the topic.
    std::string id;
    /// List of user IDs who are members of this topic.
    std::optional<std::vector<models::TopicInfoMember>> members;
    /// Display name of the topic.
    std::string name;
    /// Sub-classification of the topic type.
    std::string sub_type;
    /// Topic type.
    std::string type;
};
/// Paginated query result for profanity dictionary entries.
struct ModelsDictionaryQueryResult {
    /// List of dictionary entries matching the query.
    std::vector<models::ModelsDictionaryWithChildren> data;
    /// Cursor for forward pagination.
    std::string next;
    /// Cursor for backward pagination.
    std::string previous;
};

inline void from_json(nlohmann::json const& j, ApiAddMemberParams& o)
{
    if (j.contains("isAdmin") && !j.at("isAdmin").is_null())
        j.at("isAdmin").get_to(o.is_admin);
}
inline void to_json(nlohmann::json& j, ApiAddMemberParams const& o)
{
    j = nlohmann::json{
        {"isAdmin", o.is_admin}};
}
inline void from_json(nlohmann::json const& j, ApiCreateNamespaceTopicParams& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApiCreateNamespaceTopicParams const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ApiCreateTopicParams& o)
{
    if (j.contains("admins") && !j.at("admins").is_null())
        j.at("admins").get_to(o.admins);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("isChannel") && !j.at("isChannel").is_null())
        j.at("isChannel").get_to(o.is_channel);
    if (j.contains("isJoinable") && !j.at("isJoinable").is_null())
        j.at("isJoinable").get_to(o.is_joinable);
    if (j.contains("members") && !j.at("members").is_null())
        j.at("members").get_to(o.members);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("shardLimit") && !j.at("shardLimit").is_null())
        o.shard_limit = j.at("shardLimit").get<int32_t>();
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApiCreateTopicParams const& o)
{
    j = nlohmann::json{
        {"admins", o.admins},
        {"description", o.description},
        {"isChannel", o.is_channel},
        {"isJoinable", o.is_joinable},
        {"members", o.members},
        {"name", o.name},
        {"type", o.type}};
    if (o.shard_limit.has_value())
        j["shardLimit"] = o.shard_limit.value();
}
inline void from_json(nlohmann::json const& j, ApiCreateTopicResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("createdBy") && !j.at("createdBy").is_null())
        j.at("createdBy").get_to(o.created_by);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("isChannel") && !j.at("isChannel").is_null())
        j.at("isChannel").get_to(o.is_channel);
    if (j.contains("isJoinable") && !j.at("isJoinable").is_null())
        j.at("isJoinable").get_to(o.is_joinable);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("topicId") && !j.at("topicId").is_null())
        j.at("topicId").get_to(o.topic_id);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ApiCreateTopicResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"createdBy", o.created_by},
        {"description", o.description},
        {"isChannel", o.is_channel},
        {"isJoinable", o.is_joinable},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"topicId", o.topic_id},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ApiMuteUserRequest& o)
{
    if (j.contains("duration") && !j.at("duration").is_null())
        j.at("duration").get_to(o.duration);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ApiMuteUserRequest const& o)
{
    j = nlohmann::json{
        {"duration", o.duration},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ApiMutedTopicResponse& o)
{
    if (j.contains("expirationTime") && !j.at("expirationTime").is_null())
        j.at("expirationTime").get_to(o.expiration_time);
    if (j.contains("remainingTime") && !j.at("remainingTime").is_null())
        j.at("remainingTime").get_to(o.remaining_time);
    if (j.contains("topicId") && !j.at("topicId").is_null())
        j.at("topicId").get_to(o.topic_id);
}
inline void to_json(nlohmann::json& j, ApiMutedTopicResponse const& o)
{
    j = nlohmann::json{
        {"expirationTime", o.expiration_time},
        {"remainingTime", o.remaining_time},
        {"topicId", o.topic_id}};
}
inline void from_json(nlohmann::json const& j, ApiSendChatParams& o)
{
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("metadata") && !j.at("metadata").is_null())
        j.at("metadata").get_to(o.metadata);
}
inline void to_json(nlohmann::json& j, ApiSendChatParams const& o)
{
    j = nlohmann::json{
        {"message", o.message},
        {"metadata", o.metadata}};
}
inline void from_json(nlohmann::json const& j, ApiUnmuteUserRequest& o)
{
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ApiUnmuteUserRequest const& o)
{
    j = nlohmann::json{
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ApiUpdateTopicParams& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("isJoinable") && !j.at("isJoinable").is_null())
        j.at("isJoinable").get_to(o.is_joinable);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ApiUpdateTopicParams const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"isJoinable", o.is_joinable},
        {"name", o.name}};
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
    if (j.contains("internalAccessLogEnabled") && !j.at("internalAccessLogEnabled").is_null())
        o.internal_access_log_enabled = j.at("internalAccessLogEnabled").get<bool>();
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
    if (o.internal_access_log_enabled.has_value())
        j["internalAccessLogEnabled"] = o.internal_access_log_enabled.value();
    if (o.log_level.has_value())
        j["logLevel"] = o.log_level.value();
    if (o.log_level_db.has_value())
        j["logLevelDB"] = o.log_level_db.value();
    if (o.slow_query_threshold.has_value())
        j["slowQueryThreshold"] = o.slow_query_threshold.value();
    if (o.socket_log_enabled.has_value())
        j["socketLogEnabled"] = o.socket_log_enabled.value();
}
inline void from_json(nlohmann::json const& j, MessageActionAddUserToTopicResult& o)
{
    if (j.contains("processed") && !j.at("processed").is_null())
        j.at("processed").get_to(o.processed);
    if (j.contains("topicId") && !j.at("topicId").is_null())
        j.at("topicId").get_to(o.topic_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, MessageActionAddUserToTopicResult const& o)
{
    j = nlohmann::json{
        {"processed", o.processed},
        {"topicId", o.topic_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, MessageActionDeleteTopicResult& o)
{
    if (j.contains("processed") && !j.at("processed").is_null())
        j.at("processed").get_to(o.processed);
    if (j.contains("topicId") && !j.at("topicId").is_null())
        j.at("topicId").get_to(o.topic_id);
}
inline void to_json(nlohmann::json& j, MessageActionDeleteTopicResult const& o)
{
    j = nlohmann::json{
        {"processed", o.processed},
        {"topicId", o.topic_id}};
}
inline void from_json(nlohmann::json const& j, ModelsBanTopicMemberParam& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelsBanTopicMemberParam const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsBanTopicMemberResult& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelsBanTopicMemberResult const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsCategoryHook& o)
{
    if (j.contains("driver") && !j.at("driver").is_null())
        o.driver = j.at("driver").get<std::string>();
    if (j.contains("params") && !j.at("params").is_null())
        o.params = j.at("params").get<std::map<std::string, nlohmann::json>>();
}
inline void to_json(nlohmann::json& j, ModelsCategoryHook const& o)
{
    j = nlohmann::json{};
    if (o.driver.has_value())
        j["driver"] = o.driver.value();
    if (o.params.has_value())
        j["params"] = o.params.value();
}
inline void from_json(nlohmann::json const& j, ModelsChannelTopicResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("createdBy") && !j.at("createdBy").is_null())
        j.at("createdBy").get_to(o.created_by);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("isJoinable") && !j.at("isJoinable").is_null())
        j.at("isJoinable").get_to(o.is_joinable);
    if (j.contains("messagePerMinutes") && !j.at("messagePerMinutes").is_null())
        j.at("messagePerMinutes").get_to(o.message_per_minutes);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("shardLimit") && !j.at("shardLimit").is_null())
        j.at("shardLimit").get_to(o.shard_limit);
    if (j.contains("shardNumber") && !j.at("shardNumber").is_null())
        j.at("shardNumber").get_to(o.shard_number);
    if (j.contains("topicId") && !j.at("topicId").is_null())
        j.at("topicId").get_to(o.topic_id);
    if (j.contains("totalMember") && !j.at("totalMember").is_null())
        j.at("totalMember").get_to(o.total_member);
}
inline void to_json(nlohmann::json& j, ModelsChannelTopicResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"createdBy", o.created_by},
        {"description", o.description},
        {"isJoinable", o.is_joinable},
        {"messagePerMinutes", o.message_per_minutes},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"shardLimit", o.shard_limit},
        {"shardNumber", o.shard_number},
        {"topicId", o.topic_id},
        {"totalMember", o.total_member}};
}
inline void from_json(nlohmann::json const& j, ModelsChannelTopicSummaryResponse& o)
{
    if (j.contains("totalChannel") && !j.at("totalChannel").is_null())
        j.at("totalChannel").get_to(o.total_channel);
    if (j.contains("totalShard") && !j.at("totalShard").is_null())
        j.at("totalShard").get_to(o.total_shard);
}
inline void to_json(nlohmann::json& j, ModelsChannelTopicSummaryResponse const& o)
{
    j = nlohmann::json{
        {"totalChannel", o.total_channel},
        {"totalShard", o.total_shard}};
}
inline void from_json(nlohmann::json const& j, ModelsChatMessageResponse& o)
{
    if (j.contains("from") && !j.at("from").is_null())
        j.at("from").get_to(o.from);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("metadata") && !j.at("metadata").is_null())
        o.metadata = j.at("metadata").get<std::vector<int64_t>>();
    if (j.contains("readAt") && !j.at("readAt").is_null())
        o.read_at = j.at("readAt").get<int64_t>();
    if (j.contains("receivedAt") && !j.at("receivedAt").is_null())
        o.received_at = j.at("receivedAt").get<int64_t>();
    if (j.contains("topicId") && !j.at("topicId").is_null())
        j.at("topicId").get_to(o.topic_id);
}
inline void to_json(nlohmann::json& j, ModelsChatMessageResponse const& o)
{
    j = nlohmann::json{
        {"from", o.from},
        {"id", o.id},
        {"message", o.message},
        {"topicId", o.topic_id}};
    if (o.metadata.has_value())
        j["metadata"] = o.metadata.value();
    if (o.read_at.has_value())
        j["readAt"] = o.read_at.value();
    if (o.received_at.has_value())
        j["receivedAt"] = o.received_at.value();
}
inline void from_json(nlohmann::json const& j, ModelsChatSnapshotMessage& o)
{
    if (j.contains("chatId") && !j.at("chatId").is_null())
        j.at("chatId").get_to(o.chat_id);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("senderId") && !j.at("senderId").is_null())
        j.at("senderId").get_to(o.sender_id);
}
inline void to_json(nlohmann::json& j, ModelsChatSnapshotMessage const& o)
{
    j = nlohmann::json{
        {"chatId", o.chat_id},
        {"createdAt", o.created_at},
        {"message", o.message},
        {"senderId", o.sender_id}};
}
inline void from_json(nlohmann::json const& j, ModelsConfig& o)
{
    if (j.contains("ChatRateLimitBurst") && !j.at("ChatRateLimitBurst").is_null())
        j.at("ChatRateLimitBurst").get_to(o.chat_rate_limit_burst);
    if (j.contains("ChatRateLimitDuration") && !j.at("ChatRateLimitDuration").is_null())
        j.at("ChatRateLimitDuration").get_to(o.chat_rate_limit_duration);
    if (j.contains("ConcurrentUsersLimit") && !j.at("ConcurrentUsersLimit").is_null())
        j.at("ConcurrentUsersLimit").get_to(o.concurrent_users_limit);
    if (j.contains("EnableManualTopicCreation") && !j.at("EnableManualTopicCreation").is_null())
        o.enable_manual_topic_creation = j.at("EnableManualTopicCreation").get<bool>();
    if (j.contains("EnableProfanityFilter") && !j.at("EnableProfanityFilter").is_null())
        j.at("EnableProfanityFilter").get_to(o.enable_profanity_filter);
    if (j.contains("FilterAppName") && !j.at("FilterAppName").is_null())
        j.at("FilterAppName").get_to(o.filter_app_name);
    if (j.contains("FilterParam") && !j.at("FilterParam").is_null())
        j.at("FilterParam").get_to(o.filter_param);
    if (j.contains("FilterType") && !j.at("FilterType").is_null())
        j.at("FilterType").get_to(o.filter_type);
    if (j.contains("GeneralRateLimitBurst") && !j.at("GeneralRateLimitBurst").is_null())
        j.at("GeneralRateLimitBurst").get_to(o.general_rate_limit_burst);
    if (j.contains("GeneralRateLimitDuration") && !j.at("GeneralRateLimitDuration").is_null())
        j.at("GeneralRateLimitDuration").get_to(o.general_rate_limit_duration);
    if (j.contains("Namespace") && !j.at("Namespace").is_null())
        j.at("Namespace").get_to(o.namespace_);
    if (j.contains("ShardCapacityLimit") && !j.at("ShardCapacityLimit").is_null())
        j.at("ShardCapacityLimit").get_to(o.shard_capacity_limit);
    if (j.contains("ShardDefaultLimit") && !j.at("ShardDefaultLimit").is_null())
        j.at("ShardDefaultLimit").get_to(o.shard_default_limit);
    if (j.contains("ShardHardLimit") && !j.at("ShardHardLimit").is_null())
        j.at("ShardHardLimit").get_to(o.shard_hard_limit);
    if (j.contains("SpamChatBurst") && !j.at("SpamChatBurst").is_null())
        j.at("SpamChatBurst").get_to(o.spam_chat_burst);
    if (j.contains("SpamChatDuration") && !j.at("SpamChatDuration").is_null())
        j.at("SpamChatDuration").get_to(o.spam_chat_duration);
    if (j.contains("SpamMuteDuration") && !j.at("SpamMuteDuration").is_null())
        j.at("SpamMuteDuration").get_to(o.spam_mute_duration);
    if (j.contains("defaultDictionaryLoaded") && !j.at("defaultDictionaryLoaded").is_null())
        o.default_dictionary_loaded = j.at("defaultDictionaryLoaded").get<bool>();
    if (j.contains("enableClanChat") && !j.at("enableClanChat").is_null())
        o.enable_clan_chat = j.at("enableClanChat").get<bool>();
    if (j.contains("enablePmSendPlatformId") && !j.at("enablePmSendPlatformId").is_null())
        o.enable_pm_send_platform_id = j.at("enablePmSendPlatformId").get<bool>();
    if (j.contains("maxChatMessageLength") && !j.at("maxChatMessageLength").is_null())
        o.max_chat_message_length = j.at("maxChatMessageLength").get<int32_t>();
    if (j.contains("maxChatMetadataSize") && !j.at("maxChatMetadataSize").is_null())
        o.max_chat_metadata_size = j.at("maxChatMetadataSize").get<int32_t>();
    if (j.contains("useDefaultDictionary") && !j.at("useDefaultDictionary").is_null())
        o.use_default_dictionary = j.at("useDefaultDictionary").get<bool>();
}
inline void to_json(nlohmann::json& j, ModelsConfig const& o)
{
    j = nlohmann::json{
        {"ChatRateLimitBurst", o.chat_rate_limit_burst},
        {"ChatRateLimitDuration", o.chat_rate_limit_duration},
        {"ConcurrentUsersLimit", o.concurrent_users_limit},
        {"EnableProfanityFilter", o.enable_profanity_filter},
        {"FilterAppName", o.filter_app_name},
        {"FilterParam", o.filter_param},
        {"FilterType", o.filter_type},
        {"GeneralRateLimitBurst", o.general_rate_limit_burst},
        {"GeneralRateLimitDuration", o.general_rate_limit_duration},
        {"Namespace", o.namespace_},
        {"ShardCapacityLimit", o.shard_capacity_limit},
        {"ShardDefaultLimit", o.shard_default_limit},
        {"ShardHardLimit", o.shard_hard_limit},
        {"SpamChatBurst", o.spam_chat_burst},
        {"SpamChatDuration", o.spam_chat_duration},
        {"SpamMuteDuration", o.spam_mute_duration}};
    if (o.enable_manual_topic_creation.has_value())
        j["EnableManualTopicCreation"] = o.enable_manual_topic_creation.value();
    if (o.default_dictionary_loaded.has_value())
        j["defaultDictionaryLoaded"] = o.default_dictionary_loaded.value();
    if (o.enable_clan_chat.has_value())
        j["enableClanChat"] = o.enable_clan_chat.value();
    if (o.enable_pm_send_platform_id.has_value())
        j["enablePmSendPlatformId"] = o.enable_pm_send_platform_id.value();
    if (o.max_chat_message_length.has_value())
        j["maxChatMessageLength"] = o.max_chat_message_length.value();
    if (o.max_chat_metadata_size.has_value())
        j["maxChatMetadataSize"] = o.max_chat_metadata_size.value();
    if (o.use_default_dictionary.has_value())
        j["useDefaultDictionary"] = o.use_default_dictionary.value();
}
inline void from_json(nlohmann::json const& j, ModelsConfigExport& o)
{
    if (j.contains("chatRateLimitBurst") && !j.at("chatRateLimitBurst").is_null())
        j.at("chatRateLimitBurst").get_to(o.chat_rate_limit_burst);
    if (j.contains("chatRateLimitDuration") && !j.at("chatRateLimitDuration").is_null())
        j.at("chatRateLimitDuration").get_to(o.chat_rate_limit_duration);
    if (j.contains("concurrentUsersLimit") && !j.at("concurrentUsersLimit").is_null())
        j.at("concurrentUsersLimit").get_to(o.concurrent_users_limit);
    if (j.contains("enableClanChat") && !j.at("enableClanChat").is_null())
        o.enable_clan_chat = j.at("enableClanChat").get<bool>();
    if (j.contains("enableManualTopicCreation") && !j.at("enableManualTopicCreation").is_null())
        o.enable_manual_topic_creation = j.at("enableManualTopicCreation").get<bool>();
    if (j.contains("enablePmSendPlatformId") && !j.at("enablePmSendPlatformId").is_null())
        o.enable_pm_send_platform_id = j.at("enablePmSendPlatformId").get<bool>();
    if (j.contains("enableProfanityFilter") && !j.at("enableProfanityFilter").is_null())
        o.enable_profanity_filter = j.at("enableProfanityFilter").get<bool>();
    if (j.contains("filterAppName") && !j.at("filterAppName").is_null())
        o.filter_app_name = j.at("filterAppName").get<std::string>();
    if (j.contains("filterParam") && !j.at("filterParam").is_null())
        o.filter_param = j.at("filterParam").get<std::string>();
    if (j.contains("filterType") && !j.at("filterType").is_null())
        o.filter_type = j.at("filterType").get<std::string>();
    if (j.contains("generalRateLimitBurst") && !j.at("generalRateLimitBurst").is_null())
        j.at("generalRateLimitBurst").get_to(o.general_rate_limit_burst);
    if (j.contains("generalRateLimitDuration") && !j.at("generalRateLimitDuration").is_null())
        j.at("generalRateLimitDuration").get_to(o.general_rate_limit_duration);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("shardCapacityLimit") && !j.at("shardCapacityLimit").is_null())
        o.shard_capacity_limit = j.at("shardCapacityLimit").get<int32_t>();
    if (j.contains("shardDefaultLimit") && !j.at("shardDefaultLimit").is_null())
        o.shard_default_limit = j.at("shardDefaultLimit").get<int32_t>();
    if (j.contains("shardHardLimit") && !j.at("shardHardLimit").is_null())
        o.shard_hard_limit = j.at("shardHardLimit").get<int32_t>();
    if (j.contains("spamChatBurst") && !j.at("spamChatBurst").is_null())
        o.spam_chat_burst = j.at("spamChatBurst").get<int32_t>();
    if (j.contains("spamChatDuration") && !j.at("spamChatDuration").is_null())
        o.spam_chat_duration = j.at("spamChatDuration").get<int64_t>();
    if (j.contains("spamMuteDuration") && !j.at("spamMuteDuration").is_null())
        o.spam_mute_duration = j.at("spamMuteDuration").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ModelsConfigExport const& o)
{
    j = nlohmann::json{
        {"chatRateLimitBurst", o.chat_rate_limit_burst},
        {"chatRateLimitDuration", o.chat_rate_limit_duration},
        {"concurrentUsersLimit", o.concurrent_users_limit},
        {"generalRateLimitBurst", o.general_rate_limit_burst},
        {"generalRateLimitDuration", o.general_rate_limit_duration},
        {"namespace", o.namespace_}};
    if (o.enable_clan_chat.has_value())
        j["enableClanChat"] = o.enable_clan_chat.value();
    if (o.enable_manual_topic_creation.has_value())
        j["enableManualTopicCreation"] = o.enable_manual_topic_creation.value();
    if (o.enable_pm_send_platform_id.has_value())
        j["enablePmSendPlatformId"] = o.enable_pm_send_platform_id.value();
    if (o.enable_profanity_filter.has_value())
        j["enableProfanityFilter"] = o.enable_profanity_filter.value();
    if (o.filter_app_name.has_value())
        j["filterAppName"] = o.filter_app_name.value();
    if (o.filter_param.has_value())
        j["filterParam"] = o.filter_param.value();
    if (o.filter_type.has_value())
        j["filterType"] = o.filter_type.value();
    if (o.shard_capacity_limit.has_value())
        j["shardCapacityLimit"] = o.shard_capacity_limit.value();
    if (o.shard_default_limit.has_value())
        j["shardDefaultLimit"] = o.shard_default_limit.value();
    if (o.shard_hard_limit.has_value())
        j["shardHardLimit"] = o.shard_hard_limit.value();
    if (o.spam_chat_burst.has_value())
        j["spamChatBurst"] = o.spam_chat_burst.value();
    if (o.spam_chat_duration.has_value())
        j["spamChatDuration"] = o.spam_chat_duration.value();
    if (o.spam_mute_duration.has_value())
        j["spamMuteDuration"] = o.spam_mute_duration.value();
}
inline void from_json(nlohmann::json const& j, ModelsConfigResponse& o)
{
    if (j.contains("chatRateLimitBurst") && !j.at("chatRateLimitBurst").is_null())
        o.chat_rate_limit_burst = j.at("chatRateLimitBurst").get<int32_t>();
    if (j.contains("chatRateLimitDuration") && !j.at("chatRateLimitDuration").is_null())
        o.chat_rate_limit_duration = j.at("chatRateLimitDuration").get<int64_t>();
    if (j.contains("concurrentUsersLimit") && !j.at("concurrentUsersLimit").is_null())
        o.concurrent_users_limit = j.at("concurrentUsersLimit").get<int32_t>();
    if (j.contains("enableClanChat") && !j.at("enableClanChat").is_null())
        o.enable_clan_chat = j.at("enableClanChat").get<bool>();
    if (j.contains("enableManualTopicCreation") && !j.at("enableManualTopicCreation").is_null())
        o.enable_manual_topic_creation = j.at("enableManualTopicCreation").get<bool>();
    if (j.contains("enablePmSendPlatformId") && !j.at("enablePmSendPlatformId").is_null())
        o.enable_pm_send_platform_id = j.at("enablePmSendPlatformId").get<bool>();
    if (j.contains("enableProfanityFilter") && !j.at("enableProfanityFilter").is_null())
        o.enable_profanity_filter = j.at("enableProfanityFilter").get<bool>();
    if (j.contains("filterAppName") && !j.at("filterAppName").is_null())
        o.filter_app_name = j.at("filterAppName").get<std::string>();
    if (j.contains("filterParam") && !j.at("filterParam").is_null())
        o.filter_param = j.at("filterParam").get<std::string>();
    if (j.contains("filterType") && !j.at("filterType").is_null())
        o.filter_type = j.at("filterType").get<std::string>();
    if (j.contains("generalRateLimitBurst") && !j.at("generalRateLimitBurst").is_null())
        o.general_rate_limit_burst = j.at("generalRateLimitBurst").get<int32_t>();
    if (j.contains("generalRateLimitDuration") && !j.at("generalRateLimitDuration").is_null())
        o.general_rate_limit_duration = j.at("generalRateLimitDuration").get<int64_t>();
    if (j.contains("maxChatMessageLength") && !j.at("maxChatMessageLength").is_null())
        o.max_chat_message_length = j.at("maxChatMessageLength").get<int32_t>();
    if (j.contains("maxChatMetadataSize") && !j.at("maxChatMetadataSize").is_null())
        o.max_chat_metadata_size = j.at("maxChatMetadataSize").get<int32_t>();
    if (j.contains("shardCapacityLimit") && !j.at("shardCapacityLimit").is_null())
        o.shard_capacity_limit = j.at("shardCapacityLimit").get<int32_t>();
    if (j.contains("shardDefaultLimit") && !j.at("shardDefaultLimit").is_null())
        o.shard_default_limit = j.at("shardDefaultLimit").get<int32_t>();
    if (j.contains("shardHardLimit") && !j.at("shardHardLimit").is_null())
        o.shard_hard_limit = j.at("shardHardLimit").get<int32_t>();
    if (j.contains("spamChatBurst") && !j.at("spamChatBurst").is_null())
        o.spam_chat_burst = j.at("spamChatBurst").get<int32_t>();
    if (j.contains("spamChatDuration") && !j.at("spamChatDuration").is_null())
        o.spam_chat_duration = j.at("spamChatDuration").get<int64_t>();
    if (j.contains("spamMuteDuration") && !j.at("spamMuteDuration").is_null())
        o.spam_mute_duration = j.at("spamMuteDuration").get<int64_t>();
}
inline void to_json(nlohmann::json& j, ModelsConfigResponse const& o)
{
    j = nlohmann::json{};
    if (o.chat_rate_limit_burst.has_value())
        j["chatRateLimitBurst"] = o.chat_rate_limit_burst.value();
    if (o.chat_rate_limit_duration.has_value())
        j["chatRateLimitDuration"] = o.chat_rate_limit_duration.value();
    if (o.concurrent_users_limit.has_value())
        j["concurrentUsersLimit"] = o.concurrent_users_limit.value();
    if (o.enable_clan_chat.has_value())
        j["enableClanChat"] = o.enable_clan_chat.value();
    if (o.enable_manual_topic_creation.has_value())
        j["enableManualTopicCreation"] = o.enable_manual_topic_creation.value();
    if (o.enable_pm_send_platform_id.has_value())
        j["enablePmSendPlatformId"] = o.enable_pm_send_platform_id.value();
    if (o.enable_profanity_filter.has_value())
        j["enableProfanityFilter"] = o.enable_profanity_filter.value();
    if (o.filter_app_name.has_value())
        j["filterAppName"] = o.filter_app_name.value();
    if (o.filter_param.has_value())
        j["filterParam"] = o.filter_param.value();
    if (o.filter_type.has_value())
        j["filterType"] = o.filter_type.value();
    if (o.general_rate_limit_burst.has_value())
        j["generalRateLimitBurst"] = o.general_rate_limit_burst.value();
    if (o.general_rate_limit_duration.has_value())
        j["generalRateLimitDuration"] = o.general_rate_limit_duration.value();
    if (o.max_chat_message_length.has_value())
        j["maxChatMessageLength"] = o.max_chat_message_length.value();
    if (o.max_chat_metadata_size.has_value())
        j["maxChatMetadataSize"] = o.max_chat_metadata_size.value();
    if (o.shard_capacity_limit.has_value())
        j["shardCapacityLimit"] = o.shard_capacity_limit.value();
    if (o.shard_default_limit.has_value())
        j["shardDefaultLimit"] = o.shard_default_limit.value();
    if (o.shard_hard_limit.has_value())
        j["shardHardLimit"] = o.shard_hard_limit.value();
    if (o.spam_chat_burst.has_value())
        j["spamChatBurst"] = o.spam_chat_burst.value();
    if (o.spam_chat_duration.has_value())
        j["spamChatDuration"] = o.spam_chat_duration.value();
    if (o.spam_mute_duration.has_value())
        j["spamMuteDuration"] = o.spam_mute_duration.value();
}
inline void from_json(nlohmann::json const& j, ModelsDictionary& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentId") && !j.at("parentId").is_null())
        o.parent_id = j.at("parentId").get<std::string>();
    if (j.contains("word") && !j.at("word").is_null())
        j.at("word").get_to(o.word);
    if (j.contains("wordType") && !j.at("wordType").is_null())
        j.at("wordType").get_to(o.word_type);
}
inline void to_json(nlohmann::json& j, ModelsDictionary const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"namespace", o.namespace_},
        {"word", o.word},
        {"wordType", o.word_type}};
    if (o.parent_id.has_value())
        j["parentId"] = o.parent_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryChild& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("word") && !j.at("word").is_null())
        j.at("word").get_to(o.word);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryChild const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"word", o.word}};
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryExportItem& o)
{
    if (j.contains("falseNegative") && !j.at("falseNegative").is_null())
        o.false_negative = j.at("falseNegative").get<std::vector<std::string>>();
    if (j.contains("falsePositive") && !j.at("falsePositive").is_null())
        o.false_positive = j.at("falsePositive").get<std::vector<std::string>>();
    if (j.contains("word") && !j.at("word").is_null())
        j.at("word").get_to(o.word);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryExportItem const& o)
{
    j = nlohmann::json{
        {"word", o.word}};
    if (o.false_negative.has_value())
        j["falseNegative"] = o.false_negative.value();
    if (o.false_positive.has_value())
        j["falsePositive"] = o.false_positive.value();
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryGroup& o)
{
    if (j.contains("count") && !j.at("count").is_null())
        j.at("count").get_to(o.count);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryGroup const& o)
{
    j = nlohmann::json{
        {"count", o.count},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryInsertRequest& o)
{
    if (j.contains("falseNegative") && !j.at("falseNegative").is_null())
        j.at("falseNegative").get_to(o.false_negative);
    if (j.contains("falsePositive") && !j.at("falsePositive").is_null())
        j.at("falsePositive").get_to(o.false_positive);
    if (j.contains("word") && !j.at("word").is_null())
        j.at("word").get_to(o.word);
    if (j.contains("wordType") && !j.at("wordType").is_null())
        j.at("wordType").get_to(o.word_type);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryInsertRequest const& o)
{
    j = nlohmann::json{
        {"falseNegative", o.false_negative},
        {"falsePositive", o.false_positive},
        {"word", o.word},
        {"wordType", o.word_type}};
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryUpdateRequest& o)
{
    if (j.contains("falseNegative") && !j.at("falseNegative").is_null())
        j.at("falseNegative").get_to(o.false_negative);
    if (j.contains("falsePositive") && !j.at("falsePositive").is_null())
        j.at("falsePositive").get_to(o.false_positive);
    if (j.contains("word") && !j.at("word").is_null())
        j.at("word").get_to(o.word);
    if (j.contains("wordType") && !j.at("wordType").is_null())
        j.at("wordType").get_to(o.word_type);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryUpdateRequest const& o)
{
    j = nlohmann::json{
        {"falseNegative", o.false_negative},
        {"falsePositive", o.false_positive},
        {"word", o.word},
        {"wordType", o.word_type}};
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryWordChanges& o)
{
    if (j.contains("added") && !j.at("added").is_null())
        j.at("added").get_to(o.added);
    if (j.contains("failed") && !j.at("failed").is_null())
        j.at("failed").get_to(o.failed);
    if (j.contains("ignored") && !j.at("ignored").is_null())
        j.at("ignored").get_to(o.ignored);
    if (j.contains("replaced") && !j.at("replaced").is_null())
        j.at("replaced").get_to(o.replaced);
    if (j.contains("unchanged") && !j.at("unchanged").is_null())
        j.at("unchanged").get_to(o.unchanged);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryWordChanges const& o)
{
    j = nlohmann::json{
        {"added", o.added},
        {"failed", o.failed},
        {"ignored", o.ignored},
        {"replaced", o.replaced},
        {"unchanged", o.unchanged}};
}
inline void from_json(nlohmann::json const& j, ModelsGetInboxMessagesResponseData& o)
{
    if (j.contains("category") && !j.at("category").is_null())
        o.category = j.at("category").get<std::string>();
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        j.at("expiredAt").get_to(o.expired_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("scope") && !j.at("scope").is_null())
        j.at("scope").get_to(o.scope);
    if (j.contains("senderId") && !j.at("senderId").is_null())
        j.at("senderId").get_to(o.sender_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("userIds") && !j.at("userIds").is_null())
        o.user_ids = j.at("userIds").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelsGetInboxMessagesResponseData const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"expiredAt", o.expired_at},
        {"id", o.id},
        {"scope", o.scope},
        {"senderId", o.sender_id},
        {"status", o.status},
        {"updatedAt", o.updated_at}};
    if (o.category.has_value())
        j["category"] = o.category.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.user_ids.has_value())
        j["userIds"] = o.user_ids.value();
}
inline void from_json(nlohmann::json const& j, ModelsGetListTopicKafkaResponse& o)
{
    if (j.contains("topicName") && !j.at("topicName").is_null())
        j.at("topicName").get_to(o.topic_name);
}
inline void to_json(nlohmann::json& j, ModelsGetListTopicKafkaResponse const& o)
{
    j = nlohmann::json{
        {"topicName", o.topic_name}};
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
inline void from_json(nlohmann::json const& j, ModelsMessageRequest& o)
{
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        o.timestamp = j.at("timestamp").get<int64_t>();
    if (j.contains("topicId") && !j.at("topicId").is_null())
        o.topic_id = j.at("topicId").get<std::string>();
    if (j.contains("topicType") && !j.at("topicType").is_null())
        o.topic_type = j.at("topicType").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        o.user_id = j.at("userId").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsMessageRequest const& o)
{
    j = nlohmann::json{
        {"message", o.message}};
    if (o.timestamp.has_value())
        j["timestamp"] = o.timestamp.value();
    if (o.topic_id.has_value())
        j["topicId"] = o.topic_id.value();
    if (o.topic_type.has_value())
        j["topicType"] = o.topic_type.value();
    if (o.user_id.has_value())
        j["userId"] = o.user_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsMessageResultWithAttributes& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("attributes") && !j.at("attributes").is_null())
        o.attributes = j.at("attributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("cencoredWords") && !j.at("cencoredWords").is_null())
        o.cencored_words = j.at("cencoredWords").get<std::vector<std::string>>();
    if (j.contains("classifications") && !j.at("classifications").is_null())
        o.classifications = j.at("classifications").get<std::vector<std::string>>();
    if (j.contains("finalMessage") && !j.at("finalMessage").is_null())
        j.at("finalMessage").get_to(o.final_message);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("referenceId") && !j.at("referenceId").is_null())
        o.reference_id = j.at("referenceId").get<std::string>();
    if (j.contains("timestamp") && !j.at("timestamp").is_null())
        j.at("timestamp").get_to(o.timestamp);
}
inline void to_json(nlohmann::json& j, ModelsMessageResultWithAttributes const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"finalMessage", o.final_message},
        {"id", o.id},
        {"timestamp", o.timestamp}};
    if (o.attributes.has_value())
        j["attributes"] = o.attributes.value();
    if (o.cencored_words.has_value())
        j["cencoredWords"] = o.cencored_words.value();
    if (o.classifications.has_value())
        j["classifications"] = o.classifications.value();
    if (o.reference_id.has_value())
        j["referenceId"] = o.reference_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsMessageStats& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("messageRead") && !j.at("messageRead").is_null())
        j.at("messageRead").get_to(o.message_read);
    if (j.contains("messageStored") && !j.at("messageStored").is_null())
        j.at("messageStored").get_to(o.message_stored);
    if (j.contains("notificationSent") && !j.at("notificationSent").is_null())
        j.at("notificationSent").get_to(o.notification_sent);
}
inline void to_json(nlohmann::json& j, ModelsMessageStats const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"messageRead", o.message_read},
        {"messageStored", o.message_stored},
        {"notificationSent", o.notification_sent}};
}
inline void from_json(nlohmann::json const& j, ModelsPagination& o)
{
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
}
inline void to_json(nlohmann::json& j, ModelsPagination const& o)
{
    j = nlohmann::json{
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsPublicBanTopicMembersRequest& o)
{
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        j.at("userIDs").get_to(o.user_i_ds);
}
inline void to_json(nlohmann::json& j, ModelsPublicBanTopicMembersRequest const& o)
{
    j = nlohmann::json{
        {"userIDs", o.user_i_ds}};
}
inline void from_json(nlohmann::json const& j, ModelsPublicBanTopicMembersResponse& o)
{
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        j.at("userIDs").get_to(o.user_i_ds);
}
inline void to_json(nlohmann::json& j, ModelsPublicBanTopicMembersResponse const& o)
{
    j = nlohmann::json{
        {"userIDs", o.user_i_ds}};
}
inline void from_json(nlohmann::json const& j, ModelsPublicConfigResponse& o)
{
    if (j.contains("chatRateLimitBurst") && !j.at("chatRateLimitBurst").is_null())
        j.at("chatRateLimitBurst").get_to(o.chat_rate_limit_burst);
    if (j.contains("chatRateLimitDuration") && !j.at("chatRateLimitDuration").is_null())
        j.at("chatRateLimitDuration").get_to(o.chat_rate_limit_duration);
    if (j.contains("enablePmSendPlatformId") && !j.at("enablePmSendPlatformId").is_null())
        o.enable_pm_send_platform_id = j.at("enablePmSendPlatformId").get<bool>();
    if (j.contains("generalRateLimitBurst") && !j.at("generalRateLimitBurst").is_null())
        j.at("generalRateLimitBurst").get_to(o.general_rate_limit_burst);
    if (j.contains("generalRateLimitDuration") && !j.at("generalRateLimitDuration").is_null())
        j.at("generalRateLimitDuration").get_to(o.general_rate_limit_duration);
    if (j.contains("maxChatMessageLength") && !j.at("maxChatMessageLength").is_null())
        j.at("maxChatMessageLength").get_to(o.max_chat_message_length);
    if (j.contains("maxChatMetadataSize") && !j.at("maxChatMetadataSize").is_null())
        o.max_chat_metadata_size = j.at("maxChatMetadataSize").get<int32_t>();
    if (j.contains("spamChatBurst") && !j.at("spamChatBurst").is_null())
        j.at("spamChatBurst").get_to(o.spam_chat_burst);
    if (j.contains("spamChatDuration") && !j.at("spamChatDuration").is_null())
        j.at("spamChatDuration").get_to(o.spam_chat_duration);
    if (j.contains("spamMuteDuration") && !j.at("spamMuteDuration").is_null())
        j.at("spamMuteDuration").get_to(o.spam_mute_duration);
}
inline void to_json(nlohmann::json& j, ModelsPublicConfigResponse const& o)
{
    j = nlohmann::json{
        {"chatRateLimitBurst", o.chat_rate_limit_burst},
        {"chatRateLimitDuration", o.chat_rate_limit_duration},
        {"generalRateLimitBurst", o.general_rate_limit_burst},
        {"generalRateLimitDuration", o.general_rate_limit_duration},
        {"maxChatMessageLength", o.max_chat_message_length},
        {"spamChatBurst", o.spam_chat_burst},
        {"spamChatDuration", o.spam_chat_duration},
        {"spamMuteDuration", o.spam_mute_duration}};
    if (o.enable_pm_send_platform_id.has_value())
        j["enablePmSendPlatformId"] = o.enable_pm_send_platform_id.value();
    if (o.max_chat_metadata_size.has_value())
        j["maxChatMetadataSize"] = o.max_chat_metadata_size.value();
}
inline void from_json(nlohmann::json const& j, ModelsPublicUnbanTopicMembersRequest& o)
{
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        j.at("userIDs").get_to(o.user_i_ds);
}
inline void to_json(nlohmann::json& j, ModelsPublicUnbanTopicMembersRequest const& o)
{
    j = nlohmann::json{
        {"userIDs", o.user_i_ds}};
}
inline void from_json(nlohmann::json const& j, ModelsPublicUnbanTopicMembersResponse& o)
{
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        j.at("userIDs").get_to(o.user_i_ds);
}
inline void to_json(nlohmann::json& j, ModelsPublicUnbanTopicMembersResponse const& o)
{
    j = nlohmann::json{
        {"userIDs", o.user_i_ds}};
}
inline void from_json(nlohmann::json const& j, ModelsSaveInboxMessageRequest& o)
{
    if (j.contains("category") && !j.at("category").is_null())
        o.category = j.at("category").get<std::string>();
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        j.at("expiredAt").get_to(o.expired_at);
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("scope") && !j.at("scope").is_null())
        j.at("scope").get_to(o.scope);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelsSaveInboxMessageRequest const& o)
{
    j = nlohmann::json{
        {"expiredAt", o.expired_at},
        {"message", o.message},
        {"scope", o.scope},
        {"status", o.status},
        {"userIds", o.user_ids}};
    if (o.category.has_value())
        j["category"] = o.category.value();
}
inline void from_json(nlohmann::json const& j, ModelsSaveInboxMessageResponse& o)
{
    if (j.contains("category") && !j.at("category").is_null())
        o.category = j.at("category").get<std::string>();
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        j.at("expiredAt").get_to(o.expired_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("message") && !j.at("message").is_null())
        o.message = j.at("message").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("scope") && !j.at("scope").is_null())
        j.at("scope").get_to(o.scope);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("userIDs") && !j.at("userIDs").is_null())
        o.user_i_ds = j.at("userIDs").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelsSaveInboxMessageResponse const& o)
{
    j = nlohmann::json{
        {"expiredAt", o.expired_at},
        {"id", o.id},
        {"scope", o.scope},
        {"status", o.status}};
    if (o.category.has_value())
        j["category"] = o.category.value();
    if (o.message.has_value())
        j["message"] = o.message.value();
    if (o.user_i_ds.has_value())
        j["userIDs"] = o.user_i_ds.value();
}
inline void from_json(nlohmann::json const& j, ModelsTopicLogItem& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("senderId") && !j.at("senderId").is_null())
        j.at("senderId").get_to(o.sender_id);
    if (j.contains("topicId") && !j.at("topicId").is_null())
        j.at("topicId").get_to(o.topic_id);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsTopicLogItem const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"id", o.id},
        {"message", o.message},
        {"senderId", o.sender_id},
        {"topicId", o.topic_id},
        {"type", o.type},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsTopicMemberResponse& o)
{
    if (j.contains("isAdmin") && !j.at("isAdmin").is_null())
        j.at("isAdmin").get_to(o.is_admin);
    if (j.contains("isBanned") && !j.at("isBanned").is_null())
        j.at("isBanned").get_to(o.is_banned);
    if (j.contains("shardId") && !j.at("shardId").is_null())
        j.at("shardId").get_to(o.shard_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsTopicMemberResponse const& o)
{
    j = nlohmann::json{
        {"isAdmin", o.is_admin},
        {"isBanned", o.is_banned},
        {"shardId", o.shard_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsTopicResponse& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("createdBy") && !j.at("createdBy").is_null())
        j.at("createdBy").get_to(o.created_by);
    if (j.contains("lastMessageAt") && !j.at("lastMessageAt").is_null())
        j.at("lastMessageAt").get_to(o.last_message_at);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("topicId") && !j.at("topicId").is_null())
        j.at("topicId").get_to(o.topic_id);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelsTopicResponse const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"createdBy", o.created_by},
        {"lastMessageAt", o.last_message_at},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"topicId", o.topic_id},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ModelsUnbanTopicMemberParam& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelsUnbanTopicMemberParam const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsUnbanTopicMemberResult& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelsUnbanTopicMemberResult const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsUnsendInboxMessageRequest& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelsUnsendInboxMessageRequest const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateInboxMessageRequest& o)
{
    if (j.contains("expiredAt") && !j.at("expiredAt").is_null())
        j.at("expiredAt").get_to(o.expired_at);
    if (j.contains("message") && !j.at("message").is_null())
        j.at("message").get_to(o.message);
    if (j.contains("scope") && !j.at("scope").is_null())
        j.at("scope").get_to(o.scope);
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelsUpdateInboxMessageRequest const& o)
{
    j = nlohmann::json{
        {"expiredAt", o.expired_at},
        {"message", o.message},
        {"scope", o.scope},
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsUserInbox& o)
{
    if (j.contains("keep") && !j.at("keep").is_null())
        j.at("keep").get_to(o.keep);
    if (j.contains("readAt") && !j.at("readAt").is_null())
        j.at("readAt").get_to(o.read_at);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUserInbox const& o)
{
    j = nlohmann::json{
        {"keep", o.keep},
        {"readAt", o.read_at},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsUsersTopic& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        o.created_at = j.at("createdAt").get<int64_t>();
    if (j.contains("createdBy") && !j.at("createdBy").is_null())
        o.created_by = j.at("createdBy").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        o.id = j.at("id").get<std::string>();
    if (j.contains("leftAt") && !j.at("leftAt").is_null())
        o.left_at = j.at("leftAt").get<int64_t>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsUsersTopic const& o)
{
    j = nlohmann::json{};
    if (o.created_at.has_value())
        j["createdAt"] = o.created_at.value();
    if (o.created_by.has_value())
        j["createdBy"] = o.created_by.value();
    if (o.id.has_value())
        j["id"] = o.id.value();
    if (o.left_at.has_value())
        j["leftAt"] = o.left_at.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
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
inline void from_json(nlohmann::json const& j, TopicInfoMember& o)
{
    if (j.contains("leftAt") && !j.at("leftAt").is_null())
        o.left_at = j.at("leftAt").get<int64_t>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, TopicInfoMember const& o)
{
    j = nlohmann::json{
        {"userId", o.user_id}};
    if (o.left_at.has_value())
        j["leftAt"] = o.left_at.value();
}
inline void from_json(nlohmann::json const& j, ModelsAddInboxCategoryRequest& o)
{
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("expiresIn") && !j.at("expiresIn").is_null())
        j.at("expiresIn").get_to(o.expires_in);
    if (j.contains("hook") && !j.at("hook").is_null())
        o.hook = j.at("hook").get<models::ModelsCategoryHook>();
    if (j.contains("jsonSchema") && !j.at("jsonSchema").is_null())
        o.json_schema = j.at("jsonSchema").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("saveInbox") && !j.at("saveInbox").is_null())
        j.at("saveInbox").get_to(o.save_inbox);
    if (j.contains("sendNotification") && !j.at("sendNotification").is_null())
        j.at("sendNotification").get_to(o.send_notification);
}
inline void to_json(nlohmann::json& j, ModelsAddInboxCategoryRequest const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled},
        {"expiresIn", o.expires_in},
        {"name", o.name},
        {"saveInbox", o.save_inbox},
        {"sendNotification", o.send_notification}};
    if (o.hook.has_value())
        j["hook"] = o.hook.value();
    if (o.json_schema.has_value())
        j["jsonSchema"] = o.json_schema.value();
}
inline void from_json(nlohmann::json const& j, ModelsAddInboxCategoryResponse& o)
{
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("expiresIn") && !j.at("expiresIn").is_null())
        j.at("expiresIn").get_to(o.expires_in);
    if (j.contains("hook") && !j.at("hook").is_null())
        o.hook = j.at("hook").get<models::ModelsCategoryHook>();
    if (j.contains("jsonSchema") && !j.at("jsonSchema").is_null())
        o.json_schema = j.at("jsonSchema").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("saveInbox") && !j.at("saveInbox").is_null())
        j.at("saveInbox").get_to(o.save_inbox);
    if (j.contains("sendNotification") && !j.at("sendNotification").is_null())
        j.at("sendNotification").get_to(o.send_notification);
}
inline void to_json(nlohmann::json& j, ModelsAddInboxCategoryResponse const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled},
        {"expiresIn", o.expires_in},
        {"name", o.name},
        {"saveInbox", o.save_inbox},
        {"sendNotification", o.send_notification}};
    if (o.hook.has_value())
        j["hook"] = o.hook.value();
    if (o.json_schema.has_value())
        j["jsonSchema"] = o.json_schema.value();
}
inline void from_json(nlohmann::json const& j, ModelsGetInboxCategoriesResponseItem& o)
{
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("expiresIn") && !j.at("expiresIn").is_null())
        j.at("expiresIn").get_to(o.expires_in);
    if (j.contains("hook") && !j.at("hook").is_null())
        o.hook = j.at("hook").get<models::ModelsCategoryHook>();
    if (j.contains("jsonSchema") && !j.at("jsonSchema").is_null())
        o.json_schema = j.at("jsonSchema").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("saveInbox") && !j.at("saveInbox").is_null())
        j.at("saveInbox").get_to(o.save_inbox);
    if (j.contains("sendNotification") && !j.at("sendNotification").is_null())
        j.at("sendNotification").get_to(o.send_notification);
}
inline void to_json(nlohmann::json& j, ModelsGetInboxCategoriesResponseItem const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled},
        {"expiresIn", o.expires_in},
        {"name", o.name},
        {"saveInbox", o.save_inbox},
        {"sendNotification", o.send_notification}};
    if (o.hook.has_value())
        j["hook"] = o.hook.value();
    if (o.json_schema.has_value())
        j["jsonSchema"] = o.json_schema.value();
}
inline void from_json(nlohmann::json const& j, ModelsUpdateInboxCategoryRequest& o)
{
    if (j.contains("enabled") && !j.at("enabled").is_null())
        j.at("enabled").get_to(o.enabled);
    if (j.contains("expiresIn") && !j.at("expiresIn").is_null())
        j.at("expiresIn").get_to(o.expires_in);
    if (j.contains("hook") && !j.at("hook").is_null())
        j.at("hook").get_to(o.hook);
    if (j.contains("jsonSchema") && !j.at("jsonSchema").is_null())
        o.json_schema = j.at("jsonSchema").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("saveInbox") && !j.at("saveInbox").is_null())
        j.at("saveInbox").get_to(o.save_inbox);
    if (j.contains("sendNotification") && !j.at("sendNotification").is_null())
        j.at("sendNotification").get_to(o.send_notification);
}
inline void to_json(nlohmann::json& j, ModelsUpdateInboxCategoryRequest const& o)
{
    j = nlohmann::json{
        {"enabled", o.enabled},
        {"expiresIn", o.expires_in},
        {"hook", o.hook},
        {"saveInbox", o.save_inbox},
        {"sendNotification", o.send_notification}};
    if (o.json_schema.has_value())
        j["jsonSchema"] = o.json_schema.value();
}
inline void from_json(nlohmann::json const& j, ModelsChatSnapshots& o)
{
    if (j.contains("chatId") && !j.at("chatId").is_null())
        j.at("chatId").get_to(o.chat_id);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("joinedTopics") && !j.at("joinedTopics").is_null())
        j.at("joinedTopics").get_to(o.joined_topics);
    if (j.contains("messages") && !j.at("messages").is_null())
        j.at("messages").get_to(o.messages);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("senderId") && !j.at("senderId").is_null())
        j.at("senderId").get_to(o.sender_id);
    if (j.contains("ticketId") && !j.at("ticketId").is_null())
        j.at("ticketId").get_to(o.ticket_id);
    if (j.contains("topicId") && !j.at("topicId").is_null())
        j.at("topicId").get_to(o.topic_id);
}
inline void to_json(nlohmann::json& j, ModelsChatSnapshots const& o)
{
    j = nlohmann::json{
        {"chatId", o.chat_id},
        {"createdAt", o.created_at},
        {"joinedTopics", o.joined_topics},
        {"messages", o.messages},
        {"namespace", o.namespace_},
        {"senderId", o.sender_id},
        {"ticketId", o.ticket_id},
        {"topicId", o.topic_id}};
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
inline void from_json(nlohmann::json const& j, ModelsDictionaryWithChildren& o)
{
    if (j.contains("falseNegatives") && !j.at("falseNegatives").is_null())
        o.false_negatives = j.at("falseNegatives").get<std::vector<models::ModelsDictionaryChild>>();
    if (j.contains("falsePositives") && !j.at("falsePositives").is_null())
        o.false_positives = j.at("falsePositives").get<std::vector<models::ModelsDictionaryChild>>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentId") && !j.at("parentId").is_null())
        o.parent_id = j.at("parentId").get<std::string>();
    if (j.contains("word") && !j.at("word").is_null())
        j.at("word").get_to(o.word);
    if (j.contains("wordType") && !j.at("wordType").is_null())
        j.at("wordType").get_to(o.word_type);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryWithChildren const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"namespace", o.namespace_},
        {"word", o.word},
        {"wordType", o.word_type}};
    if (o.false_negatives.has_value())
        j["falseNegatives"] = o.false_negatives.value();
    if (o.false_positives.has_value())
        j["falsePositives"] = o.false_positives.value();
    if (o.parent_id.has_value())
        j["parentId"] = o.parent_id.value();
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryExport& o)
{
    if (j.contains("dictionaries") && !j.at("dictionaries").is_null())
        j.at("dictionaries").get_to(o.dictionaries);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryExport const& o)
{
    j = nlohmann::json{
        {"dictionaries", o.dictionaries}};
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryInsertBulkRequest& o)
{
    if (j.contains("dictionaries") && !j.at("dictionaries").is_null())
        j.at("dictionaries").get_to(o.dictionaries);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryInsertBulkRequest const& o)
{
    j = nlohmann::json{
        {"dictionaries", o.dictionaries}};
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryImportResult& o)
{
    if (j.contains("words") && !j.at("words").is_null())
        j.at("words").get_to(o.words);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryImportResult const& o)
{
    j = nlohmann::json{
        {"words", o.words}};
}
inline void from_json(nlohmann::json const& j, ModelsGetInboxMessagesResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
}
inline void to_json(nlohmann::json& j, ModelsGetInboxMessagesResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsGetInboxStatsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsGetInboxStatsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsChannelTopicWithPaginationResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, ModelsChannelTopicWithPaginationResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging},
        {"totalData", o.total_data}};
}
inline void from_json(nlohmann::json const& j, ModelsChatMessageWithPaginationResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, ModelsChatMessageWithPaginationResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging},
        {"totalData", o.total_data}};
}
inline void from_json(nlohmann::json const& j, ModelsTopicLogWithPaginationResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsTopicLogWithPaginationResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsTopicMemberWithPaginationResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
    if (j.contains("totalData") && !j.at("totalData").is_null())
        j.at("totalData").get_to(o.total_data);
}
inline void to_json(nlohmann::json& j, ModelsTopicMemberWithPaginationResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging},
        {"totalData", o.total_data}};
}
inline void from_json(nlohmann::json const& j, ModelsGetInboxUsersResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
}
inline void to_json(nlohmann::json& j, ModelsGetInboxUsersResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsTopicInfo& o)
{
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("deletedAt") && !j.at("deletedAt").is_null())
        o.deleted_at = j.at("deletedAt").get<int64_t>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("members") && !j.at("members").is_null())
        o.members = j.at("members").get<std::vector<models::TopicInfoMember>>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("subType") && !j.at("subType").is_null())
        j.at("subType").get_to(o.sub_type);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelsTopicInfo const& o)
{
    j = nlohmann::json{
        {"createdAt", o.created_at},
        {"id", o.id},
        {"name", o.name},
        {"subType", o.sub_type},
        {"type", o.type}};
    if (o.deleted_at.has_value())
        j["deletedAt"] = o.deleted_at.value();
    if (o.members.has_value())
        j["members"] = o.members.value();
}
inline void from_json(nlohmann::json const& j, ModelsDictionaryQueryResult& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
}
inline void to_json(nlohmann::json& j, ModelsDictionaryQueryResult const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"next", o.next},
        {"previous", o.previous}};
}

} // namespace accelbyte::chat::models

#endif // !ACCELBYTE_CHAT_MODELS_H_