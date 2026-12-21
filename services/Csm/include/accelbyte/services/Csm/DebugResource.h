// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_DEBUG_RESOURCE_H_
#define ACCELBYTE_CSM_DEBUG_RESOURCE_H_

#include "models/CsmModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::csm {

namespace admin {

// DebugGetRequest — Get debug info for an extend app
// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/debuginfo
struct DebugGetRequest {
    // Required fields
    std::string app;

    explicit DebugGetRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DebugUpdateRequest — Enable or disable remote debug mode for an extend app
// PUT /csm/v4/admin/namespaces/{namespace}/apps/{app}/debugmode
struct DebugUpdateRequest {
    // Required fields
    std::string app;
    models::ApimodelUpdateDebugModeRequest body;

    explicit DebugUpdateRequest(std::string const& app, models::ApimodelUpdateDebugModeRequest const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DebugResource handles admin-scoped debug operations.
class DebugResource {
public:
    explicit DebugResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DebugResource(DebugResource const&) = delete;
    DebugResource(DebugResource&&) = default;
    auto operator=(DebugResource const&) -> DebugResource& = delete;
    auto operator=(DebugResource&&) -> DebugResource& = default;
    ~DebugResource() = default;

    /// get — Get debug info for an extend app
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]&lt;/code&gt;
    ///
    /// Returns the list of debug-ready pods and exposed services for the given extend app.
    ///
    /// A pod is included only when it is in &lt;code&gt;Running&lt;/code&gt; phase and has an
    /// &lt;code&gt;extend-proxy-sidecar&lt;/code&gt; container.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name. Expected format: (^[A-Za-z](?:[A-Za-z0-9\-]*[A-Za-z0-9])?$)
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/debuginfo
    [[nodiscard]] auto get(
        DebugGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelAppDebugInfoResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelAppDebugInfoResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v4/admin/namespaces/{namespace}/apps/{app}/debuginfo");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelAppDebugInfoResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Enable or disable remote debug mode for an extend app
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [UPDATE]&lt;/code&gt;
    ///
    /// Enable or disable the remote debug sidecar container for the specified extend app.
    ///
    /// When enabled and the app is in &lt;code&gt;deployment-running&lt;/code&gt; status, a new deployment will be
    /// triggered automatically to apply the debug container configuration.
    ///
    /// This operation is rejected with &lt;code&gt;409 Conflict&lt;/code&gt; if the app is currently in a
    /// transitional state (app-creating, app-removing, app-stopping).
    ///
    /// Request fields:
    ///
    /// - `app`: App Name. Expected format: (^[A-Za-z](?:[A-Za-z0-9\-]*[A-Za-z0-9])?$)
    /// - `namespace`: Game namespace
    ///
    /// PUT /csm/v4/admin/namespaces/{namespace}/apps/{app}/debugmode
    [[nodiscard]] auto update(
        DebugUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v4/admin/namespaces/{namespace}/apps/{app}/debugmode");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelAppItem>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_DEBUG_RESOURCE_H_