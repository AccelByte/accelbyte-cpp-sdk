// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_PLATFORM_SESSIONS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_PLATFORM_SESSIONS_RESOURCE_H_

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

// PlatformSessionsRegisterBoxRequest — Registers or updates an Xbox session for a user
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/session/xbl
struct PlatformSessionsRegisterBoxRequest {
    // Required fields
    std::string user_id;
    models::XblUserSessionRequest body;

    explicit PlatformSessionsRegisterBoxRequest(std::string const& user_id, models::XblUserSessionRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformSessionsResource handles admin-scoped platform-sessions operations.
class PlatformSessionsResource {
public:
    explicit PlatformSessionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PlatformSessionsResource(PlatformSessionsResource const&) = delete;
    PlatformSessionsResource(PlatformSessionsResource&&) = default;
    auto operator=(PlatformSessionsResource const&) -> PlatformSessionsResource& = delete;
    auto operator=(PlatformSessionsResource&&) -> PlatformSessionsResource& = default;
    ~PlatformSessionsResource() = default;

    /// register_box — Registers or updates an Xbox session for a user
    ///
    /// Registers or updates a session on Xbox.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:INTEGRATION[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/session/xbl
    [[nodiscard]] auto register_box(
        PlatformSessionsRegisterBoxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/session/xbl");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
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

#endif // !ACCELBYTE_PLATFORM_PLATFORM_SESSIONS_RESOURCE_H_