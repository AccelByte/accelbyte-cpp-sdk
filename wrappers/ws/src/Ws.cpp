// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// project
#include <accelbyte/wrappers/ws/ManagedWs.h>

// AccelByte SDK — services
#include <accelbyte/services/Chat/chat_ws_service.h>
#include <accelbyte/services/Dshub/dshub_ws_service.h>
#include <accelbyte/services/Lobby/lobby_ws_service.h>
#include <accelbyte/services/Watchdog/watchdog_ws_service.h>

// STL
#include <stdexcept>
#include <thread>

namespace accelbyte::wrappers {

namespace {

constexpr char const* k_ready_listener_id = "managed-watchdog::ready";
constexpr char const* k_close_listener_id = "managed-watchdog::close";

// A connection that does nothing: lets a throwaway service report the DS id from the environment and the
// command line alone (what the id is when with_ds_id was never called).
struct NullConnection : IWebSocketConnection {
    auto connect(std::string const&, Headers const&, std::function<void(Error const&)>) -> void override {}
    auto send(std::string const&) -> bool override { return false; }
    auto send_binary(std::vector<uint8_t> const&) -> bool override { return false; }
    auto close() -> void override {}
    auto get_state() const -> WSState override { return WSState::Disconnected; }
    auto add_connect_listener(std::string const&, WSConnectListener) -> void override {}
    auto remove_connect_listener(std::string const&) -> void override {}
    auto add_message_listener(std::string const&, WSMessageListener) -> void override {}
    auto remove_message_listener(std::string const&) -> void override {}
    auto add_error_listener(std::string const&, WSErrorListener) -> void override {}
    auto remove_error_listener(std::string const&) -> void override {}
    auto add_close_listener(std::string const&, WSCloseListener) -> void override {}
    auto remove_close_listener(std::string const&) -> void override {}
};

} // namespace

ManagedWatchdog::ManagedWatchdog(
    ManagedWsService<watchdog::WatchdogWsService>& managed, SdkOptions const& options)
    : managed_{managed}
    , ds_id_setting_{options.ds_id}
{
    if (options.ams_heartbeat_interval_secs > 0) {
        heartbeat_interval_ = std::chrono::seconds{options.ams_heartbeat_interval_secs};
    }
    // Fires on every connect, the first one included (is_ready_ is still false then). A DS that
    // reconnects must send ready again, or the AMS stops treating it as ready.
    managed_.connection().add_connect_listener(k_ready_listener_id, [this]() {
        if (!is_ready_.load()) {
            return;
        }
        auto ready = managed_.service().send_ready(watchdog::ReadyRequest{});
        // The future settles once the frame is handed to the transport.
        if (ready.wait_for(std::chrono::seconds{5}) == std::future_status::ready) {
            try {
                if (ready.get().code == 0) {
                    start_heartbeat();
                }
            } catch (std::exception const&) {
                // Not sent: no heartbeat; the next reconnect tries ready again.
            }
        }
    });
    // After a drop the DS must send ready again, so the heartbeat stops with the connection.
    managed_.connection().add_close_listener(k_close_listener_id, [this](WSCloseInfo const&) {
        signal_heartbeat_stop();
    });
}

ManagedWatchdog::~ManagedWatchdog()
{
    managed_.connection().remove_connect_listener(k_ready_listener_id);
    managed_.connection().remove_close_listener(k_close_listener_id);
    stop_heartbeat();
}

auto ManagedWatchdog::apply_ds_id_setting() -> void
{
    if (ds_id_setting_.empty()) {
        return;
    }
    // The generated service cannot say where its id came from. Treat the id as given through with_ds_id
    // when it differs from what DS_ID / -dsid alone would give. An explicit id equal to the DS_ID or
    // -dsid value cannot be told apart from them, so the setting wins over it in that one case.
    NullConnection null_connection;
    watchdog::WatchdogWsService const ambient{null_connection};
    auto const current = managed_.service().session_id();
    if (!current.empty() && current != ambient.session_id()) {
        return;
    }
    managed_.service().with_ds_id(ds_id_setting_);
}

auto ManagedWatchdog::connect_and_ready(std::chrono::milliseconds const timeout) -> Expected<void, WsError>
{
    apply_ds_id_setting();
    auto const deadline = std::chrono::steady_clock::now() + timeout;
    managed_.connect();
    while (!managed_.is_connected()) {
        if (std::chrono::steady_clock::now() >= deadline) {
            return unexpected(WsError{"watchdog connect timed out", 0});
        }
        std::this_thread::sleep_for(std::chrono::milliseconds{10});
    }
    try {
        auto ready = managed_.service().send_ready(watchdog::ReadyRequest{});
        if (ready.wait_until(deadline) != std::future_status::ready) {
            return unexpected(WsError{"watchdog ready timed out", 0});
        }
        auto const response = ready.get();
        if (response.code != 0) {
            return unexpected(WsError{"watchdog ready rejected", response.code});
        }
    } catch (std::exception const& e) {
        return unexpected(WsError{e.what(), 0});
    }
    is_ready_.store(true);
    start_heartbeat();
    return {};
}

auto ManagedWatchdog::disconnect() -> void
{
    is_ready_.store(false);
    stop_heartbeat();
    managed_.disconnect();
}

auto ManagedWatchdog::set_heartbeat_interval(std::chrono::milliseconds const interval) -> void
{
    std::lock_guard<std::mutex> lock{heartbeat_mutex_};
    heartbeat_interval_ = interval;
}

auto ManagedWatchdog::heartbeat_interval() const -> std::chrono::milliseconds
{
    std::lock_guard<std::mutex> lock{heartbeat_mutex_};
    return heartbeat_interval_;
}

auto ManagedWatchdog::start_heartbeat() -> void
{
    stop_heartbeat();
    {
        std::lock_guard<std::mutex> lock{heartbeat_mutex_};
        heartbeat_stop_ = false;
    }
    heartbeat_thread_ = std::thread{[this] {
        std::unique_lock<std::mutex> lock{heartbeat_mutex_};
        while (!heartbeat_stop_) {
            if (heartbeat_cv_.wait_for(lock, heartbeat_interval_, [this] { return heartbeat_stop_; })) {
                return;
            }
            lock.unlock();
            // Fire and forget: the future settles at once; a failed send just skips this beat.
            static_cast<void>(managed_.service().send_heartbeat());
            lock.lock();
        }
    }};
}

auto ManagedWatchdog::signal_heartbeat_stop() -> void
{
    {
        std::lock_guard<std::mutex> lock{heartbeat_mutex_};
        heartbeat_stop_ = true;
    }
    heartbeat_cv_.notify_all();
}

auto ManagedWatchdog::stop_heartbeat() -> void
{
    signal_heartbeat_stop();
    if (heartbeat_thread_.joinable() && heartbeat_thread_.get_id() != std::this_thread::get_id()) {
        heartbeat_thread_.join();
    }
}

// Everything a Ws hands out. One per AccelByteInstance (kept by the instance), so every Ws made on the
// same instance sees the same services.
struct Ws::Services {
    std::mutex mutex{};
    std::unique_ptr<ManagedWsService<lobby::LobbyWsService>>       lobby{};
    std::unique_ptr<ManagedWsService<chat::ChatWsService>>         chat{};
    std::unique_ptr<ManagedWsService<dshub::DshubWsService>>       dshub{};
    std::unique_ptr<ManagedWsService<watchdog::WatchdogWsService>> watchdog{};
    // Declared last: destroyed first, it uses the watchdog service.
    std::unique_ptr<ManagedWatchdog>                               managed_watchdog{};
};

Ws::Ws(IAccelByteInstance* sdk)
    : sdk_{dynamic_cast<AccelByteInstance*>(sdk)}
{
    if (sdk_ == nullptr) {
        throw std::invalid_argument("wrappers::Ws needs an AccelByteInstance");
    }
    services_ = &sdk_->get_or_create_attachment<Services>([] { return std::make_unique<Services>(); });
}

Ws::~Ws() = default;

auto Ws::lobby(std::optional<WsReconnectPolicy> policy) -> ManagedWsService<lobby::LobbyWsService>&
{
    std::lock_guard<std::mutex> lock{services_->mutex};
    if (!services_->lobby) {
        services_->lobby = std::make_unique<ManagedWsService<lobby::LobbyWsService>>(
            *sdk_, policy.value_or(WsReconnectPolicy::from_options(sdk_->get_options())),
            "X-Ab-LobbySessionId");
    }
    return *services_->lobby;
}

auto Ws::chat(std::optional<WsReconnectPolicy> policy) -> ManagedWsService<chat::ChatWsService>&
{
    std::lock_guard<std::mutex> lock{services_->mutex};
    if (!services_->chat) {
        services_->chat = std::make_unique<ManagedWsService<chat::ChatWsService>>(
            *sdk_, policy.value_or(WsReconnectPolicy::from_options(sdk_->get_options())));
    }
    return *services_->chat;
}

auto Ws::dshub(std::optional<WsReconnectPolicy> policy) -> ManagedWsService<dshub::DshubWsService>&
{
    std::lock_guard<std::mutex> lock{services_->mutex};
    if (!services_->dshub) {
        services_->dshub = std::make_unique<ManagedWsService<dshub::DshubWsService>>(
            *sdk_, policy.value_or(WsReconnectPolicy::server_from_options(sdk_->get_options())),
            "X-Ab-ServerID");
    }
    return *services_->dshub;
}

auto Ws::watchdog(std::optional<WsReconnectPolicy> policy)
    -> ManagedWsService<watchdog::WatchdogWsService>&
{
    std::lock_guard<std::mutex> lock{services_->mutex};
    if (!services_->watchdog) {
        services_->watchdog = std::make_unique<ManagedWsService<watchdog::WatchdogWsService>>(
            *sdk_, policy.value_or(WsReconnectPolicy::server_from_options(sdk_->get_options())),
            "ams-dsid", false);
    }
    return *services_->watchdog;
}

auto Ws::managed_watchdog(std::optional<WsReconnectPolicy> policy) -> ManagedWatchdog&
{
    auto& managed = watchdog(std::move(policy));
    std::lock_guard<std::mutex> lock{services_->mutex};
    if (!services_->managed_watchdog) {
        services_->managed_watchdog = std::make_unique<ManagedWatchdog>(managed, sdk_->get_options());
    }
    return *services_->managed_watchdog;
}

} // namespace accelbyte::wrappers
