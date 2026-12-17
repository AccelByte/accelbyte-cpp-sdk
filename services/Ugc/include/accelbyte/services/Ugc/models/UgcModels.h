// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_MODELS_H_
#define ACCELBYTE_UGC_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::ugc::models {

/// Download count increment result for a content entry.
struct ModelsAddDownloadCountResponse {
    /// Unique identifier for the content.
    std::string content_id;
};
/// Content creation parameters for admin-managed entries in the V2 format.
struct ModelsAdminContentRequest {
    /// S3 content type
    std::optional<std::string> content_type;
    /// Custom key-value attributes for the content entry.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the content file, such as png or mp4.
    std::optional<std::string> file_extension;
    /// Display name of the content entry.
    std::string name;
    /// Share code for the content entry.
    std::optional<std::string> share_code;
    /// Sub-type classification of the content.
    std::optional<std::string> sub_type;
    /// List of tags associated with the content entry.
    std::optional<std::vector<std::string>> tags;
    /// Type classification of the content.
    std::optional<std::string> type;
};
/// Bulk content retrieval request for admin operations.
struct ModelsAdminGetContentBulkRequest {
    /// List of content IDs to retrieve.
    std::vector<std::string> content_ids;
};
/// Content update parameters for admin-managed V2 entries.
struct ModelsAdminUpdateContentRequest {
    /// Custom key-value attributes for the content entry.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Display name of the content entry.
    std::optional<std::string> name;
    /// Share code for the content entry.
    std::optional<std::string> share_code;
    /// Sub-type classification of the content.
    std::optional<std::string> sub_type;
    /// List of tags associated with the content entry.
    std::optional<std::vector<std::string>> tags;
    /// Type classification of the content.
    std::optional<std::string> type;
};
/// Staging content approval or rejection details.
struct ModelsApproveStagingContentRequest {
    /// Whether to approve the staging content. Defaults to false when not specified.
    bool approved;
    /// Review note or reason for the approval or rejection decision.
    std::optional<std::string> note;
};
/// Channel creation or update parameters.
struct ModelsChannelRequest {
    /// Unique identifier for the channel.
    std::optional<std::string> id;
    /// Name of the channel.
    std::string name;
};
/// Channel details returned from channel operations.
struct ModelsChannelResponse {
    /// Unique identifier for the channel.
    std::string id;
    /// Name of the channel.
    std::string name;
    /// Namespace the channel belongs to.
    std::string namespace_;
    /// Parent namespace of the channel.
    std::optional<std::string> parent_namespace;
    /// AccelByte user ID of the channel owner.
    std::string user_id;
};
/// UGC configuration key-value pair.
struct ModelsConfigResponse {
    /// Configuration key name.
    std::string key;
    /// Namespace the configuration applies to.
    std::string namespace_;
    /// Current value for the configuration key.
    std::string value;
};
/// Record of a user who downloaded a content entry.
struct ModelsContentDownloaderResponse {
    /// Unique identifier for the content.
    std::string content_id;
    /// Download timestamp in ISO 8601 (RFC 3339) format.
    std::string created_time;
    /// Identifier of the user who downloaded the content.
    std::string downloaded_by;
    /// Namespace the content belongs to.
    std::string namespace_;
};
/// Like or unlike status update for a content entry.
struct ModelsContentLikeRequest {
    /// Whether to like the content. Set to true to like, false to unlike.
    bool like_status;
};
/// Result of a like status update for a content entry.
struct ModelsContentLikeResponse {
    /// Unique identifier for the content.
    std::string content_id;
    /// Whether the user has liked this content entry.
    bool like_status;
};
/// Record of a user who liked a content entry.
struct ModelsContentLikersResponse {
    /// Unique identifier for the content.
    std::string content_id;
    /// Like timestamp in ISO 8601 (RFC 3339) format.
    std::string created_time;
    /// Identifier of the user who liked the content.
    std::string liked_by;
    /// Namespace the content belongs to.
    std::string namespace_;
};
/// Content creation parameters in the V2 format.
struct ModelsContentRequest {
    /// S3 content type
    std::optional<std::string> content_type;
    /// Custom key-value attributes for the content entry.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the content file.
    std::optional<std::string> file_extension;
    /// Display name of the content entry.
    std::string name;
    /// Sub-type classification of the content.
    std::optional<std::string> sub_type;
    /// List of tags associated with the content entry.
    std::optional<std::vector<std::string>> tags;
    /// Type classification of the content.
    std::optional<std::string> type;
};
/// Snapshot metadata for a content file, including its URL and file extension.
struct ModelsContentSnapshot {
    /// File extension of the snapshot file.
    std::string file_extension;
    /// Name of the content snapshot.
    std::string name;
    /// URL of the content snapshot file.
    std::string url;
};
/// Parameters for copying a content entry to a different channel.
struct ModelsCopyContentRequest {
    /// Custom key-value attributes for the copied content entry.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Display name for the copied content entry.
    std::optional<std::string> name;
    /// Sub-type classification of the content.
    std::optional<std::string> sub_type;
    /// List of tags associated with the copied content entry.
    std::optional<std::vector<std::string>> tags;
    /// Unique identifier of the target channel to copy the content into.
    std::string target_channel_id;
    /// Type classification of the content.
    std::optional<std::string> type;
};
/// Details for creating a content group, specifying its name and member content IDs.
struct ModelsCreateGroupRequest {
    /// List of content entries to include in the group.
    std::vector<std::string> contents;
    /// Display name of the content group.
    std::string name;
};
/// Response returned after successfully creating a content group.
struct ModelsCreateGroupResponse {
    /// List of content entries in the group.
    std::vector<std::string> contents;
    /// Creation timestamp in ISO 8601 (RFC 3339) format.
    std::string created_at;
    /// Unique identifier for the content group.
    std::string id;
    /// Display name of the content group.
    std::string name;
    /// Namespace the group belongs to.
    std::string namespace_;
    /// Parent namespace of the group, used in cross-namespace scenarios.
    std::string parent_namespace;
    /// AccelByte user ID of the group creator.
    std::string user_id;
};
/// Details for creating a UGC tag.
struct ModelsCreateTagRequest {
    /// The tag string to create.
    std::string tag;
};
/// Response returned after successfully creating a UGC tag.
struct ModelsCreateTagResponse {
    /// Unique identifier for the tag.
    std::string id;
    /// Namespace the tag belongs to.
    std::string namespace_;
    /// The tag string value.
    std::string tag;
};
/// Details for creating a UGC content type with optional sub-types.
struct ModelsCreateTypeRequest {
    /// List of sub-type strings belonging to this content type.
    std::vector<std::string> subtype;
    /// Name of the content type to create.
    std::string type;
};
/// Response returned after successfully creating a UGC content type.
struct ModelsCreateTypeResponse {
    /// Unique identifier for the content type.
    std::string id;
    /// Namespace the content type belongs to.
    std::string namespace_;
    /// Parent namespace of the content type, used in cross-namespace scenarios.
    std::string parent_namespace;
    /// List of sub-type strings belonging to this content type.
    std::vector<std::string> subtype;
    /// Name of the content type.
    std::string type;
};
/// Follow state between the current user and a content creator.
struct ModelsCreatorFollowState {
    /// Whether the current user is following the creator.
    bool state;
    /// AccelByte user ID of the creator.
    std::string user_id;
};
/// Summary profile of a UGC content creator including follower counts and liked content totals.
struct ModelsCreatorOverviewResponse {
    /// Number of followers
    int32_t follow_count;
    /// Number of other creators this creator is following.
    int32_t following_count;
    /// Unique identifier for the creator.
    std::string id;
    /// Namespace the creator belongs to.
    std::string namespace_;
    /// Parent namespace of the creator, used in cross-namespace scenarios.
    std::string parent_namespace;
    /// Total all other user's like to creator content
    int64_t total_liked_content;
};
/// Details for generating a pre-signed S3 upload URL for UGC content.
struct ModelsGenerateContentUploadURLRequest {
    /// S3 content type
    std::optional<std::string> content_type;
    /// File extension of the content to upload (e.g. png, mp4).
    std::optional<std::string> file_extension;
};
/// Response containing the pre-signed S3 upload URL for UGC content.
struct ModelsGenerateContentUploadURLResponse {
    /// S3 content type
    std::optional<std::string> content_type;
    /// File extension of the content to upload (e.g. png, mp4).
    std::optional<std::string> file_extension;
    /// S3 file location
    std::string file_location;
    /// Pre-signed URL for uploading the content file directly to S3.
    std::string url;
};
/// Details for bulk-fetching content by share codes.
struct ModelsGetContentBulkByShareCodesRequest {
    /// List of share codes identifying the content items to retrieve.
    std::vector<std::string> share_codes;
};
/// Details for toggling the visibility of UGC content.
struct ModelsHideContentRequest {
    /// Whether to hide the content from public listing. Set to true to hide, false to show.
    bool is_hidden;
};
/// Like state between the current user and a content item.
struct ModelsLikeState {
    /// Whether the current user has liked the content.
    bool state;
    /// AccelByte user ID of the user.
    std::string user_id;
};
/// Cursor-based pagination envelope providing navigation links for the result set.
struct ModelsPagingCursor {
    /// Cursor pointing to the first page of results.
    std::string first;
    /// Cursor pointing to the last page of results.
    std::string last;
    /// Cursor pointing to the next page of results. Absent when on the last page.
    std::string next;
    /// Cursor pointing to the previous page of results. Absent when on the first page.
    std::string previous;
};
/// Signed URL for downloading a content file.
struct ModelsPayloadURL {
    /// Storage source identifier for the content file.
    std::string source;
    /// Signed URL for downloading the content file.
    std::string url;
};
/// Signed URL for downloading a content preview file.
struct ModelsPreviewURL {
    /// Storage source identifier for the preview.
    std::optional<std::string> source;
    /// Signed URL for downloading the preview file.
    std::optional<std::string> url;
};
/// Details for creating or updating a UGC channel.
struct ModelsPublicChannelRequest {
    /// Display name of the channel.
    std::string name;
};
/// Details for bulk-fetching public content by content IDs.
struct ModelsPublicGetContentBulkRequest {
    /// List of content IDs to retrieve.
    std::vector<std::string> content_ids;
};
/// Metadata and download URL for a single content screenshot.
struct ModelsScreenshotResponse {
    /// MIME format of the screenshot.
    std::optional<std::string> content_type;
    /// User-provided text describing the screenshot.
    std::string description;
    /// File extension of the screenshot (e.g. png, jpg).
    std::string file_extension;
    /// Unique identifier for the screenshot.
    std::string screenshot_id;
    /// Storage source identifier for the screenshot file.
    std::string source;
    /// Signed URL for downloading the screenshot.
    std::string url;
};
/// Details for updating a UGC channel.
struct ModelsUpdateChannelRequest {
    /// New display name for the channel.
    std::string name;
};
/// Details for updating a UGC configuration value.
struct ModelsUpdateConfigRequest {
    /// New configuration value to set.
    std::string value;
};
/// Details for updating existing V2 UGC content metadata.
struct ModelsUpdateContentRequest {
    /// Arbitrary key-value metadata attached to the content.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// New display name for the content.
    std::optional<std::string> name;
    /// Sub-category of the content type.
    std::optional<std::string> sub_type;
    /// List of tags associated with the content.
    std::optional<std::vector<std::string>> tags;
    /// Top-level category of the content.
    std::optional<std::string> type;
};
/// Details for updating the share code of a content item.
struct ModelsUpdateContentShareCodeRequest {
    /// New short alphanumeric code for sharing the content.
    std::string share_code;
};
/// Details for updating the file location of V2 UGC content.
struct ModelsUpdateFileLocationRequest {
    /// File extension of the new content file (e.g. png, mp4).
    std::optional<std::string> file_extension;
    /// New storage location path for the content file.
    std::string file_location;
};
/// Details for updating file details of a staged content item.
struct ModelsUpdateStagingContentRequest {
    /// File extension of the new content file (e.g. png, mp4).
    std::optional<std::string> file_extension;
    /// New storage location path for the staged content file.
    std::string file_location;
};
/// Details for following or unfollowing a creator.
struct ModelsUserFollowRequest {
    /// Whether to follow (true) or unfollow (false) the creator.
    bool follow_status;
};
/// Response returned after a follow or unfollow action.
struct ModelsUserFollowResponse {
    /// Whether the current user is now following the creator.
    bool follow_status;
    /// AccelByte user ID of the creator the user is following or unfollowing.
    std::string user_id;
};
/// A single screenshot entry for upload, including file metadata and an optional caption.
struct ModelsCreateScreenshotRequestItem {
    /// MIME format of the screenshot.
    std::optional<std::string> content_type;
    /// Optional caption or description for the screenshot.
    std::string description;
    /// File extension of the screenshot (e.g. png, jpg).
    std::string file_extension;
};
/// Metadata describing the format of the content preview file.
struct ModelsPreviewMetadata {
    /// MIME format of the preview.
    std::string preview_content_type;
    /// Extension used to determine the preview file format, such as jpg or png.
    std::string preview_file_extension;
};
/// A single screenshot entry for update, including the screenshot ID and optional new caption.
struct ModelsUpdateScreenshot {
    /// Optional new caption or description for the screenshot.
    std::string description;
    /// Unique identifier of the screenshot to update.
    std::string screenshot_id;
};
/// Standard error response containing an error code and message.
struct ResponseError {
    /// Numeric error code identifying the error type.
    int32_t error_code;
    /// Human-readable message describing the error.
    std::string error_message;
};
/// A snapshot of a content entry at a specific version, including the version identifier, content state, and last updated timestamp.
struct ModelsContentVersionResponse {
    models::ModelsContentSnapshot content;
    /// Unique identifier for the content version.
    std::string id;
    /// Timestamp when the version was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_at;
    /// Version identifier for the content.
    std::string version;
};
/// Full profile of a UGC content creator including follower counts, liked content totals, and follow state.
struct ModelsCreatorResponse {
    models::ModelsCreatorFollowState creator_follow_state;
    /// Number of followers
    int32_t follow_count;
    /// Number of other creators this creator is following.
    int32_t following_count;
    /// Unique identifier for the creator.
    std::string id;
    /// Namespace the creator belongs to.
    std::string namespace_;
    /// Parent namespace of the creator, used in cross-namespace scenarios.
    std::string parent_namespace;
    /// Total all other user's like to creator content
    int64_t total_liked_content;
};
/// Paginated list of users who have downloaded a content item.
struct ModelsPaginatedContentDownloaderResponse {
    /// List of downloader entries for the current page.
    std::vector<models::ModelsContentDownloaderResponse> data;
    models::ModelsPagingCursor paging;
};
/// Paginated list of users who have liked a content item.
struct ModelsPaginatedContentLikersResponse {
    /// List of liker entries for the current page.
    std::vector<models::ModelsContentLikersResponse> data;
    models::ModelsPagingCursor paging;
};
/// Paginated list of creator overview profiles.
struct ModelsPaginatedCreatorOverviewResponse {
    /// List of creator overview entries for the current page.
    std::vector<models::ModelsCreatorOverviewResponse> data;
    models::ModelsPagingCursor paging;
};
/// Paginated list of UGC channels.
struct ModelsPaginatedGetChannelResponse {
    /// List of channel entries for the current page.
    std::vector<models::ModelsChannelResponse> data;
    models::ModelsPagingCursor paging;
};
/// Paginated list of UGC configuration entries.
struct ModelsPaginatedGetConfigsResponse {
    /// List of configuration entries for the current page.
    std::vector<models::ModelsConfigResponse> data;
    models::ModelsPagingCursor paging;
};
/// Paginated list of UGC tags.
struct ModelsPaginatedGetTagResponse {
    /// List of tag entries for the current page.
    std::vector<models::ModelsCreateTagResponse> data;
    models::ModelsPagingCursor paging;
};
/// Paginated list of UGC content types.
struct ModelsPaginatedGetTypeResponse {
    /// List of content type entries for the current page.
    std::vector<models::ModelsCreateTypeResponse> data;
    models::ModelsPagingCursor paging;
};
/// Paginated list of UGC content groups.
struct ModelsPaginatedGroupResponse {
    /// List of content group entries for the current page.
    std::vector<models::ModelsCreateGroupResponse> data;
    models::ModelsPagingCursor paging;
};
/// Response returned after successfully creating V2 UGC content, including identifiers, metadata, and download URLs.
struct ModelsCreateContentResponse {
    /// Unique identifier for the channel the content belongs to.
    std::string channel_id;
    /// Publication status of the content.
    std::string content_status;
    /// S3 content type
    std::optional<std::string> content_type;
    /// Creation timestamp in ISO 8601 (RFC 3339) format.
    std::string created_time;
    /// Arbitrary key-value metadata attached to the content.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the content (e.g. png, mp4).
    std::optional<std::string> file_extension;
    /// Storage location path of the content file.
    std::string file_location;
    /// Unique identifier for the content.
    std::string id;
    /// Hides the content entry from public listings when true. Defaults to false.
    bool is_hidden;
    /// Whether an administrator has marked the content as official. Defaults to false.
    bool is_official;
    /// Display name of the content.
    std::string name;
    /// Namespace the content belongs to.
    std::string namespace_;
    /// Parent namespace of the content, used in cross-namespace scenarios.
    std::string parent_namespace;
    /// List of signed download URLs for the content file.
    std::optional<std::vector<models::ModelsPayloadURL>> payload_url;
    /// ShareCode will be empty if content is under review
    std::string share_code;
    /// Sub-category of the content type.
    std::optional<std::string> sub_type;
    /// List of tags associated with the content.
    std::vector<std::string> tags;
    /// Top-level category of the content.
    std::optional<std::string> type;
    /// Timestamp when the content was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_time;
    /// AccelByte user ID of the content creator.
    std::string user_id;
};
/// Response returned after successfully updating V2 UGC content, including identifiers, metadata, and download URLs.
struct ModelsUpdateContentResponse {
    /// Unique identifier for the channel the content belongs to.
    std::string channel_id;
    /// Publication status of the content.
    std::string content_status;
    /// S3 content type
    std::optional<std::string> content_type;
    /// Creation timestamp in ISO 8601 (RFC 3339) format.
    std::string created_time;
    /// Arbitrary key-value metadata attached to the content.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the content (e.g. png, mp4).
    std::optional<std::string> file_extension;
    /// Storage location path of the content file.
    std::string file_location;
    /// Unique identifier for the content.
    std::string id;
    /// Hides the content entry from public listings when true. Defaults to false.
    bool is_hidden;
    /// Whether an administrator has marked the content as official. Defaults to false.
    bool is_official;
    /// Display name of the content.
    std::string name;
    /// Namespace the content belongs to.
    std::string namespace_;
    /// Parent namespace of the content, used in cross-namespace scenarios.
    std::string parent_namespace;
    /// List of signed download URLs for the content file.
    std::optional<std::vector<models::ModelsPayloadURL>> payload_url;
    /// Short alphanumeric code used to share the content with other users.
    std::string share_code;
    /// Sub-category of the content type.
    std::optional<std::string> sub_type;
    /// List of tags associated with the content.
    std::vector<std::string> tags;
    /// Top-level category of the content.
    std::optional<std::string> type;
    /// Timestamp when the content was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_time;
    /// AccelByte user ID of the content creator.
    std::string user_id;
};
/// Response returned after successfully creating UGC content, including identifiers, metadata, and download URLs.
struct ModelsCreateContentResponseV1 {
    /// Unique identifier for the channel the content belongs to.
    std::string channel_id;
    /// Publication status of the content.
    std::optional<std::string> content_status;
    /// Content MIME type.
    std::optional<std::string> content_type;
    /// Creation timestamp in ISO 8601 (RFC 3339) format.
    std::string created_time;
    /// Deprecated. The creator name is no longer populated.
    std::string creator_name;
    /// Arbitrary key-value metadata attached to the content.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the content (e.g. png, mp4).
    std::string file_extension;
    /// Unique identifier for the content.
    std::string id;
    /// Hides the content entry from public listings when true. Defaults to false.
    bool is_hidden;
    /// Whether an administrator has marked the content as official. Defaults to false.
    bool is_official;
    /// Display name of the content.
    std::string name;
    /// Namespace the content belongs to.
    std::string namespace_;
    /// Parent namespace of the content, used in cross-namespace scenarios.
    std::string parent_namespace;
    /// List of signed download URLs for the content file.
    std::optional<std::vector<models::ModelsPayloadURL>> payload_url;
    /// Preview is legacy code, please use Screenshot instead
    std::string preview;
    /// List of signed URLs for downloading the content preview.
    std::optional<std::vector<models::ModelsPreviewURL>> preview_url;
    /// ShareCode will be empty if content is under review
    std::string share_code;
    /// Sub-category of the content type.
    std::string sub_type;
    /// List of tags associated with the content.
    std::vector<std::string> tags;
    /// Top-level category of the content.
    std::string type;
    /// Timestamp when the content was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_time;
    /// AccelByte user ID of the content creator.
    std::string user_id;
};
/// Response containing the preview data and URL for UGC content.
struct ModelsGetContentPreviewResponse {
    /// Preview is legacy code, please use Screenshot instead
    std::string preview;
    std::optional<models::ModelsPreviewURL> preview_url;
};
/// V2 content entry details including download and metadata information.
struct ModelsContentDownloadResponse {
    /// Unique identifier for the channel.
    std::string channel_id;
    /// Creation timestamp in ISO 8601 (RFC 3339) format.
    std::string created_time;
    models::ModelsCreatorFollowState creator_follow_state;
    /// Custom key-value attributes for the content entry.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Total number of downloads for the content entry.
    int32_t download_count;
    /// File extension of the content file.
    std::optional<std::string> file_extension;
    /// List of groups this content belongs to.
    std::optional<std::vector<std::string>> groups;
    /// Unique identifier for the content.
    std::string id;
    /// Hides the content entry from public listings when true.
    bool is_hidden;
    /// Whether the content is official.
    bool is_official;
    /// Number of likes the content has received.
    int32_t like_count;
    std::optional<models::ModelsLikeState> like_state;
    /// Display name of the content entry.
    std::string name;
    /// Namespace the content belongs to.
    std::string namespace_;
    /// List of download URLs for the content file.
    std::optional<std::vector<models::ModelsPayloadURL>> payload_url;
    /// List of screenshots for the content entry.
    std::optional<std::vector<models::ModelsScreenshotResponse>> screenshots;
    /// Share code for the content entry.
    std::string share_code;
    /// Sub-type classification of the content.
    std::optional<std::string> sub_type;
    /// List of tags associated with the content entry.
    std::vector<std::string> tags;
    /// Type classification of the content.
    std::optional<std::string> type;
    /// Timestamp when the content was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_time;
    /// AccelByte user ID of the content creator.
    std::string user_id;
};
/// Content entry details including download and metadata information.
struct ModelsContentDownloadResponseV1 {
    /// Unique identifier for the channel.
    std::string channel_id;
    /// Creation timestamp in ISO 8601 (RFC 3339) format.
    std::string created_time;
    models::ModelsCreatorFollowState creator_follow_state;
    /// Deprecated. The creator name is no longer populated.
    std::string creator_name;
    /// Custom key-value attributes for the content entry.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// Total number of downloads for the content entry.
    int32_t download_count;
    /// File extension of the content file.
    std::string file_extension;
    /// List of groups this content belongs to.
    std::optional<std::vector<std::string>> groups;
    /// Unique identifier for the content.
    std::string id;
    /// Hides the content entry from public listings when true.
    bool is_hidden;
    /// Whether the content is official.
    bool is_official;
    /// Number of likes the content has received.
    int32_t like_count;
    std::optional<models::ModelsLikeState> like_state;
    /// Display name of the content entry.
    std::string name;
    /// Namespace the content belongs to.
    std::string namespace_;
    /// Extended metadata or custom attributes for the content entry.
    std::optional<std::string> payload;
    /// List of download URLs for the content file.
    std::optional<std::vector<models::ModelsPayloadURL>> payload_url;
    /// List of preview image URLs.
    std::optional<std::vector<models::ModelsPreviewURL>> preview_url;
    /// List of screenshots for the content entry.
    std::optional<std::vector<models::ModelsScreenshotResponse>> screenshots;
    /// Share code for the content entry.
    std::string share_code;
    /// Sub-type classification of the content.
    std::string sub_type;
    /// List of tags associated with the content entry.
    std::vector<std::string> tags;
    /// Type classification of the content.
    std::string type;
    /// Timestamp when the content was last updated. Format: ISO 8601 (RFC 3339).
    std::string updated_time;
    /// AccelByte user ID of the content creator.
    std::string user_id;
};
/// Response returned after successfully uploading content screenshots.
struct ModelsCreateScreenshotResponse {
    /// List of uploaded screenshot entries with their metadata.
    std::vector<models::ModelsScreenshotResponse> screenshots;
};
/// Details of a UGC content item in the staging queue, including its approval status and review note.
struct ModelsStagingContentResponse {
    /// Unique identifier for the channel the staged content belongs to.
    std::string channel_id;
    /// Submission timestamp in ISO 8601 (RFC 3339) format.
    std::string created_time;
    /// Arbitrary key-value metadata attached to the staged content.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the staged content (e.g. png, mp4).
    std::optional<std::string> file_extension;
    /// Unique identifier for the staged content entry.
    std::string id;
    /// Display name of the staged content.
    std::string name;
    /// Namespace the staged content belongs to.
    std::string namespace_;
    /// Note from the reviewer explaining the approval or rejection decision.
    std::optional<std::string> note;
    /// List of signed download URLs for the staged content file.
    std::optional<std::string> payload_url;
    /// List of screenshots associated with the staged content.
    std::optional<std::vector<models::ModelsScreenshotResponse>> screenshots;
    /// Current review status of the staged content (e.g. PENDING, APPROVED, REJECTED).
    std::string status;
    /// Sub-category of the content type.
    std::optional<std::string> sub_type;
    /// List of tags associated with the staged content.
    std::vector<std::string> tags;
    /// Top-level category of the content.
    std::optional<std::string> type;
    /// Timestamp when the staged content was last updated. Format: ISO 8601 (RFC 3339).
    std::optional<std::string> updated_time;
    /// AccelByte user ID of the content submitter.
    std::string user_id;
};
/// Details for uploading screenshots associated with content.
struct ModelsCreateScreenshotRequest {
    /// List of screenshot entries to upload.
    std::vector<models::ModelsCreateScreenshotRequestItem> screenshots;
};
/// Content update parameters for admin-managed entries.
struct ModelsAdminUpdateContentRequestV1 {
    /// Content MIME type.
    std::string content_type;
    /// Custom key-value attributes for the content entry.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the content file.
    std::string file_extension;
    /// Display name of the content entry.
    std::string name;
    /// Extended metadata or custom attributes for the content entry.
    std::string payload;
    /// Preview is legacy code, please use Screenshot instead
    std::string preview;
    std::optional<models::ModelsPreviewMetadata> preview_metadata;
    /// Share code for the content entry.
    std::optional<std::string> share_code;
    /// Sub-type classification of the content.
    std::string sub_type;
    /// List of tags associated with the content entry.
    std::vector<std::string> tags;
    /// Type classification of the content.
    std::string type;
    /// Whether to update the content file when modifying the entry. Defaults to false when not specified.
    bool update_content_file;
};
/// Details for creating UGC content via S3 direct upload, including metadata and optional categorisation.
struct ModelsCreateContentRequestS3 {
    /// Content MIME type.
    std::optional<std::string> content_type;
    /// Arbitrary key-value metadata attached to the content.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the uploaded content (e.g. png, mp4).
    std::optional<std::string> file_extension;
    /// Display name of the content.
    std::string name;
    /// Preview is legacy code, please use Screenshot instead
    std::string preview;
    std::optional<models::ModelsPreviewMetadata> preview_metadata;
    /// Short alphanumeric code used to share the content with other users.
    std::optional<std::string> share_code;
    /// Sub-category of the content type.
    std::string sub_type;
    /// List of tags associated with the content.
    std::vector<std::string> tags;
    /// Top-level category of the content.
    std::string type;
};
/// Details for publicly creating UGC content via S3 direct upload.
struct ModelsPublicCreateContentRequestS3 {
    /// Content MIME type.
    std::optional<std::string> content_type;
    /// Arbitrary key-value metadata attached to the content.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the uploaded content (e.g. png, mp4).
    std::optional<std::string> file_extension;
    /// Display name of the content.
    std::string name;
    /// Preview is legacy code, please use Screenshot instead
    std::string preview;
    std::optional<models::ModelsPreviewMetadata> preview_metadata;
    /// Sub-category of the content type.
    std::string sub_type;
    /// List of tags associated with the content.
    std::vector<std::string> tags;
    /// Top-level category of the content.
    std::string type;
};
/// Details for updating existing UGC content metadata and optional file replacement.
struct ModelsUpdateContentRequestV1 {
    /// Content MIME type.
    std::string content_type;
    /// Arbitrary key-value metadata attached to the content.
    std::optional<std::map<std::string, nlohmann::json>> custom_attributes;
    /// File extension of the content (e.g. png, mp4).
    std::string file_extension;
    /// New display name for the content.
    std::string name;
    /// Storage path of the new content file, if replacing the existing one.
    std::string payload;
    /// Preview is legacy code, please use Screenshot instead
    std::string preview;
    std::optional<models::ModelsPreviewMetadata> preview_metadata;
    /// Sub-category of the content type.
    std::string sub_type;
    /// List of tags associated with the content.
    std::vector<std::string> tags;
    /// Top-level category of the content.
    std::string type;
    /// Whether to replace the existing content file. Set to true to upload a new file.
    bool update_content_file;
};
/// Details for updating metadata of existing content screenshots.
struct ModelsUpdateScreenshotRequest {
    /// List of screenshot entries with updated metadata.
    std::vector<models::ModelsUpdateScreenshot> screenshots;
};
/// Response returned after successfully updating content screenshots.
struct ModelsUpdateScreenshotResponse {
    /// List of updated screenshot entries with their metadata.
    std::vector<models::ModelsUpdateScreenshot> screenshots;
};
/// Response containing the list of versions for a UGC content item.
struct ModelsListContentVersionsResponse {
    /// List of content version entries.
    std::vector<models::ModelsContentVersionResponse> data;
};
/// Paginated list of V2 content download entries.
struct ModelsPaginatedContentDownloadResponse {
    /// List of V2 content download entries for the current page.
    std::vector<models::ModelsContentDownloadResponse> data;
    models::ModelsPagingCursor paging;
};
/// Paginated list of content download entries.
struct ModelsPaginatedContentDownloadResponseV1 {
    /// List of content download entries for the current page.
    std::vector<models::ModelsContentDownloadResponseV1> data;
    models::ModelsPagingCursor paging;
};
/// Paginated list of staging content items awaiting review.
struct ModelsPaginatedListStagingContentResponse {
    /// List of staging content entries for the current page.
    std::vector<models::ModelsStagingContentResponse> data;
    models::ModelsPagingCursor paging;
};

inline void from_json(nlohmann::json const& j, ModelsAddDownloadCountResponse& o)
{
    if (j.contains("contentId") && !j.at("contentId").is_null())
        j.at("contentId").get_to(o.content_id);
}
inline void to_json(nlohmann::json& j, ModelsAddDownloadCountResponse const& o)
{
    j = nlohmann::json{
        {"contentId", o.content_id}};
}
inline void from_json(nlohmann::json const& j, ModelsAdminContentRequest& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        o.share_code = j.at("shareCode").get<std::string>();
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsAdminContentRequest const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
    if (o.share_code.has_value())
        j["shareCode"] = o.share_code.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ModelsAdminGetContentBulkRequest& o)
{
    if (j.contains("contentIds") && !j.at("contentIds").is_null())
        j.at("contentIds").get_to(o.content_ids);
}
inline void to_json(nlohmann::json& j, ModelsAdminGetContentBulkRequest const& o)
{
    j = nlohmann::json{
        {"contentIds", o.content_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsAdminUpdateContentRequest& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        o.share_code = j.at("shareCode").get<std::string>();
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsAdminUpdateContentRequest const& o)
{
    j = nlohmann::json{};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.share_code.has_value())
        j["shareCode"] = o.share_code.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ModelsApproveStagingContentRequest& o)
{
    if (j.contains("approved") && !j.at("approved").is_null())
        j.at("approved").get_to(o.approved);
    if (j.contains("note") && !j.at("note").is_null())
        o.note = j.at("note").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsApproveStagingContentRequest const& o)
{
    j = nlohmann::json{
        {"approved", o.approved}};
    if (o.note.has_value())
        j["note"] = o.note.value();
}
inline void from_json(nlohmann::json const& j, ModelsChannelRequest& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        o.id = j.at("id").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsChannelRequest const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
    if (o.id.has_value())
        j["id"] = o.id.value();
}
inline void from_json(nlohmann::json const& j, ModelsChannelResponse& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        o.parent_namespace = j.at("parentNamespace").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsChannelResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"userId", o.user_id}};
    if (o.parent_namespace.has_value())
        j["parentNamespace"] = o.parent_namespace.value();
}
inline void from_json(nlohmann::json const& j, ModelsConfigResponse& o)
{
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsConfigResponse const& o)
{
    j = nlohmann::json{
        {"key", o.key},
        {"namespace", o.namespace_},
        {"value", o.value}};
}
inline void from_json(nlohmann::json const& j, ModelsContentDownloaderResponse& o)
{
    if (j.contains("contentId") && !j.at("contentId").is_null())
        j.at("contentId").get_to(o.content_id);
    if (j.contains("createdTime") && !j.at("createdTime").is_null())
        j.at("createdTime").get_to(o.created_time);
    if (j.contains("downloadedBy") && !j.at("downloadedBy").is_null())
        j.at("downloadedBy").get_to(o.downloaded_by);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, ModelsContentDownloaderResponse const& o)
{
    j = nlohmann::json{
        {"contentId", o.content_id},
        {"createdTime", o.created_time},
        {"downloadedBy", o.downloaded_by},
        {"namespace", o.namespace_}};
}
inline void from_json(nlohmann::json const& j, ModelsContentLikeRequest& o)
{
    if (j.contains("likeStatus") && !j.at("likeStatus").is_null())
        j.at("likeStatus").get_to(o.like_status);
}
inline void to_json(nlohmann::json& j, ModelsContentLikeRequest const& o)
{
    j = nlohmann::json{
        {"likeStatus", o.like_status}};
}
inline void from_json(nlohmann::json const& j, ModelsContentLikeResponse& o)
{
    if (j.contains("contentId") && !j.at("contentId").is_null())
        j.at("contentId").get_to(o.content_id);
    if (j.contains("likeStatus") && !j.at("likeStatus").is_null())
        j.at("likeStatus").get_to(o.like_status);
}
inline void to_json(nlohmann::json& j, ModelsContentLikeResponse const& o)
{
    j = nlohmann::json{
        {"contentId", o.content_id},
        {"likeStatus", o.like_status}};
}
inline void from_json(nlohmann::json const& j, ModelsContentLikersResponse& o)
{
    if (j.contains("contentId") && !j.at("contentId").is_null())
        j.at("contentId").get_to(o.content_id);
    if (j.contains("createdTime") && !j.at("createdTime").is_null())
        j.at("createdTime").get_to(o.created_time);
    if (j.contains("likedBy") && !j.at("likedBy").is_null())
        j.at("likedBy").get_to(o.liked_by);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, ModelsContentLikersResponse const& o)
{
    j = nlohmann::json{
        {"contentId", o.content_id},
        {"createdTime", o.created_time},
        {"likedBy", o.liked_by},
        {"namespace", o.namespace_}};
}
inline void from_json(nlohmann::json const& j, ModelsContentRequest& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsContentRequest const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ModelsContentSnapshot& o)
{
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        j.at("fileExtension").get_to(o.file_extension);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ModelsContentSnapshot const& o)
{
    j = nlohmann::json{
        {"fileExtension", o.file_extension},
        {"name", o.name},
        {"url", o.url}};
}
inline void from_json(nlohmann::json const& j, ModelsCopyContentRequest& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("targetChannelId") && !j.at("targetChannelId").is_null())
        j.at("targetChannelId").get_to(o.target_channel_id);
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsCopyContentRequest const& o)
{
    j = nlohmann::json{
        {"targetChannelId", o.target_channel_id}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ModelsCreateGroupRequest& o)
{
    if (j.contains("contents") && !j.at("contents").is_null())
        j.at("contents").get_to(o.contents);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsCreateGroupRequest const& o)
{
    j = nlohmann::json{
        {"contents", o.contents},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateGroupResponse& o)
{
    if (j.contains("contents") && !j.at("contents").is_null())
        j.at("contents").get_to(o.contents);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        j.at("parentNamespace").get_to(o.parent_namespace);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsCreateGroupResponse const& o)
{
    j = nlohmann::json{
        {"contents", o.contents},
        {"createdAt", o.created_at},
        {"id", o.id},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"parentNamespace", o.parent_namespace},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateTagRequest& o)
{
    if (j.contains("tag") && !j.at("tag").is_null())
        j.at("tag").get_to(o.tag);
}
inline void to_json(nlohmann::json& j, ModelsCreateTagRequest const& o)
{
    j = nlohmann::json{
        {"tag", o.tag}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateTagResponse& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("tag") && !j.at("tag").is_null())
        j.at("tag").get_to(o.tag);
}
inline void to_json(nlohmann::json& j, ModelsCreateTagResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"namespace", o.namespace_},
        {"tag", o.tag}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateTypeRequest& o)
{
    if (j.contains("subtype") && !j.at("subtype").is_null())
        j.at("subtype").get_to(o.subtype);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelsCreateTypeRequest const& o)
{
    j = nlohmann::json{
        {"subtype", o.subtype},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateTypeResponse& o)
{
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        j.at("parentNamespace").get_to(o.parent_namespace);
    if (j.contains("subtype") && !j.at("subtype").is_null())
        j.at("subtype").get_to(o.subtype);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelsCreateTypeResponse const& o)
{
    j = nlohmann::json{
        {"id", o.id},
        {"namespace", o.namespace_},
        {"parentNamespace", o.parent_namespace},
        {"subtype", o.subtype},
        {"type", o.type}};
}
inline void from_json(nlohmann::json const& j, ModelsCreatorFollowState& o)
{
    if (j.contains("state") && !j.at("state").is_null())
        j.at("state").get_to(o.state);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsCreatorFollowState const& o)
{
    j = nlohmann::json{
        {"state", o.state},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsCreatorOverviewResponse& o)
{
    if (j.contains("followCount") && !j.at("followCount").is_null())
        j.at("followCount").get_to(o.follow_count);
    if (j.contains("followingCount") && !j.at("followingCount").is_null())
        j.at("followingCount").get_to(o.following_count);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        j.at("parentNamespace").get_to(o.parent_namespace);
    if (j.contains("totalLikedContent") && !j.at("totalLikedContent").is_null())
        j.at("totalLikedContent").get_to(o.total_liked_content);
}
inline void to_json(nlohmann::json& j, ModelsCreatorOverviewResponse const& o)
{
    j = nlohmann::json{
        {"followCount", o.follow_count},
        {"followingCount", o.following_count},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"parentNamespace", o.parent_namespace},
        {"totalLikedContent", o.total_liked_content}};
}
inline void from_json(nlohmann::json const& j, ModelsGenerateContentUploadURLRequest& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsGenerateContentUploadURLRequest const& o)
{
    j = nlohmann::json{};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
}
inline void from_json(nlohmann::json const& j, ModelsGenerateContentUploadURLResponse& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("fileLocation") && !j.at("fileLocation").is_null())
        j.at("fileLocation").get_to(o.file_location);
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ModelsGenerateContentUploadURLResponse const& o)
{
    j = nlohmann::json{
        {"fileLocation", o.file_location},
        {"url", o.url}};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
}
inline void from_json(nlohmann::json const& j, ModelsGetContentBulkByShareCodesRequest& o)
{
    if (j.contains("shareCodes") && !j.at("shareCodes").is_null())
        j.at("shareCodes").get_to(o.share_codes);
}
inline void to_json(nlohmann::json& j, ModelsGetContentBulkByShareCodesRequest const& o)
{
    j = nlohmann::json{
        {"shareCodes", o.share_codes}};
}
inline void from_json(nlohmann::json const& j, ModelsHideContentRequest& o)
{
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        j.at("isHidden").get_to(o.is_hidden);
}
inline void to_json(nlohmann::json& j, ModelsHideContentRequest const& o)
{
    j = nlohmann::json{
        {"isHidden", o.is_hidden}};
}
inline void from_json(nlohmann::json const& j, ModelsLikeState& o)
{
    if (j.contains("state") && !j.at("state").is_null())
        j.at("state").get_to(o.state);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsLikeState const& o)
{
    j = nlohmann::json{
        {"state", o.state},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsPagingCursor& o)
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
inline void to_json(nlohmann::json& j, ModelsPagingCursor const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsPayloadURL& o)
{
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ModelsPayloadURL const& o)
{
    j = nlohmann::json{
        {"source", o.source},
        {"url", o.url}};
}
inline void from_json(nlohmann::json const& j, ModelsPreviewURL& o)
{
    if (j.contains("source") && !j.at("source").is_null())
        o.source = j.at("source").get<std::string>();
    if (j.contains("url") && !j.at("url").is_null())
        o.url = j.at("url").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsPreviewURL const& o)
{
    j = nlohmann::json{};
    if (o.source.has_value())
        j["source"] = o.source.value();
    if (o.url.has_value())
        j["url"] = o.url.value();
}
inline void from_json(nlohmann::json const& j, ModelsPublicChannelRequest& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsPublicChannelRequest const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelsPublicGetContentBulkRequest& o)
{
    if (j.contains("contentIds") && !j.at("contentIds").is_null())
        j.at("contentIds").get_to(o.content_ids);
}
inline void to_json(nlohmann::json& j, ModelsPublicGetContentBulkRequest const& o)
{
    j = nlohmann::json{
        {"contentIds", o.content_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsScreenshotResponse& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        j.at("fileExtension").get_to(o.file_extension);
    if (j.contains("screenshotId") && !j.at("screenshotId").is_null())
        j.at("screenshotId").get_to(o.screenshot_id);
    if (j.contains("source") && !j.at("source").is_null())
        j.at("source").get_to(o.source);
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
}
inline void to_json(nlohmann::json& j, ModelsScreenshotResponse const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"fileExtension", o.file_extension},
        {"screenshotId", o.screenshot_id},
        {"source", o.source},
        {"url", o.url}};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
}
inline void from_json(nlohmann::json const& j, ModelsUpdateChannelRequest& o)
{
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsUpdateChannelRequest const& o)
{
    j = nlohmann::json{
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateConfigRequest& o)
{
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsUpdateConfigRequest const& o)
{
    j = nlohmann::json{
        {"value", o.value}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateContentRequest& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("name") && !j.at("name").is_null())
        o.name = j.at("name").get<std::string>();
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
}
inline void to_json(nlohmann::json& j, ModelsUpdateContentRequest const& o)
{
    j = nlohmann::json{};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.name.has_value())
        j["name"] = o.name.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
}
inline void from_json(nlohmann::json const& j, ModelsUpdateContentShareCodeRequest& o)
{
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        j.at("shareCode").get_to(o.share_code);
}
inline void to_json(nlohmann::json& j, ModelsUpdateContentShareCodeRequest const& o)
{
    j = nlohmann::json{
        {"shareCode", o.share_code}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateFileLocationRequest& o)
{
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("fileLocation") && !j.at("fileLocation").is_null())
        j.at("fileLocation").get_to(o.file_location);
}
inline void to_json(nlohmann::json& j, ModelsUpdateFileLocationRequest const& o)
{
    j = nlohmann::json{
        {"fileLocation", o.file_location}};
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
}
inline void from_json(nlohmann::json const& j, ModelsUpdateStagingContentRequest& o)
{
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("fileLocation") && !j.at("fileLocation").is_null())
        j.at("fileLocation").get_to(o.file_location);
}
inline void to_json(nlohmann::json& j, ModelsUpdateStagingContentRequest const& o)
{
    j = nlohmann::json{
        {"fileLocation", o.file_location}};
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
}
inline void from_json(nlohmann::json const& j, ModelsUserFollowRequest& o)
{
    if (j.contains("followStatus") && !j.at("followStatus").is_null())
        j.at("followStatus").get_to(o.follow_status);
}
inline void to_json(nlohmann::json& j, ModelsUserFollowRequest const& o)
{
    j = nlohmann::json{
        {"followStatus", o.follow_status}};
}
inline void from_json(nlohmann::json const& j, ModelsUserFollowResponse& o)
{
    if (j.contains("followStatus") && !j.at("followStatus").is_null())
        j.at("followStatus").get_to(o.follow_status);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUserFollowResponse const& o)
{
    j = nlohmann::json{
        {"followStatus", o.follow_status},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateScreenshotRequestItem& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        j.at("fileExtension").get_to(o.file_extension);
}
inline void to_json(nlohmann::json& j, ModelsCreateScreenshotRequestItem const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"fileExtension", o.file_extension}};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
}
inline void from_json(nlohmann::json const& j, ModelsPreviewMetadata& o)
{
    if (j.contains("previewContentType") && !j.at("previewContentType").is_null())
        j.at("previewContentType").get_to(o.preview_content_type);
    if (j.contains("previewFileExtension") && !j.at("previewFileExtension").is_null())
        j.at("previewFileExtension").get_to(o.preview_file_extension);
}
inline void to_json(nlohmann::json& j, ModelsPreviewMetadata const& o)
{
    j = nlohmann::json{
        {"previewContentType", o.preview_content_type},
        {"previewFileExtension", o.preview_file_extension}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateScreenshot& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("screenshotId") && !j.at("screenshotId").is_null())
        j.at("screenshotId").get_to(o.screenshot_id);
}
inline void to_json(nlohmann::json& j, ModelsUpdateScreenshot const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"screenshotId", o.screenshot_id}};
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
inline void from_json(nlohmann::json const& j, ModelsContentVersionResponse& o)
{
    if (j.contains("content") && !j.at("content").is_null())
        j.at("content").get_to(o.content);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ModelsContentVersionResponse const& o)
{
    j = nlohmann::json{
        {"content", o.content},
        {"id", o.id},
        {"updatedAt", o.updated_at},
        {"version", o.version}};
}
inline void from_json(nlohmann::json const& j, ModelsCreatorResponse& o)
{
    if (j.contains("creatorFollowState") && !j.at("creatorFollowState").is_null())
        j.at("creatorFollowState").get_to(o.creator_follow_state);
    if (j.contains("followCount") && !j.at("followCount").is_null())
        j.at("followCount").get_to(o.follow_count);
    if (j.contains("followingCount") && !j.at("followingCount").is_null())
        j.at("followingCount").get_to(o.following_count);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        j.at("parentNamespace").get_to(o.parent_namespace);
    if (j.contains("totalLikedContent") && !j.at("totalLikedContent").is_null())
        j.at("totalLikedContent").get_to(o.total_liked_content);
}
inline void to_json(nlohmann::json& j, ModelsCreatorResponse const& o)
{
    j = nlohmann::json{
        {"creatorFollowState", o.creator_follow_state},
        {"followCount", o.follow_count},
        {"followingCount", o.following_count},
        {"id", o.id},
        {"namespace", o.namespace_},
        {"parentNamespace", o.parent_namespace},
        {"totalLikedContent", o.total_liked_content}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedContentDownloaderResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedContentDownloaderResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedContentLikersResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedContentLikersResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedCreatorOverviewResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedCreatorOverviewResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedGetChannelResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedGetChannelResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedGetConfigsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedGetConfigsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedGetTagResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedGetTagResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedGetTypeResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedGetTypeResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedGroupResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedGroupResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateContentResponse& o)
{
    if (j.contains("channelId") && !j.at("channelId").is_null())
        j.at("channelId").get_to(o.channel_id);
    if (j.contains("contentStatus") && !j.at("contentStatus").is_null())
        j.at("contentStatus").get_to(o.content_status);
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("createdTime") && !j.at("createdTime").is_null())
        j.at("createdTime").get_to(o.created_time);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("fileLocation") && !j.at("fileLocation").is_null())
        j.at("fileLocation").get_to(o.file_location);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        j.at("isHidden").get_to(o.is_hidden);
    if (j.contains("isOfficial") && !j.at("isOfficial").is_null())
        j.at("isOfficial").get_to(o.is_official);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        j.at("parentNamespace").get_to(o.parent_namespace);
    if (j.contains("payloadURL") && !j.at("payloadURL").is_null())
        o.payload_url = j.at("payloadURL").get<std::vector<models::ModelsPayloadURL>>();
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        j.at("shareCode").get_to(o.share_code);
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
    if (j.contains("updatedTime") && !j.at("updatedTime").is_null())
        o.updated_time = j.at("updatedTime").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsCreateContentResponse const& o)
{
    j = nlohmann::json{
        {"channelId", o.channel_id},
        {"contentStatus", o.content_status},
        {"createdTime", o.created_time},
        {"fileLocation", o.file_location},
        {"id", o.id},
        {"isHidden", o.is_hidden},
        {"isOfficial", o.is_official},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"parentNamespace", o.parent_namespace},
        {"shareCode", o.share_code},
        {"tags", o.tags},
        {"userId", o.user_id}};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
    if (o.payload_url.has_value())
        j["payloadURL"] = o.payload_url.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
    if (o.updated_time.has_value())
        j["updatedTime"] = o.updated_time.value();
}
inline void from_json(nlohmann::json const& j, ModelsUpdateContentResponse& o)
{
    if (j.contains("channelId") && !j.at("channelId").is_null())
        j.at("channelId").get_to(o.channel_id);
    if (j.contains("contentStatus") && !j.at("contentStatus").is_null())
        j.at("contentStatus").get_to(o.content_status);
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("createdTime") && !j.at("createdTime").is_null())
        j.at("createdTime").get_to(o.created_time);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("fileLocation") && !j.at("fileLocation").is_null())
        j.at("fileLocation").get_to(o.file_location);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        j.at("isHidden").get_to(o.is_hidden);
    if (j.contains("isOfficial") && !j.at("isOfficial").is_null())
        j.at("isOfficial").get_to(o.is_official);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        j.at("parentNamespace").get_to(o.parent_namespace);
    if (j.contains("payloadURL") && !j.at("payloadURL").is_null())
        o.payload_url = j.at("payloadURL").get<std::vector<models::ModelsPayloadURL>>();
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        j.at("shareCode").get_to(o.share_code);
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
    if (j.contains("updatedTime") && !j.at("updatedTime").is_null())
        o.updated_time = j.at("updatedTime").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUpdateContentResponse const& o)
{
    j = nlohmann::json{
        {"channelId", o.channel_id},
        {"contentStatus", o.content_status},
        {"createdTime", o.created_time},
        {"fileLocation", o.file_location},
        {"id", o.id},
        {"isHidden", o.is_hidden},
        {"isOfficial", o.is_official},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"parentNamespace", o.parent_namespace},
        {"shareCode", o.share_code},
        {"tags", o.tags},
        {"userId", o.user_id}};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
    if (o.payload_url.has_value())
        j["payloadURL"] = o.payload_url.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
    if (o.updated_time.has_value())
        j["updatedTime"] = o.updated_time.value();
}
inline void from_json(nlohmann::json const& j, ModelsCreateContentResponseV1& o)
{
    if (j.contains("channelId") && !j.at("channelId").is_null())
        j.at("channelId").get_to(o.channel_id);
    if (j.contains("contentStatus") && !j.at("contentStatus").is_null())
        o.content_status = j.at("contentStatus").get<std::string>();
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("createdTime") && !j.at("createdTime").is_null())
        j.at("createdTime").get_to(o.created_time);
    if (j.contains("creatorName") && !j.at("creatorName").is_null())
        j.at("creatorName").get_to(o.creator_name);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        j.at("fileExtension").get_to(o.file_extension);
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        j.at("isHidden").get_to(o.is_hidden);
    if (j.contains("isOfficial") && !j.at("isOfficial").is_null())
        j.at("isOfficial").get_to(o.is_official);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("parentNamespace") && !j.at("parentNamespace").is_null())
        j.at("parentNamespace").get_to(o.parent_namespace);
    if (j.contains("payloadURL") && !j.at("payloadURL").is_null())
        o.payload_url = j.at("payloadURL").get<std::vector<models::ModelsPayloadURL>>();
    if (j.contains("preview") && !j.at("preview").is_null())
        j.at("preview").get_to(o.preview);
    if (j.contains("previewURL") && !j.at("previewURL").is_null())
        o.preview_url = j.at("previewURL").get<std::vector<models::ModelsPreviewURL>>();
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        j.at("shareCode").get_to(o.share_code);
    if (j.contains("subType") && !j.at("subType").is_null())
        j.at("subType").get_to(o.sub_type);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("updatedTime") && !j.at("updatedTime").is_null())
        j.at("updatedTime").get_to(o.updated_time);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsCreateContentResponseV1 const& o)
{
    j = nlohmann::json{
        {"channelId", o.channel_id},
        {"createdTime", o.created_time},
        {"creatorName", o.creator_name},
        {"fileExtension", o.file_extension},
        {"id", o.id},
        {"isHidden", o.is_hidden},
        {"isOfficial", o.is_official},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"parentNamespace", o.parent_namespace},
        {"preview", o.preview},
        {"shareCode", o.share_code},
        {"subType", o.sub_type},
        {"tags", o.tags},
        {"type", o.type},
        {"updatedTime", o.updated_time},
        {"userId", o.user_id}};
    if (o.content_status.has_value())
        j["contentStatus"] = o.content_status.value();
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.payload_url.has_value())
        j["payloadURL"] = o.payload_url.value();
    if (o.preview_url.has_value())
        j["previewURL"] = o.preview_url.value();
}
inline void from_json(nlohmann::json const& j, ModelsGetContentPreviewResponse& o)
{
    if (j.contains("preview") && !j.at("preview").is_null())
        j.at("preview").get_to(o.preview);
    if (j.contains("previewURL") && !j.at("previewURL").is_null())
        o.preview_url = j.at("previewURL").get<models::ModelsPreviewURL>();
}
inline void to_json(nlohmann::json& j, ModelsGetContentPreviewResponse const& o)
{
    j = nlohmann::json{
        {"preview", o.preview}};
    if (o.preview_url.has_value())
        j["previewURL"] = o.preview_url.value();
}
inline void from_json(nlohmann::json const& j, ModelsContentDownloadResponse& o)
{
    if (j.contains("channelId") && !j.at("channelId").is_null())
        j.at("channelId").get_to(o.channel_id);
    if (j.contains("createdTime") && !j.at("createdTime").is_null())
        j.at("createdTime").get_to(o.created_time);
    if (j.contains("creatorFollowState") && !j.at("creatorFollowState").is_null())
        j.at("creatorFollowState").get_to(o.creator_follow_state);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("downloadCount") && !j.at("downloadCount").is_null())
        j.at("downloadCount").get_to(o.download_count);
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("groups") && !j.at("groups").is_null())
        o.groups = j.at("groups").get<std::vector<std::string>>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        j.at("isHidden").get_to(o.is_hidden);
    if (j.contains("isOfficial") && !j.at("isOfficial").is_null())
        j.at("isOfficial").get_to(o.is_official);
    if (j.contains("likeCount") && !j.at("likeCount").is_null())
        j.at("likeCount").get_to(o.like_count);
    if (j.contains("likeState") && !j.at("likeState").is_null())
        o.like_state = j.at("likeState").get<models::ModelsLikeState>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("payloadURL") && !j.at("payloadURL").is_null())
        o.payload_url = j.at("payloadURL").get<std::vector<models::ModelsPayloadURL>>();
    if (j.contains("screenshots") && !j.at("screenshots").is_null())
        o.screenshots = j.at("screenshots").get<std::vector<models::ModelsScreenshotResponse>>();
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        j.at("shareCode").get_to(o.share_code);
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
    if (j.contains("updatedTime") && !j.at("updatedTime").is_null())
        o.updated_time = j.at("updatedTime").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsContentDownloadResponse const& o)
{
    j = nlohmann::json{
        {"channelId", o.channel_id},
        {"createdTime", o.created_time},
        {"creatorFollowState", o.creator_follow_state},
        {"downloadCount", o.download_count},
        {"id", o.id},
        {"isHidden", o.is_hidden},
        {"isOfficial", o.is_official},
        {"likeCount", o.like_count},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"shareCode", o.share_code},
        {"tags", o.tags},
        {"userId", o.user_id}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
    if (o.groups.has_value())
        j["groups"] = o.groups.value();
    if (o.like_state.has_value())
        j["likeState"] = o.like_state.value();
    if (o.payload_url.has_value())
        j["payloadURL"] = o.payload_url.value();
    if (o.screenshots.has_value())
        j["screenshots"] = o.screenshots.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
    if (o.updated_time.has_value())
        j["updatedTime"] = o.updated_time.value();
}
inline void from_json(nlohmann::json const& j, ModelsContentDownloadResponseV1& o)
{
    if (j.contains("channelId") && !j.at("channelId").is_null())
        j.at("channelId").get_to(o.channel_id);
    if (j.contains("createdTime") && !j.at("createdTime").is_null())
        j.at("createdTime").get_to(o.created_time);
    if (j.contains("creatorFollowState") && !j.at("creatorFollowState").is_null())
        j.at("creatorFollowState").get_to(o.creator_follow_state);
    if (j.contains("creatorName") && !j.at("creatorName").is_null())
        j.at("creatorName").get_to(o.creator_name);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("downloadCount") && !j.at("downloadCount").is_null())
        j.at("downloadCount").get_to(o.download_count);
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        j.at("fileExtension").get_to(o.file_extension);
    if (j.contains("groups") && !j.at("groups").is_null())
        o.groups = j.at("groups").get<std::vector<std::string>>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("isHidden") && !j.at("isHidden").is_null())
        j.at("isHidden").get_to(o.is_hidden);
    if (j.contains("isOfficial") && !j.at("isOfficial").is_null())
        j.at("isOfficial").get_to(o.is_official);
    if (j.contains("likeCount") && !j.at("likeCount").is_null())
        j.at("likeCount").get_to(o.like_count);
    if (j.contains("likeState") && !j.at("likeState").is_null())
        o.like_state = j.at("likeState").get<models::ModelsLikeState>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("payload") && !j.at("payload").is_null())
        o.payload = j.at("payload").get<std::string>();
    if (j.contains("payloadURL") && !j.at("payloadURL").is_null())
        o.payload_url = j.at("payloadURL").get<std::vector<models::ModelsPayloadURL>>();
    if (j.contains("previewURL") && !j.at("previewURL").is_null())
        o.preview_url = j.at("previewURL").get<std::vector<models::ModelsPreviewURL>>();
    if (j.contains("screenshots") && !j.at("screenshots").is_null())
        o.screenshots = j.at("screenshots").get<std::vector<models::ModelsScreenshotResponse>>();
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        j.at("shareCode").get_to(o.share_code);
    if (j.contains("subType") && !j.at("subType").is_null())
        j.at("subType").get_to(o.sub_type);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("updatedTime") && !j.at("updatedTime").is_null())
        j.at("updatedTime").get_to(o.updated_time);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsContentDownloadResponseV1 const& o)
{
    j = nlohmann::json{
        {"channelId", o.channel_id},
        {"createdTime", o.created_time},
        {"creatorFollowState", o.creator_follow_state},
        {"creatorName", o.creator_name},
        {"downloadCount", o.download_count},
        {"fileExtension", o.file_extension},
        {"id", o.id},
        {"isHidden", o.is_hidden},
        {"isOfficial", o.is_official},
        {"likeCount", o.like_count},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"shareCode", o.share_code},
        {"subType", o.sub_type},
        {"tags", o.tags},
        {"type", o.type},
        {"updatedTime", o.updated_time},
        {"userId", o.user_id}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.groups.has_value())
        j["groups"] = o.groups.value();
    if (o.like_state.has_value())
        j["likeState"] = o.like_state.value();
    if (o.payload.has_value())
        j["payload"] = o.payload.value();
    if (o.payload_url.has_value())
        j["payloadURL"] = o.payload_url.value();
    if (o.preview_url.has_value())
        j["previewURL"] = o.preview_url.value();
    if (o.screenshots.has_value())
        j["screenshots"] = o.screenshots.value();
}
inline void from_json(nlohmann::json const& j, ModelsCreateScreenshotResponse& o)
{
    if (j.contains("screenshots") && !j.at("screenshots").is_null())
        j.at("screenshots").get_to(o.screenshots);
}
inline void to_json(nlohmann::json& j, ModelsCreateScreenshotResponse const& o)
{
    j = nlohmann::json{
        {"screenshots", o.screenshots}};
}
inline void from_json(nlohmann::json const& j, ModelsStagingContentResponse& o)
{
    if (j.contains("channelId") && !j.at("channelId").is_null())
        j.at("channelId").get_to(o.channel_id);
    if (j.contains("createdTime") && !j.at("createdTime").is_null())
        j.at("createdTime").get_to(o.created_time);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("id") && !j.at("id").is_null())
        j.at("id").get_to(o.id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("note") && !j.at("note").is_null())
        o.note = j.at("note").get<std::string>();
    if (j.contains("payloadURL") && !j.at("payloadURL").is_null())
        o.payload_url = j.at("payloadURL").get<std::string>();
    if (j.contains("screenshots") && !j.at("screenshots").is_null())
        o.screenshots = j.at("screenshots").get<std::vector<models::ModelsScreenshotResponse>>();
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("subType") && !j.at("subType").is_null())
        o.sub_type = j.at("subType").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        o.type = j.at("type").get<std::string>();
    if (j.contains("updatedTime") && !j.at("updatedTime").is_null())
        o.updated_time = j.at("updatedTime").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsStagingContentResponse const& o)
{
    j = nlohmann::json{
        {"channelId", o.channel_id},
        {"createdTime", o.created_time},
        {"id", o.id},
        {"name", o.name},
        {"namespace", o.namespace_},
        {"status", o.status},
        {"tags", o.tags},
        {"userId", o.user_id}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
    if (o.note.has_value())
        j["note"] = o.note.value();
    if (o.payload_url.has_value())
        j["payloadURL"] = o.payload_url.value();
    if (o.screenshots.has_value())
        j["screenshots"] = o.screenshots.value();
    if (o.sub_type.has_value())
        j["subType"] = o.sub_type.value();
    if (o.type.has_value())
        j["type"] = o.type.value();
    if (o.updated_time.has_value())
        j["updatedTime"] = o.updated_time.value();
}
inline void from_json(nlohmann::json const& j, ModelsCreateScreenshotRequest& o)
{
    if (j.contains("screenshots") && !j.at("screenshots").is_null())
        j.at("screenshots").get_to(o.screenshots);
}
inline void to_json(nlohmann::json& j, ModelsCreateScreenshotRequest const& o)
{
    j = nlohmann::json{
        {"screenshots", o.screenshots}};
}
inline void from_json(nlohmann::json const& j, ModelsAdminUpdateContentRequestV1& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        j.at("contentType").get_to(o.content_type);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        j.at("fileExtension").get_to(o.file_extension);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("payload") && !j.at("payload").is_null())
        j.at("payload").get_to(o.payload);
    if (j.contains("preview") && !j.at("preview").is_null())
        j.at("preview").get_to(o.preview);
    if (j.contains("previewMetadata") && !j.at("previewMetadata").is_null())
        o.preview_metadata = j.at("previewMetadata").get<models::ModelsPreviewMetadata>();
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        o.share_code = j.at("shareCode").get<std::string>();
    if (j.contains("subType") && !j.at("subType").is_null())
        j.at("subType").get_to(o.sub_type);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("updateContentFile") && !j.at("updateContentFile").is_null())
        j.at("updateContentFile").get_to(o.update_content_file);
}
inline void to_json(nlohmann::json& j, ModelsAdminUpdateContentRequestV1 const& o)
{
    j = nlohmann::json{
        {"contentType", o.content_type},
        {"fileExtension", o.file_extension},
        {"name", o.name},
        {"payload", o.payload},
        {"preview", o.preview},
        {"subType", o.sub_type},
        {"tags", o.tags},
        {"type", o.type},
        {"updateContentFile", o.update_content_file}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.preview_metadata.has_value())
        j["previewMetadata"] = o.preview_metadata.value();
    if (o.share_code.has_value())
        j["shareCode"] = o.share_code.value();
}
inline void from_json(nlohmann::json const& j, ModelsCreateContentRequestS3& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("preview") && !j.at("preview").is_null())
        j.at("preview").get_to(o.preview);
    if (j.contains("previewMetadata") && !j.at("previewMetadata").is_null())
        o.preview_metadata = j.at("previewMetadata").get<models::ModelsPreviewMetadata>();
    if (j.contains("shareCode") && !j.at("shareCode").is_null())
        o.share_code = j.at("shareCode").get<std::string>();
    if (j.contains("subType") && !j.at("subType").is_null())
        j.at("subType").get_to(o.sub_type);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelsCreateContentRequestS3 const& o)
{
    j = nlohmann::json{
        {"name", o.name},
        {"preview", o.preview},
        {"subType", o.sub_type},
        {"tags", o.tags},
        {"type", o.type}};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
    if (o.preview_metadata.has_value())
        j["previewMetadata"] = o.preview_metadata.value();
    if (o.share_code.has_value())
        j["shareCode"] = o.share_code.value();
}
inline void from_json(nlohmann::json const& j, ModelsPublicCreateContentRequestS3& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        o.content_type = j.at("contentType").get<std::string>();
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        o.file_extension = j.at("fileExtension").get<std::string>();
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("preview") && !j.at("preview").is_null())
        j.at("preview").get_to(o.preview);
    if (j.contains("previewMetadata") && !j.at("previewMetadata").is_null())
        o.preview_metadata = j.at("previewMetadata").get<models::ModelsPreviewMetadata>();
    if (j.contains("subType") && !j.at("subType").is_null())
        j.at("subType").get_to(o.sub_type);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
}
inline void to_json(nlohmann::json& j, ModelsPublicCreateContentRequestS3 const& o)
{
    j = nlohmann::json{
        {"name", o.name},
        {"preview", o.preview},
        {"subType", o.sub_type},
        {"tags", o.tags},
        {"type", o.type}};
    if (o.content_type.has_value())
        j["contentType"] = o.content_type.value();
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.file_extension.has_value())
        j["fileExtension"] = o.file_extension.value();
    if (o.preview_metadata.has_value())
        j["previewMetadata"] = o.preview_metadata.value();
}
inline void from_json(nlohmann::json const& j, ModelsUpdateContentRequestV1& o)
{
    if (j.contains("contentType") && !j.at("contentType").is_null())
        j.at("contentType").get_to(o.content_type);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        o.custom_attributes = j.at("customAttributes").get<std::map<std::string, nlohmann::json>>();
    if (j.contains("fileExtension") && !j.at("fileExtension").is_null())
        j.at("fileExtension").get_to(o.file_extension);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("payload") && !j.at("payload").is_null())
        j.at("payload").get_to(o.payload);
    if (j.contains("preview") && !j.at("preview").is_null())
        j.at("preview").get_to(o.preview);
    if (j.contains("previewMetadata") && !j.at("previewMetadata").is_null())
        o.preview_metadata = j.at("previewMetadata").get<models::ModelsPreviewMetadata>();
    if (j.contains("subType") && !j.at("subType").is_null())
        j.at("subType").get_to(o.sub_type);
    if (j.contains("tags") && !j.at("tags").is_null())
        j.at("tags").get_to(o.tags);
    if (j.contains("type") && !j.at("type").is_null())
        j.at("type").get_to(o.type);
    if (j.contains("updateContentFile") && !j.at("updateContentFile").is_null())
        j.at("updateContentFile").get_to(o.update_content_file);
}
inline void to_json(nlohmann::json& j, ModelsUpdateContentRequestV1 const& o)
{
    j = nlohmann::json{
        {"contentType", o.content_type},
        {"fileExtension", o.file_extension},
        {"name", o.name},
        {"payload", o.payload},
        {"preview", o.preview},
        {"subType", o.sub_type},
        {"tags", o.tags},
        {"type", o.type},
        {"updateContentFile", o.update_content_file}};
    if (o.custom_attributes.has_value())
        j["customAttributes"] = o.custom_attributes.value();
    if (o.preview_metadata.has_value())
        j["previewMetadata"] = o.preview_metadata.value();
}
inline void from_json(nlohmann::json const& j, ModelsUpdateScreenshotRequest& o)
{
    if (j.contains("screenshots") && !j.at("screenshots").is_null())
        j.at("screenshots").get_to(o.screenshots);
}
inline void to_json(nlohmann::json& j, ModelsUpdateScreenshotRequest const& o)
{
    j = nlohmann::json{
        {"screenshots", o.screenshots}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateScreenshotResponse& o)
{
    if (j.contains("screenshots") && !j.at("screenshots").is_null())
        j.at("screenshots").get_to(o.screenshots);
}
inline void to_json(nlohmann::json& j, ModelsUpdateScreenshotResponse const& o)
{
    j = nlohmann::json{
        {"screenshots", o.screenshots}};
}
inline void from_json(nlohmann::json const& j, ModelsListContentVersionsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsListContentVersionsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedContentDownloadResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedContentDownloadResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedContentDownloadResponseV1& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedContentDownloadResponseV1 const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsPaginatedListStagingContentResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsPaginatedListStagingContentResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}

} // namespace accelbyte::ugc::models

#endif // !ACCELBYTE_UGC_MODELS_H_