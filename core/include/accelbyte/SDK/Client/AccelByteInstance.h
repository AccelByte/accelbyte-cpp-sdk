// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_CLIENT_ACCELBYTEINSTANCE_H_
#define ACCELBYTE_SDK_CLIENT_ACCELBYTEINSTANCE_H_

// STL
#include <memory>
#include <mutex>
#include <typeindex>
#include <unordered_map>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IAccelByteInstance.h"
#include "accelbyte/SDK/Interfaces/DeviceIdProvider.h"
#include "accelbyte/SDK/Interfaces/ICacheManager.h"
#include "accelbyte/SDK/Interfaces/IConfigProvider.h"
#include "accelbyte/SDK/Interfaces/ICredentialManager.h"
#include "accelbyte/SDK/Interfaces/IDebugger.h"
#include "accelbyte/SDK/Interfaces/IHttpClient.h"
#include "accelbyte/SDK/Interfaces/IScheduler.h"
#include "accelbyte/SDK/Interfaces/ServerTimeClock.h"
#include "accelbyte/SDK/Interfaces/TokenStorage.h"
#include "accelbyte/SDK/HttpUtil/HttpRequestBuilder.h"
#include "accelbyte/SDK/Client/AccelByteConfig.h"
#include "accelbyte/SDK/Config/SdkOptions.h"
#include "accelbyte/SDK/Http/HttpPipeline.h"
#include "accelbyte/SDK/WebSocket/WsResilientConnection.h"

namespace accelbyte {

// LIFETIME CONTRACT: AccelByteInstance must outlive all in-flight HTTP callbacks.
// Destroy only after all pending execute() calls have completed.
class AccelByteInstance : public IAccelByteInstance {
public:
    // Internal: constructed by AccelByteConfig::build()
    explicit AccelByteInstance(
        std::unique_ptr<IHttpClient>        http,
        std::unique_ptr<ICredentialManager> creds,
        std::unique_ptr<IConfigProvider>    config,
        std::unique_ptr<IDebugger>          debugger,
        std::unique_ptr<ICacheManager>      cache,
        std::unique_ptr<IScheduler>         scheduler,
        std::unique_ptr<DeviceIdProvider>   device_id_provider,
        std::unique_ptr<ServerTimeClock>    server_time_clock);

    AccelByteInstance(AccelByteInstance const&)            = delete;
    AccelByteInstance(AccelByteInstance&&)                 = delete;
    auto operator=(AccelByteInstance const&) -> AccelByteInstance& = delete;
    auto operator=(AccelByteInstance&&)      -> AccelByteInstance& = delete;
    ~AccelByteInstance() override;

    [[nodiscard]] static auto init() -> AccelByteConfig;

    [[nodiscard]] auto get_http_client()  const -> IHttpClient*        override;
    [[nodiscard]] auto get_credentials()  const -> ICredentialManager* override;
    [[nodiscard]] auto get_config()       const -> IConfigProvider*    override;
    [[nodiscard]] auto get_debugger()     const -> IDebugger*          override;
    [[nodiscard]] auto get_cache()        const -> ICacheManager*      override;
    [[nodiscard]] auto get_scheduler()    const -> IScheduler*         override;
    [[nodiscard]] auto get_device_id_provider() const -> DeviceIdProvider* override;
    [[nodiscard]] auto get_server_time_clock()  const -> ServerTimeClock*  override;
    [[nodiscard]] auto raw()                    -> HttpRequestBuilder  override;

    // Adds a hook to the pipeline's hooks node (see HooksMiddleware). No-op when the instance was
    // assembled by hand without a pipeline.
    auto add_pre_send_hook(PreSendHook hook) -> void;
    auto add_post_send_hook(PostSendHook hook) -> void;

    // The pipeline wrapping the transport; nullptr only if the instance was
    // assembled by hand with a plain IHttpClient.
    [[nodiscard]] auto get_http_pipeline() const -> HttpPipeline*;
    [[nodiscard]] auto get_options() const -> SdkOptions const&;
    // Internal: called by AccelByteConfig::build().
    auto set_options(SdkOptions const& options) -> void;
    // Internal: set by AccelByteConfig::build().
    auto set_websocket_factory(WebSocketFactory factory) -> void;

    // One new connection for one service (Lobby, Chat, DSHub, ...): pass it to
    // the generated *WsService constructor (`*conn`). The transport comes from
    // with_websocket_factory() or is a DefaultWebSocketClient with the
    // ws_ping_interval_ms heartbeat. It reconnects with the ws_reconnect_*
    // policy, sends a fresh `Authorization: Bearer` header on every reconnect,
    // and exposes OnReconnectAttempt / OnMassiveOutage hooks. Must not outlive
    // this instance (it uses the instance scheduler and credentials).
    [[nodiscard]] auto create_websocket_connection() -> std::unique_ptr<WsResilientConnection>;
    // Same, with an explicit reconnect policy instead of the ws_reconnect_* options (for example
    // WsReconnectPolicy::server_default() for DSHub and Watchdog).
    [[nodiscard]] auto create_websocket_connection(WsReconnectPolicy policy)
        -> std::unique_ptr<WsResilientConnection>;

    // One object of type T per instance, created by factory() on the first call and owned by the
    // instance (destroyed before the instance's other members, so it may use them until then).
    // Later calls return the same object; their factory is not invoked. Thread-safe. Used by the
    // wrappers to give every SDK instance one managed WebSocket service set.
    template <typename T, typename Factory>
    [[nodiscard]] auto get_or_create_attachment(Factory&& factory) -> T&
    {
        std::lock_guard<std::mutex> lock{attachments_mutex_};
        auto& slot = attachments_[std::type_index(typeid(T))];
        if (!slot) {
            slot = std::shared_ptr<void>{factory()};   // factory returns std::unique_ptr<T>
        }
        return *static_cast<T*>(slot.get());
    }

    // Internal: keeps the storage alive as long as the credential manager.
    auto set_token_storage(std::unique_ptr<TokenStorage> storage) -> void;
    [[nodiscard]] auto get_token_storage() const -> TokenStorage*;
    // x-flight-id is per instance and may change at runtime.
    auto set_flight_id(std::string const& flight_id) -> void;
    [[nodiscard]] auto get_flight_id() const -> std::string;
    // The `Namespace` header: starts as the configured namespace, follows the namespace of the latest
    // stored token, reverts to the configured namespace on logout. Empty = header not sent.
    auto set_namespace_header(std::string const& value) -> void;
    [[nodiscard]] auto get_namespace_header() const -> std::string;

private:
    // Declared first so it is destroyed last: creds_ may touch it until then.
    std::unique_ptr<TokenStorage>       token_storage_{nullptr};
    WebSocketFactory                    websocket_factory_{};
    std::unique_ptr<IHttpClient>        http_{nullptr};
    std::unique_ptr<ICredentialManager> creds_{nullptr};
    std::unique_ptr<IConfigProvider>    config_{nullptr};
    std::unique_ptr<IDebugger>          debugger_{nullptr};
    std::unique_ptr<ICacheManager>      cache_{nullptr};
    std::unique_ptr<IScheduler>         scheduler_{nullptr};
    std::unique_ptr<DeviceIdProvider>   device_id_provider_{nullptr};
    std::unique_ptr<ServerTimeClock>    server_time_clock_{nullptr};
    SdkOptions                          options_{};
    // Declared last so it is destroyed first (attachments may use every member above).
    std::mutex                                          attachments_mutex_{};
    std::unordered_map<std::type_index, std::shared_ptr<void>> attachments_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_CLIENT_ACCELBYTEINSTANCE_H_
