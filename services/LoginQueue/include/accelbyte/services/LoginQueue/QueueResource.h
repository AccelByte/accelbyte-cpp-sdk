// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOGIN_QUEUE_QUEUE_RESOURCE_H_
#define ACCELBYTE_LOGIN_QUEUE_QUEUE_RESOURCE_H_

#include "models/LoginQueueModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::login_queue {

// QueueRefreshTicketRequest — Refreshes a login queue ticket
// GET /login-queue/v1/namespaces/{namespace}/ticket
struct QueueRefreshTicketRequest {
    // Required fields
    std::string ticket_id; // login-queue ticket ID, sent as Authorization: Bearer <ticket_id>

    explicit QueueRefreshTicketRequest(std::string const& ticket_id)
        : ticket_id(ticket_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// QueueCancelTicketRequest — Cancels a login queue ticket
// DELETE /login-queue/v1/namespaces/{namespace}/ticket
struct QueueCancelTicketRequest {
    // Required fields
    std::string ticket_id; // login-queue ticket ID, sent as Authorization: Bearer <ticket_id>

    explicit QueueCancelTicketRequest(std::string const& ticket_id)
        : ticket_id(ticket_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// QueueResource handles public-scoped queue operations.
class QueueResource {
public:
    explicit QueueResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    QueueResource(QueueResource const&) = delete;
    QueueResource(QueueResource&&) = default;
    auto operator=(QueueResource const&) -> QueueResource& = delete;
    auto operator=(QueueResource&&) -> QueueResource& = default;
    ~QueueResource() = default;

    /// refresh_ticket — Refreshes a login queue ticket
    ///
    /// Refreshes the current login queue ticket for the specified namespace. Supply the ticket in the `Authorization` header using the format `Bearer ticketID`. The operation returns `401 Unauthorized` when the ticket is empty or the service cannot find it.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /login-queue/v1/namespaces/{namespace}/ticket
    [[nodiscard]] auto refresh_ticket(
        QueueRefreshTicketRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsRefreshTicketResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsRefreshTicketResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/login-queue/v1/namespaces/{namespace}/ticket");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_header("Authorization", "Bearer " + req.ticket_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsRefreshTicketResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel_ticket — Cancels a login queue ticket
    ///
    /// Cancels the current login queue ticket for the specified namespace. Supply the ticket in the `Authorization` header using the format `Bearer ticketID`.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /login-queue/v1/namespaces/{namespace}/ticket
    [[nodiscard]] auto cancel_ticket(
        QueueCancelTicketRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/login-queue/v1/namespaces/{namespace}/ticket");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_header("Authorization", "Bearer " + req.ticket_id);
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

// QueueGetConfigRequest — Retrieves login queue configuration
// GET /login-queue/v1/admin/namespaces/{namespace}/config
struct QueueGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// QueueUpdateConfigRequest — Updates login queue configuration
// PUT /login-queue/v1/admin/namespaces/{namespace}/config
struct QueueUpdateConfigRequest {
    // Required fields
    models::ApimodelsConfigurationRequest body;

    explicit QueueUpdateConfigRequest(models::ApimodelsConfigurationRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// QueueGetStatusRequest — Retrieves login queue status
// GET /login-queue/v1/admin/namespaces/{namespace}/status
struct QueueGetStatusRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// QueueResource handles admin-scoped queue operations.
class QueueResource {
public:
    explicit QueueResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    QueueResource(QueueResource const&) = delete;
    QueueResource(QueueResource&&) = default;
    auto operator=(QueueResource const&) -> QueueResource& = delete;
    auto operator=(QueueResource&&) -> QueueResource& = default;
    ~QueueResource() = default;

    /// get_config — Retrieves login queue configuration
    ///
    /// Gets the login queue configuration for the specified namespace. If the namespace does not have a saved configuration, the operation returns the default configuration values.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:QUEUE:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /login-queue/v1/admin/namespaces/{namespace}/config
    [[nodiscard]] auto get_config(
        QueueGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/login-queue/v1/admin/namespaces/{namespace}/config");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates login queue configuration
    ///
    /// Creates or updates the login queue configuration for the specified namespace. When the namespace does not already have a configuration, the operation creates one and applies default values to omitted fields. When a configuration already exists, the operation replaces it and enforces the documented numeric limits for concurrency, rate, grace periods, polling time, and safety margin percentage.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:QUEUE:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /login-queue/v1/admin/namespaces/{namespace}/config
    [[nodiscard]] auto update_config(
        QueueUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/login-queue/v1/admin/namespaces/{namespace}/config");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_status — Retrieves login queue status
    ///
    /// Returns the current status of the login queue for the specified namespace, including queue depth and processing metrics.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:QUEUE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /login-queue/v1/admin/namespaces/{namespace}/status
    [[nodiscard]] auto get_status(
        QueueGetStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsQueueStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsQueueStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/login-queue/v1/admin/namespaces/{namespace}/status");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsQueueStatusResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::login_queue

#endif // !ACCELBYTE_LOGIN_QUEUE_QUEUE_RESOURCE_H_