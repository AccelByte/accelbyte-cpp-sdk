// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_TICKETS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_TICKETS_RESOURCE_H_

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

// TicketsGetDynamicRequest — Retrieves ticket dynamic data
// GET /platform/admin/namespaces/{namespace}/tickets/{boothName}
struct TicketsGetDynamicRequest {
    // Required fields
    std::string booth_name;

    explicit TicketsGetDynamicRequest(std::string const& booth_name)
        : booth_name(booth_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TicketsDecrementRequest — Decrements ticket sale count
// PUT /platform/admin/namespaces/{namespace}/tickets/{boothName}/decrement
struct TicketsDecrementRequest {
    // Required fields
    std::string booth_name;
    models::TicketSaleDecrementRequest body;

    explicit TicketsDecrementRequest(std::string const& booth_name, models::TicketSaleDecrementRequest const& body)
        : booth_name(booth_name), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TicketsGetBoothIdRequest — Retrieves the ticket booth ID
// GET /platform/admin/namespaces/{namespace}/tickets/{boothName}/id
struct TicketsGetBoothIdRequest {
    // Required fields
    std::string booth_name;

    explicit TicketsGetBoothIdRequest(std::string const& booth_name)
        : booth_name(booth_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TicketsIncrementRequest — Increments ticket sale count
// PUT /platform/admin/namespaces/{namespace}/tickets/{boothName}/increment
struct TicketsIncrementRequest {
    // Required fields
    std::string booth_name;
    models::TicketSaleIncrementRequest body;

    explicit TicketsIncrementRequest(std::string const& booth_name, models::TicketSaleIncrementRequest const& body)
        : booth_name(booth_name), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TicketsAcquireRequest — Acquires a ticket from a booth for a user
// POST /platform/admin/namespaces/{namespace}/users/{userId}/tickets/{boothName}
struct TicketsAcquireRequest {
    // Required fields
    std::string booth_name;
    std::string user_id;
    models::TicketAcquireRequest body;

    explicit TicketsAcquireRequest(std::string const& booth_name, std::string const& user_id, models::TicketAcquireRequest const& body)
        : booth_name(booth_name), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TicketsResource handles admin-scoped tickets operations.
class TicketsResource {
public:
    explicit TicketsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TicketsResource(TicketsResource const&) = delete;
    TicketsResource(TicketsResource&&) = default;
    auto operator=(TicketsResource const&) -> TicketsResource& = delete;
    auto operator=(TicketsResource&&) -> TicketsResource& = default;
    ~TicketsResource() = default;

    /// get_dynamic — Retrieves ticket dynamic data
    ///
    /// [SERVICE COMMUNICATION ONLY] Get ticket(code/key) dynamic based on booth name. Other detail info: Returns: ticket dynamic
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [READ]
    ///
    /// Request fields:
    ///
    /// - `boothName`: Booth name to retrieve ticket dynamic data for.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/tickets/{boothName}
    [[nodiscard]] auto get_dynamic(
        TicketsGetDynamicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TicketDynamicInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TicketDynamicInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/tickets/{boothName}");
            builder = builder.with_path_param("boothName", req.booth_name);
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
                return nlohmann::json::parse(resp.body).get<models::TicketDynamicInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// decrement — Decrements ticket sale count
    ///
    /// &lt;b&gt;[SERVICE COMMUNICATION ONLY]&lt;/b&gt; Decrease ticket(code/key) sale if requested orderNo is already increased.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `boothName`: Booth name whose ticket sale to decrement.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/tickets/{boothName}/decrement
    [[nodiscard]] auto decrement(
        TicketsDecrementRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/tickets/{boothName}/decrement");
            builder = builder.with_path_param("boothName", req.booth_name);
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

    /// get_booth_id — Retrieves the ticket booth ID
    ///
    /// Get ticket(code/key) booth ID. Other detail info: Returns: ticket booth id
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [READ]
    ///
    /// Request fields:
    ///
    /// - `boothName`: Booth name to retrieve the identifier for.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/tickets/{boothName}/id
    [[nodiscard]] auto get_booth_id(
        TicketsGetBoothIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TicketBoothID, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TicketBoothID, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/tickets/{boothName}/id");
            builder = builder.with_path_param("boothName", req.booth_name);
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
                return nlohmann::json::parse(resp.body).get<models::TicketBoothID>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// increment — Increments ticket sale count
    ///
    /// [SERVICE COMMUNICATION ONLY] increase ticket(code/key) sale. Other detail info: Returns: Ticket sale increment result
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TICKET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `boothName`: Booth name whose ticket sale to increment.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/tickets/{boothName}/increment
    [[nodiscard]] auto increment(
        TicketsIncrementRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TicketSaleIncrementResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TicketSaleIncrementResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/tickets/{boothName}/increment");
            builder = builder.with_path_param("boothName", req.booth_name);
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
                return nlohmann::json::parse(resp.body).get<models::TicketSaleIncrementResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// acquire — Acquires a ticket from a booth for a user
    ///
    /// [SERVICE COMMUNICATION ONLY] Acquires a ticket (code or key) from the specified booth for a user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:TICKET [CREATE]
    ///
    /// Request fields:
    ///
    /// - `boothName`: Name of the ticket booth to acquire from.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/tickets/{boothName}
    [[nodiscard]] auto acquire(
        TicketsAcquireRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TicketAcquireResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TicketAcquireResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/tickets/{boothName}");
            builder = builder.with_path_param("boothName", req.booth_name);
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
                return nlohmann::json::parse(resp.body).get<models::TicketAcquireResult>();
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

#endif // !ACCELBYTE_PLATFORM_TICKETS_RESOURCE_H_