// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CLOUD_SAVE_GAME_RECORDS_PROTECTED_RESOURCE_H_
#define ACCELBYTE_CLOUD_SAVE_GAME_RECORDS_PROTECTED_RESOURCE_H_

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

namespace admin {

// GameRecordsProtectedListRequest — Lists admin game record keys
// GET /cloudsave/v1/admin/namespaces/{namespace}/adminrecords
struct GameRecordsProtectedListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> query;
    std::optional<std::vector<std::string>> tags;
};

// GameRecordsProtectedBulkGetRequest — Retrieves admin game records by keys in bulk
// POST /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/bulk
struct GameRecordsProtectedBulkGetRequest {
    // Required fields
    models::ModelsBulkGetAdminGameRecordRequest body;

    explicit GameRecordsProtectedBulkGetRequest(models::ModelsBulkGetAdminGameRecordRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsProtectedGetRequest — Retrieves an admin game record by key
// GET /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}
struct GameRecordsProtectedGetRequest {
    // Required fields
    std::string key;

    explicit GameRecordsProtectedGetRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsProtectedUpdateRequest — Creates or replaces an admin game record
// PUT /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}
struct GameRecordsProtectedUpdateRequest {
    // Required fields
    std::string key;
    models::ModelsAdminGameRecordRequest body;

    explicit GameRecordsProtectedUpdateRequest(std::string const& key, models::ModelsAdminGameRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsProtectedCreateRequest — Creates or appends an admin game record
// POST /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}
struct GameRecordsProtectedCreateRequest {
    // Required fields
    std::string key;
    models::ModelsAdminGameRecordRequest body;

    explicit GameRecordsProtectedCreateRequest(std::string const& key, models::ModelsAdminGameRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsProtectedDeleteRequest — Deletes an admin game record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}
struct GameRecordsProtectedDeleteRequest {
    // Required fields
    std::string key;

    explicit GameRecordsProtectedDeleteRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsProtectedDeleteTtlRequest — Deletes the TTL configuration for an admin game record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}/ttl
struct GameRecordsProtectedDeleteTtlRequest {
    // Required fields
    std::string key;

    explicit GameRecordsProtectedDeleteTtlRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsProtectedUpdateConcurrentRequest — Creates or replaces an admin game record with optimistic concurrency control
// PUT /cloudsave/v1/admin/namespaces/{namespace}/concurrent/adminrecords/{key}
struct GameRecordsProtectedUpdateConcurrentRequest {
    // Required fields
    std::string key;
    models::ModelsAdminGameConcurrentRecordRequest body;

    explicit GameRecordsProtectedUpdateConcurrentRequest(std::string const& key, models::ModelsAdminGameConcurrentRecordRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameRecordsProtectedResource handles admin-scoped game-records-protected operations.
class GameRecordsProtectedResource {
public:
    explicit GameRecordsProtectedResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameRecordsProtectedResource(GameRecordsProtectedResource const&) = delete;
    GameRecordsProtectedResource(GameRecordsProtectedResource&&) = default;
    auto operator=(GameRecordsProtectedResource const&) -> GameRecordsProtectedResource& = delete;
    auto operator=(GameRecordsProtectedResource&&) -> GameRecordsProtectedResource& = default;
    ~GameRecordsProtectedResource() = default;

    /// list — Lists admin game record keys
    ///
    /// Lists admin game record keys for the specified namespace. Supports pagination using the `limit` and `offset` query parameters.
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
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/adminrecords
    [[nodiscard]] auto list(
        GameRecordsProtectedListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListAdminGameRecordKeysResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListAdminGameRecordKeysResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/adminrecords");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListAdminGameRecordKeysResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves admin game records by keys in bulk
    ///
    /// Retrieves admin game records by keys in bulk. Accepts up to 20 keys per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/bulk
    [[nodiscard]] auto bulk_get(
        GameRecordsProtectedBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetAdminGameRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetAdminGameRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/adminrecords/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetAdminGameRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an admin game record by key
    ///
    /// Get a record by its key in namespace-level.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin game record.
    /// - `namespace`: Game namespace
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}
    [[nodiscard]] auto get(
        GameRecordsProtectedGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAdminGameRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAdminGameRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAdminGameRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Creates or replaces an admin game record
    ///
    /// Creates a new admin game record or replaces an existing one for the specified namespace. Replace behavior overwrites the entire record with the new JSON.
    ///
    /// Include record metadata using the `__META` field in the record object. Supported metadata:
    /// - `tags`: Array of strings for categorising the record.
    /// - `ttl_config`: TTL configuration; set `action` to `DELETE` to remove the record when it expires.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin game record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}
    [[nodiscard]] auto update(
        GameRecordsProtectedUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAdminGameRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAdminGameRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAdminGameRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates or appends an admin game record
    ///
    /// Creates a new admin game record or appends to an existing one for the specified namespace. Append behavior merges JSON objects recursively: the merge preserves existing keys and adds new ones.
    ///
    /// Include record metadata using the `__META` field in the record object. Supported metadata:
    /// - `tags`: Array of strings for categorising the record.
    /// - `ttl_config`: TTL configuration; set `action` to `DELETE` to remove the record when it expires.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin game record.
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}
    [[nodiscard]] auto create(
        GameRecordsProtectedCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAdminGameRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAdminGameRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAdminGameRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an admin game record
    ///
    /// Permanently deletes the specified admin game record from the namespace. This action cannot be undone.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin game record.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}
    [[nodiscard]] auto delete_(
        GameRecordsProtectedDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}");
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

    /// delete_ttl — Deletes the TTL configuration for an admin game record
    ///
    /// Removes the TTL configuration for the specified admin game record. Once removed, the record will no longer expire automatically.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin game record.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}/ttl
    [[nodiscard]] auto delete_ttl(
        GameRecordsProtectedDeleteTtlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/adminrecords/{key}/ttl");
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

    /// update_concurrent — Creates or replaces an admin game record with optimistic concurrency control
    ///
    /// Creates a new admin game record or replaces an existing one for the specified namespace. Uses optimistic concurrency control: include the `updatedAt` timestamp from the latest fetch; if the record has changed since then, the server returns 412 and the client must re-fetch and retry.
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
    /// - `key`: Unique key identifying the admin game record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/concurrent/adminrecords/{key}
    [[nodiscard]] auto update_concurrent(
        GameRecordsProtectedUpdateConcurrentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/concurrent/adminrecords/{key}");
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::cloud_save

#endif // !ACCELBYTE_CLOUD_SAVE_GAME_RECORDS_PROTECTED_RESOURCE_H_