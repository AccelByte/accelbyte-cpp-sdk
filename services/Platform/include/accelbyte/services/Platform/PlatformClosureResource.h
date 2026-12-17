// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_PLATFORM_CLOSURE_RESOURCE_H_
#define ACCELBYTE_PLATFORM_PLATFORM_CLOSURE_RESOURCE_H_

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

// PlatformClosureGetUserHistoryRequest — Retrieves platform account closure history for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/platform/closure/history
struct PlatformClosureGetUserHistoryRequest {
    // Required fields
    std::string user_id;

    explicit PlatformClosureGetUserHistoryRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformClosureResource handles admin-scoped platform-closure operations.
class PlatformClosureResource {
public:
    explicit PlatformClosureResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PlatformClosureResource(PlatformClosureResource const&) = delete;
    PlatformClosureResource(PlatformClosureResource&&) = default;
    auto operator=(PlatformClosureResource const&) -> PlatformClosureResource& = delete;
    auto operator=(PlatformClosureResource&&) -> PlatformClosureResource& = default;
    ~PlatformClosureResource() = default;

    /// get_user_history — Retrieves platform account closure history for a user
    ///
    /// Get user platform account closure history.&lt;br&gt;
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/platform/closure/history
    [[nodiscard]] auto get_user_history(
        PlatformClosureGetUserHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::PlatformAccountClosureHistoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::PlatformAccountClosureHistoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/platform/closure/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::PlatformAccountClosureHistoryInfo>>();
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

#endif // !ACCELBYTE_PLATFORM_PLATFORM_CLOSURE_RESOURCE_H_