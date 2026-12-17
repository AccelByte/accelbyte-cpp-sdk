// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Client/AccelByteInstance.h"

// STL
#include "accelbyte/SDK/WebSocket/DefaultWebSocketClient.h"

#include <utility>

namespace accelbyte {

// ---------------------------------------------------------------------------
// Constructor / destructor
// ---------------------------------------------------------------------------

AccelByteInstance::AccelByteInstance(
    std::unique_ptr<IHttpClient>        http,
    std::unique_ptr<ICredentialManager> creds,
    std::unique_ptr<IConfigProvider>    config,
    std::unique_ptr<IDebugger>          debugger,
    std::unique_ptr<ICacheManager>      cache,
    std::unique_ptr<IScheduler>         scheduler,
    std::unique_ptr<DeviceIdProvider>   device_id_provider,
    std::unique_ptr<ServerTimeClock>    server_time_clock)
    : http_(std::move(http))
    , creds_(std::move(creds))
    , config_(std::move(config))
    , debugger_(std::move(debugger))
    , cache_(std::move(cache))
    , scheduler_(std::move(scheduler))
    , device_id_provider_(std::move(device_id_provider))
    , server_time_clock_(std::move(server_time_clock)) {}

AccelByteInstance::~AccelByteInstance() = default;

// ---------------------------------------------------------------------------
// Static factory
// ---------------------------------------------------------------------------

auto AccelByteInstance::init() -> AccelByteConfig
{
    return AccelByteConfig{};
}

// ---------------------------------------------------------------------------
// IAccelByteInstance overrides
// ---------------------------------------------------------------------------

auto AccelByteInstance::get_http_client() const -> IHttpClient*
{
    return http_.get();
}

auto AccelByteInstance::get_credentials() const -> ICredentialManager*
{
    return creds_.get();
}

auto AccelByteInstance::get_config() const -> IConfigProvider*
{
    return config_.get();
}

auto AccelByteInstance::get_debugger() const -> IDebugger*
{
    return debugger_.get();
}

auto AccelByteInstance::get_cache() const -> ICacheManager*
{
    return cache_.get();
}

auto AccelByteInstance::get_scheduler() const -> IScheduler*
{
    return scheduler_.get();
}

auto AccelByteInstance::get_device_id_provider() const -> DeviceIdProvider*
{
    return device_id_provider_.get();
}

auto AccelByteInstance::get_server_time_clock() const -> ServerTimeClock*
{
    return server_time_clock_.get();
}

auto AccelByteInstance::get_http_pipeline() const -> HttpPipeline*
{
    return dynamic_cast<HttpPipeline*>(http_.get());
}

auto AccelByteInstance::get_options() const -> SdkOptions const&
{
    return options_;
}

auto AccelByteInstance::set_options(SdkOptions const& options) -> void
{
    options_ = options;
}

auto AccelByteInstance::set_websocket_factory(WebSocketFactory factory) -> void
{
    websocket_factory_ = std::move(factory);
}

auto AccelByteInstance::create_websocket_connection() -> std::unique_ptr<WsResilientConnection>
{
    return create_websocket_connection(WsReconnectPolicy::from_options(options_));
}

auto AccelByteInstance::create_websocket_connection(WsReconnectPolicy policy)
    -> std::unique_ptr<WsResilientConnection>
{
    std::shared_ptr<IWebSocketConnection> transport;
    if (websocket_factory_) {
        transport = websocket_factory_();
    }
    if (!transport) {
        transport = std::make_shared<DefaultWebSocketClient>(
            std::chrono::milliseconds{options_.ws_ping_interval_ms});
    }
    // Non-owning: the scheduler belongs to this instance.
    std::shared_ptr<IScheduler> scheduler{scheduler_.get(), [](IScheduler*) {}};
    auto connection = std::make_unique<WsResilientConnection>(
        std::move(transport), std::move(scheduler), std::move(policy), debugger_.get());

    auto* creds = creds_.get();
    connection->set_headers_factory([creds]() -> Headers {
        Headers headers;
        auto token = creds->get_valid_token();
        if (!token.empty()) {
            headers["Authorization"] = "Bearer " + token;
        }
        return headers;
    });
    return connection;
}

auto AccelByteInstance::add_pre_send_hook(PreSendHook hook) -> void
{
    if (auto* pipeline = get_http_pipeline()) {
        if (auto node = pipeline->find<HooksMiddleware>()) {
            node->add_pre_send(std::move(hook));
        }
    }
}

auto AccelByteInstance::add_post_send_hook(PostSendHook hook) -> void
{
    if (auto* pipeline = get_http_pipeline()) {
        if (auto node = pipeline->find<HooksMiddleware>()) {
            node->add_post_send(std::move(hook));
        }
    }
}

auto AccelByteInstance::set_token_storage(std::unique_ptr<TokenStorage> storage) -> void
{
    token_storage_ = std::move(storage);
}

auto AccelByteInstance::get_token_storage() const -> TokenStorage*
{
    return token_storage_.get();
}

auto AccelByteInstance::set_flight_id(std::string const& flight_id) -> void
{
    if (auto* pipeline = get_http_pipeline()) {
        if (auto node = pipeline->find<MandatoryHeadersMiddleware>()) {
            node->set_flight_id(flight_id);
        }
    }
}

auto AccelByteInstance::get_flight_id() const -> std::string
{
    if (auto* pipeline = get_http_pipeline()) {
        if (auto node = pipeline->find<MandatoryHeadersMiddleware>()) {
            return node->flight_id();
        }
    }
    return {};
}

auto AccelByteInstance::set_namespace_header(std::string const& value) -> void
{
    if (auto* pipeline = get_http_pipeline()) {
        if (auto node = pipeline->find<MandatoryHeadersMiddleware>()) {
            node->set_namespace_header(value);
        }
    }
}

auto AccelByteInstance::get_namespace_header() const -> std::string
{
    if (auto* pipeline = get_http_pipeline()) {
        if (auto node = pipeline->find<MandatoryHeadersMiddleware>()) {
            return node->namespace_header();
        }
    }
    return {};
}

auto AccelByteInstance::raw() -> HttpRequestBuilder
{
    auto builder = HttpRequestBuilder(http_.get(), creds_.get(), debugger_.get());
    // Body logging (Trace only) and the consumer's extra redaction keys come from the options.
    static_cast<void>(builder.with_body_logging(
        options_.http_enable_body_logging || options_.log_http_body, options_.log_redact_keys));
    return builder;
}

} // namespace accelbyte
