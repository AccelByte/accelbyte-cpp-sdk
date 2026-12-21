// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_TYPES_RESOURCE_H_
#define ACCELBYTE_UGC_TYPES_RESOURCE_H_

#include "models/UgcModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::ugc {

// TypesListRequest — Lists available content types in a namespace
// GET /ugc/v1/public/namespaces/{namespace}/types
struct TypesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// TypesResource handles public-scoped types operations.
class TypesResource {
public:
    explicit TypesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TypesResource(TypesResource const&) = delete;
    TypesResource(TypesResource&&) = default;
    auto operator=(TypesResource const&) -> TypesResource& = delete;
    auto operator=(TypesResource&&) -> TypesResource& = default;
    ~TypesResource() = default;

    /// list — Lists available content types in a namespace
    ///
    /// Get available types paginated
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/types
    [[nodiscard]] auto list(
        TypesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGetTypeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGetTypeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/types");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGetTypeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// TypesListRequest — Lists available content types in a namespace
// GET /ugc/v1/admin/namespaces/{namespace}/types
struct TypesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// TypesCreateRequest — Creates a type and subtype in the namespace
// POST /ugc/v1/admin/namespaces/{namespace}/types
struct TypesCreateRequest {
    // Required fields
    models::ModelsCreateTypeRequest body;

    explicit TypesCreateRequest(models::ModelsCreateTypeRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TypesUpdateRequest — Updates a type and its subtypes
// PUT /ugc/v1/admin/namespaces/{namespace}/types/{typeId}
struct TypesUpdateRequest {
    // Required fields
    std::string type_id;
    models::ModelsCreateTypeRequest body;

    explicit TypesUpdateRequest(std::string const& type_id, models::ModelsCreateTypeRequest const& body)
        : type_id(type_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TypesDeleteRequest — Deletes a type by ID
// DELETE /ugc/v1/admin/namespaces/{namespace}/types/{typeId}
struct TypesDeleteRequest {
    // Required fields
    std::string type_id;

    explicit TypesDeleteRequest(std::string const& type_id)
        : type_id(type_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TypesResource handles admin-scoped types operations.
class TypesResource {
public:
    explicit TypesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TypesResource(TypesResource const&) = delete;
    TypesResource(TypesResource&&) = default;
    auto operator=(TypesResource const&) -> TypesResource& = delete;
    auto operator=(TypesResource&&) -> TypesResource& = default;
    ~TypesResource() = default;

    /// list — Lists available content types in a namespace
    ///
    /// Get available types paginated
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:UGCCONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/types
    [[nodiscard]] auto list(
        TypesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedGetTypeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedGetTypeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/types");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedGetTypeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a type and subtype in the namespace
    ///
    /// Creates a new type and subtype
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:UGCCONFIG [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/admin/namespaces/{namespace}/types
    [[nodiscard]] auto create(
        TypesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateTypeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateTypeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/types");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateTypeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a type and its subtypes
    ///
    /// Updates a type and subtype
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:UGCCONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `typeId`: Unique identifier of the type to update.
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/types/{typeId}
    [[nodiscard]] auto update(
        TypesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateTypeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateTypeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/types/{typeId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("typeId", req.type_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateTypeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a type by ID
    ///
    /// Delete existing type
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:UGCCONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `typeId`: Unique identifier of the type to delete.
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/types/{typeId}
    [[nodiscard]] auto delete_(
        TypesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/types/{typeId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("typeId", req.type_id);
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

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_TYPES_RESOURCE_H_