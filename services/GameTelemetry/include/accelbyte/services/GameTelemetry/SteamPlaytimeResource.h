// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GAME_TELEMETRY_STEAM_PLAYTIME_RESOURCE_H_
#define ACCELBYTE_GAME_TELEMETRY_STEAM_PLAYTIME_RESOURCE_H_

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

// SteamPlaytimeGetRequest — Retrieves a player's total Steam playtime for a specific game
// GET /game-telemetry/v1/protected/steamIds/{steamId}/playtime
struct SteamPlaytimeGetRequest {
    // Required fields
    std::string steam_id;

    explicit SteamPlaytimeGetRequest(std::string const& steam_id)
        : steam_id(steam_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SteamPlaytimeUpdateRequest — Updates a player's cached Steam playtime for a specific game
// PUT /game-telemetry/v1/protected/steamIds/{steamId}/playtime/{playtime}
struct SteamPlaytimeUpdateRequest {
    // Required fields
    std::string playtime;
    std::string steam_id;

    explicit SteamPlaytimeUpdateRequest(std::string const& playtime, std::string const& steam_id)
        : playtime(playtime), steam_id(steam_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SteamPlaytimeResource handles public-scoped steam-playtime operations.
class SteamPlaytimeResource {
public:
    explicit SteamPlaytimeResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SteamPlaytimeResource(SteamPlaytimeResource const&) = delete;
    SteamPlaytimeResource(SteamPlaytimeResource&&) = default;
    auto operator=(SteamPlaytimeResource const&) -> SteamPlaytimeResource& = delete;
    auto operator=(SteamPlaytimeResource&&) -> SteamPlaytimeResource& = default;
    ~SteamPlaytimeResource() = default;

    /// get — Retrieves a player's total Steam playtime for a specific game
    ///
    /// Retrieves the player's total Steam playtime for a specific game (AppId) and caches the result. The player's Steam account must be public for the service to access their playtime data.
    ///
    /// Request fields:
    ///
    /// - `steamId`: Steam account ID of the player.
    ///
    /// GET /game-telemetry/v1/protected/steamIds/{steamId}/playtime
    [[nodiscard]] auto get(
        SteamPlaytimeGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlayTimeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlayTimeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/game-telemetry/v1/protected/steamIds/{steamId}/playtime");
            builder = builder.with_path_param("steamId", req.steam_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PlayTimeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a player's cached Steam playtime for a specific game
    ///
    /// Updates the player's total Steam playtime in the cache for a specific game (AppId).
    ///
    /// Request fields:
    ///
    /// - `playtime`: Total playtime value to set, in minutes.
    /// - `steamId`: Steam account ID of the player.
    ///
    /// PUT /game-telemetry/v1/protected/steamIds/{steamId}/playtime/{playtime}
    [[nodiscard]] auto update(
        SteamPlaytimeUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlayTimeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlayTimeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/game-telemetry/v1/protected/steamIds/{steamId}/playtime/{playtime}");
            builder = builder.with_path_param("playtime", req.playtime);
            builder = builder.with_path_param("steamId", req.steam_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PlayTimeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::game_telemetry

#endif // !ACCELBYTE_GAME_TELEMETRY_STEAM_PLAYTIME_RESOURCE_H_