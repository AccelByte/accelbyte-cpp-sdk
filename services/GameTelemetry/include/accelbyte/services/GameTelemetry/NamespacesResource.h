// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GAME_TELEMETRY_NAMESPACES_RESOURCE_H_
#define ACCELBYTE_GAME_TELEMETRY_NAMESPACES_RESOURCE_H_

#include "models/GameTelemetryModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::game_telemetry {

namespace admin {

// NamespacesListRequest — Retrieves all game telemetry namespaces available to the caller
// GET /game-telemetry/v1/admin/namespaces
struct NamespacesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NamespacesResource handles admin-scoped namespaces operations.
class NamespacesResource {
public:
    explicit NamespacesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    NamespacesResource(NamespacesResource const&) = delete;
    NamespacesResource(NamespacesResource&&) = default;
    auto operator=(NamespacesResource const&) -> NamespacesResource& = delete;
    auto operator=(NamespacesResource&&) -> NamespacesResource& = default;
    ~NamespacesResource() = default;

    /// list — Retrieves all game telemetry namespaces available to the caller
    ///
    /// Retrieves the list of game telemetry namespaces available to the caller.
    ///
    /// Required permission: ADMIN:NAMESPACE:*:TELEMETRY [READ]
    ///
    /// GET /game-telemetry/v1/admin/namespaces
    [[nodiscard]] auto list(
        NamespacesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ListBaseResponseStr, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ListBaseResponseStr, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/game-telemetry/v1/admin/namespaces");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ListBaseResponseStr>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::game_telemetry

#endif // !ACCELBYTE_GAME_TELEMETRY_NAMESPACES_RESOURCE_H_