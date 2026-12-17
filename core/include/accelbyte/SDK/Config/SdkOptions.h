// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_CONFIG_SDKOPTIONS_H_
#define ACCELBYTE_SDK_CONFIG_SDKOPTIONS_H_

#include <map>
#include <optional>
#include <string>
#include <vector>

namespace accelbyte {

// Settings-Spec keys that are not part of IConfigProvider (identity keys live
// there). Defaults match the spec. Loaded by SettingsLoader, applied through
// AccelByteConfig::with_options().
struct SdkOptions {
    // 3. App identity
    std::string app_name{"UnknownApp"};
    std::string app_version{"0.0.0"};

    // 4. Per-service URL overrides
    std::map<std::string, std::string> service_urls{};

    // 5. HTTP client
    int    http_timeout_secs{60};
    int    http_connect_timeout_secs{10};
    int    http_retry_max{3};
    int    http_retry_base_delay_ms{1000};
    int    http_retry_max_delay_ms{30000};
    double http_retry_jitter_factor{0.25};
    bool   http_enable_cache{false};
    int    http_cache_max_entries{512};
    bool   http_enable_body_logging{false};

    // 6. WebSocket client
    int ws_ping_interval_ms{4000};
    // Attempts before giving up, for every managed WebSocket service (Lobby, Chat, DSHub, Watchdog). At least 1.
    int ws_reconnect_max_attempts{10};
    // Total seconds spent reconnecting before giving up, for every managed service. At least 1.
    int ws_reconnect_total_timeout_secs{60};
    int ws_reconnect_base_delay_ms{1000};
    int ws_reconnect_max_delay_ms{30000};
    int ws_massive_outage_threshold_secs{30};

    // 7. Token refresh
    double token_refresh_threshold{0.8};
    int    token_refresh_max_retries{10};
    int    token_refresh_base_delay_ms{30000};
    int    token_refresh_max_delay_ms{3600000};

    // 8. Telemetry
    int  telemetry_flush_interval_secs{5};
    int  telemetry_presence_interval_secs{600};
    int  telemetry_client_analytics_interval_secs{10};
    bool telemetry_enable_predefined_events{false};
    bool telemetry_enable_cache{true};

    // 9. QoS
    int    qos_latency_poll_interval_secs{600};
    double qos_ping_timeout_secs{0.6};
    bool   qos_auto_poll_disabled{false};

    // 10. Tracing
    bool        trace_id_enabled{true};
    std::string trace_id_version{"1"};
    std::string flight_id{};      // empty = generated per instance
    bool        user_agent_enabled{true};

    // 11. Logging
    std::string log_level{"Warning"};
    bool        log_http_body{false};
    // Extra body keys to mask (case-insensitive, '_' and '-' ignored), added to the built-in list.
    std::vector<std::string> log_redact_keys{};

    // 12. Server / DS mode
    bool        server_mode{false};
    std::string ds_id{};
    int         ams_heartbeat_interval_secs{15};
    std::string statsd_url{};
    int         statsd_port{0};
    int         statsd_metric_interval_secs{0};

    // 13. Feature flags
    std::map<std::string, bool> flags{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_CONFIG_SDKOPTIONS_H_
