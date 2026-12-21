// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_WEBSOCKET_WSRECONNECTPOLICY_H_
#define ACCELBYTE_SDK_WEBSOCKET_WSRECONNECTPOLICY_H_

#include <accelbyte/SDK/Config/SdkOptions.h>

#include <chrono>
#include <set>

namespace accelbyte {

struct WsReconnectPolicy {
    static constexpr int k_default_max_attempts{10};
    static constexpr int k_default_total_timeout_secs{60};
    static constexpr int k_default_initial_delay_ms{1000};
    static constexpr int k_default_max_delay_ms{30000};
    static constexpr int k_max_backoff_shift{20};
    static constexpr double k_default_jitter_factor{0.25};
    static constexpr int k_default_massive_outage_threshold_secs{30};
    static constexpr int k_close_normal{4001};
    static constexpr int k_close_shutdown{4002};
    static constexpr int k_close_restart{4003};
    static constexpr int k_close_going_away{4004};

    int max_attempts{k_default_max_attempts};   // give up once this many attempts failed since the drop
    std::chrono::milliseconds initial_delay{k_default_initial_delay_ms};
    std::chrono::milliseconds max_delay{k_default_max_delay_ms};
    // Give up when this much time passed since the connection dropped.
    std::chrono::milliseconds total_timeout{std::chrono::seconds{k_default_total_timeout_secs}};
    // Fire the massive outage hook once the connection has been down this long.
    // 0 = never.
    std::chrono::milliseconds massive_outage_threshold{
        std::chrono::seconds{k_default_massive_outage_threshold_secs}};
    // Each delay is multiplied by a random factor in [1 - j, 1 + j]. 0 = none.
    double jitter_factor{0.0};
    std::set<int> stop_codes{};

    [[nodiscard]] auto backoff_delay(int attempt) const -> std::chrono::milliseconds;
    // backoff_delay() with jitter applied.
    [[nodiscard]] auto jittered_delay(int attempt) const -> std::chrono::milliseconds;
    [[nodiscard]] auto should_stop(int code) const -> bool;
    [[nodiscard]] static auto client_default() -> WsReconnectPolicy;
    [[nodiscard]] static auto server_default() -> WsReconnectPolicy;
    // Settings-Spec ws_reconnect_* keys on top of the client stop codes.
    [[nodiscard]] static auto from_options(SdkOptions const& options) -> WsReconnectPolicy;
    // server_default() with the ws_reconnect_* settings on top (DSHub, Watchdog).
    [[nodiscard]] static auto server_from_options(SdkOptions const& options) -> WsReconnectPolicy;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_WEBSOCKET_WSRECONNECTPOLICY_H_
