// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GAME_TELEMETRY_H_
#define ACCELBYTE_GAME_TELEMETRY_H_

#include "NamespacesResource.h"
#include "EventsResource.h"
#include "SteamPlaytimeResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::game_telemetry {

// ---------------------------------------------------------------------------
// GameTelemetryAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class GameTelemetryAdminAccessor {
public:
    explicit GameTelemetryAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameTelemetryAdminAccessor(GameTelemetryAdminAccessor const&) = delete;
    GameTelemetryAdminAccessor(GameTelemetryAdminAccessor&&) = default;
    auto operator=(GameTelemetryAdminAccessor const&) -> GameTelemetryAdminAccessor& = delete;
    auto operator=(GameTelemetryAdminAccessor&&) -> GameTelemetryAdminAccessor& = default;
    ~GameTelemetryAdminAccessor() = default;

    [[nodiscard]] auto namespaces() -> admin::NamespacesResource { return admin::NamespacesResource(sdk_); }
    [[nodiscard]] auto events() -> admin::EventsResource { return admin::EventsResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// GameTelemetryAccessor — top-level entry point for GameTelemetry service.
// Usage:
//   sdk->game-telemetry().[resource]().[method](req, on_success, on_error)         // public
//   sdk->game-telemetry().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class GameTelemetryAccessor {
public:
    explicit GameTelemetryAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameTelemetryAccessor(GameTelemetryAccessor const&) = delete;
    GameTelemetryAccessor(GameTelemetryAccessor&&) = default;
    auto operator=(GameTelemetryAccessor const&) -> GameTelemetryAccessor& = delete;
    auto operator=(GameTelemetryAccessor&&) -> GameTelemetryAccessor& = default;
    ~GameTelemetryAccessor() = default;

    [[nodiscard]] auto events() -> EventsResource { return EventsResource(sdk_); }
    [[nodiscard]] auto steam_playtime() -> SteamPlaytimeResource { return SteamPlaytimeResource(sdk_); }

    [[nodiscard]] auto admin() -> GameTelemetryAdminAccessor { return GameTelemetryAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use GameTelemetry / GameTelemetryAdmin instead of the verbose Accessor names.
using GameTelemetry = GameTelemetryAccessor;
using GameTelemetryAdmin = GameTelemetryAdminAccessor;

} // namespace accelbyte::game_telemetry

#endif // !ACCELBYTE_GAME_TELEMETRY_H_