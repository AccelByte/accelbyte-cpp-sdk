// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_H_
#define ACCELBYTE_SESSION_HISTORY_H_

#include "ConfigResource.h"
#include "GameSessionsResource.h"
#include "MatchmakingHistoriesResource.h"
#include "PartiesResource.h"
#include "TicketsResource.h"
#include "XrayMatchPoolsResource.h"
#include "XrayMatchesResource.h"
#include "XrayMetricsResource.h"
#include "XrayTicketsResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::session_history {

// ---------------------------------------------------------------------------
// SessionHistoryAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class SessionHistoryAdminAccessor {
public:
    explicit SessionHistoryAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SessionHistoryAdminAccessor(SessionHistoryAdminAccessor const&) = delete;
    SessionHistoryAdminAccessor(SessionHistoryAdminAccessor&&) = default;
    auto operator=(SessionHistoryAdminAccessor const&) -> SessionHistoryAdminAccessor& = delete;
    auto operator=(SessionHistoryAdminAccessor&&) -> SessionHistoryAdminAccessor& = default;
    ~SessionHistoryAdminAccessor() = default;

    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto game_sessions() -> admin::GameSessionsResource { return admin::GameSessionsResource(sdk_); }
    [[nodiscard]] auto matchmaking_histories() -> admin::MatchmakingHistoriesResource { return admin::MatchmakingHistoriesResource(sdk_); }
    [[nodiscard]] auto parties() -> admin::PartiesResource { return admin::PartiesResource(sdk_); }
    [[nodiscard]] auto tickets() -> admin::TicketsResource { return admin::TicketsResource(sdk_); }
    [[nodiscard]] auto xray_match_pools() -> admin::XrayMatchPoolsResource { return admin::XrayMatchPoolsResource(sdk_); }
    [[nodiscard]] auto xray_matches() -> admin::XrayMatchesResource { return admin::XrayMatchesResource(sdk_); }
    [[nodiscard]] auto xray_metrics() -> admin::XrayMetricsResource { return admin::XrayMetricsResource(sdk_); }
    [[nodiscard]] auto xray_tickets() -> admin::XrayTicketsResource { return admin::XrayTicketsResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// SessionHistoryAccessor — top-level entry point for SessionHistory service.
// Usage:
//   sdk->session-history().[resource]().[method](req, on_success, on_error)         // public
//   sdk->session-history().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class SessionHistoryAccessor {
public:
    explicit SessionHistoryAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SessionHistoryAccessor(SessionHistoryAccessor const&) = delete;
    SessionHistoryAccessor(SessionHistoryAccessor&&) = default;
    auto operator=(SessionHistoryAccessor const&) -> SessionHistoryAccessor& = delete;
    auto operator=(SessionHistoryAccessor&&) -> SessionHistoryAccessor& = default;
    ~SessionHistoryAccessor() = default;

    [[nodiscard]] auto game_sessions() -> GameSessionsResource { return GameSessionsResource(sdk_); }

    [[nodiscard]] auto admin() -> SessionHistoryAdminAccessor { return SessionHistoryAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use SessionHistory / SessionHistoryAdmin instead of the verbose Accessor names.
using SessionHistory = SessionHistoryAccessor;
using SessionHistoryAdmin = SessionHistoryAdminAccessor;

} // namespace accelbyte::session_history

#endif // !ACCELBYTE_SESSION_HISTORY_H_