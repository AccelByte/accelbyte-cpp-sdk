// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_REVOCATIONS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_REVOCATIONS_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

namespace admin {

// RevocationsGetConfigRequest — Retrieves the revocation configuration for a namespace
// GET /platform/admin/namespaces/{namespace}/revocation/config
struct RevocationsGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// RevocationsUpdateConfigRequest — Updates the revocation configuration for a namespace
// PUT /platform/admin/namespaces/{namespace}/revocation/config
struct RevocationsUpdateConfigRequest {
    // Required fields
    models::RevocationConfigUpdate body;

    explicit RevocationsUpdateConfigRequest(models::RevocationConfigUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RevocationsDeleteConfigRequest — Deletes the revocation config for a namespace
// DELETE /platform/admin/namespaces/{namespace}/revocation/config
struct RevocationsDeleteConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// RevocationsGetHistoryRequest — Queries revocation histories in a namespace
// GET /platform/admin/namespaces/{namespace}/revocation/history
struct RevocationsGetHistoryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_time;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> source;
    std::optional<std::string> start_time;
    std::optional<std::string> status;
    std::optional<std::string> transaction_id;
    std::optional<std::string> user_id;
};

// RevocationsExecuteRequest — Performs a revocation for a user
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/revocation
struct RevocationsExecuteRequest {
    // Required fields
    std::string user_id;
    models::RevocationRequest body;

    explicit RevocationsExecuteRequest(std::string const& user_id, models::RevocationRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RevocationsResource handles admin-scoped revocations operations.
class RevocationsResource {
public:
    explicit RevocationsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RevocationsResource(RevocationsResource const&) = delete;
    RevocationsResource(RevocationsResource&&) = default;
    auto operator=(RevocationsResource const&) -> RevocationsResource& = delete;
    auto operator=(RevocationsResource&&) -> RevocationsResource& = default;
    ~RevocationsResource() = default;

    /// get_config — Retrieves the revocation configuration for a namespace
    ///
    /// Get revocation configuration. Other detail info: Returns: Revocation config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REVOCATION[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/revocation/config
    [[nodiscard]] auto get_config(
        RevocationsGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RevocationConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RevocationConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/revocation/config");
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
                return nlohmann::json::parse(resp.body).get<models::RevocationConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the revocation configuration for a namespace
    ///
    /// Update revocation configuration. Other detail info: Returns: Revocation config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REVOCATION[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/revocation/config
    [[nodiscard]] auto update_config(
        RevocationsUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RevocationConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RevocationConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/revocation/config");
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
                return nlohmann::json::parse(resp.body).get<models::RevocationConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_config — Deletes the revocation config for a namespace
    ///
    /// Delete revocation config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REVOCATION[DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/revocation/config
    [[nodiscard]] auto delete_config(
        RevocationsDeleteConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/revocation/config");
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

    /// get_history — Queries revocation histories in a namespace
    ///
    /// Queries revocation histories in the namespace. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REVOCATION[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endTime`: End time is exclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZ
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `source`: Revocation source filter.
    /// - `startTime`: Start time is inclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZ
    /// - `status`: Revocation status filter.
    /// - `transactionId`: Transaction ID to filter by.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/revocation/history
    [[nodiscard]] auto get_history(
        RevocationsGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RevocationHistoryPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RevocationHistoryPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/revocation/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end_time.has_value())
                builder = builder.with_query_param("endTime", req.end_time.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.source.has_value())
                builder = builder.with_query_param("source", req.source.value());
            if (req.start_time.has_value())
                builder = builder.with_query_param("startTime", req.start_time.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.transaction_id.has_value())
                builder = builder.with_query_param("transactionId", req.transaction_id.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RevocationHistoryPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// execute — Performs a revocation for a user
    ///
    /// Performs a revocation for a user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:REVOCATION[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/revocation
    [[nodiscard]] auto execute(
        RevocationsExecuteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RevocationResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RevocationResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/revocation");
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
                return nlohmann::json::parse(resp.body).get<models::RevocationResult>();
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

#endif // !ACCELBYTE_PLATFORM_REVOCATIONS_RESOURCE_H_