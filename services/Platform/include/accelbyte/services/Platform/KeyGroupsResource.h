// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_KEY_GROUPS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_KEY_GROUPS_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

namespace admin {

// KeyGroupsListRequest — Queries key groups by name or tag
// GET /platform/admin/namespaces/{namespace}/keygroups
struct KeyGroupsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<std::string> name;
    std::optional<int32_t> offset;
    std::optional<std::string> tag;
};

// KeyGroupsCreateRequest — Creates a key group
// POST /platform/admin/namespaces/{namespace}/keygroups
struct KeyGroupsCreateRequest {
    // Required fields
    models::KeyGroupCreate body;

    explicit KeyGroupsCreateRequest(models::KeyGroupCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyGroupsGetRequest — Retrieves a key group by identifier
// GET /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}
struct KeyGroupsGetRequest {
    // Required fields
    std::string key_group_id;

    explicit KeyGroupsGetRequest(std::string const& key_group_id)
        : key_group_id(key_group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyGroupsUpdateRequest — Updates a key group
// PUT /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}
struct KeyGroupsUpdateRequest {
    // Required fields
    std::string key_group_id;
    models::KeyGroupUpdate body;

    explicit KeyGroupsUpdateRequest(std::string const& key_group_id, models::KeyGroupUpdate const& body)
        : key_group_id(key_group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyGroupsGetDynamicRequest — Retrieves dynamic data for a key group
// GET /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}/dynamic
struct KeyGroupsGetDynamicRequest {
    // Required fields
    std::string key_group_id;

    explicit KeyGroupsGetDynamicRequest(std::string const& key_group_id)
        : key_group_id(key_group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// KeyGroupsListKeysRequest — Lists keys in a key group
// GET /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}/keys
struct KeyGroupsListKeysRequest {
    // Required fields
    std::string key_group_id;

    explicit KeyGroupsListKeysRequest(std::string const& key_group_id)
        : key_group_id(key_group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> status;
};

// KeyGroupsUploadKeysRequest — Uploads keys from a CSV file to a key group
// POST /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}/keys
struct KeyGroupsUploadKeysRequest {
    // Required fields
    std::string key_group_id;

    explicit KeyGroupsUploadKeysRequest(std::string const& key_group_id)
        : key_group_id(key_group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
};

// KeyGroupsResource handles admin-scoped key-groups operations.
class KeyGroupsResource {
public:
    explicit KeyGroupsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    KeyGroupsResource(KeyGroupsResource const&) = delete;
    KeyGroupsResource(KeyGroupsResource&&) = default;
    auto operator=(KeyGroupsResource const&) -> KeyGroupsResource& = delete;
    auto operator=(KeyGroupsResource&&) -> KeyGroupsResource& = default;
    ~KeyGroupsResource() = default;

    /// list — Queries key groups by name or tag
    ///
    /// Queries key groups in the namespace. Filters by name (fuzzy match) or tag. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:KEYGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Name filter for fuzzy match search.
    /// - `offset`: Number of results to skip for pagination
    /// - `tag`: Tag filter for key group search.
    ///
    /// GET /platform/admin/namespaces/{namespace}/keygroups
    [[nodiscard]] auto list(
        KeyGroupsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::KeyGroupPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::KeyGroupPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/keygroups");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.tag.has_value())
                builder = builder.with_query_param("tag", req.tag.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::KeyGroupPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a key group
    ///
    /// Create key group. Other detail info: Returns: created key group
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:KEYGROUP [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/keygroups
    [[nodiscard]] auto create(
        KeyGroupsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::KeyGroupInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::KeyGroupInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/keygroups");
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
                return nlohmann::json::parse(resp.body).get<models::KeyGroupInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a key group by identifier
    ///
    /// Get key group. Other detail info: Returns: key group info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:KEYGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `keyGroupId`: Key group identifier to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}
    [[nodiscard]] auto get(
        KeyGroupsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::KeyGroupInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::KeyGroupInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}");
            builder = builder.with_path_param("keyGroupId", req.key_group_id);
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
                return nlohmann::json::parse(resp.body).get<models::KeyGroupInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a key group
    ///
    /// Update key group. Other detail info: Returns: updated key group
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:KEYGROUP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `keyGroupId`: Key group identifier to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}
    [[nodiscard]] auto update(
        KeyGroupsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::KeyGroupInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::KeyGroupInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}");
            builder = builder.with_path_param("keyGroupId", req.key_group_id);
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
                return nlohmann::json::parse(resp.body).get<models::KeyGroupInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_dynamic — Retrieves dynamic data for a key group
    ///
    /// Get key group dynamic. Other detail info: Returns: key group info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:KEYGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `keyGroupId`: Key group identifier to retrieve dynamic data for.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}/dynamic
    [[nodiscard]] auto get_dynamic(
        KeyGroupsGetDynamicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::KeyGroupDynamicInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::KeyGroupDynamicInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}/dynamic");
            builder = builder.with_path_param("keyGroupId", req.key_group_id);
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
                return nlohmann::json::parse(resp.body).get<models::KeyGroupDynamicInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_keys — Lists keys in a key group
    ///
    /// Lists keys in the key group. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:KEYGROUP [READ]
    ///
    /// Request fields:
    ///
    /// - `keyGroupId`: Key group identifier to list keys for.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `status`: Key status filter (e.g., ACTIVE, ACQUIRED).
    ///
    /// GET /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}/keys
    [[nodiscard]] auto list_keys(
        KeyGroupsListKeysRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::KeyPagingSliceResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::KeyPagingSliceResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}/keys");
            builder = builder.with_path_param("keyGroupId", req.key_group_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::KeyPagingSliceResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upload_keys — Uploads keys from a CSV file to a key group
    ///
    /// Uploads keys in CSV format to the specified key group.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:KEYGROUP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `keyGroupId`: Key group identifier to upload keys to.
    /// - `namespace`: Game namespace
    /// - `file`: CSV file containing keys to upload.
    ///
    /// POST /platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}/keys
    [[nodiscard]] auto upload_keys(
        KeyGroupsUploadKeysRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkOperationResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkOperationResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/keygroups/{keyGroupId}/keys");
            builder = builder.with_path_param("keyGroupId", req.key_group_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::BulkOperationResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_KEY_GROUPS_RESOURCE_H_