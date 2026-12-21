// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/WebSocket/WsReconnectPolicy.h>

// STL
#include <algorithm>
#include <cmath>
#include <random>

namespace accelbyte {

auto WsReconnectPolicy::backoff_delay(int attempt) const -> std::chrono::milliseconds
{
    auto ms = initial_delay.count() * (1LL << std::min(attempt, k_max_backoff_shift));
    return std::chrono::milliseconds(std::min<long long>(ms, static_cast<long long>(max_delay.count())));
}

auto WsReconnectPolicy::jittered_delay(int attempt) const -> std::chrono::milliseconds
{
    auto base = backoff_delay(attempt);
    if (jitter_factor <= 0.0) {
        return base;
    }
    thread_local std::mt19937_64 engine{std::random_device{}()};
    std::uniform_real_distribution<double> dist{1.0 - jitter_factor, 1.0 + jitter_factor};
    auto scaled = static_cast<long long>(std::llround(static_cast<double>(base.count()) * dist(engine)));
    return std::chrono::milliseconds{std::max(0LL, scaled)};
}

auto WsReconnectPolicy::should_stop(int code) const -> bool
{
    return stop_codes.count(code) > 0;
}

auto WsReconnectPolicy::client_default() -> WsReconnectPolicy
{
    WsReconnectPolicy p;
    p.jitter_factor = k_default_jitter_factor;
    p.max_attempts  = k_default_max_attempts;
    p.initial_delay = std::chrono::milliseconds{k_default_initial_delay_ms};
    p.max_delay     = std::chrono::milliseconds{k_default_max_delay_ms};
    p.stop_codes    = {k_close_normal, k_close_shutdown, k_close_restart, k_close_going_away};
    return p;
}

auto WsReconnectPolicy::from_options(SdkOptions const& options) -> WsReconnectPolicy
{
    auto p = client_default();
    p.max_attempts             = options.ws_reconnect_max_attempts;
    p.initial_delay            = std::chrono::milliseconds{options.ws_reconnect_base_delay_ms};
    p.max_delay                = std::chrono::milliseconds{options.ws_reconnect_max_delay_ms};
    p.total_timeout            = std::chrono::seconds{options.ws_reconnect_total_timeout_secs};
    p.massive_outage_threshold = std::chrono::seconds{options.ws_massive_outage_threshold_secs};
    return p;
}

auto WsReconnectPolicy::server_default() -> WsReconnectPolicy
{
    WsReconnectPolicy p;
    p.max_attempts  = k_default_max_attempts;
    p.initial_delay = std::chrono::milliseconds{k_default_initial_delay_ms};
    p.max_delay     = std::chrono::milliseconds{k_default_max_delay_ms};
    p.jitter_factor = k_default_jitter_factor;
    return p;
}

auto WsReconnectPolicy::server_from_options(SdkOptions const& options) -> WsReconnectPolicy
{
    auto p = server_default();
    p.max_attempts             = options.ws_reconnect_max_attempts;
    p.initial_delay            = std::chrono::milliseconds{options.ws_reconnect_base_delay_ms};
    p.max_delay                = std::chrono::milliseconds{options.ws_reconnect_max_delay_ms};
    p.total_timeout            = std::chrono::seconds{options.ws_reconnect_total_timeout_secs};
    p.massive_outage_threshold = std::chrono::seconds{options.ws_massive_outage_threshold_secs};
    return p;
}

} // namespace accelbyte
