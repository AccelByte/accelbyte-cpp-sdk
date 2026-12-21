// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_PLATFORM_ACHIEVEMENTS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_PLATFORM_ACHIEVEMENTS_RESOURCE_H_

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

// PlatformAchievementsGetSteamRequest — Unlocks a Steam achievement for a user
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/achievement/steam
struct PlatformAchievementsGetSteamRequest {
    // Required fields
    std::string user_id;
    models::SteamAchievementUpdateRequest body;

    explicit PlatformAchievementsGetSteamRequest(std::string const& user_id, models::SteamAchievementUpdateRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformAchievementsGetXboxRequest — Retrieves Xbox Live achievements for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/achievement/xbl
struct PlatformAchievementsGetXboxRequest {
    // Required fields
    std::string user_id;
    std::string xbox_user_id;

    explicit PlatformAchievementsGetXboxRequest(std::string const& user_id, std::string const& xbox_user_id)
        : user_id(user_id), xbox_user_id(xbox_user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PlatformAchievementsUpdateXboxRequest — Updates Xbox Live achievements for a user
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/achievement/xbl
struct PlatformAchievementsUpdateXboxRequest {
    // Required fields
    std::string user_id;
    models::XblAchievementUpdateRequest body;

    explicit PlatformAchievementsUpdateXboxRequest(std::string const& user_id, models::XblAchievementUpdateRequest const& body)
        : user_id(user_id), body(body) {}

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

    /// get_steam — Unlocks a Steam achievement for a user
    ///
    /// Unlocks a Steam achievement for the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/achievement/steam
    [[nodiscard]] auto get_steam(
        PlatformAchievementsGetSteamRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/achievement/steam");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// get_xbox — Retrieves Xbox Live achievements for a user
    ///
    /// Retrieves Xbox Live achievements for the specified user. For test use only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `xboxUserId`: Xbox Live user identifier.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/achievement/xbl
    [[nodiscard]] auto get_xbox(
        PlatformAchievementsGetXboxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::XblUserAchievements, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::XblUserAchievements, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/achievement/xbl");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("xboxUserId", req.xbox_user_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::XblUserAchievements>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_xbox — Updates Xbox Live achievements for a user
    ///
    /// Updates Xbox Live achievements for the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/achievement/xbl
    [[nodiscard]] auto update_xbox(
        PlatformAchievementsUpdateXboxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/achievement/xbl");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_PLATFORM_ACHIEVEMENTS_RESOURCE_H_