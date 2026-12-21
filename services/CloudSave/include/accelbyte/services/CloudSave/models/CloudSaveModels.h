// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CLOUD_SAVE_MODELS_H_
#define ACCELBYTE_CLOUD_SAVE_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::cloud_save::models {

using ModelsAdminGameRecordRequest = nlohmann::json;
/// Admin OCC write data for player records. Includes the new record value and the `updatedAt` precondition for concurrency control.
struct ModelsAdminPlayerConcurrentRecordRequest {
    /// Tagging for admin player record
    std::optional<std::vector<std::string>> tags;
    /// Precondition for concurrent request, updatedAt should be the same as record's updatedAt
    std::string updated_at;
    /// Admin player record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Player record key and owner user ID.
struct ModelsAdminPlayerRecordKeyInfo {
    /// Unique key identifying the player record.
    std::string key;
    /// User ID who owns the record
    std::string user_id;
};
using ModelsAdminPlayerRecordRequest = nlohmann::json;
/// Admin player record details including metadata and record value.
struct ModelsAdminPlayerRecordResponse {
    /// Timestamp of record creation. Format: ISO 8601.
    std::string created_at;
    /// Admin player record identifier
    std::string key;
    /// Namespace of the game
    std::string namespace_;
    /// Tagging for admin player record
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the record was last updated. Format: ISO 8601.
    std::string updated_at;
    /// User ID who owns the record
    std::string user_id;
    /// Admin player record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Configuration for an APP-type extend plugin.
struct ModelsAppConfig {
    /// Extend app name
    std::string app_name;
};
/// Binary record metadata including the presigned download URL, file location, and version.
struct ModelsBinaryInfoResponse {
    /// MIME content type for the binary file (e.g., `application/octet-stream`, `image/png`).
    std::string content_type;
    /// Timestamp of record creation. Format: ISO 8601.
    std::string created_at;
    /// File location of the binary record
    std::string file_location;
    /// Timestamp when the record was last updated. Format: ISO 8601.
    std::string updated_at;
    /// URL for accessing the binary record
    std::optional<std::string> url;
    /// Version of the binary file
    int32_t version;
};
/// Request body for updating binary record metadata after upload.
struct ModelsBinaryRecordRequest {
    /// MIME content type for the binary file (e.g., `application/octet-stream`, `image/png`).
    std::string content_type;
    /// File location of the binary record
    std::string file_location;
};
/// Bulk fetch request for admin game records.
struct ModelsBulkGetAdminGameRecordRequest {
    /// Record keys to retrieve.
    std::vector<std::string> keys;
};
/// Bulk fetch request for admin player records.
struct ModelsBulkGetAdminPlayerRecordRequest {
    /// Record keys to retrieve.
    std::vector<std::string> keys;
};
/// Bulk fetch request for game records.
struct ModelsBulkGetGameRecordRequest {
    /// Record keys to retrieve.
    std::vector<std::string> keys;
};
/// Bulk fetch request for player records.
struct ModelsBulkGetPlayerRecordsRequest {
    /// Record keys to retrieve.
    std::vector<std::string> keys;
};
/// Player record update detail for a bulk-by-key operation, containing the user ID and new record value.
struct ModelsBulkUpdatePlayerRecordByKeyRequestDetail {
    /// User ID who owns the record, should follow UUID version 4 without hyphen format
    std::string user_id;
    /// Player record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Result of a single player record update in a bulk-by-key operation.
struct ModelsBulkUpdatePlayerRecordByKeyResponse {
    /// Detail if the update operation failed
    std::map<std::string, nlohmann::json> detail;
    /// Success state of the update operation
    bool success;
    /// User ID who owns the record
    std::string user_id;
};
/// Player record update detail for a bulk operation, containing the record key and new value.
struct ModelsBulkUpdatePlayerRecordRequestDetail {
    /// Player record identifier
    std::string key;
    /// Player record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Result of a single player record update in a bulk operation.
struct ModelsBulkUpdatePlayerRecordResponse {
    /// Detail if the update operation failed
    std::map<std::string, nlohmann::json> detail;
    /// Player record identifier
    std::string key;
    /// Success state of the update operation
    bool success;
};
/// Bulk request containing a list of user IDs.
struct ModelsBulkUserIDsRequest {
    /// User IDs who own the record
    std::vector<std::string> user_ids;
};
/// OCC write data containing the new record value and the `updatedAt` precondition.
struct ModelsConcurrentRecordRequest {
    /// Precondition for concurrent request, updatedAt should be the same as record's updatedAt
    std::string updated_at;
    /// Record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Configuration for a CUSTOM-type extend plugin using a gRPC connection.
struct ModelsCustomConfig {
    /// Address of the gRPC server to call (host:port).
    std::string grpc_address;
};
/// Flags controlling which CloudSave record lifecycle hooks are active for custom validation via the extend plugin.
struct ModelsCustomFunction {
    /// Enable/disable after bulk read game binary record custom validation
    bool after_bulk_read_game_binary_record;
    /// Enable/disable after bulk read game record custom validation
    bool after_bulk_read_game_record;
    /// Enable/disable after bulk read player binary record custom validation
    bool after_bulk_read_player_binary_record;
    /// Enable/disable after bulk read player record custom validation
    bool after_bulk_read_player_record;
    /// Enable/disable after read game binary record custom validation
    bool after_read_game_binary_record;
    /// Enable/disable after read game record custom validation
    bool after_read_game_record;
    /// Enable/disable after read player binary record custom validation
    bool after_read_player_binary_record;
    /// Enable/disable after read player record custom validation
    bool after_read_player_record;
    /// Enable/disable before write admin game record custom validation
    bool before_write_admin_game_record;
    /// Enable/disable before write admin player record custom validation
    bool before_write_admin_player_record;
    /// Enable/disable before write game binary record custom validation
    bool before_write_game_binary_record;
    /// Enable/disable before write game record custom validation
    bool before_write_game_record;
    /// Enable/disable before write player binary record custom validation
    bool before_write_player_binary_record;
    /// Enable/disable before write player record custom validation
    bool before_write_player_record;
};
using ModelsGameRecordRequest = nlohmann::json;
/// Game record details including metadata and record value.
struct ModelsGameRecordResponse {
    /// Timestamp of record creation. Format: ISO 8601.
    std::string created_at;
    /// Game record identifier
    std::string key;
    /// Namespace of the game
    std::string namespace_;
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::optional<std::string> set_by;
    /// Tagging for game record
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the record was last updated. Format: ISO 8601.
    std::string updated_at;
    /// Game record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Pagination cursor links for navigating a paginated result set.
struct ModelsPagination {
    /// URL of the first page.
    std::string first;
    /// URL of the last page.
    std::string last;
    /// URL of the next page. Empty when on the last page.
    std::string next;
    /// URL of the previous page. Empty when on the first page.
    std::string previous;
};
/// Request body for creating a new player binary record.
struct ModelsPlayerBinaryRecordCreate {
    /// File extension identifying the binary format (e.g., `png`, `json`, `bin`).
    std::string file_type;
    /// Whether the record is publicly readable by other users. Defaults to `false`.
    std::optional<bool> is_public;
    /// Player binary record identifier
    std::string key;
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::string set_by;
};
/// Request body for updating the public visibility of a player binary record.
struct ModelsPlayerBinaryRecordMetadataPublicRequest {
    /// Whether the record is publicly readable by other users.
    std::optional<bool> is_public;
};
/// Request body for updating player binary record metadata.
struct ModelsPlayerBinaryRecordMetadataRequest {
    /// Whether the record is publicly readable by other users.
    std::optional<bool> is_public;
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::optional<std::string> set_by;
    /// Tagging for player binary record
    std::optional<std::vector<std::string>> tags;
};
/// Response returned after a successful OCC player record update, containing the new `updatedAt` timestamp.
struct ModelsPlayerRecordConcurrentUpdateResponse {
    /// Precondition for concurrent request, required for making the concurrent request
    std::string updated_at;
};
/// Player record key and owner user ID.
struct ModelsPlayerRecordKeyInfo {
    /// Player record identifier
    std::string key;
    /// User ID who owns the record
    std::string user_id;
};
using ModelsPlayerRecordRequest = nlohmann::json;
/// Player record details including metadata and record value.
struct ModelsPlayerRecordResponse {
    /// Timestamp of record creation. Format: ISO 8601.
    std::string created_at;
    /// Whether the record is publicly readable by other users.
    bool is_public;
    /// Player record identifier
    std::string key;
    /// Namespace of the game
    std::string namespace_;
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::optional<std::string> set_by;
    /// Tagging for the player record
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the record was last updated. Format: ISO 8601.
    std::string updated_at;
    /// User ID who owns the record
    std::string user_id;
    /// Player record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Player record size information including current usage and remaining capacity.
struct ModelsPlayerRecordSizeResponse {
    /// Player record current size
    int64_t current_size;
    /// Player record identifier
    std::string key;
    /// Namespace of the game
    std::string namespace_;
    /// Player record remaining size
    int64_t remaining_size;
    /// User ID who owns the record
    std::string user_id;
};
/// Request body for creating a new public game binary record.
struct ModelsPublicGameBinaryRecordCreate {
    /// File extension identifying the binary format (e.g., `png`, `json`, `bin`).
    std::string file_type;
    /// Game binary record identifier
    std::string key;
};
/// Request body for creating a new public player binary record.
struct ModelsPublicPlayerBinaryRecordCreate {
    /// File extension identifying the binary format (e.g., `png`, `json`, `bin`).
    std::string file_type;
    /// Whether the record is publicly readable by other users. Defaults to `false`.
    std::optional<bool> is_public;
    /// Player binary record identifier
    std::string key;
};
/// Standard error response containing an error code and human-readable message.
struct ModelsResponseError {
    /// AccelByte error code identifying the error type.
    int32_t error_code;
    /// Human-readable description of the error.
    std::string error_message;
};
/// Time-to-live configuration controlling record expiry behavior.
struct ModelsTTLConfigDTO {
    /// Action taken when the record expires. Valid values: DELETE.
    std::string action;
    /// Timestamp when the record expires. Format: RFC 3339 (ISO 8601).
    std::string expires_at;
};
/// Tag entry with its creation timestamp.
struct ModelsTagInfo {
    /// Timestamp of tag creation. Format: ISO 8601.
    std::string created_at;
    /// The tag label string applied to categorise records.
    std::string tag;
};
/// Request body for creating a record tag.
struct ModelsTagRequest {
    /// Tag value to create.
    std::string tag;
};
/// Request body for initiating a binary record upload.
struct ModelsUploadBinaryRecordRequest {
    /// File extension identifying the binary format (e.g., `png`, `json`, `bin`).
    std::string file_type;
};
/// Response after initiating a binary record upload, containing the presigned upload URL.
struct ModelsUploadBinaryRecordResponse {
    /// MIME type for the upload request (e.g., `application/octet-stream`, `image/png`).
    std::string content_type;
    /// File location of the binary record
    std::string file_location;
    /// URL for accessing the binary record
    std::string url;
    /// Version of the binary file
    int32_t version;
};
/// User ID and their corresponding record keys for a bulk operation.
struct ModelsUserKeyRequest {
    /// Record keys to retrieve for this user.
    std::vector<std::string> keys;
    /// User ID who owns the record
    std::string user_id;
};
/// Bulk response containing admin player records.
struct ModelsBulkGetAdminPlayerRecordResponse {
    /// List of admin player records.
    std::vector<models::ModelsAdminPlayerRecordResponse> data;
};
/// Game binary record details including binary info and metadata.
struct ModelsGameBinaryRecordResponse {
    std::optional<models::ModelsBinaryInfoResponse> binary_info;
    /// Timestamp of record creation. Format: ISO 8601.
    std::string created_at;
    /// Unique key identifying the game binary record.
    std::string key;
    /// Namespace of the game
    std::string namespace_;
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::optional<std::string> set_by;
    /// Tagging for game binary record
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the record was last updated. Format: ISO 8601.
    std::string updated_at;
};
/// Player binary record details including binary info and metadata.
struct ModelsPlayerBinaryRecordResponse {
    std::optional<models::ModelsBinaryInfoResponse> binary_info;
    /// Timestamp of record creation. Format: ISO 8601.
    std::string created_at;
    /// Whether the record is publicly readable by other users.
    bool is_public;
    /// Player binary record identifier
    std::string key;
    /// Namespace of the game
    std::string namespace_;
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::optional<std::string> set_by;
    /// Tagging for player binary record
    std::optional<std::vector<std::string>> tags;
    /// Timestamp when the record was last updated. Format: ISO 8601.
    std::string updated_at;
    /// User ID who owns the binary record
    std::string user_id;
};
/// Bulk player record update request keyed by record key, containing a list of user-value pairs.
struct ModelsBulkUpdatePlayerRecordsByKeyRequest {
    /// List of player record update entries.
    std::vector<models::ModelsBulkUpdatePlayerRecordByKeyRequestDetail> data;
};
/// Bulk player record update request containing a list of key-value pairs to update.
struct ModelsBulkUpdatePlayerRecordsRequest {
    /// List of player record update entries.
    std::vector<models::ModelsBulkUpdatePlayerRecordRequestDetail> data;
};
/// Request body for configuring the CloudSave extend plugin.
struct ModelsPluginRequest {
    /// Config for APP extend type
    std::optional<models::ModelsAppConfig> app_config;
    /// Config for CUSTOM extend type
    std::optional<models::ModelsCustomConfig> custom_config;
    /// Custom validation hooks available for extension.
    models::ModelsCustomFunction custom_function;
    /// Plugin extend type
    std::string extend_type;
};
/// Current configuration of the CloudSave extend plugin.
struct ModelsPluginResponse {
    /// Config for APP extend type
    std::optional<models::ModelsAppConfig> app_config;
    /// Config for CUSTOM extend type
    std::optional<models::ModelsCustomConfig> custom_config;
    /// Custom validation hooks available for extension.
    models::ModelsCustomFunction custom_function;
    /// Plugin extend type
    std::string extend_type;
    /// Namespace of the game
    std::string namespace_;
};
/// Bulk response containing game records.
struct ModelsBulkGetGameRecordResponse {
    /// List of game records.
    std::vector<models::ModelsGameRecordResponse> data;
};
/// Paginated list of admin game record keys.
struct ModelsListAdminGameRecordKeysResponse {
    /// List of record key entries.
    std::vector<std::string> data;
    models::ModelsPagination paging;
};
/// Paginated list of admin player record keys.
struct ModelsListAdminPlayerRecordKeysResponse {
    /// List of player record key entries.
    std::vector<models::ModelsAdminPlayerRecordKeyInfo> data;
    models::ModelsPagination paging;
};
/// Paginated list of game record keys.
struct ModelsListGameRecordKeysResponse {
    /// List of record key entries.
    std::vector<std::string> data;
    models::ModelsPagination paging;
};
/// Paginated list of player record keys.
struct ModelsListPlayerRecordKeysResponse {
    /// List of player record key entries.
    std::vector<models::ModelsPlayerRecordKeyInfo> data;
    models::ModelsPagination paging;
};
/// Bulk response containing player records.
struct ModelsBulkGetPlayerRecordResponse {
    /// List of player records.
    std::vector<models::ModelsPlayerRecordResponse> data;
};
/// Bulk response containing player record sizes.
struct ModelsBulkGetPlayerRecordSizeResponse {
    /// List of player record size entries.
    std::vector<models::ModelsPlayerRecordSizeResponse> data;
};
/// Admin OCC write data. Includes the new record value, the `updatedAt` precondition for concurrency control, and optional record configuration.
struct ModelsAdminConcurrentRecordRequest {
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::string set_by;
    /// Tagging for the record
    std::optional<std::vector<std::string>> tags;
    /// TTL configuration for the game record
    std::optional<models::ModelsTTLConfigDTO> ttl_config;
    /// Precondition for concurrent request, updatedAt should be the same as record's updatedAt
    std::string updated_at;
    /// Record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Admin OCC write data for game records. Includes the new record value, the `updatedAt` precondition for concurrency control, and optional tags and TTL configuration.
struct ModelsAdminGameConcurrentRecordRequest {
    /// Tagging for admin game record
    std::optional<std::vector<std::string>> tags;
    /// TTL configuration for the admin game record
    std::optional<models::ModelsTTLConfigDTO> ttl_config;
    /// Precondition for concurrent request, updatedAt should be the same as record's updatedAt
    std::string updated_at;
    /// Admin game record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Admin game record details including metadata and record value.
struct ModelsAdminGameRecordResponse {
    /// Timestamp of record creation. Format: ISO 8601.
    std::string created_at;
    /// Admin game record identifier
    std::string key;
    /// Namespace of the game
    std::string namespace_;
    /// Tagging for admin game record
    std::optional<std::vector<std::string>> tags;
    /// TTL configuration for the admin record
    std::optional<models::ModelsTTLConfigDTO> ttl_config;
    /// Timestamp when the record was last updated. Format: ISO 8601.
    std::string updated_at;
    /// Admin game record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Admin view of a game binary record including metadata, binary info, and TTL configuration.
struct ModelsGameBinaryRecordAdminResponse {
    std::optional<models::ModelsBinaryInfoResponse> binary_info;
    /// Timestamp of record creation. Format: ISO 8601.
    std::string created_at;
    /// Unique key identifying the game binary record.
    std::string key;
    /// Namespace of the game
    std::string namespace_;
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::optional<std::string> set_by;
    /// Tagging for game binary record
    std::optional<std::vector<std::string>> tags;
    /// TTL configuration for the game record
    std::optional<models::ModelsTTLConfigDTO> ttl_config;
    /// Timestamp when the record was last updated. Format: ISO 8601.
    std::string updated_at;
};
/// Request body for creating a new game binary record.
struct ModelsGameBinaryRecordCreate {
    /// File extension identifying the binary format (e.g., `png`, `json`, `bin`).
    std::string file_type;
    /// Game binary record identifier
    std::string key;
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::string set_by;
    /// TTL configuration for the game record
    std::optional<models::ModelsTTLConfigDTO> ttl_config;
};
/// Request body for updating game binary record metadata.
struct ModelsGameBinaryRecordMetadataRequest {
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::string set_by;
    /// Tagging for game binary record
    std::optional<std::vector<std::string>> tags;
    /// TTL configuration for the game record
    std::optional<models::ModelsTTLConfigDTO> ttl_config;
};
/// Admin view of a game record including metadata, value, and TTL configuration.
struct ModelsGameRecordAdminResponse {
    /// Timestamp of record creation. Format: ISO 8601.
    std::string created_at;
    /// Game record identifier
    std::string key;
    /// Namespace of the game
    std::string namespace_;
    /// Specifies which party can update the record. Valid values: CLIENT, SERVER.
    std::optional<std::string> set_by;
    /// Tagging for game record
    std::optional<std::vector<std::string>> tags;
    /// TTL configuration for the game record
    std::optional<models::ModelsTTLConfigDTO> ttl_config;
    /// Timestamp when the record was last updated. Format: ISO 8601.
    std::string updated_at;
    /// Game record data, should be in valid json format
    std::map<std::string, nlohmann::json> value;
};
/// Paginated list of record tags.
struct ModelsListTagsResponse {
    /// List of tag entries.
    std::vector<models::ModelsTagInfo> data;
    models::ModelsPagination paging;
};
/// Bulk request containing user IDs and their corresponding record keys.
struct ModelsBulkUserKeyRequest {
    /// List of user ID and record key pairs.
    std::vector<models::ModelsUserKeyRequest> data;
};
/// Bulk response containing game binary records.
struct ModelsBulkGetGameBinaryRecordResponse {
    /// List of game binary records.
    std::vector<models::ModelsGameBinaryRecordResponse> data;
};
/// Paginated list of game binary records.
struct ModelsListGameBinaryRecordsResponse {
    /// List of game binary record entries.
    std::vector<models::ModelsGameBinaryRecordResponse> data;
    models::ModelsPagination paging;
};
/// Bulk response containing player binary records.
struct ModelsBulkGetPlayerBinaryRecordResponse {
    /// List of player binary records.
    std::vector<models::ModelsPlayerBinaryRecordResponse> data;
};
/// Paginated list of player binary records.
struct ModelsListPlayerBinaryRecordsResponse {
    /// List of player binary record entries.
    std::vector<models::ModelsPlayerBinaryRecordResponse> data;
    models::ModelsPagination paging;
};
/// Bulk response containing admin game records.
struct ModelsBulkGetAdminGameRecordResponse {
    /// List of admin game records.
    std::vector<models::ModelsAdminGameRecordResponse> data;
};
/// Paginated list of game binary records (admin view).
struct ModelsListGameBinaryRecordsAdminResponse {
    /// List of game binary record entries.
    std::vector<models::ModelsGameBinaryRecordAdminResponse> data;
    models::ModelsPagination paging;
};

inline void from_json(nlohmann::json const& j, ModelsAdminPlayerConcurrentRecordRequest& o)
{
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsAdminPlayerConcurrentRecordRequest const& o)
{
    j = nlohmann::json{
        {"updatedAt", o.updated_at},
        {"value", o.value}};
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelsAdminPlayerRecordKeyInfo& o)
{
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsAdminPlayerRecordKeyInfo const& o)
{
    j = nlohmann::json{
        {"key", o.key},
        {"user_id", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsAdminPlayerRecordResponse& o)
{
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsAdminPlayerRecordResponse const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"key", o.key},
        {"namespace", o.namespace_},
        {"updated_at", o.updated_at},
        {"user_id", o.user_id},
        {"value", o.value}};
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelsAppConfig& o)
{
    if (j.contains("appName") && !j.at("appName").is_null())
        j.at("appName").get_to(o.app_name);
}
inline void to_json(nlohmann::json& j, ModelsAppConfig const& o)
{
    j = nlohmann::json{
        {"appName", o.app_name}};
}
inline void from_json(nlohmann::json const& j, ModelsBinaryInfoResponse& o)
{
    if (j.contains("content_type") && !j.at("content_type").is_null())
        j.at("content_type").get_to(o.content_type);
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("file_location") && !j.at("file_location").is_null())
        j.at("file_location").get_to(o.file_location);
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
    if (j.contains("url") && !j.at("url").is_null())
        o.url = j.at("url").get<std::string>();
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ModelsBinaryInfoResponse const& o)
{
    j = nlohmann::json{
        {"content_type", o.content_type},
        {"created_at", o.created_at},
        {"file_location", o.file_location},
        {"updated_at", o.updated_at},
        {"version", o.version}};
    if (o.url.has_value())
        j["url"] = o.url.value();
}
inline void from_json(nlohmann::json const& j, ModelsBinaryRecordRequest& o)
{
    if (j.contains("content_type") && !j.at("content_type").is_null())
        j.at("content_type").get_to(o.content_type);
    if (j.contains("file_location") && !j.at("file_location").is_null())
        j.at("file_location").get_to(o.file_location);
}
inline void to_json(nlohmann::json& j, ModelsBinaryRecordRequest const& o)
{
    j = nlohmann::json{
        {"content_type", o.content_type},
        {"file_location", o.file_location}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetAdminGameRecordRequest& o)
{
    if (j.contains("keys") && !j.at("keys").is_null())
        j.at("keys").get_to(o.keys);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetAdminGameRecordRequest const& o)
{
    j = nlohmann::json{
        {"keys", o.keys}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetAdminPlayerRecordRequest& o)
{
    if (j.contains("keys") && !j.at("keys").is_null())
        j.at("keys").get_to(o.keys);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetAdminPlayerRecordRequest const& o)
{
    j = nlohmann::json{
        {"keys", o.keys}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetGameRecordRequest& o)
{
    if (j.contains("keys") && !j.at("keys").is_null())
        j.at("keys").get_to(o.keys);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetGameRecordRequest const& o)
{
    j = nlohmann::json{
        {"keys", o.keys}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetPlayerRecordsRequest& o)
{
    if (j.contains("keys") && !j.at("keys").is_null())
        j.at("keys").get_to(o.keys);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetPlayerRecordsRequest const& o)
{
    j = nlohmann::json{
        {"keys", o.keys}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUpdatePlayerRecordByKeyRequestDetail& o)
{
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsBulkUpdatePlayerRecordByKeyRequestDetail const& o)
{
    j = nlohmann::json{
        {"user_id", o.user_id},
        {"value", o.value}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUpdatePlayerRecordByKeyResponse& o)
{
    if (j.contains("detail") && !j.at("detail").is_null())
        j.at("detail").get_to(o.detail);
    if (j.contains("success") && !j.at("success").is_null())
        j.at("success").get_to(o.success);
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsBulkUpdatePlayerRecordByKeyResponse const& o)
{
    j = nlohmann::json{
        {"detail", o.detail},
        {"success", o.success},
        {"user_id", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUpdatePlayerRecordRequestDetail& o)
{
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsBulkUpdatePlayerRecordRequestDetail const& o)
{
    j = nlohmann::json{
        {"key", o.key},
        {"value", o.value}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUpdatePlayerRecordResponse& o)
{
    if (j.contains("detail") && !j.at("detail").is_null())
        j.at("detail").get_to(o.detail);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("success") && !j.at("success").is_null())
        j.at("success").get_to(o.success);
}
inline void to_json(nlohmann::json& j, ModelsBulkUpdatePlayerRecordResponse const& o)
{
    j = nlohmann::json{
        {"detail", o.detail},
        {"key", o.key},
        {"success", o.success}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUserIDsRequest& o)
{
    if (j.contains("userIds") && !j.at("userIds").is_null())
        j.at("userIds").get_to(o.user_ids);
}
inline void to_json(nlohmann::json& j, ModelsBulkUserIDsRequest const& o)
{
    j = nlohmann::json{
        {"userIds", o.user_ids}};
}
inline void from_json(nlohmann::json const& j, ModelsConcurrentRecordRequest& o)
{
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsConcurrentRecordRequest const& o)
{
    j = nlohmann::json{
        {"updatedAt", o.updated_at},
        {"value", o.value}};
}
inline void from_json(nlohmann::json const& j, ModelsCustomConfig& o)
{
    if (j.contains("GRPCAddress") && !j.at("GRPCAddress").is_null())
        j.at("GRPCAddress").get_to(o.grpc_address);
}
inline void to_json(nlohmann::json& j, ModelsCustomConfig const& o)
{
    j = nlohmann::json{
        {"GRPCAddress", o.grpc_address}};
}
inline void from_json(nlohmann::json const& j, ModelsCustomFunction& o)
{
    if (j.contains("afterBulkReadGameBinaryRecord") && !j.at("afterBulkReadGameBinaryRecord").is_null())
        j.at("afterBulkReadGameBinaryRecord").get_to(o.after_bulk_read_game_binary_record);
    if (j.contains("afterBulkReadGameRecord") && !j.at("afterBulkReadGameRecord").is_null())
        j.at("afterBulkReadGameRecord").get_to(o.after_bulk_read_game_record);
    if (j.contains("afterBulkReadPlayerBinaryRecord") && !j.at("afterBulkReadPlayerBinaryRecord").is_null())
        j.at("afterBulkReadPlayerBinaryRecord").get_to(o.after_bulk_read_player_binary_record);
    if (j.contains("afterBulkReadPlayerRecord") && !j.at("afterBulkReadPlayerRecord").is_null())
        j.at("afterBulkReadPlayerRecord").get_to(o.after_bulk_read_player_record);
    if (j.contains("afterReadGameBinaryRecord") && !j.at("afterReadGameBinaryRecord").is_null())
        j.at("afterReadGameBinaryRecord").get_to(o.after_read_game_binary_record);
    if (j.contains("afterReadGameRecord") && !j.at("afterReadGameRecord").is_null())
        j.at("afterReadGameRecord").get_to(o.after_read_game_record);
    if (j.contains("afterReadPlayerBinaryRecord") && !j.at("afterReadPlayerBinaryRecord").is_null())
        j.at("afterReadPlayerBinaryRecord").get_to(o.after_read_player_binary_record);
    if (j.contains("afterReadPlayerRecord") && !j.at("afterReadPlayerRecord").is_null())
        j.at("afterReadPlayerRecord").get_to(o.after_read_player_record);
    if (j.contains("beforeWriteAdminGameRecord") && !j.at("beforeWriteAdminGameRecord").is_null())
        j.at("beforeWriteAdminGameRecord").get_to(o.before_write_admin_game_record);
    if (j.contains("beforeWriteAdminPlayerRecord") && !j.at("beforeWriteAdminPlayerRecord").is_null())
        j.at("beforeWriteAdminPlayerRecord").get_to(o.before_write_admin_player_record);
    if (j.contains("beforeWriteGameBinaryRecord") && !j.at("beforeWriteGameBinaryRecord").is_null())
        j.at("beforeWriteGameBinaryRecord").get_to(o.before_write_game_binary_record);
    if (j.contains("beforeWriteGameRecord") && !j.at("beforeWriteGameRecord").is_null())
        j.at("beforeWriteGameRecord").get_to(o.before_write_game_record);
    if (j.contains("beforeWritePlayerBinaryRecord") && !j.at("beforeWritePlayerBinaryRecord").is_null())
        j.at("beforeWritePlayerBinaryRecord").get_to(o.before_write_player_binary_record);
    if (j.contains("beforeWritePlayerRecord") && !j.at("beforeWritePlayerRecord").is_null())
        j.at("beforeWritePlayerRecord").get_to(o.before_write_player_record);
}
inline void to_json(nlohmann::json& j, ModelsCustomFunction const& o)
{
    j = nlohmann::json{
        {"afterBulkReadGameBinaryRecord", o.after_bulk_read_game_binary_record},
        {"afterBulkReadGameRecord", o.after_bulk_read_game_record},
        {"afterBulkReadPlayerBinaryRecord", o.after_bulk_read_player_binary_record},
        {"afterBulkReadPlayerRecord", o.after_bulk_read_player_record},
        {"afterReadGameBinaryRecord", o.after_read_game_binary_record},
        {"afterReadGameRecord", o.after_read_game_record},
        {"afterReadPlayerBinaryRecord", o.after_read_player_binary_record},
        {"afterReadPlayerRecord", o.after_read_player_record},
        {"beforeWriteAdminGameRecord", o.before_write_admin_game_record},
        {"beforeWriteAdminPlayerRecord", o.before_write_admin_player_record},
        {"beforeWriteGameBinaryRecord", o.before_write_game_binary_record},
        {"beforeWriteGameRecord", o.before_write_game_record},
        {"beforeWritePlayerBinaryRecord", o.before_write_player_binary_record},
        {"beforeWritePlayerRecord", o.before_write_player_record}};
}
inline void from_json(nlohmann::json const& j, ModelsGameRecordResponse& o)
{
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("set_by") && !j.at("set_by").is_null())
        o.set_by = j.at("set_by").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsGameRecordResponse const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"key", o.key},
        {"namespace", o.namespace_},
        {"updated_at", o.updated_at},
        {"value", o.value}};
    if (o.set_by.has_value())
        j["set_by"] = o.set_by.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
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
inline void from_json(nlohmann::json const& j, ModelsPlayerBinaryRecordCreate& o)
{
    if (j.contains("file_type") && !j.at("file_type").is_null())
        j.at("file_type").get_to(o.file_type);
    if (j.contains("is_public") && !j.at("is_public").is_null())
        o.is_public = j.at("is_public").get<bool>();
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("set_by") && !j.at("set_by").is_null())
        j.at("set_by").get_to(o.set_by);
}
inline void to_json(nlohmann::json& j, ModelsPlayerBinaryRecordCreate const& o)
{
    j = nlohmann::json{
        {"file_type", o.file_type},
        {"key", o.key},
        {"set_by", o.set_by}};
    if (o.is_public.has_value())
        j["is_public"] = o.is_public.value();
}
inline void from_json(nlohmann::json const& j, ModelsPlayerBinaryRecordMetadataPublicRequest& o)
{
    if (j.contains("is_public") && !j.at("is_public").is_null())
        o.is_public = j.at("is_public").get<bool>();
}
inline void to_json(nlohmann::json& j, ModelsPlayerBinaryRecordMetadataPublicRequest const& o)
{
    j = nlohmann::json{};
    if (o.is_public.has_value())
        j["is_public"] = o.is_public.value();
}
inline void from_json(nlohmann::json const& j, ModelsPlayerBinaryRecordMetadataRequest& o)
{
    if (j.contains("is_public") && !j.at("is_public").is_null())
        o.is_public = j.at("is_public").get<bool>();
    if (j.contains("set_by") && !j.at("set_by").is_null())
        o.set_by = j.at("set_by").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
}
inline void to_json(nlohmann::json& j, ModelsPlayerBinaryRecordMetadataRequest const& o)
{
    j = nlohmann::json{};
    if (o.is_public.has_value())
        j["is_public"] = o.is_public.value();
    if (o.set_by.has_value())
        j["set_by"] = o.set_by.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelsPlayerRecordConcurrentUpdateResponse& o)
{
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsPlayerRecordConcurrentUpdateResponse const& o)
{
    j = nlohmann::json{
        {"updated_at", o.updated_at}};
}
inline void from_json(nlohmann::json const& j, ModelsPlayerRecordKeyInfo& o)
{
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsPlayerRecordKeyInfo const& o)
{
    j = nlohmann::json{
        {"key", o.key},
        {"user_id", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsPlayerRecordResponse& o)
{
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("is_public") && !j.at("is_public").is_null())
        j.at("is_public").get_to(o.is_public);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("set_by") && !j.at("set_by").is_null())
        o.set_by = j.at("set_by").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsPlayerRecordResponse const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"is_public", o.is_public},
        {"key", o.key},
        {"namespace", o.namespace_},
        {"updated_at", o.updated_at},
        {"user_id", o.user_id},
        {"value", o.value}};
    if (o.set_by.has_value())
        j["set_by"] = o.set_by.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelsPlayerRecordSizeResponse& o)
{
    if (j.contains("current_size") && !j.at("current_size").is_null())
        j.at("current_size").get_to(o.current_size);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("remaining_size") && !j.at("remaining_size").is_null())
        j.at("remaining_size").get_to(o.remaining_size);
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsPlayerRecordSizeResponse const& o)
{
    j = nlohmann::json{
        {"current_size", o.current_size},
        {"key", o.key},
        {"namespace", o.namespace_},
        {"remaining_size", o.remaining_size},
        {"user_id", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsPublicGameBinaryRecordCreate& o)
{
    if (j.contains("file_type") && !j.at("file_type").is_null())
        j.at("file_type").get_to(o.file_type);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
}
inline void to_json(nlohmann::json& j, ModelsPublicGameBinaryRecordCreate const& o)
{
    j = nlohmann::json{
        {"file_type", o.file_type},
        {"key", o.key}};
}
inline void from_json(nlohmann::json const& j, ModelsPublicPlayerBinaryRecordCreate& o)
{
    if (j.contains("file_type") && !j.at("file_type").is_null())
        j.at("file_type").get_to(o.file_type);
    if (j.contains("is_public") && !j.at("is_public").is_null())
        o.is_public = j.at("is_public").get<bool>();
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
}
inline void to_json(nlohmann::json& j, ModelsPublicPlayerBinaryRecordCreate const& o)
{
    j = nlohmann::json{
        {"file_type", o.file_type},
        {"key", o.key}};
    if (o.is_public.has_value())
        j["is_public"] = o.is_public.value();
}
inline void from_json(nlohmann::json const& j, ModelsResponseError& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, ModelsResponseError const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, ModelsTTLConfigDTO& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("expires_at") && !j.at("expires_at").is_null())
        j.at("expires_at").get_to(o.expires_at);
}
inline void to_json(nlohmann::json& j, ModelsTTLConfigDTO const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"expires_at", o.expires_at}};
}
inline void from_json(nlohmann::json const& j, ModelsTagInfo& o)
{
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("tag") && !j.at("tag").is_null())
        j.at("tag").get_to(o.tag);
}
inline void to_json(nlohmann::json& j, ModelsTagInfo const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"tag", o.tag}};
}
inline void from_json(nlohmann::json const& j, ModelsTagRequest& o)
{
    if (j.contains("tag") && !j.at("tag").is_null())
        j.at("tag").get_to(o.tag);
}
inline void to_json(nlohmann::json& j, ModelsTagRequest const& o)
{
    j = nlohmann::json{
        {"tag", o.tag}};
}
inline void from_json(nlohmann::json const& j, ModelsUploadBinaryRecordRequest& o)
{
    if (j.contains("file_type") && !j.at("file_type").is_null())
        j.at("file_type").get_to(o.file_type);
}
inline void to_json(nlohmann::json& j, ModelsUploadBinaryRecordRequest const& o)
{
    j = nlohmann::json{
        {"file_type", o.file_type}};
}
inline void from_json(nlohmann::json const& j, ModelsUploadBinaryRecordResponse& o)
{
    if (j.contains("content_type") && !j.at("content_type").is_null())
        j.at("content_type").get_to(o.content_type);
    if (j.contains("file_location") && !j.at("file_location").is_null())
        j.at("file_location").get_to(o.file_location);
    if (j.contains("url") && !j.at("url").is_null())
        j.at("url").get_to(o.url);
    if (j.contains("version") && !j.at("version").is_null())
        j.at("version").get_to(o.version);
}
inline void to_json(nlohmann::json& j, ModelsUploadBinaryRecordResponse const& o)
{
    j = nlohmann::json{
        {"content_type", o.content_type},
        {"file_location", o.file_location},
        {"url", o.url},
        {"version", o.version}};
}
inline void from_json(nlohmann::json const& j, ModelsUserKeyRequest& o)
{
    if (j.contains("keys") && !j.at("keys").is_null())
        j.at("keys").get_to(o.keys);
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUserKeyRequest const& o)
{
    j = nlohmann::json{
        {"keys", o.keys},
        {"user_id", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetAdminPlayerRecordResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetAdminPlayerRecordResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsGameBinaryRecordResponse& o)
{
    if (j.contains("binary_info") && !j.at("binary_info").is_null())
        o.binary_info = j.at("binary_info").get<models::ModelsBinaryInfoResponse>();
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("set_by") && !j.at("set_by").is_null())
        o.set_by = j.at("set_by").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsGameBinaryRecordResponse const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"key", o.key},
        {"namespace", o.namespace_},
        {"updated_at", o.updated_at}};
    if (o.binary_info.has_value())
        j["binary_info"] = o.binary_info.value();
    if (o.set_by.has_value())
        j["set_by"] = o.set_by.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelsPlayerBinaryRecordResponse& o)
{
    if (j.contains("binary_info") && !j.at("binary_info").is_null())
        o.binary_info = j.at("binary_info").get<models::ModelsBinaryInfoResponse>();
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("is_public") && !j.at("is_public").is_null())
        j.at("is_public").get_to(o.is_public);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("set_by") && !j.at("set_by").is_null())
        o.set_by = j.at("set_by").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
    if (j.contains("user_id") && !j.at("user_id").is_null())
        j.at("user_id").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsPlayerBinaryRecordResponse const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"is_public", o.is_public},
        {"key", o.key},
        {"namespace", o.namespace_},
        {"updated_at", o.updated_at},
        {"user_id", o.user_id}};
    if (o.binary_info.has_value())
        j["binary_info"] = o.binary_info.value();
    if (o.set_by.has_value())
        j["set_by"] = o.set_by.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
}
inline void from_json(nlohmann::json const& j, ModelsBulkUpdatePlayerRecordsByKeyRequest& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkUpdatePlayerRecordsByKeyRequest const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUpdatePlayerRecordsRequest& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkUpdatePlayerRecordsRequest const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsPluginRequest& o)
{
    if (j.contains("appConfig") && !j.at("appConfig").is_null())
        o.app_config = j.at("appConfig").get<models::ModelsAppConfig>();
    if (j.contains("customConfig") && !j.at("customConfig").is_null())
        o.custom_config = j.at("customConfig").get<models::ModelsCustomConfig>();
    if (j.contains("customFunction") && !j.at("customFunction").is_null())
        j.at("customFunction").get_to(o.custom_function);
    if (j.contains("extendType") && !j.at("extendType").is_null())
        j.at("extendType").get_to(o.extend_type);
}
inline void to_json(nlohmann::json& j, ModelsPluginRequest const& o)
{
    j = nlohmann::json{
        {"customFunction", o.custom_function},
        {"extendType", o.extend_type}};
    if (o.app_config.has_value())
        j["appConfig"] = o.app_config.value();
    if (o.custom_config.has_value())
        j["customConfig"] = o.custom_config.value();
}
inline void from_json(nlohmann::json const& j, ModelsPluginResponse& o)
{
    if (j.contains("appConfig") && !j.at("appConfig").is_null())
        o.app_config = j.at("appConfig").get<models::ModelsAppConfig>();
    if (j.contains("customConfig") && !j.at("customConfig").is_null())
        o.custom_config = j.at("customConfig").get<models::ModelsCustomConfig>();
    if (j.contains("customFunction") && !j.at("customFunction").is_null())
        j.at("customFunction").get_to(o.custom_function);
    if (j.contains("extendType") && !j.at("extendType").is_null())
        j.at("extendType").get_to(o.extend_type);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, ModelsPluginResponse const& o)
{
    j = nlohmann::json{
        {"customFunction", o.custom_function},
        {"extendType", o.extend_type},
        {"namespace", o.namespace_}};
    if (o.app_config.has_value())
        j["appConfig"] = o.app_config.value();
    if (o.custom_config.has_value())
        j["customConfig"] = o.custom_config.value();
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetGameRecordResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetGameRecordResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsListAdminGameRecordKeysResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListAdminGameRecordKeysResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsListAdminPlayerRecordKeysResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListAdminPlayerRecordKeysResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsListGameRecordKeysResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListGameRecordKeysResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsListPlayerRecordKeysResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListPlayerRecordKeysResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetPlayerRecordResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetPlayerRecordResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetPlayerRecordSizeResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetPlayerRecordSizeResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsAdminConcurrentRecordRequest& o)
{
    if (j.contains("set_by") && !j.at("set_by").is_null())
        j.at("set_by").get_to(o.set_by);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("ttl_config") && !j.at("ttl_config").is_null())
        o.ttl_config = j.at("ttl_config").get<models::ModelsTTLConfigDTO>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsAdminConcurrentRecordRequest const& o)
{
    j = nlohmann::json{
        {"set_by", o.set_by},
        {"updatedAt", o.updated_at},
        {"value", o.value}};
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.ttl_config.has_value())
        j["ttl_config"] = o.ttl_config.value();
}
inline void from_json(nlohmann::json const& j, ModelsAdminGameConcurrentRecordRequest& o)
{
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("ttl_config") && !j.at("ttl_config").is_null())
        o.ttl_config = j.at("ttl_config").get<models::ModelsTTLConfigDTO>();
    if (j.contains("updatedAt") && !j.at("updatedAt").is_null())
        j.at("updatedAt").get_to(o.updated_at);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsAdminGameConcurrentRecordRequest const& o)
{
    j = nlohmann::json{
        {"updatedAt", o.updated_at},
        {"value", o.value}};
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.ttl_config.has_value())
        j["ttl_config"] = o.ttl_config.value();
}
inline void from_json(nlohmann::json const& j, ModelsAdminGameRecordResponse& o)
{
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("ttl_config") && !j.at("ttl_config").is_null())
        o.ttl_config = j.at("ttl_config").get<models::ModelsTTLConfigDTO>();
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsAdminGameRecordResponse const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"key", o.key},
        {"namespace", o.namespace_},
        {"updated_at", o.updated_at},
        {"value", o.value}};
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.ttl_config.has_value())
        j["ttl_config"] = o.ttl_config.value();
}
inline void from_json(nlohmann::json const& j, ModelsGameBinaryRecordAdminResponse& o)
{
    if (j.contains("binary_info") && !j.at("binary_info").is_null())
        o.binary_info = j.at("binary_info").get<models::ModelsBinaryInfoResponse>();
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("set_by") && !j.at("set_by").is_null())
        o.set_by = j.at("set_by").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("ttl_config") && !j.at("ttl_config").is_null())
        o.ttl_config = j.at("ttl_config").get<models::ModelsTTLConfigDTO>();
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
}
inline void to_json(nlohmann::json& j, ModelsGameBinaryRecordAdminResponse const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"key", o.key},
        {"namespace", o.namespace_},
        {"updated_at", o.updated_at}};
    if (o.binary_info.has_value())
        j["binary_info"] = o.binary_info.value();
    if (o.set_by.has_value())
        j["set_by"] = o.set_by.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.ttl_config.has_value())
        j["ttl_config"] = o.ttl_config.value();
}
inline void from_json(nlohmann::json const& j, ModelsGameBinaryRecordCreate& o)
{
    if (j.contains("file_type") && !j.at("file_type").is_null())
        j.at("file_type").get_to(o.file_type);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("set_by") && !j.at("set_by").is_null())
        j.at("set_by").get_to(o.set_by);
    if (j.contains("ttl_config") && !j.at("ttl_config").is_null())
        o.ttl_config = j.at("ttl_config").get<models::ModelsTTLConfigDTO>();
}
inline void to_json(nlohmann::json& j, ModelsGameBinaryRecordCreate const& o)
{
    j = nlohmann::json{
        {"file_type", o.file_type},
        {"key", o.key},
        {"set_by", o.set_by}};
    if (o.ttl_config.has_value())
        j["ttl_config"] = o.ttl_config.value();
}
inline void from_json(nlohmann::json const& j, ModelsGameBinaryRecordMetadataRequest& o)
{
    if (j.contains("set_by") && !j.at("set_by").is_null())
        j.at("set_by").get_to(o.set_by);
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("ttl_config") && !j.at("ttl_config").is_null())
        o.ttl_config = j.at("ttl_config").get<models::ModelsTTLConfigDTO>();
}
inline void to_json(nlohmann::json& j, ModelsGameBinaryRecordMetadataRequest const& o)
{
    j = nlohmann::json{
        {"set_by", o.set_by}};
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.ttl_config.has_value())
        j["ttl_config"] = o.ttl_config.value();
}
inline void from_json(nlohmann::json const& j, ModelsGameRecordAdminResponse& o)
{
    if (j.contains("created_at") && !j.at("created_at").is_null())
        j.at("created_at").get_to(o.created_at);
    if (j.contains("key") && !j.at("key").is_null())
        j.at("key").get_to(o.key);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
    if (j.contains("set_by") && !j.at("set_by").is_null())
        o.set_by = j.at("set_by").get<std::string>();
    if (j.contains("tags") && !j.at("tags").is_null())
        o.tags = j.at("tags").get<std::vector<std::string>>();
    if (j.contains("ttl_config") && !j.at("ttl_config").is_null())
        o.ttl_config = j.at("ttl_config").get<models::ModelsTTLConfigDTO>();
    if (j.contains("updated_at") && !j.at("updated_at").is_null())
        j.at("updated_at").get_to(o.updated_at);
    if (j.contains("value") && !j.at("value").is_null())
        j.at("value").get_to(o.value);
}
inline void to_json(nlohmann::json& j, ModelsGameRecordAdminResponse const& o)
{
    j = nlohmann::json{
        {"created_at", o.created_at},
        {"key", o.key},
        {"namespace", o.namespace_},
        {"updated_at", o.updated_at},
        {"value", o.value}};
    if (o.set_by.has_value())
        j["set_by"] = o.set_by.value();
    if (o.tags.has_value())
        j["tags"] = o.tags.value();
    if (o.ttl_config.has_value())
        j["ttl_config"] = o.ttl_config.value();
}
inline void from_json(nlohmann::json const& j, ModelsListTagsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListTagsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkUserKeyRequest& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkUserKeyRequest const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetGameBinaryRecordResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetGameBinaryRecordResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsListGameBinaryRecordsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListGameBinaryRecordsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetPlayerBinaryRecordResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetPlayerBinaryRecordResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsListPlayerBinaryRecordsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListPlayerBinaryRecordsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsBulkGetAdminGameRecordResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsBulkGetAdminGameRecordResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}
inline void from_json(nlohmann::json const& j, ModelsListGameBinaryRecordsAdminResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListGameBinaryRecordsAdminResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}

} // namespace accelbyte::cloud_save::models

#endif // !ACCELBYTE_CLOUD_SAVE_MODELS_H_