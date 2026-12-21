// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHAT_PROFANITY_RESOURCE_H_
#define ACCELBYTE_CHAT_PROFANITY_RESOURCE_H_

#include "models/ChatModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::chat {

namespace admin {

// ProfanityQueryRequest — Queries the profanity word dictionary
// GET /chat/v1/admin/profanity/namespaces/{namespace}/dictionary
struct ProfanityQueryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> filter_mask;
    std::optional<bool> include_children;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> parent_id;
    std::optional<std::string> start_with;
    std::optional<std::string> word_type;
};

// ProfanityCreateRequest — Adds a profanity word to the namespace dictionary
// POST /chat/v1/admin/profanity/namespaces/{namespace}/dictionary
struct ProfanityCreateRequest {
    // Required fields
    models::ModelsDictionaryInsertRequest body;

    explicit ProfanityCreateRequest(models::ModelsDictionaryInsertRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfanityBulkCreateRequest — Adds profanity words to the namespace dictionary in bulk
// POST /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/bulk
struct ProfanityBulkCreateRequest {
    // Required fields
    models::ModelsDictionaryInsertBulkRequest body;

    explicit ProfanityBulkCreateRequest(models::ModelsDictionaryInsertBulkRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfanityExportRequest — Exports profanity words from the dictionary
// GET /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/export
struct ProfanityExportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfanityListGroupsRequest — Lists profanity word groups
// GET /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/group
struct ProfanityListGroupsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ProfanityImportRequest — Imports profanity words from a file
// POST /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/import
struct ProfanityImportRequest {
    // Required fields
    accelbyte::FilePart file;

    explicit ProfanityImportRequest(accelbyte::FilePart const& file)
        : file(file) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> action;
    std::optional<bool> show_result;
};

// ProfanityUpdateRequest — Updates a profanity word in the dictionary
// PUT /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/{id}
struct ProfanityUpdateRequest {
    // Required fields
    std::string id;
    models::ModelsDictionaryUpdateRequest body;

    explicit ProfanityUpdateRequest(std::string const& id, models::ModelsDictionaryUpdateRequest const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfanityDeleteRequest — Deletes a profanity word from the dictionary
// DELETE /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/{id}
struct ProfanityDeleteRequest {
    // Required fields
    std::string id;

    explicit ProfanityDeleteRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfanityResource handles admin-scoped profanity operations.
class ProfanityResource {
public:
    explicit ProfanityResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ProfanityResource(ProfanityResource const&) = delete;
    ProfanityResource(ProfanityResource&&) = default;
    auto operator=(ProfanityResource const&) -> ProfanityResource& = delete;
    auto operator=(ProfanityResource&&) -> ProfanityResource& = default;
    ~ProfanityResource() = default;

    /// query — Queries the profanity word dictionary
    ///
    /// Queries the profanity word dictionary for a namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:PROFANITY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `filterMask`: Glob pattern to filter words by.
    /// - `includeChildren`: Include false positives and false negatives
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `parentId`: Parent ID of the word
    /// - `startWith`: Word start with
    /// - `wordType`: The word classification. Valid values: PROFANITY, FALSEPOSITIVE, FALSENEGATIVE.
    ///
    /// GET /chat/v1/admin/profanity/namespaces/{namespace}/dictionary
    [[nodiscard]] auto query(
        ProfanityQueryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDictionaryQueryResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDictionaryQueryResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/profanity/namespaces/{namespace}/dictionary");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.filter_mask.has_value())
                builder = builder.with_query_param("filterMask", req.filter_mask.value());
            if (req.include_children.has_value())
                builder = builder.with_query_param("includeChildren", req.include_children.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.parent_id.has_value())
                builder = builder.with_query_param("parentId", req.parent_id.value());
            if (req.start_with.has_value())
                builder = builder.with_query_param("startWith", req.start_with.value());
            if (req.word_type.has_value())
                builder = builder.with_query_param("wordType", req.word_type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsDictionaryQueryResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Adds a profanity word to the namespace dictionary
    ///
    /// Insert new word for profanity censor
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:PROFANITY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /chat/v1/admin/profanity/namespaces/{namespace}/dictionary
    [[nodiscard]] auto create(
        ProfanityCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDictionary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDictionary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/v1/admin/profanity/namespaces/{namespace}/dictionary");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsDictionary>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_create — Adds profanity words to the namespace dictionary in bulk
    ///
    /// Bulk insert new word for profanity censor
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:PROFANITY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/bulk
    [[nodiscard]] auto bulk_create(
        ProfanityBulkCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/v1/admin/profanity/namespaces/{namespace}/dictionary/bulk");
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

    /// export — Exports profanity words from the dictionary
    ///
    /// Export profanity words
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:PROFANITY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/export
    [[nodiscard]] auto export_(
        ProfanityExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDictionaryExport, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDictionaryExport, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/profanity/namespaces/{namespace}/dictionary/export");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsDictionaryExport>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_groups — Lists profanity word groups
    ///
    /// Lists profanity word groups for a namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:PROFANITY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/group
    [[nodiscard]] auto list_groups(
        ProfanityListGroupsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsDictionaryGroup>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsDictionaryGroup>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/profanity/namespaces/{namespace}/dictionary/group");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsDictionaryGroup>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// import — Imports profanity words from a file
    ///
    /// Import profanity words
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:PROFANITY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `action`: Conflict resolution strategy for duplicate words. Valid values: REPLACE (update existing), FULLREPLACE (replace all and remove non-imported), LEAVEOUT (skip duplicates).
    /// - `showResult`: When true, returns the list of imported words in the response.
    /// - `file`: The profanity word list file to import.
    ///
    /// POST /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/import
    [[nodiscard]] auto import(
        ProfanityImportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDictionaryImportResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDictionaryImportResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/v1/admin/profanity/namespaces/{namespace}/dictionary/import");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.action.has_value())
                builder = builder.with_query_param("action", req.action.value());
            if (req.show_result.has_value())
                builder = builder.with_query_param("showResult", req.show_result.value() ? "true" : "false");
            builder = builder.with_multipart_file("file", req.file);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsDictionaryImportResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a profanity word in the dictionary
    ///
    /// Update profanity word
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:PROFANITY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Id of the dictionary
    /// - `namespace`: Game namespace
    ///
    /// PUT /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/{id}
    [[nodiscard]] auto update(
        ProfanityUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDictionary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDictionary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/chat/v1/admin/profanity/namespaces/{namespace}/dictionary/{id}");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsDictionary>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a profanity word from the dictionary
    ///
    /// Delete profanity words.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:PROFANITY [DELETE]
    ///
    /// Request fields:
    ///
    /// - `id`: Id of the dictionary
    /// - `namespace`: Game namespace
    ///
    /// DELETE /chat/v1/admin/profanity/namespaces/{namespace}/dictionary/{id}
    [[nodiscard]] auto delete_(
        ProfanityDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/chat/v1/admin/profanity/namespaces/{namespace}/dictionary/{id}");
            builder = builder.with_path_param("id", req.id);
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

} // namespace accelbyte::chat

#endif // !ACCELBYTE_CHAT_PROFANITY_RESOURCE_H_