// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.

#ifndef ACCELBYTE_SDK_WATCHDOG_WATCHDOG_WS_MESSAGE_TYPES_H_
#define ACCELBYTE_SDK_WATCHDOG_WATCHDOG_WS_MESSAGE_TYPES_H_

// STL
#include <string>

namespace accelbyte::watchdog {

/// Wire-string constants for Watchdog WebSocket messages.
struct WatchdogMsgTypes {
    // Requests (client → server)
    static constexpr char const* k_ready_request = "ready";
    static constexpr char const* k_heartbeat_request = "heartbeat";
    static constexpr char const* k_claim_request = "claim";
    static constexpr char const* k_reset_session_timeout_request = "reset_session_timeout";

    // Responses (server → client, correlated by id)

    // Notifications (server → client, unsolicited)
    static constexpr char const* k_drain_notif = "drain";
};

} // namespace accelbyte::watchdog

#endif // !ACCELBYTE_SDK_WATCHDOG_WATCHDOG_WS_MESSAGE_TYPES_H_