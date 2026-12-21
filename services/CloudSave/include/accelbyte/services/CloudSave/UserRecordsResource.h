// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CLOUD_SAVE_USER_RECORDS_RESOURCE_H_
#define ACCELBYTE_CLOUD_SAVE_USER_RECORDS_RESOURCE_H_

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

// UserRecordsBulkGetPublicByKeyRequest — Retrieves public records for players in bulk
// POST /cloudsave/v1/namespaces/{namespace}/users/bulk/records/{key}/public
struct UserRecordsBulkGetPublicByKeyRequest {
    // Required fields
    std::string key;
    models::ModelsBulkUserIDsRequest body;

    explicit UserRecordsBulkGetPublicByKeyRequest(std::string const& key, models::ModelsBulkUserIDsRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsListMyRequest — Lists the current user's record keys
// GET /cloudsave/v1/namespaces/{namespace}/users/me/records
struct UserRecordsListMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::vector<std::string>> tags;
};

// UserRecordsBulkGetMyRequest — Retrieves records for the current user in bulk
// POST /cloudsave/v1/namespaces/{namespace}/users/me/records/bulk
struct UserRecordsBulkGetMyRequest {
    // Required fields
    models::ModelsBulkGetPlayerRecordsRequest body;

    explicit UserRecordsBulkGetMyRequest(models::ModelsBulkGetPlayerRecordsRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsDeletePublicRequest — Deletes a player public record
// DELETE /cloudsave/v1/namespaces/{namespace}/users/me/records/{key}/public
struct UserRecordsDeletePublicRequest {
    // Required fields
    std::string key;

    explicit UserRecordsDeletePublicRequest(std::string const& key)
        : key(key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsUpdateConcurrentRequest — Creates or replaces a player record with optimistic concurrency control
// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/concurrent/records/{key}
struct UserRecordsUpdateConcurrentRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsConcurrentRecordRequest body;

    explicit UserRecordsUpdateConcurrentRequest(std::string const& key, std::string const& user_id, models::ModelsConcurrentRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> response_body;
};

// UserRecordsUpdateConcurrentPublicRequest — Creates or replaces a public player record with optimistic concurrency control
// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/concurrent/records/{key}/public
struct UserRecordsUpdateConcurrentPublicRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsConcurrentRecordRequest body;

    explicit UserRecordsUpdateConcurrentPublicRequest(std::string const& key, std::string const& user_id, models::ModelsConcurrentRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> response_body;
};

// UserRecordsListPublicRequest — Lists public record keys for a player
// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/public
struct UserRecordsListPublicRequest {
    // Required fields
    std::string user_id;

    explicit UserRecordsListPublicRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::vector<std::string>> tags;
};

// UserRecordsBulkGetPublicRequest — Retrieves public records for a player in bulk
// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/public/bulk
struct UserRecordsBulkGetPublicRequest {
    // Required fields
    std::string user_id;
    models::ModelsBulkGetPlayerRecordsRequest body;

    explicit UserRecordsBulkGetPublicRequest(std::string const& user_id, models::ModelsBulkGetPlayerRecordsRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsGetRequest — Retrieves a player record
// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}
struct UserRecordsGetRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsGetRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsUpdateRequest — Creates or replaces a player record
// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}
struct UserRecordsUpdateRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerRecordRequest body;

    explicit UserRecordsUpdateRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsCreateRequest — Creates or appends to a player record
// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}
struct UserRecordsCreateRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerRecordRequest body;

    explicit UserRecordsCreateRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsDeleteRequest — Deletes a player record
// DELETE /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}
struct UserRecordsDeleteRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsDeleteRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsGetPublicRequest — Retrieves a player's public record
// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}/public
struct UserRecordsGetPublicRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsGetPublicRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsUpdatePublicRequest — Creates or replaces a public player record
// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}/public
struct UserRecordsUpdatePublicRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerRecordRequest body;

    explicit UserRecordsUpdatePublicRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsCreatePublicRequest — Creates or appends to a public player record
// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}/public
struct UserRecordsCreatePublicRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerRecordRequest body;

    explicit UserRecordsCreatePublicRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsResource handles public-scoped user-records operations.
class UserRecordsResource {
public:
    explicit UserRecordsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserRecordsResource(UserRecordsResource const&) = delete;
    UserRecordsResource(UserRecordsResource&&) = default;
    auto operator=(UserRecordsResource const&) -> UserRecordsResource& = delete;
    auto operator=(UserRecordsResource&&) -> UserRecordsResource& = default;
    ~UserRecordsResource() = default;

    /// bulk_get_public_by_key — Retrieves public records for players in bulk
    ///
    /// Retrieves a public player record for up to 20 players by user ID. The response includes only records with `is_public=true`.
    ///
    /// Required permission: NAMESPACE:{namespace}:PUBLIC:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/bulk/records/{key}/public
    [[nodiscard]] auto bulk_get_public_by_key(
        UserRecordsBulkGetPublicByKeyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/bulk/records/{key}/public");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my — Lists the current user's record keys
    ///
    /// Lists record keys belonging to the current user in the namespace. Supports pagination using `offset` and `limit`.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `tags`: Filter list by tags, max 5 tags per request
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/users/me/records
    [[nodiscard]] auto list_my(
        UserRecordsListMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListPlayerRecordKeysResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListPlayerRecordKeysResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/me/records");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListPlayerRecordKeysResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_my — Retrieves records for the current user in bulk
    ///
    /// Retrieves up to 20 records for the current user by key in a single request.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/me/records/bulk
    [[nodiscard]] auto bulk_get_my(
        UserRecordsBulkGetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/me/records/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_public — Deletes a player public record
    ///
    /// Deletes a player public record. Deprecated. Use the POST or PUT player record operations with `__META` instead.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /cloudsave/v1/namespaces/{namespace}/users/me/records/{key}/public
    [[nodiscard]] auto delete_public(
        UserRecordsDeletePublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/me/records/{key}/public");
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

    /// update_concurrent — Creates or replaces a player record with optimistic concurrency control
    ///
    /// Creates a new player record or replaces an existing one. Replace behavior overwrites the entire record with the new JSON. Uses optimistic concurrency control: include `updatedAt` from the current record; the server returns 412 if the record has changed since the last fetch. `__META` is a reserved field; the server ignores it if included. For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `responseBody`: Flag to tell the service to return non empty response
    ///
    /// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/concurrent/records/{key}
    [[nodiscard]] auto update_concurrent(
        UserRecordsUpdateConcurrentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/concurrent/records/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.response_body.has_value())
                builder = builder.with_query_param("responseBody", req.response_body.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordConcurrentUpdateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_concurrent_public — Creates or replaces a public player record with optimistic concurrency control
    ///
    /// Creates a new public player record or replaces an existing one. Replace behavior overwrites the entire record with the new JSON. Uses optimistic concurrency control: include `updatedAt` from the current record; the server returns 412 if the record has changed since the last fetch. `__META` is a reserved field; the server ignores it if included. For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `responseBody`: Flag to tell the service to return non empty response
    ///
    /// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/concurrent/records/{key}/public
    [[nodiscard]] auto update_concurrent_public(
        UserRecordsUpdateConcurrentPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/concurrent/records/{key}/public");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.response_body.has_value())
                builder = builder.with_query_param("responseBody", req.response_body.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordConcurrentUpdateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_public — Lists public record keys for a player
    ///
    /// Lists public record keys for the specified player. Supports offset-based pagination using the `limit` and `offset` parameters. Use the `tags` parameter to filter results (up to 5 tags per request).
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:*:PUBLIC:CLOUDSAVE:RECORD [READ]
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
    /// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/public
    [[nodiscard]] auto list_public(
        UserRecordsListPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListPlayerRecordKeysResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListPlayerRecordKeysResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/records/public");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListPlayerRecordKeysResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_public — Retrieves public records for a player in bulk
    ///
    /// Retrieves public record keys and payloads for the specified player in bulk. Each call supports up to 20 keys.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:*:PUBLIC:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/public/bulk
    [[nodiscard]] auto bulk_get_public(
        UserRecordsBulkGetPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/records/public/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a player record
    ///
    /// Returns a player record by its key.
    ///
    /// **Private Record**: Only the user who owns the record can retrieve it.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}
    [[nodiscard]] auto get(
        UserRecordsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Creates or replaces a player record
    ///
    /// Creates a new player record or replaces an existing one. Replace behavior overwrites the entire record with the new JSON. Only the record owner can update an existing record. The `__META` field controls visibility: set `is_public` to `true` to make the record publicly readable (default: `false`). For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}
    [[nodiscard]] auto update(
        UserRecordsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates or appends to a player record
    ///
    /// Creates a new player record or appends fields to an existing one. Append merges new JSON into the existing record recursively — the merge preserves existing fields. Only the record owner can update an existing record. The `__META` field controls visibility: set `is_public` to `true` to make the record publicly readable (default: `false`). For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}
    [[nodiscard]] auto create(
        UserRecordsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a player record
    ///
    /// Delete player record by its key.
    /// Only user that own the player record could delete it.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}
    [[nodiscard]] auto delete_(
        UserRecordsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}");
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

    /// get_public — Retrieves a player's public record
    ///
    /// Retrieves a publicly visible record for the specified player. Only records with `is_public` set to `true` are accessible through this operation.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}/public
    [[nodiscard]] auto get_public(
        UserRecordsGetPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}/public");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_public — Creates or replaces a public player record
    ///
    /// Creates a new public player record or replaces an existing one. Replace behavior overwrites the entire record with the new JSON. `__META` is a reserved field; the server ignores it if included. **Deprecated**: use PUT `/records/{key}` with `__META.is_public: true` instead.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}/public
    [[nodiscard]] auto update_public(
        UserRecordsUpdatePublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}/public");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_public — Creates or appends to a public player record
    ///
    /// Creates a new public player record or appends fields to an existing one. Append merges new JSON into the existing record recursively — the merge preserves existing fields. `__META` is a reserved field; the server ignores it if included. **Deprecated**: use POST or PUT to `/records/{key}` with `__META.is_public: true` instead.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}/public
    [[nodiscard]] auto create_public(
        UserRecordsCreatePublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/namespaces/{namespace}/users/{userId}/records/{key}/public");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// UserRecordsBulkGetSizeRequest — Retrieves player record sizes in bulk
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/bulk/records/size
struct UserRecordsBulkGetSizeRequest {
    // Required fields
    models::ModelsBulkUserKeyRequest body;

    explicit UserRecordsBulkGetSizeRequest(models::ModelsBulkUserKeyRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsBulkUpdateByKeyRequest — Creates or replaces player records in bulk
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/records/{key}/bulk
struct UserRecordsBulkUpdateByKeyRequest {
    // Required fields
    std::string key;
    models::ModelsBulkUpdatePlayerRecordsByKeyRequest body;

    explicit UserRecordsBulkUpdateByKeyRequest(std::string const& key, models::ModelsBulkUpdatePlayerRecordsByKeyRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsBulkGetByKeyRequest — Retrieves player records by user IDs in bulk
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/records/{key}/bulk
struct UserRecordsBulkGetByKeyRequest {
    // Required fields
    std::string key;
    models::ModelsBulkUserIDsRequest body;

    explicit UserRecordsBulkGetByKeyRequest(std::string const& key, models::ModelsBulkUserIDsRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsUpdateConcurrentRequest — Creates or replaces a player private record with optimistic concurrency control
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/concurrent/records/{key}
struct UserRecordsUpdateConcurrentRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsAdminConcurrentRecordRequest body;

    explicit UserRecordsUpdateConcurrentRequest(std::string const& key, std::string const& user_id, models::ModelsAdminConcurrentRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> response_body;
};

// UserRecordsUpdateConcurrentPublicRequest — Creates or replaces a player public record with optimistic concurrency control
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/concurrent/records/{key}/public
struct UserRecordsUpdateConcurrentPublicRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsAdminConcurrentRecordRequest body;

    explicit UserRecordsUpdateConcurrentPublicRequest(std::string const& key, std::string const& user_id, models::ModelsAdminConcurrentRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> response_body;
};

// UserRecordsListByUserIdRequest — Lists player record keys
// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records
struct UserRecordsListByUserIdRequest {
    // Required fields
    std::string user_id;

    explicit UserRecordsListByUserIdRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> query;
    std::optional<std::vector<std::string>> tags;
};

// UserRecordsBulkUpdateRequest — Creates or replaces player records in bulk
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/bulk
struct UserRecordsBulkUpdateRequest {
    // Required fields
    std::string user_id;
    models::ModelsBulkUpdatePlayerRecordsRequest body;

    explicit UserRecordsBulkUpdateRequest(std::string const& user_id, models::ModelsBulkUpdatePlayerRecordsRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsBulkGetRequest — Retrieves player records by record keys in bulk
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/bulk
struct UserRecordsBulkGetRequest {
    // Required fields
    std::string user_id;
    models::ModelsBulkGetPlayerRecordsRequest body;

    explicit UserRecordsBulkGetRequest(std::string const& user_id, models::ModelsBulkGetPlayerRecordsRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsGetRequest — Retrieves a player record by key
// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}
struct UserRecordsGetRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsGetRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsUpdateRequest — Creates or replaces a player record
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}
struct UserRecordsUpdateRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerRecordRequest body;

    explicit UserRecordsUpdateRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsCreateRequest — Creates or appends a player record
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}
struct UserRecordsCreateRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerRecordRequest body;

    explicit UserRecordsCreateRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsDeleteRequest — Deletes a player record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}
struct UserRecordsDeleteRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsDeleteRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsGetPublicRequest — Retrieves a player public record
// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public
struct UserRecordsGetPublicRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsGetPublicRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsUpdatePublicRequest — Creates or replaces a player public record
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public
struct UserRecordsUpdatePublicRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerRecordRequest body;

    explicit UserRecordsUpdatePublicRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsCreatePublicRequest — Creates or appends a player public record
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public
struct UserRecordsCreatePublicRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsPlayerRecordRequest body;

    explicit UserRecordsCreatePublicRequest(std::string const& key, std::string const& user_id, models::ModelsPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsDeletePublicRequest — Deletes a player public record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public
struct UserRecordsDeletePublicRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsDeletePublicRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsGetSizeRequest — Retrieves the size of a player record
// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/size
struct UserRecordsGetSizeRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsGetSizeRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsResource handles admin-scoped user-records operations.
class UserRecordsResource {
public:
    explicit UserRecordsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserRecordsResource(UserRecordsResource const&) = delete;
    UserRecordsResource(UserRecordsResource&&) = default;
    auto operator=(UserRecordsResource const&) -> UserRecordsResource& = delete;
    auto operator=(UserRecordsResource&&) -> UserRecordsResource& = default;
    ~UserRecordsResource() = default;

    /// bulk_get_size — Retrieves player record sizes in bulk
    ///
    /// Retrieves record sizes for players by user ID and key in bulk, up to 20 entries per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/bulk/records/size
    [[nodiscard]] auto bulk_get_size(
        UserRecordsBulkGetSizeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetPlayerRecordSizeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetPlayerRecordSizeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/bulk/records/size");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetPlayerRecordSizeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_by_key — Creates or replaces player records in bulk
    ///
    /// Creates new player records or replaces existing ones in bulk for the specified namespace. Accepts up to 10 user IDs per request, with a total request size limit of 5 MB. For optimal performance, keep the request under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/records/{key}/bulk
    [[nodiscard]] auto bulk_update_by_key(
        UserRecordsBulkUpdateByKeyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsBulkUpdatePlayerRecordByKeyResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsBulkUpdatePlayerRecordByKeyResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/records/{key}/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsBulkUpdatePlayerRecordByKeyResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_by_key — Retrieves player records by user IDs in bulk
    ///
    /// Retrieves player record keys and values in bulk for the specified namespace. Accepts up to 20 user IDs per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/records/{key}/bulk
    [[nodiscard]] auto bulk_get_by_key(
        UserRecordsBulkGetByKeyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/records/{key}/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_concurrent — Creates or replaces a player private record with optimistic concurrency control
    ///
    /// Creates a new player private record or replaces an existing one for the specified user. Uses optimistic concurrency control: include the `updatedAt` timestamp from the latest fetch; if the record has changed since then, the server returns 412 and the client must re-fetch and retry.
    ///
    /// The `set_by` field controls which party can update the record: `SERVER` allows only server-side writes; `CLIENT` allows both. Defaults to `CLIENT`.
    ///
    /// `__META` is a reserved field name; do not use it in record values.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `responseBody`: Flag to tell the service to return non empty response
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/concurrent/records/{key}
    [[nodiscard]] auto update_concurrent(
        UserRecordsUpdateConcurrentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/concurrent/records/{key}");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.response_body.has_value())
                builder = builder.with_query_param("responseBody", req.response_body.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordConcurrentUpdateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_concurrent_public — Creates or replaces a player public record with optimistic concurrency control
    ///
    /// Creates a new player public record or replaces an existing one for the specified user. Uses optimistic concurrency control: include the `updatedAt` timestamp from the latest fetch; if the record has changed since then, the server returns 412 and the client must re-fetch and retry.
    ///
    /// The `set_by` field controls which party can update the record: `SERVER` allows only server-side writes; `CLIENT` allows both. Defaults to `CLIENT`.
    ///
    /// `__META` is a reserved field name; do not use it in record values.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `responseBody`: Flag to tell the service to return non empty response
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/concurrent/records/{key}/public
    [[nodiscard]] auto update_concurrent_public(
        UserRecordsUpdateConcurrentPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/concurrent/records/{key}/public");
            builder = builder.with_path_param("key", req.key);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.response_body.has_value())
                builder = builder.with_query_param("responseBody", req.response_body.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordConcurrentUpdateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_by_user_id — Lists player record keys
    ///
    /// Lists player record keys for a user in the specified namespace. Supports pagination using the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:RECORD [READ]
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
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records
    [[nodiscard]] auto list_by_user_id(
        UserRecordsListByUserIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListPlayerRecordKeysResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListPlayerRecordKeysResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListPlayerRecordKeysResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update — Creates or replaces player records in bulk
    ///
    /// Creates new player records or replaces existing ones in bulk for the specified user. Accepts up to 10 records per request, with a total request size limit of 5 MB. For optimal performance, keep the request under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/bulk
    [[nodiscard]] auto bulk_update(
        UserRecordsBulkUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsBulkUpdatePlayerRecordResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsBulkUpdatePlayerRecordResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsBulkUpdatePlayerRecordResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves player records by record keys in bulk
    ///
    /// Retrieves player record keys and values in bulk for the specified user. Accepts up to 20 keys per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/bulk
    [[nodiscard]] auto bulk_get(
        UserRecordsBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetAdminPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetAdminPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetAdminPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a player record by key
    ///
    /// Get a record in user-level (arbitrary JSON data) by its key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}
    [[nodiscard]] auto get(
        UserRecordsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Creates or replaces a player record
    ///
    /// Creates a new player record or replaces an existing one for the specified user. Replace behavior overwrites the entire record with the new JSON.
    ///
    /// Include record metadata using the `__META` field in the record object. Supported metadata:
    /// - `set_by`: Controls which party can update the record. `SERVER` allows only server-side writes; `CLIENT` allows both. Defaults to `CLIENT`.
    /// - `is_public`: Whether the record is publicly readable. Defaults to `false`.
    /// - `tags`: Array of strings for categorising the record.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}
    [[nodiscard]] auto update(
        UserRecordsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates or appends a player record
    ///
    /// Creates a new player record or appends to an existing one for the specified user. Append behavior merges JSON objects recursively: the merge preserves existing keys and adds new ones.
    ///
    /// Include record metadata using the `__META` field in the record object. Supported metadata:
    /// - `set_by`: Controls which party can update the record. `SERVER` allows only server-side writes; `CLIENT` allows both. Defaults to `CLIENT`.
    /// - `is_public`: Whether the record is publicly readable. Defaults to `false`.
    /// - `tags`: Array of strings for categorising the record.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}
    [[nodiscard]] auto create(
        UserRecordsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a player record
    ///
    /// Delete a record (arbitrary JSON data) in user-level with given key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}
    [[nodiscard]] auto delete_(
        UserRecordsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}");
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

    /// get_public — Retrieves a player public record
    ///
    /// Get a record in user-level (arbitrary JSON data) by its key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public
    [[nodiscard]] auto get_public(
        UserRecordsGetPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_public — Creates or replaces a player public record
    ///
    /// Creates a new player public record or replaces an existing one. Replace behavior overwrites the entire record with the new JSON. Deprecated. Use the POST or PUT player record operations with `__META` instead.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public
    [[nodiscard]] auto update_public(
        UserRecordsUpdatePublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_public — Creates or appends a player public record
    ///
    /// Creates a new player public record or appends to an existing one. Append behavior merges new JSON keys into the existing record without removing existing keys. Deprecated. Use the POST or PUT player record operations with `__META` instead.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public
    [[nodiscard]] auto create_public(
        UserRecordsCreatePublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_public — Deletes a player public record
    ///
    /// Deletes a player public record. Deprecated. Use the POST or PUT player record operations with `__META` instead.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PUBLIC:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public
    [[nodiscard]] auto delete_public(
        UserRecordsDeletePublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/public");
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

    /// get_size — Retrieves the size of a player record
    ///
    /// Returns the storage size in bytes of the specified player record. Useful for quota management and storage monitoring.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/size
    [[nodiscard]] auto get_size(
        UserRecordsGetSizeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordSizeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordSizeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/records/{key}/size");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPlayerRecordSizeResponse>();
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

#endif // !ACCELBYTE_CLOUD_SAVE_USER_RECORDS_RESOURCE_H_