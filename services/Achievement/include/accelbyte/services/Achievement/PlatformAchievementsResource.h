// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_ACHIEVEMENT_PLATFORM_ACHIEVEMENTS_RESOURCE_H_
#define ACCELBYTE_ACHIEVEMENT_PLATFORM_ACHIEVEMENTS_RESOURCE_H_

#include "models/AchievementModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::achievement {

namespace admin {

// PlatformAchievementsBulkCreatePlaystationEventRequest — Creates PSN UDS events
// POST /achievement/v1/admin/namespaces/{namespace}/platforms/psn/bulk
struct PlatformAchievementsBulkCreatePlaystationEventRequest {
    // Required fields
    models::ModelsBulkCreatePSNEvents body;

    explicit PlatformAchievementsBulkCreatePlaystationEventRequest(models::ModelsBulkCreatePSNEvents const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformAchievementsResource handles admin-scoped platform-achievements operations.
class PlatformAchievementsResource {
public:
    explicit PlatformAchievementsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PlatformAchievementsResource(PlatformAchievementsResource const&) = delete;
    PlatformAchievementsResource(PlatformAchievementsResource&&) = default;
    auto operator=(PlatformAchievementsResource const&) -> PlatformAchievementsResource& = delete;
    auto operator=(PlatformAchievementsResource&&) -> PlatformAchievementsResource& = default;
    ~PlatformAchievementsResource() = default;

    /// bulk_create_playstation_event — Creates PSN UDS events
    ///
    /// Creates PSN UDS events for the namespace. Players must sign in to IAM with a PlayStation token before AccelByte processes these events.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT:PLATFORM [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /achievement/v1/admin/namespaces/{namespace}/platforms/psn/bulk
    [[nodiscard]] auto bulk_create_playstation_event(
        PlatformAchievementsBulkCreatePlaystationEventRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsBulkCreatePSNEventResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsBulkCreatePSNEventResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/platforms/psn/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsBulkCreatePSNEventResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::achievement

#endif // !ACCELBYTE_ACHIEVEMENT_PLATFORM_ACHIEVEMENTS_RESOURCE_H_