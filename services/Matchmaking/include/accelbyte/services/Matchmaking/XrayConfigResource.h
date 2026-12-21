// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_XRAY_CONFIG_RESOURCE_H_
#define ACCELBYTE_MATCHMAKING_XRAY_CONFIG_RESOURCE_H_

#include "models/MatchmakingModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::matchmaking {

namespace admin {

// XrayConfigGetRequest — Retrieves the X-Ray configuration for the namespace
// GET /match2/v1/admin/namespaces/{namespace}/xray/config
struct XrayConfigGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// XrayConfigUpdateRequest — Updates the X-Ray configuration for the namespace
// POST /match2/v1/admin/namespaces/{namespace}/xray/config
struct XrayConfigUpdateRequest {
    // Required fields
    models::ModelsXRayConfigHttpUpdateRequest body;

    explicit XrayConfigUpdateRequest(models::ModelsXRayConfigHttpUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// XrayConfigResource handles admin-scoped xray-config operations.
class XrayConfigResource {
public:
    explicit XrayConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    XrayConfigResource(XrayConfigResource const&) = delete;
    XrayConfigResource(XrayConfigResource&&) = default;
    auto operator=(XrayConfigResource const&) -> XrayConfigResource& = delete;
    auto operator=(XrayConfigResource&&) -> XrayConfigResource& = default;
    ~XrayConfigResource() = default;

    /// get — Retrieves the X-Ray configuration for the namespace
    ///
    /// Retrieves the X-Ray analytics configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:XRAY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /match2/v1/admin/namespaces/{namespace}/xray/config
    [[nodiscard]] auto get(
        XrayConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsXRayConfigHttpResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsXRayConfigHttpResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/admin/namespaces/{namespace}/xray/config");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsXRayConfigHttpResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates the X-Ray configuration for the namespace
    ///
    /// Updates the X-Ray analytics configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MATCHMAKING:XRAY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /match2/v1/admin/namespaces/{namespace}/xray/config
    [[nodiscard]] auto update(
        XrayConfigUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/match2/v1/admin/namespaces/{namespace}/xray/config");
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::matchmaking

#endif // !ACCELBYTE_MATCHMAKING_XRAY_CONFIG_RESOURCE_H_