// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHALLENGE_ASSIGNMENT_PLUGINS_RESOURCE_H_
#define ACCELBYTE_CHALLENGE_ASSIGNMENT_PLUGINS_RESOURCE_H_

#include "models/ChallengeModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::challenge {

namespace admin {

// AssignmentPluginsGetRequest — Retrieves the assignment plugin
// GET /challenge/v1/admin/namespaces/{namespace}/plugins/assignment
struct AssignmentPluginsGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AssignmentPluginsUpdateRequest — Updates the assignment plugin
// PUT /challenge/v1/admin/namespaces/{namespace}/plugins/assignment
struct AssignmentPluginsUpdateRequest {
    // Required fields
    models::ModelPluginAssignmentRequest body;

    explicit AssignmentPluginsUpdateRequest(models::ModelPluginAssignmentRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AssignmentPluginsCreateRequest — Creates an assignment plugin
// POST /challenge/v1/admin/namespaces/{namespace}/plugins/assignment
struct AssignmentPluginsCreateRequest {
    // Required fields
    models::ModelPluginAssignmentRequest body;

    explicit AssignmentPluginsCreateRequest(models::ModelPluginAssignmentRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AssignmentPluginsDeleteRequest — Deletes the assignment plugin
// DELETE /challenge/v1/admin/namespaces/{namespace}/plugins/assignment
struct AssignmentPluginsDeleteRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AssignmentPluginsResource handles admin-scoped assignment-plugins operations.
class AssignmentPluginsResource {
public:
    explicit AssignmentPluginsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AssignmentPluginsResource(AssignmentPluginsResource const&) = delete;
    AssignmentPluginsResource(AssignmentPluginsResource&&) = default;
    auto operator=(AssignmentPluginsResource const&) -> AssignmentPluginsResource& = delete;
    auto operator=(AssignmentPluginsResource&&) -> AssignmentPluginsResource& = default;
    ~AssignmentPluginsResource() = default;

    /// get — Retrieves the assignment plugin
    ///
    /// Retrieves the assignment plugin configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:PLUGIN [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/plugins/assignment
    [[nodiscard]] auto get(
        AssignmentPluginsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPluginAssignmentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPluginAssignmentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/plugins/assignment");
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
                return nlohmann::json::parse(resp.body).get<models::ModelPluginAssignmentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates the assignment plugin
    ///
    /// Updates the assignment plugin configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:PLUGIN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /challenge/v1/admin/namespaces/{namespace}/plugins/assignment
    [[nodiscard]] auto update(
        AssignmentPluginsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPluginAssignmentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPluginAssignmentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/plugins/assignment");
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
                return nlohmann::json::parse(resp.body).get<models::ModelPluginAssignmentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an assignment plugin
    ///
    /// Creates an assignment plugin configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:PLUGIN [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /challenge/v1/admin/namespaces/{namespace}/plugins/assignment
    [[nodiscard]] auto create(
        AssignmentPluginsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPluginAssignmentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPluginAssignmentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/plugins/assignment");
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
                return nlohmann::json::parse(resp.body).get<models::ModelPluginAssignmentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes the assignment plugin
    ///
    /// Deletes the configured assignment plugin for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE:PLUGIN [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /challenge/v1/admin/namespaces/{namespace}/plugins/assignment
    [[nodiscard]] auto delete_(
        AssignmentPluginsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/plugins/assignment");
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

} // namespace accelbyte::challenge

#endif // !ACCELBYTE_CHALLENGE_ASSIGNMENT_PLUGINS_RESOURCE_H_