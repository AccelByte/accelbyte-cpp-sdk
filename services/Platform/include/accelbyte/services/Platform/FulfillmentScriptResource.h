// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_FULFILLMENT_SCRIPT_RESOURCE_H_
#define ACCELBYTE_PLATFORM_FULFILLMENT_SCRIPT_RESOURCE_H_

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

// FulfillmentScriptListRequest — Lists all fulfillment scripts
// GET /platform/admin/fulfillment/scripts
struct FulfillmentScriptListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentScriptGetRequest — Retrieves a fulfillment script by ID
// GET /platform/admin/fulfillment/scripts/{id}
struct FulfillmentScriptGetRequest {
    // Required fields
    std::string id;

    explicit FulfillmentScriptGetRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentScriptCreateRequest — Creates a fulfillment script
// POST /platform/admin/fulfillment/scripts/{id}
struct FulfillmentScriptCreateRequest {
    // Required fields
    std::string id;
    models::FulfillmentScriptCreate body;

    explicit FulfillmentScriptCreateRequest(std::string const& id, models::FulfillmentScriptCreate const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentScriptDeleteRequest — Deletes a fulfillment script
// DELETE /platform/admin/fulfillment/scripts/{id}
struct FulfillmentScriptDeleteRequest {
    // Required fields
    std::string id;

    explicit FulfillmentScriptDeleteRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentScriptUpdateRequest — Updates a fulfillment script
// PATCH /platform/admin/fulfillment/scripts/{id}
struct FulfillmentScriptUpdateRequest {
    // Required fields
    std::string id;
    models::FulfillmentScriptUpdate body;

    explicit FulfillmentScriptUpdateRequest(std::string const& id, models::FulfillmentScriptUpdate const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentScriptResource handles admin-scoped fulfillment-script operations.
class FulfillmentScriptResource {
public:
    explicit FulfillmentScriptResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FulfillmentScriptResource(FulfillmentScriptResource const&) = delete;
    FulfillmentScriptResource(FulfillmentScriptResource&&) = default;
    auto operator=(FulfillmentScriptResource const&) -> FulfillmentScriptResource& = delete;
    auto operator=(FulfillmentScriptResource&&) -> FulfillmentScriptResource& = default;
    ~FulfillmentScriptResource() = default;

    /// list — Lists all fulfillment scripts
    ///
    /// [Not supported yet in AGS Shared Cloud] List all fulfillment scripts.
    ///
    /// Required permission: ADMIN:FULFILLMENT [READ]
    ///
    /// GET /platform/admin/fulfillment/scripts
    [[nodiscard]] auto list(
        FulfillmentScriptListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::FulfillmentScriptInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::FulfillmentScriptInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/fulfillment/scripts");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::FulfillmentScriptInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a fulfillment script by ID
    ///
    /// [Not supported yet in AGS Shared Cloud] Get fulfillment script by id. Other detail info: Returns: get fulfillment script
    ///
    /// Required permission: ADMIN:FULFILLMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Fulfillment script ID.
    ///
    /// GET /platform/admin/fulfillment/scripts/{id}
    [[nodiscard]] auto get(
        FulfillmentScriptGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentScriptInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentScriptInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/fulfillment/scripts/{id}");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FulfillmentScriptInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a fulfillment script
    ///
    /// [Not supported yet in AGS Shared Cloud] Create fulfillment script. Other detail info: Fulfillment scripts add custom fulfillment logic based on ITEM_TYPE: [MEDIA,INGAMEITEM] for now, and the custom scripts only cover `grantDays`. Example for `grantDays`: `order && ((order.currency && order.currency.currencyCode) == 'LP' || order.isFree) ? 30 : -1`
    ///
    /// Required permission: ADMIN:FULFILLMENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Fulfillment script ID.
    ///
    /// POST /platform/admin/fulfillment/scripts/{id}
    [[nodiscard]] auto create(
        FulfillmentScriptCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentScriptInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentScriptInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/fulfillment/scripts/{id}");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::FulfillmentScriptInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a fulfillment script
    ///
    /// [Not supported yet in AGS Shared Cloud] Delete fulfillment script.
    ///
    /// Required permission: ADMIN:FULFILLMENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `id`: Fulfillment script ID.
    ///
    /// DELETE /platform/admin/fulfillment/scripts/{id}
    [[nodiscard]] auto delete_(
        FulfillmentScriptDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/fulfillment/scripts/{id}");
            builder = builder.with_path_param("id", req.id);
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

    /// update — Updates a fulfillment script
    ///
    /// [Not supported yet in AGS Shared Cloud] Update fulfillment script.
    ///
    /// Required permission: ADMIN:FULFILLMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Fulfillment script ID.
    ///
    /// PATCH /platform/admin/fulfillment/scripts/{id}
    [[nodiscard]] auto update(
        FulfillmentScriptUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentScriptInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentScriptInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/platform/admin/fulfillment/scripts/{id}");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::FulfillmentScriptInfo>();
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

#endif // !ACCELBYTE_PLATFORM_FULFILLMENT_SCRIPT_RESOURCE_H_