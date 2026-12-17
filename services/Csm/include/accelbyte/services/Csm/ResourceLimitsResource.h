// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_RESOURCE_LIMITS_RESOURCE_H_
#define ACCELBYTE_CSM_RESOURCE_LIMITS_RESOURCE_H_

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

// ResourceLimitsListRequest — Get Extend App configurable limits (v5)
// GET /csm/v5/admin/namespaces/{namespace}/resources/limits
struct ResourceLimitsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ResourceLimitsResource handles admin-scoped resource-limits operations.
class ResourceLimitsResource {
public:
    explicit ResourceLimitsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ResourceLimitsResource(ResourceLimitsResource const&) = delete;
    ResourceLimitsResource(ResourceLimitsResource&&) = default;
    auto operator=(ResourceLimitsResource const&) -> ResourceLimitsResource& = delete;
    auto operator=(ResourceLimitsResource&&) -> ResourceLimitsResource& = default;
    ~ResourceLimitsResource() = default;

    /// list — Get Extend App configurable limits (v5)
    ///
    /// Returns the Extend App configurable limits used by the AB Portal for
    /// pre-create validation (replica limit, cpu/memory limits, autoscaling
    /// bounds, max notification subscribers). No permission required — auth
    /// is valid token + valid audience + validated studio only.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/resources/limits
    [[nodiscard]] auto list(
        ResourceLimitsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelCSMAppLimitsV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelCSMAppLimitsV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/resources/limits");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelCSMAppLimitsV5Response>();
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

#endif // !ACCELBYTE_CSM_RESOURCE_LIMITS_RESOURCE_H_