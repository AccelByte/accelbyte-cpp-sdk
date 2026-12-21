// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CLOUD_SAVE_GAME_FILES_RESOURCE_H_
#define ACCELBYTE_CLOUD_SAVE_GAME_FILES_RESOURCE_H_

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

// GameFilesListRequest — Lists game binary records
// GET /cloudsave/v1/namespaces/{namespace}/binaries
struct GameFilesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> query;
    std::optional<std::vector<std::string>> tags;
};

// GameFilesCreateRequest — Creates a game binary record
// POST /cloudsave/v1/namespaces/{namespace}/binaries
struct GameFilesCreateRequest {
    // Required fields
    models::ModelsPublicGameBinaryRecordCreate body;

    explicit GameFilesCreateRequest(models::ModelsPublicGameBinaryRecordCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesBulkGetRequest — Retrieves game binary records in bulk
// POST /cloudsave/v1/namespaces/{namespace}/binaries/bulk
struct GameFilesBulkGetRequest {
    // Required fields
    models::ModelsBulkGetGameRecordRequest body;

    explicit GameFilesBulkGetRequest(models::ModelsBulkGetGameRecordRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesGetRequest — Retrieves a game binary record
// GET /cloudsave/v1/namespaces/{namespace}/binaries/{key}
struct GameFilesGetRequest {
    // Required fields
    std::string key;

    explicit GameFilesGetRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesUpdateRequest — Updates a game binary record file
// PUT /cloudsave/v1/namespaces/{namespace}/binaries/{key}
struct GameFilesUpdateRequest {
    // Required fields
    std::string key;
    models::ModelsBinaryRecordRequest body;

    explicit GameFilesUpdateRequest(std::string const& key, models::ModelsBinaryRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesDeleteRequest — Deletes a game binary record
// DELETE /cloudsave/v1/namespaces/{namespace}/binaries/{key}
struct GameFilesDeleteRequest {
    // Required fields
    std::string key;

    explicit GameFilesDeleteRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesGenerateUploadUrlRequest — Generates a presigned URL for uploading a game binary record
// POST /cloudsave/v1/namespaces/{namespace}/binaries/{key}/presigned
struct GameFilesGenerateUploadUrlRequest {
    // Required fields
    std::string key;
    models::ModelsUploadBinaryRecordRequest body;

    explicit GameFilesGenerateUploadUrlRequest(std::string const& key, models::ModelsUploadBinaryRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesResource handles public-scoped game-files operations.
class GameFilesResource {
public:
    explicit GameFilesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameFilesResource(GameFilesResource const&) = delete;
    GameFilesResource(GameFilesResource&&) = default;
    auto operator=(GameFilesResource const&) -> GameFilesResource& = delete;
    auto operator=(GameFilesResource&&) -> GameFilesResource& = default;
    ~GameFilesResource() = default;

    /// list — Lists game binary records
    ///
    /// Lists game binary records in the namespace. Supports pagination using `offset` and `limit`, and filtering by tag or key substring using `tags` and `query`.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `query`: Query, search game records by key
    /// - `tags`: Filter list by tags, max 5 tags per request
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/binaries
    [[nodiscard]] auto list(
        GameFilesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListGameBinaryRecordsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListGameBinaryRecordsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/binaries");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListGameBinaryRecordsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a game binary record
    ///
    /// Creates a game binary record with an associated file. The `key` must start and end with a letter or number, may contain hyphens, underscores, and dots as separators (not consecutive), and must not contain spaces. Supported file types: jpeg, jpg, png, bmp, gif, mp3, webp, and bin.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/binaries
    [[nodiscard]] auto create(
        GameFilesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/binaries");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUploadBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves game binary records in bulk
    ///
    /// Retrieves up to 20 game binary records by key in a single request.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/binaries/bulk
    [[nodiscard]] auto bulk_get(
        GameFilesBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetGameBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetGameBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/binaries/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetGameBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a game binary record
    ///
    /// Get a game binary record by its key.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/binaries/{key}
    [[nodiscard]] auto get(
        GameFilesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGameBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a game binary record file
    ///
    /// Updates a game binary record file by its key.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/namespaces/{namespace}/binaries/{key}
    [[nodiscard]] auto update(
        GameFilesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/binaries/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a game binary record
    ///
    /// Delete a game binary record.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/namespaces/{namespace}/binaries/{key}
    [[nodiscard]] auto delete_(
        GameFilesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

    /// generate_upload_url — Generates a presigned URL for uploading a game binary record
    ///
    /// Request presigned URL to upload the binary record to s3.
    ///
    /// Other detail info:
    ///
    /// Supported file types: jpeg, jpg, png, bmp, gif, mp3, webp, and bin.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the binary record.
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/binaries/{key}/presigned
    [[nodiscard]] auto generate_upload_url(
        GameFilesGenerateUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/binaries/{key}/presigned");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUploadBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// GameFilesListRequest — Lists game binary records
// GET /cloudsave/v1/admin/namespaces/{namespace}/binaries
struct GameFilesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> query;
    std::optional<std::vector<std::string>> tags;
};

// GameFilesCreateRequest — Creates a game binary record
// POST /cloudsave/v1/admin/namespaces/{namespace}/binaries
struct GameFilesCreateRequest {
    // Required fields
    models::ModelsGameBinaryRecordCreate body;

    explicit GameFilesCreateRequest(models::ModelsGameBinaryRecordCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesGetRequest — Retrieves a game binary record by key
// GET /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}
struct GameFilesGetRequest {
    // Required fields
    std::string key;

    explicit GameFilesGetRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesUpdateRequest — Updates a game binary record file
// PUT /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}
struct GameFilesUpdateRequest {
    // Required fields
    std::string key;
    models::ModelsBinaryRecordRequest body;

    explicit GameFilesUpdateRequest(std::string const& key, models::ModelsBinaryRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesDeleteRequest — Deletes a game binary record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}
struct GameFilesDeleteRequest {
    // Required fields
    std::string key;

    explicit GameFilesDeleteRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesUpdateMetadataRequest — Updates game binary record metadata
// PUT /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}/metadata
struct GameFilesUpdateMetadataRequest {
    // Required fields
    std::string key;
    models::ModelsGameBinaryRecordMetadataRequest body;

    explicit GameFilesUpdateMetadataRequest(std::string const& key, models::ModelsGameBinaryRecordMetadataRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesGenerateUploadUrlRequest — Generates a presigned URL for uploading a game binary record
// POST /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}/presigned
struct GameFilesGenerateUploadUrlRequest {
    // Required fields
    std::string key;
    models::ModelsUploadBinaryRecordRequest body;

    explicit GameFilesGenerateUploadUrlRequest(std::string const& key, models::ModelsUploadBinaryRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesDeleteTtlRequest — Deletes the TTL configuration for a game binary record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}/ttl
struct GameFilesDeleteTtlRequest {
    // Required fields
    std::string key;

    explicit GameFilesDeleteTtlRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameFilesResource handles admin-scoped game-files operations.
class GameFilesResource {
public:
    explicit GameFilesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameFilesResource(GameFilesResource const&) = delete;
    GameFilesResource(GameFilesResource&&) = default;
    auto operator=(GameFilesResource const&) -> GameFilesResource& = delete;
    auto operator=(GameFilesResource&&) -> GameFilesResource& = default;
    ~GameFilesResource() = default;

    /// list — Lists game binary records
    ///
    /// Lists game binary records for the specified namespace. Supports pagination using the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `query`: Query, search game records by key
    /// - `tags`: Filter list by tags, max 5 tags per request
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/binaries
    [[nodiscard]] auto list(
        GameFilesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListGameBinaryRecordsAdminResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListGameBinaryRecordsAdminResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/binaries");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListGameBinaryRecordsAdminResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a game binary record
    ///
    /// Creates a game binary record for the specified namespace.
    ///
    /// The record key must start and end with a letter or number, may contain letters, numbers, hyphens (`-`), underscores (`_`), and dots (`.`), and must not contain spaces or consecutive separators.
    ///
    /// Supported file types: jpeg, jpg, png, bmp, gif, mp3, webp, and bin.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/binaries
    [[nodiscard]] auto create(
        GameFilesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/binaries");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUploadBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a game binary record by key
    ///
    /// Get a game binary record by its key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game binary record.
    /// - `namespace`: Game namespace
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}
    [[nodiscard]] auto get(
        GameFilesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameBinaryRecordAdminResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameBinaryRecordAdminResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGameBinaryRecordAdminResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a game binary record file
    ///
    /// Updates a game binary record file by its key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game binary record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}
    [[nodiscard]] auto update(
        GameFilesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameBinaryRecordAdminResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameBinaryRecordAdminResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameBinaryRecordAdminResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a game binary record
    ///
    /// Delete a game binary record.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game binary record.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}
    [[nodiscard]] auto delete_(
        GameFilesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

    /// update_metadata — Updates game binary record metadata
    ///
    /// Updates a game binary record's metadata by its key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game binary record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}/metadata
    [[nodiscard]] auto update_metadata(
        GameFilesUpdateMetadataRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameBinaryRecordAdminResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameBinaryRecordAdminResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}/metadata");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameBinaryRecordAdminResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_upload_url — Generates a presigned URL for uploading a game binary record
    ///
    /// Request presigned URL to upload the binary record to s3.
    ///
    /// Other detail info:
    ///
    /// Supported file types: jpeg, jpg, png, bmp, gif, mp3, webp, and bin.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game binary record.
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}/presigned
    [[nodiscard]] auto generate_upload_url(
        GameFilesGenerateUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUploadBinaryRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}/presigned");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUploadBinaryRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_ttl — Deletes the TTL configuration for a game binary record
    ///
    /// Removes the TTL configuration for the specified game binary record. Once removed, the record will no longer expire automatically.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game binary record.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}/ttl
    [[nodiscard]] auto delete_ttl(
        GameFilesDeleteTtlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/binaries/{key}/ttl");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::cloud_save

#endif // !ACCELBYTE_CLOUD_SAVE_GAME_FILES_RESOURCE_H_