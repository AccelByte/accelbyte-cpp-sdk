// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CLOUD_SAVE_USER_FILES_RESOURCE_H_
#define ACCELBYTE_CLOUD_SAVE_USER_FILES_RESOURCE_H_

#include "models/CloudSaveModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::cloud_save {

// UserFilesBulkGetPublicByKeyRequest — Retrieves public binary records for players in bulk
// POST /cloudsave/v1/namespaces/{namespace}/users/bulk/binaries/{key}/public
struct UserFilesBulkGetPublicByKeyRequest {
    // Required fields
    std::string key;
    models::ModelsBulkUserIDsRequest body;

    explicit UserFilesBulkGetPublicByKeyRequest(std::string const& key, models::ModelsBulkUserIDsRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesListRequest — Lists my binary records
// GET /cloudsave/v1/namespaces/{namespace}/users/me/binaries
struct UserFilesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> query;
    std::optional<std::vector<std::string>> tags;
};

// UserFilesBulkGetMyRequest — Retrieves binary records for the current user in bulk
// POST /cloudsave/v1/namespaces/{namespace}/users/me/binaries/bulk
struct UserFilesBulkGetMyRequest {
    // Required fields
    models::ModelsBulkGetPlayerRecordsRequest body;

    explicit UserFilesBulkGetMyRequest(models::ModelsBulkGetPlayerRecordsRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesCreateRequest — Creates a player binary record
// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries
struct UserFilesCreateRequest {
    // Required fields
    std::string user_id;
    models::ModelsPublicPlayerBinaryRecordCreate body;

    explicit UserFilesCreateRequest(std::string const& user_id, models::ModelsPublicPlayerBinaryRecordCreate const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesListPublicRequest — Lists another player's public binary records
// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/public
struct UserFilesListPublicRequest {
    // Required fields
    std::string user_id;

    explicit UserFilesListPublicRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::vector<std::string>> tags;
};

// UserFilesBulkGetPublicRequest — Retrieves public binary records for a player in bulk
// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/public/bulk
struct UserFilesBulkGetPublicRequest {
    // Required fields
    std::string user_id;
    models::ModelsBulkGetPlayerRecordsRequest body;

    explicit UserFilesBulkGetPublicRequest(std::string const& user_id, models::ModelsBulkGetPlayerRecordsRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesGetRequest — Retrieves a player binary record
// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}
struct UserFilesGetRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserFilesGetRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesUpdateRequest — Updates a player binary record file
// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}
struct UserFilesUpdateRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsBinaryRecordRequest body;

    explicit UserFilesUpdateRequest(std::string const& key, std::string const& user_id, models::ModelsBinaryRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesDeleteRequest — Deletes a player binary record
// DELETE /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}
struct UserFilesDeleteRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserFilesDeleteRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesUpdateMetadataRequest — Updates the metadata of a player binary record
// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}/metadata
struct UserFilesUpdateMetadataRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerBinaryRecordMetadataPublicRequest body;

    explicit UserFilesUpdateMetadataRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerBinaryRecordMetadataPublicRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesGenerateUploadUrlRequest — Generates a presigned URL for uploading a player binary record
// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}/presigned
struct UserFilesGenerateUploadUrlRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsUploadBinaryRecordRequest body;

    explicit UserFilesGenerateUploadUrlRequest(std::string const& key, std::string const& user_id, models::ModelsUploadBinaryRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesGetPublicRequest — Retrieves a player's public binary record
// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}/public
struct UserFilesGetPublicRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserFilesGetPublicRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesResource handles public-scoped user-files operations.
class UserFilesResource {
public:
    explicit UserFilesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserFilesResource(UserFilesResource const&) = delete;
    UserFilesResource(UserFilesResource&&) = default;
    auto operator=(UserFilesResource const&) -> UserFilesResource& = delete;
    auto operator=(UserFilesResource&&) -> UserFilesResource& = default;
    ~UserFilesResource() = default;

    /// bulk_get_public_by_key — Retrieves public binary records for players in bulk
    ///
    /// Retrieves a public binary record for up to 20 players by user ID. The response includes only records with `is_public=true`.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/bulk/binaries/{key}/public
    [[nodiscard]] auto bulk_get_public_by_key(
        UserFilesBulkGetPublicByKeyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/bulk/binaries/{key}/public");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists my binary records
    ///
    /// Lists the current user's binary records in the namespace. Supports pagination using `offset` and `limit`.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `query`: Query, search player records by key
    /// - `tags`: Filter list by tags, max 5 tags per request
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/users/me/binaries
    [[nodiscard]] auto list(
        UserFilesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListPlayerBinaryRecordsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListPlayerBinaryRecordsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/me/binaries");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.query.has_value())
                builder = builder.with_query_param("query", req.query.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsListPlayerBinaryRecordsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_my — Retrieves binary records for the current user in bulk
    ///
    /// Retrieves up to 20 binary records for the current user by key in a single request.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/me/binaries/bulk
    [[nodiscard]] auto bulk_get_my(
        UserFilesBulkGetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/me/binaries/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a player binary record
    ///
    /// Creates a player binary record with an associated file. The `key` must start and end with a letter or number, may contain hyphens, underscores, and dots as separators (not consecutive), and must not contain spaces. Supported file types: jpeg, jpg, png, bmp, gif, mp3, webp, and bin.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries
    [[nodiscard]] auto create(
        UserFilesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUploadBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_public — Lists another player's public binary records
    ///
    /// Lists the public binary records of the specified player. The response includes only records with `is_public=true`. Supports pagination using `offset` and `limit`.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `tags`: Filter list by tags, max 5 tags per request
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/public
    [[nodiscard]] auto list_public(
        UserFilesListPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListPlayerBinaryRecordsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListPlayerBinaryRecordsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/public");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsListPlayerBinaryRecordsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_public — Retrieves public binary records for a player in bulk
    ///
    /// Retrieves up to 20 public binary records for the specified player by key in a single request.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/public/bulk
    [[nodiscard]] auto bulk_get_public(
        UserFilesBulkGetPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/public/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a player binary record
    ///
    /// Returns a player binary record by its key.
    ///
    /// **Private Record**: Only the user who owns the record can retrieve it.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}
    [[nodiscard]] auto get(
        UserFilesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a player binary record file
    ///
    /// Updates a player binary record file by its key.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}
    [[nodiscard]] auto update(
        UserFilesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a player binary record
    ///
    /// Deletes a player binary record by its key. Only the player who owns the record can delete it.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}
    [[nodiscard]] auto delete_(
        UserFilesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// update_metadata — Updates the metadata of a player binary record
    ///
    /// Updates a player binary record's metadata by its key.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}/metadata
    [[nodiscard]] auto update_metadata(
        UserFilesUpdateMetadataRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}/metadata");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_upload_url — Generates a presigned URL for uploading a player binary record
    ///
    /// Request presigned URL to upload the binary record to s3.
    ///
    /// Other detail info:
    ///
    /// Supported file types: jpeg, jpg, png, bmp, gif, mp3, webp, and bin.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}/presigned
    [[nodiscard]] auto generate_upload_url(
        UserFilesGenerateUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}/presigned");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUploadBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_public — Retrieves a player's public binary record
    ///
    /// Retrieves a single public binary record of the specified player. Only records with `is_public=true` are accessible.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}/public
    [[nodiscard]] auto get_public(
        UserFilesGetPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/binaries/{key}/public");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// UserFilesListRequest — Lists player binary records
// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries
struct UserFilesListRequest {
    // Required fields
    std::string user_id;

    explicit UserFilesListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> query;
    std::optional<std::vector<std::string>> tags;
};

// UserFilesCreateRequest — Creates a player binary record
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries
struct UserFilesCreateRequest {
    // Required fields
    std::string user_id;
    models::ModelsPlayerBinaryRecordCreate body;

    explicit UserFilesCreateRequest(std::string const& user_id, models::ModelsPlayerBinaryRecordCreate const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesGetRequest — Retrieves a player binary record by key
// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}
struct UserFilesGetRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserFilesGetRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesUpdateRequest — Updates a player binary record file
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}
struct UserFilesUpdateRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsBinaryRecordRequest body;

    explicit UserFilesUpdateRequest(std::string const& key, std::string const& user_id, models::ModelsBinaryRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesDeleteRequest — Deletes a player binary record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}
struct UserFilesDeleteRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserFilesDeleteRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesUpdateMetadataRequest — Updates player binary record metadata
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}/metadata
struct UserFilesUpdateMetadataRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerBinaryRecordMetadataRequest body;

    explicit UserFilesUpdateMetadataRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerBinaryRecordMetadataRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesGenerateUploadUrlRequest — Generates a presigned URL for uploading a player binary record
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}/presigned
struct UserFilesGenerateUploadUrlRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsUploadBinaryRecordRequest body;

    explicit UserFilesGenerateUploadUrlRequest(std::string const& key, std::string const& user_id, models::ModelsUploadBinaryRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserFilesResource handles admin-scoped user-files operations.
class UserFilesResource {
public:
    explicit UserFilesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserFilesResource(UserFilesResource const&) = delete;
    UserFilesResource(UserFilesResource&&) = default;
    auto operator=(UserFilesResource const&) -> UserFilesResource& = delete;
    auto operator=(UserFilesResource&&) -> UserFilesResource& = default;
    ~UserFilesResource() = default;

    /// list — Lists player binary records
    ///
    /// Lists player binary records for a user in the specified namespace. Supports pagination using the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `query`: Query, search player records by key
    /// - `tags`: Filter list by tags, max 5 tags per request
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries
    [[nodiscard]] auto list(
        UserFilesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListPlayerBinaryRecordsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListPlayerBinaryRecordsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.query.has_value())
                builder = builder.with_query_param("query", req.query.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsListPlayerBinaryRecordsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a player binary record
    ///
    /// Creates a player binary record for the specified user.
    ///
    /// The record key must start and end with a letter or number, may contain letters, numbers, hyphens (`-`), underscores (`_`), and dots (`.`), and must not contain spaces or consecutive separators.
    ///
    /// Supported file types: jpeg, jpg, png, bmp, gif, mp3, webp, and bin.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries
    [[nodiscard]] auto create(
        UserFilesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUploadBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a player binary record by key
    ///
    /// Get a player binary record by its key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}
    [[nodiscard]] auto get(
        UserFilesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a player binary record file
    ///
    /// Updates a player binary record file by its key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}
    [[nodiscard]] auto update(
        UserFilesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a player binary record
    ///
    /// Delete a player binary record.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}
    [[nodiscard]] auto delete_(
        UserFilesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// update_metadata — Updates player binary record metadata
    ///
    /// Updates a player binary record's metadata by its key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}/metadata
    [[nodiscard]] auto update_metadata(
        UserFilesUpdateMetadataRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}/metadata");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_upload_url — Generates a presigned URL for uploading a player binary record
    ///
    /// Request presigned URL to upload the binary record to s3.
    ///
    /// Other detail info:
    ///
    /// Supported file types: jpeg, jpg, png, bmp, gif, mp3, webp, and bin.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player binary record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}/presigned
    [[nodiscard]] auto generate_upload_url(
        UserFilesGenerateUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/binaries/{key}/presigned");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUploadBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::cloud_save

#endif // !ACCELBYTE_CLOUD_SAVE_USER_FILES_RESOURCE_H_