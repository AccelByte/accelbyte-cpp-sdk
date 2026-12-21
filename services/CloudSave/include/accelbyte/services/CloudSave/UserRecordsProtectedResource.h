// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CLOUD_SAVE_USER_RECORDS_PROTECTED_RESOURCE_H_
#define ACCELBYTE_CLOUD_SAVE_USER_RECORDS_PROTECTED_RESOURCE_H_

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

// UserRecordsProtectedBulkGetByKeyRequest — Retrieves admin player records by user IDs in bulk
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/adminrecords/{key}/bulk
struct UserRecordsProtectedBulkGetByKeyRequest {
    // Required fields
    std::string key;
    models::ModelsBulkUserIDsRequest body;

    explicit UserRecordsProtectedBulkGetByKeyRequest(std::string const& key, models::ModelsBulkUserIDsRequest const& body)
        : key(key), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsProtectedListRequest — Lists admin player record keys
// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords
struct UserRecordsProtectedListRequest {
    // Required fields
    std::string user_id;

    explicit UserRecordsProtectedListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> query;
    std::optional<std::vector<std::string>> tags;
};

// UserRecordsProtectedBulkGetRequest — Retrieves admin player records by key in bulk
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/bulk
struct UserRecordsProtectedBulkGetRequest {
    // Required fields
    std::string user_id;
    models::ModelsBulkGetAdminPlayerRecordRequest body;

    explicit UserRecordsProtectedBulkGetRequest(std::string const& user_id, models::ModelsBulkGetAdminPlayerRecordRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsProtectedGetRequest — Retrieves an admin player record by key
// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}
struct UserRecordsProtectedGetRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsProtectedGetRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsProtectedUpdateRequest — Creates or replaces an admin player record
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}
struct UserRecordsProtectedUpdateRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsAdminPlayerRecordRequest body;

    explicit UserRecordsProtectedUpdateRequest(std::string const& key, std::string const& user_id, models::ModelsAdminPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsProtectedCreateRequest — Creates or appends an admin player record
// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}
struct UserRecordsProtectedCreateRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsAdminPlayerRecordRequest body;

    explicit UserRecordsProtectedCreateRequest(std::string const& key, std::string const& user_id, models::ModelsAdminPlayerRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsProtectedDeleteRequest — Deletes an admin player record
// DELETE /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}
struct UserRecordsProtectedDeleteRequest {
    // Required fields
    std::string key;
    std::string user_id;

    explicit UserRecordsProtectedDeleteRequest(std::string const& key, std::string const& user_id)
        : key(key), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserRecordsProtectedUpdateConcurrentRequest — Creates or replaces an admin player record with optimistic concurrency control
// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/concurrent/adminrecords/{key}
struct UserRecordsProtectedUpdateConcurrentRequest {
    // Required fields
    std::string key;
    std::string user_id;
    models::ModelsAdminPlayerConcurrentRecordRequest body;

    explicit UserRecordsProtectedUpdateConcurrentRequest(std::string const& key, std::string const& user_id, models::ModelsAdminPlayerConcurrentRecordRequest const& body)
        : key(key), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> response_body;
};

// UserRecordsProtectedResource handles admin-scoped user-records-protected operations.
class UserRecordsProtectedResource {
public:
    explicit UserRecordsProtectedResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserRecordsProtectedResource(UserRecordsProtectedResource const&) = delete;
    UserRecordsProtectedResource(UserRecordsProtectedResource&&) = default;
    auto operator=(UserRecordsProtectedResource const&) -> UserRecordsProtectedResource& = delete;
    auto operator=(UserRecordsProtectedResource&&) -> UserRecordsProtectedResource& = default;
    ~UserRecordsProtectedResource() = default;

    /// bulk_get_by_key — Retrieves admin player records by user IDs in bulk
    ///
    /// Bulk get admin player record by userIds, max allowed 20 at a time.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin player record.
    /// - `namespace`: Game namespace
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/adminrecords/{key}/bulk
    [[nodiscard]] auto bulk_get_by_key(
        UserRecordsProtectedBulkGetByKeyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetAdminPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetAdminPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/adminrecords/{key}/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkGetAdminPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists admin player record keys
    ///
    /// Lists admin player record keys for a user in the specified namespace. Supports pagination using the `limit` and `offset` query parameters.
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
    /// - `query`: Query, search admin player records by key
    /// - `tags`: Filter list by tags, max 5 tags per request
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords
    [[nodiscard]] auto list(
        UserRecordsProtectedListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListAdminPlayerRecordKeysResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListAdminPlayerRecordKeysResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListAdminPlayerRecordKeysResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves admin player records by key in bulk
    ///
    /// Retrieves admin player records by key for a user in bulk. Accepts up to 20 keys per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/bulk
    [[nodiscard]] auto bulk_get(
        UserRecordsProtectedBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkGetAdminPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkGetAdminPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/bulk");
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

    /// get — Retrieves an admin player record by key
    ///
    /// Get a admin record in user-level (arbitrary JSON data) by its key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}
    [[nodiscard]] auto get(
        UserRecordsProtectedGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAdminPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAdminPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAdminPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Creates or replaces an admin player record
    ///
    /// Creates a new admin player record or replaces an existing one for the specified user. Replace behavior overwrites the entire record with the new JSON.
    ///
    /// Include record metadata using the `__META` field in the record object. Supported metadata:
    /// - `tags`: Array of strings for categorising the record.
    /// - `ttl_config`: TTL configuration; set `action` to `DELETE` to remove the record when it expires.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}
    [[nodiscard]] auto update(
        UserRecordsProtectedUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAdminPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAdminPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAdminPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates or appends an admin player record
    ///
    /// Creates a new admin player record or appends to an existing one for the specified user. Append behavior merges JSON objects recursively: the merge preserves existing keys and adds new ones.
    ///
    /// Include record metadata using the `__META` field in the record object. Supported metadata:
    /// - `tags`: Array of strings for categorising the record.
    /// - `ttl_config`: TTL configuration; set `action` to `DELETE` to remove the record when it expires.
    ///
    /// For optimal performance, keep the record under 250 KB.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}
    [[nodiscard]] auto create(
        UserRecordsProtectedCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAdminPlayerRecordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAdminPlayerRecordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAdminPlayerRecordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an admin player record
    ///
    /// Delete a record (arbitrary JSON data) in user-level with given key.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CLOUDSAVE:RECORD [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `key`: Unique key identifying the admin player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}
    [[nodiscard]] auto delete_(
        UserRecordsProtectedDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/adminrecords/{key}");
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

    /// update_concurrent — Creates or replaces an admin player record with optimistic concurrency control
    ///
    /// Creates a new admin player record or replaces an existing one for the specified user. Uses optimistic concurrency control: include the `updatedAt` timestamp from the latest fetch; if the record has changed since then, the server returns 412 and the client must re-fetch and retry.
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
    /// - `key`: Unique key identifying the admin player record.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `responseBody`: Flag to tell the service to return non empty response
    ///
    /// PUT /cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/concurrent/adminrecords/{key}
    [[nodiscard]] auto update_concurrent(
        UserRecordsProtectedUpdateConcurrentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPlayerRecordConcurrentUpdateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/cloudsave/v1/admin/namespaces/{namespace}/users/{userId}/concurrent/adminrecords/{key}");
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::cloud_save

#endif // !ACCELBYTE_CLOUD_SAVE_USER_RECORDS_PROTECTED_RESOURCE_H_