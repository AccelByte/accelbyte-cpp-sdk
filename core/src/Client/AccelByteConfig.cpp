// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Client/AccelByteConfig.h>

// AccelByte SDK
#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <accelbyte/SDK/Auth/DefaultCredentialManager.h>
#include <accelbyte/SDK/Auth/DefaultDeviceIdProvider.h>
#include <accelbyte/SDK/Auth/InMemoryTokenStorage.h>
#include <accelbyte/SDK/Cache/InMemoryCache.h>
#include <accelbyte/SDK/Cache/NoOpCache.h>
#include <accelbyte/SDK/Config/InMemorySettings.h>
#include <accelbyte/SDK/Http/DefaultHttpClient.h>
#include <accelbyte/SDK/Http/HttpPipeline.h>
#include <accelbyte/SDK/Interfaces/IConfigProvider.h>
#include <accelbyte/SDK/Retry/ExponentialRetry.h>
#include <accelbyte/SDK/Version.h>
#include <accelbyte/SDK/Logging/ConsoleDebugger.h>
#include <accelbyte/SDK/Time/DefaultServerTimeClock.h>

#include "../DefaultScheduler.h"

// STL
#include <cctype>
#include <chrono>

namespace accelbyte {

namespace {

// Settings-Spec log_level (validated, case-insensitive) to the SDK enum.
auto parse_log_level(std::string const& value) -> LogLevel {
    std::string lower;
    for (auto c : value) {
        lower.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    if (lower == "verbose") return LogLevel::Trace;
    if (lower == "debug")   return LogLevel::Debug;
    if (lower == "info")    return LogLevel::Info;
    if (lower == "error")   return LogLevel::Error;
    if (lower == "off")     return LogLevel::Off;
    return LogLevel::Warn;
}

} // namespace

auto AccelByteConfig::with_base_url(std::string const& value) -> AccelByteConfig& {
    base_url_ = value;
    return *this;
}

auto AccelByteConfig::with_client_id(std::string const& value) -> AccelByteConfig& {
    client_id_ = value;
    return *this;
}

auto AccelByteConfig::with_client_secret(std::string const& value) -> AccelByteConfig& {
    client_secret_ = value;
    return *this;
}

auto AccelByteConfig::with_namespace(std::string const& value) -> AccelByteConfig& {
    namespace_ = value;
    return *this;
}

auto AccelByteConfig::with_publisher_namespace(std::string const& value) -> AccelByteConfig& {
    publisher_namespace_ = value;
    return *this;
}

auto AccelByteConfig::with_redirect_uri(std::string const& value) -> AccelByteConfig& {
    redirect_uri_ = value;
    return *this;
}

auto AccelByteConfig::with_sdk_version(std::string const& value) -> AccelByteConfig& {
    sdk_version_ = value;
    return *this;
}

auto AccelByteConfig::with_game_client_version(std::string const& value) -> AccelByteConfig& {
    game_client_version_ = value;
    return *this;
}

auto AccelByteConfig::with_http_client(std::unique_ptr<IHttpClient> client) -> AccelByteConfig& {
    http_client_ = std::move(client);
    return *this;
}

auto AccelByteConfig::with_credential_manager(
    std::unique_ptr<ICredentialManager> credential_manager) -> AccelByteConfig& {
    credential_manager_ = std::move(credential_manager);
    return *this;
}

auto AccelByteConfig::with_config_provider(
    std::unique_ptr<IConfigProvider> config_provider) -> AccelByteConfig& {
    config_provider_ = std::move(config_provider);
    return *this;
}

auto AccelByteConfig::with_pre_send_hook(PreSendHook hook) -> AccelByteConfig& {
    pre_send_hooks_.push_back(std::move(hook));
    return *this;
}

auto AccelByteConfig::with_post_send_hook(PostSendHook hook) -> AccelByteConfig& {
    post_send_hooks_.push_back(std::move(hook));
    return *this;
}

auto AccelByteConfig::with_debugger(std::unique_ptr<IDebugger> debugger) -> AccelByteConfig& {
    debugger_ = std::move(debugger);
    return *this;
}

auto AccelByteConfig::with_cache_manager(
    std::unique_ptr<ICacheManager> cache_manager) -> AccelByteConfig& {
    cache_manager_ = std::move(cache_manager);
    return *this;
}

auto AccelByteConfig::with_scheduler(
    std::unique_ptr<IScheduler> scheduler) -> AccelByteConfig& {
    scheduler_ = std::move(scheduler);
    return *this;
}

auto AccelByteConfig::with_http_retry(std::unique_ptr<IHttpRetry> retry) -> AccelByteConfig& {
    http_retry_ = std::move(retry);
    return *this;
}

auto AccelByteConfig::with_device_id_provider(
    std::unique_ptr<DeviceIdProvider> device_id_provider) -> AccelByteConfig& {
    device_id_provider_ = std::move(device_id_provider);
    return *this;
}

auto AccelByteConfig::with_server_time_clock(
    std::unique_ptr<ServerTimeClock> server_time_clock) -> AccelByteConfig& {
    server_time_clock_ = std::move(server_time_clock);
    return *this;
}

auto AccelByteConfig::with_app_name(std::string const& value) -> AccelByteConfig& {
    options_.app_name = value;
    return *this;
}

auto AccelByteConfig::with_flight_id(std::string const& value) -> AccelByteConfig& {
    options_.flight_id = value;
    return *this;
}

auto AccelByteConfig::with_options(SdkOptions const& options) -> AccelByteConfig& {
    options_ = options;
    return *this;
}

auto AccelByteConfig::with_token_storage(
    std::unique_ptr<TokenStorage> token_storage) -> AccelByteConfig& {
    token_storage_ = std::move(token_storage);
    return *this;
}

auto AccelByteConfig::with_websocket_factory(WebSocketFactory factory) -> AccelByteConfig& {
    websocket_factory_ = std::move(factory);
    return *this;
}

auto AccelByteConfig::with_environment(Environment value) -> AccelByteConfig& {
    environment_ = value;
    return *this;
}

auto AccelByteConfig::with_settings(LoadedSettings const& settings) -> AccelByteConfig& {
    base_url_            = settings.base_url;
    client_id_           = settings.client_id;
    client_secret_       = settings.client_secret;
    namespace_           = settings.namespace_;
    publisher_namespace_ = settings.publisher_namespace;
    redirect_uri_        = settings.redirect_uri;
    sdk_version_         = settings.sdk_version;
    game_client_version_ = settings.game_client_version;
    options_             = settings.options;
    environment_         = settings.environment;
    return *this;
}

auto AccelByteConfig::from_settings(SettingsLoadOptions const& options) -> AccelByteConfig& {
    auto loaded = load_settings(options);
    if (!loaded) {
        throw ConfigException{loaded.error().message};
    }
    return with_settings(loaded.value());
}

auto AccelByteConfig::validate() const -> Expected<void, Error> {
    if (config_provider_) {
        return validate_settings(
            config_provider_->get_base_url(),
            config_provider_->get_client_id(),
            config_provider_->get_client_secret(),
            options_);
    }
    return validate_settings(base_url_, client_id_, client_secret_, options_);
}

auto AccelByteConfig::build() -> std::unique_ptr<AccelByteInstance> {
    auto result = try_build();
    if (!result) {
        throw ConfigException{result.error().message};
    }
    return std::move(result.value());
}

auto AccelByteConfig::try_build() -> Expected<std::unique_ptr<AccelByteInstance>, Error> {
    auto valid = validate();
    if (!valid) {
        return unexpected(valid.error());
    }

    if (!http_client_) {
        http_client_ = std::make_unique<DefaultHttpClient>();
    }

    if (!credential_manager_) {
        auto manager = std::make_unique<DefaultCredentialManager>();
        manager->set_refresh_options(TokenRefreshOptions{
            options_.token_refresh_threshold,
            options_.token_refresh_max_retries,
            options_.token_refresh_base_delay_ms,
            options_.token_refresh_max_delay_ms});
        credential_manager_ = std::move(manager);
    }

    // The cache manager is created first: the pipeline's response cache uses it.
    // Default is NoOpCache (Swappable-Interfaces section 6). InMemoryCache only when http_enable_cache is on.
    if (!cache_manager_) {
        if (options_.http_enable_cache) {
            cache_manager_ = std::make_unique<InMemoryCache>(
                std::function<InMemoryCache::TimePoint()>{},
                static_cast<std::size_t>(options_.http_cache_max_entries > 0 ? options_.http_cache_max_entries : InMemoryCache::k_default_max_entries));
        } else {
            cache_manager_ = std::make_unique<NoOpCache>();
        }
    }

    // Wrap the transport in the pipeline: mandatory headers, default timeouts,
    // 401 refresh-and-replay. Applies to custom IHttpClient implementations too.
    auto pipeline = std::make_unique<HttpPipeline>(std::move(http_client_));
    {
        MandatoryHeaderOptions headers;
        if (options_.user_agent_enabled) {
            headers.user_agent = make_user_agent(
                sdk_version_.empty() ? sdk_version() : sdk_version_);
        }
        headers.trace_enabled = options_.trace_id_enabled;
        headers.trace_version = options_.trace_id_version;
        headers.flight_id     = options_.flight_id.empty() ? generate_uuid() : options_.flight_id;
        headers.namespace_header = namespace_;

        if (!options_.service_urls.empty()) {
            pipeline->append(std::make_shared<ServiceUrlMiddleware>(
                config_provider_ ? config_provider_->get_base_url() : base_url_, options_.service_urls));
        }
        pipeline->append(std::make_shared<TimeoutMiddleware>(
            static_cast<int64_t>(options_.http_timeout_secs) * 1000,
            static_cast<int64_t>(options_.http_connect_timeout_secs) * 1000));
        pipeline->append(std::make_shared<MandatoryHeadersMiddleware>(std::move(headers)));
        pipeline->append(std::make_shared<BearerRefreshMiddleware>(credential_manager_.get()));
        if (http_retry_) {
            pipeline->append(std::make_shared<RetryMiddleware>(std::move(http_retry_)));
        } else if (options_.http_retry_max > 0) {
            ExponentialRetry::Config retry;
            retry.max_attempts  = options_.http_retry_max + 1;   // attempts = first try + retries
            retry.base_delay    = std::chrono::milliseconds{options_.http_retry_base_delay_ms};
            retry.max_delay     = std::chrono::milliseconds{options_.http_retry_max_delay_ms};
            retry.jitter_factor = options_.http_retry_jitter_factor;
            pipeline->append(std::make_shared<RetryMiddleware>(std::make_unique<ExponentialRetry>(retry)));
        }
        auto hooks = std::make_shared<HooksMiddleware>();
        for (auto& hook : pre_send_hooks_) {
            hooks->add_pre_send(std::move(hook));
        }
        for (auto& hook : post_send_hooks_) {
            hooks->add_post_send(std::move(hook));
        }
        pipeline->append(std::move(hooks));
        if (options_.http_enable_cache) {
            pipeline->append(std::make_shared<CacheMiddleware>(cache_manager_.get()));
        }
    }
    http_client_ = std::move(pipeline);

    if (!debugger_) {
        debugger_ = std::make_unique<ConsoleDebugger>(parse_log_level(options_.log_level));
    }

    if (!scheduler_) {
        scheduler_ = std::make_unique<DefaultScheduler>();
    }

    if (!device_id_provider_) {
        // The publisher namespace keys the MAC hash; the namespace is the fallback (Swappable-Interfaces section 10).
        auto hmac_key = config_provider_ ? config_provider_->get_publisher_namespace() : publisher_namespace_;
        if (hmac_key.empty()) {
            hmac_key = config_provider_ ? config_provider_->get_namespace() : namespace_;
        }
        device_id_provider_ = std::make_unique<DefaultDeviceIdProvider>(std::string{}, std::move(hmac_key));
    }

    // Default token storage is in-memory (Swappable-Interfaces section 11): tokens never reach disk unless
    // the caller passes a persistent with_token_storage().
    if (!token_storage_) {
        token_storage_ = std::make_unique<InMemoryTokenStorage>();
    }

    if (!server_time_clock_) {
        // Debugger and scheduler are created above; the instance destroys the clock before both.
        server_time_clock_ = std::make_unique<DefaultServerTimeClock>(*http_client_, debugger_.get(), scheduler_.get());
    }

    // Refresh token persistence: the default credential manager reads/writes the
    // storage, keyed by the device id. The instance owns the storage.
    if (token_storage_) {
        if (auto* manager = dynamic_cast<DefaultCredentialManager*>(credential_manager_.get())) {
            manager->set_token_storage(token_storage_.get());
            manager->set_device_id_provider(device_id_provider_.get());
        }
    }

    if (!config_provider_) {
        auto settings = std::make_unique<InMemorySettings>();
        settings->set_base_url(base_url_);
        settings->set_client_id(client_id_);
        settings->set_client_secret(client_secret_);
        settings->set_namespace(namespace_);
        settings->set_publisher_namespace(publisher_namespace_);
        settings->set_redirect_uri(redirect_uri_);
        settings->set_sdk_version(sdk_version_);
        settings->set_game_client_version(game_client_version_);
        if (environment_.has_value()) {
            settings->set_environment(*environment_);
        }
        config_provider_ = std::move(settings);
    }

    auto instance = std::make_unique<AccelByteInstance>(
        std::move(http_client_),
        std::move(credential_manager_),
        std::move(config_provider_),
        std::move(debugger_),
        std::move(cache_manager_),
        std::move(scheduler_),
        std::move(device_id_provider_),
        std::move(server_time_clock_));
    instance->set_options(options_);
    instance->set_token_storage(std::move(token_storage_));
    instance->set_websocket_factory(std::move(websocket_factory_));

    // The Namespace header follows the namespace of the latest stored token (every grant and the
    // background refresh store through the credential manager). Logout reverts it in the IAM wrapper.
    // The instance owns the credential manager and destroys it first, so the raw pointer stays valid.
    if (auto* creds = instance->get_credentials()) {
        auto* raw_instance = instance.get();
        creds->add_token_listener("accelbyte.namespace_header", [raw_instance](TokenData const* token) {
            if (token == nullptr) {
                // Token cleared (logout): the Namespace header reverts to the configured namespace.
                if (auto* config = raw_instance->get_config()) {
                    raw_instance->set_namespace_header(config->get_namespace());
                }
                return;
            }
            if (!token->namespace_.empty()) {
                raw_instance->set_namespace_header(token->namespace_);
            }
        });
    }
    return instance;
}

} // namespace accelbyte
