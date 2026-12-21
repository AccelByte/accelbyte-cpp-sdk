// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CLOUD_SAVE_GAME_RECORDS_RESOURCE_H_
#define ACCELBYTE_CLOUD_SAVE_GAME_RECORDS_RESOURCE_H_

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

// GameRecordsUpdateConcurrentRequest — Creates or replaces a game record with optimistic concurrency control
// PUT /cloudsave/v1/namespaces/{namespace}/concurrent/records/{key}
struct GameRecordsUpdateConcurrentRequest {
    // Required fields
    std::string key;
    models::ModelsConcurrentRecordRequest body;

    explicit GameRecordsUpdateConcurrentRequest(std::string const& key, models::ModelsConcurrentRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsBulkGetRequest — Retrieves game records in bulk
// POST /cloudsave/v1/namespaces/{namespace}/records/bulk
struct GameRecordsBulkGetRequest {
    // Required fields
    models::ModelsBulkGetGameRecordRequest body;

    explicit GameRecordsBulkGetRequest(models::ModelsBulkGetGameRecordRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsGetRequest — Retrieves a game record
// GET /cloudsave/v1/namespaces/{namespace}/records/{key}
struct GameRecordsGetRequest {
    // Required fields
    std::string key;

    explicit GameRecordsGetRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsUpdateRequest — Creates or replaces a game record
// PUT /cloudsave/v1/namespaces/{namespace}/records/{key}
struct GameRecordsUpdateRequest {
    // Required fields
    std::string key;
    models::ModelsGameRecordRequest body;

    explicit GameRecordsUpdateRequest(std::string const& key, models::ModelsGameRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsCreateRequest — Creates or appends a game record
// POST /cloudsave/v1/namespaces/{namespace}/records/{key}
struct GameRecordsCreateRequest {
    // Required fields
    std::string key;
    models::ModelsGameRecordRequest body;

    explicit GameRecordsCreateRequest(std::string const& key, models::ModelsGameRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsDeleteRequest — Deletes a game record
// DELETE /cloudsave/v1/namespaces/{namespace}/records/{key}
struct GameRecordsDeleteRequest {
    // Required fields
    std::string key;

    explicit GameRecordsDeleteRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsResource handles public-scoped game-records operations.
class GameRecordsResource {
public:
    explicit GameRecordsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameRecordsResource(GameRecordsResource const&) = delete;
    GameRecordsResource(GameRecordsResource&&) = default;
    auto operator=(GameRecordsResource const&) -> GameRecordsResource& = delete;
    auto operator=(GameRecordsResource&&) -> GameRecordsResource& = default;
    ~GameRecordsResource() = default;

    /// update_concurrent — Creates or replaces a game record with optimistic concurrency control
    ///
    /// Creates a new game record or replaces an existing one. Replace behavior overwrites the entire record with the new JSON. Uses optimistic concurrency control: include `updatedAt` from the current record; the server returns 412 if the record has changed since the last fetch. `__META` is a reserved field; the server ignores it if included. For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/namespaces/{namespace}/concurrent/records/{key}
    [[nodiscard]] auto update_concurrent(
        GameRecordsUpdateConcurrentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/concurrent/records/{key}");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// bulk_get — Retrieves game records in bulk
    ///
    /// Retrieves up to 20 game records by key in a single request.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/records/bulk
    [[nodiscard]] auto bulk_get(
        GameRecordsBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetGameRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetGameRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/records/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetGameRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a game record
    ///
    /// Get game record by its key.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/records/{key}
    [[nodiscard]] auto get(
        GameRecordsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Creates or replaces a game record
    ///
    /// Creates a new game record or replaces an existing one. Replace behavior overwrites the entire record with the new JSON. `__META` is a reserved field; the server ignores it if included. For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/namespaces/{namespace}/records/{key}
    [[nodiscard]] auto update(
        GameRecordsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates or appends a game record
    ///
    /// Creates a new game record or appends to an existing one. Append behavior merges new JSON keys into the existing record without removing existing keys. `__META` is a reserved field; the server ignores it if included. For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/records/{key}
    [[nodiscard]] auto create(
        GameRecordsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a game record
    ///
    /// Deletes a game record by its key.
    ///
    /// Required permission: NAMESPACE:{namespace}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/namespaces/{namespace}/records/{key}
    [[nodiscard]] auto delete_(
        GameRecordsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/records/{key}");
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

namespace admin {

// GameRecordsUpdateConcurrentRequest — Creates or replaces a game record with optimistic concurrency control
// PUT /cloudsave/v1/admin/namespaces/{namespace}/concurrent/records/{key}
struct GameRecordsUpdateConcurrentRequest {
    // Required fields
    std::string key;
    models::ModelsAdminConcurrentRecordRequest body;

    explicit GameRecordsUpdateConcurrentRequest(std::string const& key, models::ModelsAdminConcurrentRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsListRequest — Lists game record keys
// GET /cloudsave/v1/admin/namespaces/{namespace}/records
struct GameRecordsListRequest {
    // Required fields
    int64_t limit;
    int64_t offset;

    explicit GameRecordsListRequest(int64_t const& limit, int64_t const& offset)
        : limit(limit), offset(offset) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> query;
    std::optional<std::vector<std::string>> tags;
};

// GameRecordsGetRequest — Retrieves a game record by key
// GET /cloudsave/v1/admin/namespaces/{namespace}/records/{key}
struct GameRecordsGetRequest {
    // Required fields
    std::string key;

    explicit GameRecordsGetRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsUpdateRequest — Creates or replaces a game record
// PUT /cloudsave/v1/admin/namespaces/{namespace}/records/{key}
struct GameRecordsUpdateRequest {
    // Required fields
    std::string key;
    models::ModelsGameRecordRequest body;

    explicit GameRecordsUpdateRequest(std::string const& key, models::ModelsGameRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsCreateRequest — Creates or appends a game record
// POST /cloudsave/v1/admin/namespaces/{namespace}/records/{key}
struct GameRecordsCreateRequest {
    // Required fields
    std::string key;
    models::ModelsGameRecordRequest body;

    explicit GameRecordsCreateRequest(std::string const& key, models::ModelsGameRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsDeleteRequest — Deletes a game record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/records/{key}
struct GameRecordsDeleteRequest {
    // Required fields
    std::string key;

    explicit GameRecordsDeleteRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsDeleteTtlRequest — Deletes the TTL configuration for a game record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/records/{key}/ttl
struct GameRecordsDeleteTtlRequest {
    // Required fields
    std::string key;

    explicit GameRecordsDeleteTtlRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsResource handles admin-scoped game-records operations.
class GameRecordsResource {
public:
    explicit GameRecordsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameRecordsResource(GameRecordsResource const&) = delete;
    GameRecordsResource(GameRecordsResource&&) = default;
    auto operator=(GameRecordsResource const&) -> GameRecordsResource& = delete;
    auto operator=(GameRecordsResource&&) -> GameRecordsResource& = default;
    ~GameRecordsResource() = default;

    /// update_concurrent — Creates or replaces a game record with optimistic concurrency control
    ///
    /// Creates a new game record or replaces an existing one for the specified namespace. Uses optimistic concurrency control: include the `updatedAt` timestamp from the latest fetch; if the record has changed since then, the server returns 412 and the client must re-fetch and retry.
    ///
    /// The `set_by` field controls which party can update the record: `SERVER` allows only server-side writes; `CLIENT` allows both client and server writes. Defaults to `CLIENT`.
    ///
    /// `__META` is a reserved field name; do not use it in record values.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/concurrent/records/{key}
    [[nodiscard]] auto update_concurrent(
        GameRecordsUpdateConcurrentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/concurrent/records/{key}");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list — Lists game record keys
    ///
    /// Lists game record keys for the specified namespace. Supports pagination using the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `query`: Query, search game records by key
    /// - `tags`: Filter list by tags, max 5 tags per request
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/records
    [[nodiscard]] auto list(
        GameRecordsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListGameRecordKeysResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListGameRecordKeysResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/records");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("limit", std::to_string(req.limit));
            builder = builder.with_query_param("offset", std::to_string(req.offset));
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListGameRecordKeysResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a game record by key
    ///
    /// Get a record by its key in namespace-level.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/records/{key}
    [[nodiscard]] auto get(
        GameRecordsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameRecordAdminResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameRecordAdminResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameRecordAdminResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Creates or replaces a game record
    ///
    /// Creates a new game record or replaces an existing one for the specified namespace. Replace behavior overwrites the entire record with the new JSON.
    ///
    /// Include record metadata using the `__META` field in the record object. Supported metadata:
    /// - `set_by`: Controls which party can update the record. `SERVER` allows only server-side writes; `CLIENT` allows both. Defaults to `CLIENT`.
    /// - `ttl_config`: TTL configuration; set `action` to `DELETE` to remove the record when it expires.
    /// - `tags`: Array of strings for categorising the record.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/records/{key}
    [[nodiscard]] auto update(
        GameRecordsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameRecordAdminResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameRecordAdminResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameRecordAdminResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates or appends a game record
    ///
    /// Creates a new game record or appends to an existing one for the specified namespace. Append behavior merges JSON objects recursively: the merge preserves existing keys and adds new ones.
    ///
    /// Include record metadata using the `__META` field in the record object. Supported metadata:
    /// - `set_by`: Controls which party can update the record. `SERVER` allows only server-side writes; `CLIENT` allows both. Defaults to `CLIENT`.
    /// - `ttl_config`: TTL configuration; set `action` to `DELETE` to remove the record when it expires.
    /// - `tags`: Array of strings for categorising the record.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/records/{key}
    [[nodiscard]] auto create(
        GameRecordsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGameRecordAdminResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGameRecordAdminResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGameRecordAdminResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a game record
    ///
    /// Permanently deletes the specified game record from the namespace. This action cannot be undone.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/records/{key}
    [[nodiscard]] auto delete_(
        GameRecordsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/records/{key}");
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

    /// delete_ttl — Deletes the TTL configuration for a game record
    ///
    /// Removes the TTL configuration for the specified game record. Once removed, the record will no longer expire automatically.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the game record.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/records/{key}/ttl
    [[nodiscard]] auto delete_ttl(
        GameRecordsDeleteTtlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/records/{key}/ttl");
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

#endif // !ACCELBYTE_CLOUD_SAVE_GAME_RECORDS_RESOURCE_H_