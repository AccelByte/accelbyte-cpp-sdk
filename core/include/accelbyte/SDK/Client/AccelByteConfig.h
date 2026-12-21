// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_CLIENT_ACCELBYTECONFIG_H_
#define ACCELBYTE_SDK_CLIENT_ACCELBYTECONFIG_H_

// STL
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// AccelByte SDK
#include <accelbyte/SDK/Config/SdkOptions.h>
#include <accelbyte/SDK/Config/SettingsLoader.h>
#include <accelbyte/SDK/Http/HttpPipeline.h>
#include <accelbyte/SDK/Interfaces/DeviceIdProvider.h>
#include <accelbyte/SDK/Interfaces/ICacheManager.h>
#include <accelbyte/SDK/Interfaces/IConfigProvider.h>
#include <accelbyte/SDK/Interfaces/ICredentialManager.h>
#include <accelbyte/SDK/Interfaces/IDebugger.h>
#include <accelbyte/SDK/Interfaces/IHttpClient.h>
#include <accelbyte/SDK/Interfaces/IHttpRetry.h>
#include <accelbyte/SDK/Interfaces/IScheduler.h>
#include <accelbyte/SDK/Interfaces/IWebSocketConnection.h>
#include <accelbyte/SDK/Interfaces/ServerTimeClock.h>
#include <accelbyte/SDK/Interfaces/TokenStorage.h>
#include <accelbyte/SDK/Types/Environment.h>
#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/Expected.h>

namespace accelbyte {

class AccelByteInstance;

// Creates the transport for one WebSocket connection. Called once per
// AccelByteInstance::create_websocket_connection() so every service gets its
// own connection. Default: DefaultWebSocketClient.
using WebSocketFactory = std::function<std::shared_ptr<IWebSocketConnection>()>;

class AccelByteConfig {
public:
    [[nodiscard]] auto with_base_url(std::string const& value) -> AccelByteConfig&;
    [[nodiscard]] auto with_client_id(std::string const& value) -> AccelByteConfig&;
    [[nodiscard]] auto with_client_secret(std::string const& value) -> AccelByteConfig&;
    [[nodiscard]] auto with_namespace(std::string const& value) -> AccelByteConfig&;
    [[nodiscard]] auto with_publisher_namespace(std::string const& value) -> AccelByteConfig&;
    [[nodiscard]] auto with_redirect_uri(std::string const& value) -> AccelByteConfig&;
    [[nodiscard]] auto with_sdk_version(std::string const& value) -> AccelByteConfig&;
    [[nodiscard]] auto with_game_client_version(std::string const& value) -> AccelByteConfig&;
    [[nodiscard]] auto with_http_client(std::unique_ptr<IHttpClient> client) -> AccelByteConfig&;
    [[nodiscard]] auto with_credential_manager(
        std::unique_ptr<ICredentialManager> credential_manager) -> AccelByteConfig&;
    [[nodiscard]] auto with_config_provider(
        std::unique_ptr<IConfigProvider> config_provider) -> AccelByteConfig&;
    [[nodiscard]] auto with_debugger(std::unique_ptr<IDebugger> debugger) -> AccelByteConfig&;
    // Replaces the default retry policy (built from the http_retry_* options) for every request of the
    // instance, also when http_retry_max is 0. Pass NoRetry to switch retry off; nullptr keeps the default.
    // A per-request HttpRequestBuilder::with_retry replaces this policy for that request.
    [[nodiscard]] auto with_http_retry(std::unique_ptr<IHttpRetry> retry) -> AccelByteConfig&;
    [[nodiscard]] auto with_cache_manager(
        std::unique_ptr<ICacheManager> cache_manager) -> AccelByteConfig&;
    [[nodiscard]] auto with_scheduler(
        std::unique_ptr<IScheduler> scheduler) -> AccelByteConfig&;
    [[nodiscard]] auto with_device_id_provider(
        std::unique_ptr<DeviceIdProvider> device_id_provider) -> AccelByteConfig&;
    [[nodiscard]] auto with_server_time_clock(
        std::unique_ptr<ServerTimeClock> server_time_clock) -> AccelByteConfig&;
    [[nodiscard]] auto with_app_name(std::string const& value) -> AccelByteConfig&;
    [[nodiscard]] auto with_flight_id(std::string const& value) -> AccelByteConfig&;
    // Replaces every SdkOptions value (timeouts, tracing, token refresh, ...).
    [[nodiscard]] auto with_options(SdkOptions const& options) -> AccelByteConfig&;
    // Opt-in refresh token persistence (XOR+Base64 keyed by the device id).
    // Default: nothing is written. Wired into the default credential manager; a
    // custom ICredentialManager manages its own persistence.
    [[nodiscard]] auto with_token_storage(
        std::unique_ptr<TokenStorage> token_storage) -> AccelByteConfig&;
    // Swap the WebSocket transport (engine implementation). Per-service
    // connections are still created through the instance, each from this factory.
    [[nodiscard]] auto with_websocket_factory(WebSocketFactory factory) -> AccelByteConfig&;
    // Hooks on every HTTP request (see HooksMiddleware): a pre-send hook may mutate the final request, a
    // post-send hook may replace the result. More can be added later with AccelByteInstance.
    [[nodiscard]] auto with_pre_send_hook(PreSendHook hook) -> AccelByteConfig&;
    [[nodiscard]] auto with_post_send_hook(PostSendHook hook) -> AccelByteConfig&;
    [[nodiscard]] auto with_environment(Environment value) -> AccelByteConfig&;
    // Apply loaded settings (JSON / env / CLI, see load_settings()). Call before
    // the other with_* options so code overrides win.
    [[nodiscard]] auto with_settings(LoadedSettings const& settings) -> AccelByteConfig&;
    // Load JSON files, AB_* env vars and -AB* args (see load_settings()), then apply them
    // like with_settings(). Throws ConfigException when loading fails; missing required
    // fields are reported by build(). Usage: AccelByteInstance::init().from_settings().build().
    [[nodiscard]] auto from_settings(SettingsLoadOptions const& options = {}) -> AccelByteConfig&;

    // Settings-Spec validation (required fields, URL shape, ranges). Checks the
    // injected IConfigProvider when one was given, the with_* values otherwise.
    // Error messages start with "ConfigError: ".
    [[nodiscard]] auto validate() const -> Expected<void, Error>;

    // Validates, then builds. No exception on bad config.
    [[nodiscard]] auto try_build() -> Expected<std::unique_ptr<AccelByteInstance>, Error>;

    // Validates, then builds. Throws ConfigException on invalid config.
    [[nodiscard]] auto build() -> std::unique_ptr<AccelByteInstance>;

private:
    std::vector<PreSendHook>  pre_send_hooks_{};
    std::vector<PostSendHook> post_send_hooks_{};
    std::string base_url_{};
    std::string client_id_{};
    std::string client_secret_{};
    std::string namespace_{};
    std::string publisher_namespace_{};
    std::string redirect_uri_{};
    std::string sdk_version_{};
    std::string game_client_version_{};
    std::unique_ptr<IHttpClient>        http_client_{nullptr};
    std::unique_ptr<ICredentialManager> credential_manager_{nullptr};
    std::unique_ptr<IConfigProvider>    config_provider_{nullptr};
    std::unique_ptr<IDebugger>          debugger_{nullptr};
    std::unique_ptr<IHttpRetry>         http_retry_{nullptr};
    std::unique_ptr<ICacheManager>      cache_manager_{nullptr};
    std::unique_ptr<IScheduler>         scheduler_{nullptr};
    std::unique_ptr<DeviceIdProvider>   device_id_provider_{nullptr};
    std::unique_ptr<ServerTimeClock>    server_time_clock_{nullptr};
    std::unique_ptr<TokenStorage>       token_storage_{nullptr};
    WebSocketFactory                    websocket_factory_{};
    SdkOptions                          options_{};
    std::optional<Environment>          environment_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_CLIENT_ACCELBYTECONFIG_H_
