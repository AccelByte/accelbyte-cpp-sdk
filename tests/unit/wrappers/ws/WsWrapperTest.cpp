// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// project
#include <accelbyte/wrappers/ws/ManagedWs.h>

// AccelByte SDK
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/services/Chat/chat_ws_service.h>
#include <accelbyte/services/Dshub/dshub_ws_service.h>
#include <accelbyte/services/Lobby/lobby_ws_service.h>
#include <accelbyte/services/Watchdog/watchdog_ws_service.h>

// third-party
#include <gtest/gtest.h>

// STL
#include <atomic>
#include <chrono>
#include <map>
#include <memory>
#include <mutex>
#include <cstdlib>
#include <functional>
#include <thread>
#include <vector>

using namespace accelbyte;
using namespace std::chrono_literals;

namespace {

struct FakeWs : IWebSocketConnection {
    int         connects{0};
    std::string last_url{};
    Headers     last_headers{};
    WSState     state{WSState::Disconnected};
    std::map<std::string, WSConnectListener> on_connect{};
    std::map<std::string, WSCloseListener>   on_close{};
    std::map<std::string, WSErrorListener>   on_err{};
    std::map<std::string, WSMessageListener> on_msg{};

    auto connect(std::string const& url, Headers const& headers,
                 std::function<void(Error const&)>) -> void override {
        ++connects;
        last_url     = url;
        last_headers = headers;
        state        = WSState::Connecting;
    }
    std::vector<std::string> sent{};
    std::atomic<int>         heartbeats{0};
    std::mutex               sent_mutex{};
    auto send(std::string const& text) -> bool override {
        if (state != WSState::Connected) { return false; }
        std::lock_guard<std::mutex> lock{sent_mutex};
        sent.push_back(text);
        if (text.find("\"heartbeat\"") != std::string::npos) { ++heartbeats; }
        return true;
    }
    auto send_binary(std::vector<uint8_t> const&) -> bool override { return state == WSState::Connected; }
    auto close() -> void override { state = WSState::Disconnected; }
    auto get_state() const -> WSState override { return state; }
    auto add_connect_listener(std::string const& id, WSConnectListener fn) -> void override { on_connect[id] = fn; }
    auto remove_connect_listener(std::string const& id) -> void override { on_connect.erase(id); }
    auto add_message_listener(std::string const& id, WSMessageListener fn) -> void override { on_msg[id] = fn; }
    auto remove_message_listener(std::string const& id) -> void override { on_msg.erase(id); }
    auto add_error_listener(std::string const& id, WSErrorListener fn) -> void override { on_err[id] = fn; }
    auto remove_error_listener(std::string const& id) -> void override { on_err.erase(id); }
    auto add_close_listener(std::string const& id, WSCloseListener fn) -> void override { on_close[id] = fn; }
    auto remove_close_listener(std::string const& id) -> void override { on_close.erase(id); }

    auto fire_connect() -> void {
        state     = WSState::Connected;
        auto copy = on_connect;
        for (auto& [_, fn] : copy) { fn(); }
    }
    auto fire_close(int code = 1006) -> void {
        state = WSState::Disconnected;
        WSCloseInfo info;
        info.code = code;
        auto copy = on_close;
        for (auto& [_, fn] : copy) { fn(info); }
    }
};

struct Rig {
    std::vector<std::shared_ptr<FakeWs>> sockets{};
    std::unique_ptr<AccelByteInstance>   sdk{};

    explicit Rig(SdkOptions const& options = SdkOptions{}) {
        sdk = AccelByteConfig{}
            .with_options(options)
            .with_base_url("https://x.io").with_client_id("id").with_client_secret("secret")
            .with_websocket_factory([this]() -> std::shared_ptr<IWebSocketConnection> {
                sockets.push_back(std::make_shared<FakeWs>());
                return sockets.back();
            })
            .build();
        TokenData token;
        token.access_token = "tok-1";
        token.expires_in   = 3600;
        token.issued_at    = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        sdk->get_credentials()->store_token(token);
    }
};

auto fast_policy() -> WsReconnectPolicy {
    WsReconnectPolicy p;
    p.max_attempts  = 1000;
    p.initial_delay = 10ms;
    p.max_delay     = 10ms;
    return p;
}

} // namespace

TEST(WsWrapper, ServicesAreCreatedOnceAndEachOwnsAConnection) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};

    auto& lobby = ws.lobby();
    EXPECT_EQ(&ws.lobby(), &lobby);
    EXPECT_EQ(rig.sockets.size(), 1u);

    auto& chat = ws.chat();
    EXPECT_NE(static_cast<void*>(&chat), static_cast<void*>(&lobby));
    EXPECT_EQ(rig.sockets.size(), 2u);
    EXPECT_FALSE(lobby.is_connected());
}

TEST(WsWrapper, ConnectIsExplicitAndReconnectsAfterADrop) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    auto& lobby = ws.lobby(fast_policy());
    auto& fake  = *rig.sockets.at(0);
    EXPECT_EQ(fake.connects, 0);

    lobby.connect();
    EXPECT_EQ(fake.connects, 1);
    EXPECT_NE(fake.last_url.find("/lobby"), std::string::npos);
    fake.fire_connect();
    EXPECT_TRUE(lobby.is_connected());

    fake.fire_close();
    for (int i = 0; i < 100 && fake.connects < 2; ++i) {
        std::this_thread::sleep_for(20ms);
    }
    EXPECT_GE(fake.connects, 2);
    EXPECT_EQ(fake.last_headers.at("Authorization"), "Bearer tok-1");
}

TEST(WsWrapper, LobbyResendsTheServerIssuedSessionIdOnReconnect) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    auto& lobby = ws.lobby(fast_policy());
    auto& fake  = *rig.sockets.at(0);

    lobby.connect();
    fake.fire_connect();
    EXPECT_EQ(fake.last_headers.count("X-Ab-LobbySessionId"), 0u);

    WSMessage msg;
    msg.text = "type: connectNotif\nlobbySessionID: sess-1\n";
    auto listeners = fake.on_msg;
    for (auto& [_, fn] : listeners) { fn(msg); }
    EXPECT_EQ(lobby.service().session_id(), "sess-1");

    fake.fire_close();
    for (int i = 0; i < 100 && fake.connects < 2; ++i) {
        std::this_thread::sleep_for(20ms);
    }
    ASSERT_GE(fake.connects, 2);
    EXPECT_EQ(fake.last_headers.at("X-Ab-LobbySessionId"), "sess-1");
    EXPECT_EQ(fake.last_headers.at("Authorization"), "Bearer tok-1");
}

TEST(WsWrapper, DisconnectStopsReconnecting) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    auto& chat = ws.chat(fast_policy());
    auto& fake = *rig.sockets.at(0);

    chat.connect();
    fake.fire_connect();
    chat.disconnect();
    std::this_thread::sleep_for(150ms);

    EXPECT_EQ(fake.connects, 1);
    EXPECT_FALSE(chat.is_connected());
}

TEST(WsWrapper, ServerServicesCarryTheirIdOnConnect) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};

    auto& dshub = ws.dshub();
    dshub.service().with_server_id("srv-1");
    dshub.connect();
    EXPECT_EQ(rig.sockets.at(0)->last_headers.at("X-Ab-ServerID"), "srv-1");

    auto& watchdog = ws.watchdog();
    watchdog.service().with_ds_id("ds-1");
    watchdog.connect();
    EXPECT_EQ(rig.sockets.at(1)->last_headers.at("ams-dsid"), "ds-1");
    // The watchdog is local to the DS: no bearer token (the other services above send one).
    EXPECT_EQ(rig.sockets.at(1)->last_headers.count("Authorization"), 0U);
}

TEST(WsWrapper, ManagedWatchdogSendsReadyOnConnectAndAgainAfterAReconnect) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    auto& watchdog = ws.managed_watchdog(fast_policy());
    watchdog.managed().service().with_ds_id("ds-1");
    auto& fake = *rig.sockets.at(0);

    std::thread server{[&fake] {
        for (int i = 0; i < 200 && fake.connects < 1; ++i) { std::this_thread::sleep_for(5ms); }
        fake.fire_connect();
    }};
    auto const result = watchdog.connect_and_ready(5s);
    server.join();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(fake.sent.size(), 1U);
    EXPECT_NE(fake.sent.at(0).find("\"ready\""), std::string::npos);
    EXPECT_NE(fake.sent.at(0).find("ds-1"), std::string::npos);

    fake.fire_close();
    for (int i = 0; i < 100 && fake.connects < 2; ++i) { std::this_thread::sleep_for(20ms); }
    ASSERT_GE(fake.connects, 2);
    fake.fire_connect();
    // The reconnect is a fresh connection to the AMS: ready must go out again.
    std::size_t ready_frames = 0;
    for (auto const& frame : fake.sent) {
        if (frame.find("\"ready\"") != std::string::npos) { ++ready_frames; }
    }
    EXPECT_EQ(ready_frames, 2U);
    watchdog.disconnect();
}

TEST(WsWrapper, ReconnectedFiresAfterADropOnly) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    auto& lobby = ws.lobby(fast_policy());
    auto& fake  = *rig.sockets.at(0);
    std::atomic<int> reconnected{0};
    lobby.set_on_reconnected([&reconnected] { ++reconnected; });

    lobby.connect();
    fake.fire_connect();
    EXPECT_EQ(reconnected.load(), 0);

    fake.fire_close();
    for (int i = 0; i < 100 && fake.connects < 2; ++i) { std::this_thread::sleep_for(20ms); }
    ASSERT_GE(fake.connects, 2);
    fake.fire_connect();
    EXPECT_EQ(reconnected.load(), 1);

    lobby.disconnect();
    lobby.connect();
    fake.fire_connect();
    EXPECT_EQ(reconnected.load(), 1);
}

namespace {

// connect_and_ready() on a fake socket whose handshake completes as soon as connect() is called.
auto ready_watchdog(Rig& rig, wrappers::ManagedWatchdog& watchdog) -> void {
    auto& fake = *rig.sockets.at(0);
    std::thread server{[&fake] {
        for (int i = 0; i < 200 && fake.connects < 1; ++i) { std::this_thread::sleep_for(5ms); }
        fake.fire_connect();
    }};
    auto const result = watchdog.connect_and_ready(5s);
    server.join();
    ASSERT_TRUE(result.has_value());
}

auto wait_for_heartbeats(FakeWs& fake, int count) -> bool {
    for (int i = 0; i < 300 && fake.heartbeats.load() < count; ++i) { std::this_thread::sleep_for(10ms); }
    return fake.heartbeats.load() >= count;
}

} // namespace

TEST(WsWrapper, ManagedWatchdogHeartbeatsOnlyAfterReadyAndStopsOnDisconnect) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    auto& watchdog = ws.managed_watchdog(fast_policy());
    watchdog.set_heartbeat_interval(20ms);
    auto& fake = *rig.sockets.at(0);

    // Connected but not ready: no heartbeat.
    watchdog.managed().connect();
    fake.fire_connect();
    std::this_thread::sleep_for(150ms);
    EXPECT_EQ(fake.heartbeats.load(), 0);
    watchdog.disconnect();

    Rig ready_rig;
    wrappers::Ws ready_ws{ready_rig.sdk.get()};
    auto& ready = ready_ws.managed_watchdog(fast_policy());
    ready.set_heartbeat_interval(20ms);
    ready_watchdog(ready_rig, ready);
    auto& ready_fake = *ready_rig.sockets.at(0);
    ASSERT_TRUE(wait_for_heartbeats(ready_fake, 3)) << "heartbeats did not arrive";

    ready.disconnect();
    int const after_stop = ready_fake.heartbeats.load();
    std::this_thread::sleep_for(100ms);
    EXPECT_EQ(ready_fake.heartbeats.load(), after_stop);
}

TEST(WsWrapper, ManagedWatchdogHeartbeatStopsOnADropAndResumesAfterReady) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    auto& watchdog = ws.managed_watchdog(fast_policy());
    watchdog.set_heartbeat_interval(20ms);
    ready_watchdog(rig, watchdog);
    auto& fake = *rig.sockets.at(0);
    ASSERT_TRUE(wait_for_heartbeats(fake, 2));

    fake.fire_close();
    std::this_thread::sleep_for(60ms);
    int const during_outage = fake.heartbeats.load();
    std::this_thread::sleep_for(100ms);
    EXPECT_EQ(fake.heartbeats.load(), during_outage) << "no heartbeat while disconnected";

    for (int i = 0; i < 100 && fake.connects < 2; ++i) { std::this_thread::sleep_for(20ms); }
    ASSERT_GE(fake.connects, 2);
    fake.fire_connect();
    EXPECT_TRUE(wait_for_heartbeats(fake, during_outage + 2)) << "heartbeat resumes after re-ready";
    watchdog.disconnect();
}

TEST(WsWrapper, ManagedWatchdogDestructionStopsTheHeartbeat) {
    Rig rig;
    std::shared_ptr<FakeWs> fake;
    {
        // The services belong to the SDK instance now: destroying a Ws object leaves them running,
        // destroying the instance stops them.
        wrappers::Ws ws{rig.sdk.get()};
        auto& watchdog = ws.managed_watchdog(fast_policy());
        watchdog.set_heartbeat_interval(10ms);
        ready_watchdog(rig, watchdog);
        fake = rig.sockets.at(0);
        ASSERT_TRUE(wait_for_heartbeats(*fake, 2));
    }
    rig.sdk.reset();
    int const after_destroy = fake->heartbeats.load();
    std::this_thread::sleep_for(80ms);
    EXPECT_EQ(fake->heartbeats.load(), after_destroy);
}

TEST(WsWrapper, GaveUpFiresWhenThePolicyStopsRetrying) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    WsReconnectPolicy policy = fast_policy();
    policy.max_attempts = 1;
    auto& lobby = ws.lobby(policy);
    auto& fake  = *rig.sockets.at(0);
    std::atomic<int> gave_up{0};
    lobby.set_on_gave_up([&gave_up] { ++gave_up; });

    lobby.connect();
    fake.fire_connect();
    fake.fire_close();
    for (int i = 0; i < 100 && fake.connects < 2; ++i) { std::this_thread::sleep_for(20ms); }
    ASSERT_GE(fake.connects, 2);
    EXPECT_EQ(gave_up.load(), 0);
    fake.fire_close();
    EXPECT_EQ(gave_up.load(), 1);
}

TEST(WsWrapper, ManagedWatchdogReportsAConnectTimeout) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    auto const result = ws.managed_watchdog().connect_and_ready(50ms);
    ASSERT_FALSE(result.has_value());
    EXPECT_NE(result.error().message.find("timed out"), std::string::npos);
}

TEST(WsWrapper, RejectsAnInstanceThatIsNotAnAccelByteInstance) {
    struct NotAnInstance : IAccelByteInstance {
        auto get_http_client() const -> IHttpClient* override { return nullptr; }
        auto get_credentials() const -> ICredentialManager* override { return nullptr; }
        auto get_config() const -> IConfigProvider* override { return nullptr; }
        auto get_debugger() const -> IDebugger* override { return nullptr; }
        auto get_cache() const -> ICacheManager* override { return nullptr; }
        auto get_scheduler() const -> IScheduler* override { return nullptr; }
        auto get_device_id_provider() const -> DeviceIdProvider* override { return nullptr; }
        auto get_server_time_clock() const -> ServerTimeClock* override { return nullptr; }
        auto raw() -> HttpRequestBuilder override { throw std::logic_error("unused"); }
    } fake;
    EXPECT_THROW(wrappers::Ws{&fake}, std::invalid_argument);
}

// ---------------------------------------------------------------------------
// ws_reconnect_* settings reach the server services (DSHub, Watchdog)
// ---------------------------------------------------------------------------

TEST(WsWrapper, ServerServicesFollowExplicitReconnectSettings) {
    SdkOptions options;
    options.ws_reconnect_max_attempts  = 1;
    options.ws_reconnect_base_delay_ms = 10;
    options.ws_reconnect_max_delay_ms  = 10;
    Rig rig{options};
    wrappers::Ws ws{rig.sdk.get()};
    auto& dshub = ws.dshub();
    auto& fake  = *rig.sockets.at(0);
    std::atomic<int> gave_up{0};
    dshub.set_on_gave_up([&gave_up] { ++gave_up; });

    dshub.connect();
    fake.fire_connect();
    fake.fire_close();
    for (int i = 0; i < 100 && fake.connects < 2; ++i) { std::this_thread::sleep_for(20ms); }
    ASSERT_GE(fake.connects, 2);
    fake.fire_close();
    EXPECT_EQ(gave_up.load(), 1) << "one explicit attempt must bound DSHub too";
}

TEST(WsWrapper, ServerServicesGiveUpAfterTheDefaultAttemptsWhenMaxAttemptsIsUnset) {
    SdkOptions options;
    options.ws_reconnect_base_delay_ms = 10;
    options.ws_reconnect_max_delay_ms  = 10;
    Rig rig{options};
    wrappers::Ws ws{rig.sdk.get()};
    auto& dshub = ws.dshub();
    auto& fake  = *rig.sockets.at(0);
    std::atomic<int> gave_up{0};
    dshub.set_on_gave_up([&gave_up] { ++gave_up; });
    dshub.connect();
    fake.fire_connect();
    for (int round = 1; round <= 10; ++round) {
        fake.fire_close();
        for (int i = 0; i < 100 && fake.connects < round + 1; ++i) { std::this_thread::sleep_for(10ms); }
        ASSERT_GE(fake.connects, round + 1) << "round " << round;
    }
    EXPECT_EQ(gave_up.load(), 0);
    fake.fire_close();
    for (int i = 0; i < 100 && gave_up.load() == 0; ++i) { std::this_thread::sleep_for(10ms); }
    EXPECT_EQ(gave_up.load(), 1) << "10 attempts is the default for DSHub too";
    dshub.disconnect();
}

// ---------------------------------------------------------------------------
// Watchdog DS id order: with_ds_id, ds_id setting, DS_ID env, -dsid argument
// ---------------------------------------------------------------------------

namespace {

struct EnvGuard {
    std::string name;
    std::string previous{};
    bool        had_previous{false};
    EnvGuard(std::string n, char const* value) : name{std::move(n)} {
        if (char const* old = std::getenv(name.c_str()); old != nullptr) {
            had_previous = true;
            previous     = old;
        }
        set(value);
    }
    ~EnvGuard() { set(had_previous ? previous.c_str() : nullptr); }
    EnvGuard(EnvGuard const&) = delete;
    auto operator=(EnvGuard const&) -> EnvGuard& = delete;
    auto set(char const* value) const -> void {
#if defined(_WIN32)
        _putenv_s(name.c_str(), value != nullptr ? value : "");
#else
        if (value != nullptr) { setenv(name.c_str(), value, 1); } else { unsetenv(name.c_str()); }
#endif
    }
};

// Connects the managed watchdog and returns the ams-dsid header it sent ("" = none).
auto connected_ds_id(SdkOptions const& options,
                     std::function<void(wrappers::ManagedWatchdog&)> const& prepare = {}) -> std::string {
    Rig rig{options};
    wrappers::Ws ws{rig.sdk.get()};
    auto& watchdog = ws.managed_watchdog(fast_policy());
    if (prepare) { prepare(watchdog); }
    ready_watchdog(rig, watchdog);
    auto const& headers = rig.sockets.at(0)->last_headers;
    auto const it = headers.find("ams-dsid");
    std::string id = it != headers.end() ? it->second : std::string{};
    watchdog.disconnect();
    return id;
}

} // namespace

TEST(WsWrapper, WatchdogDsIdFromWithDsIdBeatsSettingAndEnv) {
    EnvGuard env{"DS_ID", "env-id"};
    SdkOptions options;
    options.ds_id = "option-id";
    EXPECT_EQ(connected_ds_id(options, [](wrappers::ManagedWatchdog& w) {
        w.managed().service().with_ds_id("explicit-id");
    }), "explicit-id");
}

TEST(WsWrapper, WatchdogDsIdFromSettingBeatsEnv) {
    EnvGuard env{"DS_ID", "env-id"};
    SdkOptions options;
    options.ds_id = "option-id";
    EXPECT_EQ(connected_ds_id(options), "option-id");
}

TEST(WsWrapper, WatchdogDsIdFallsBackToEnvWithoutSetting) {
    EnvGuard env{"DS_ID", "env-id"};
    EXPECT_EQ(connected_ds_id(SdkOptions{}), "env-id");
}

TEST(WsWrapper, WatchdogDsIdIsEmptyWhenNothingIsGiven) {
    EnvGuard env{"DS_ID", nullptr};
    EXPECT_EQ(connected_ds_id(SdkOptions{}), "");
}

TEST(WsWrapper, WatchdogReadyFrameCarriesTheSettingDsId) {
    EnvGuard env{"DS_ID", "env-id"};
    SdkOptions options;
    options.ds_id = "option-id";
    Rig rig{options};
    wrappers::Ws ws{rig.sdk.get()};
    auto& watchdog = ws.managed_watchdog(fast_policy());
    ready_watchdog(rig, watchdog);
    ASSERT_FALSE(rig.sockets.at(0)->sent.empty());
    EXPECT_NE(rig.sockets.at(0)->sent.at(0).find("option-id"), std::string::npos);
    watchdog.disconnect();
}

#if defined(_WIN32)
namespace {
// Replaces the process command line the watchdog service reads (MSVC __argc / __argv).
struct CommandLineGuard {
    int    saved_argc{__argc};
    char** saved_argv{__argv};
    std::vector<std::string> storage{};
    std::vector<char*>       pointers{};
    explicit CommandLineGuard(std::vector<std::string> args) : storage{std::move(args)} {
        for (auto& a : storage) { pointers.push_back(a.data()); }
        pointers.push_back(nullptr);
        *__p___argc() = static_cast<int>(storage.size());
        *__p___argv() = pointers.data();
    }
    ~CommandLineGuard() {
        *__p___argc() = saved_argc;
        *__p___argv() = saved_argv;
    }
    CommandLineGuard(CommandLineGuard const&) = delete;
    auto operator=(CommandLineGuard const&) -> CommandLineGuard& = delete;
};
} // namespace

TEST(WsWrapper, WatchdogDsIdFallsBackToTheDsidArgument) {
    EnvGuard env{"DS_ID", nullptr};
    CommandLineGuard args{{"server.exe", "-dsid", "arg-id"}};
    EXPECT_EQ(connected_ds_id(SdkOptions{}), "arg-id");
}

TEST(WsWrapper, WatchdogDsIdEnvBeatsTheDsidArgument) {
    EnvGuard env{"DS_ID", "env-id"};
    CommandLineGuard args{{"server.exe", "-dsid=arg-id"}};
    EXPECT_EQ(connected_ds_id(SdkOptions{}), "env-id");
}

TEST(WsWrapper, WatchdogDsIdSettingBeatsTheDsidArgument) {
    EnvGuard env{"DS_ID", nullptr};
    CommandLineGuard args{{"server.exe", "-dsid", "arg-id"}};
    SdkOptions options;
    options.ds_id = "option-id";
    EXPECT_EQ(connected_ds_id(options), "option-id");
}
#endif

// ---------------------------------------------------------------------------
// Watchdog heartbeat interval: set_heartbeat_interval, ams_heartbeat_interval_secs, 15 s
// ---------------------------------------------------------------------------

TEST(WsWrapper, WatchdogHeartbeatIntervalDefaultsToFifteenSeconds) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    EXPECT_EQ(ws.managed_watchdog().heartbeat_interval(), 15s);
}

TEST(WsWrapper, WatchdogHeartbeatIntervalFollowsTheSetting) {
    SdkOptions options;
    options.ams_heartbeat_interval_secs = 7;
    Rig rig{options};
    wrappers::Ws ws{rig.sdk.get()};
    EXPECT_EQ(ws.managed_watchdog().heartbeat_interval(), 7s);
}

TEST(WsWrapper, WatchdogHeartbeatIntervalSetterBeatsTheSetting) {
    SdkOptions options;
    options.ams_heartbeat_interval_secs = 7;
    Rig rig{options};
    wrappers::Ws ws{rig.sdk.get()};
    auto& watchdog = ws.managed_watchdog();
    watchdog.set_heartbeat_interval(20ms);
    EXPECT_EQ(watchdog.heartbeat_interval(), 20ms);
}

TEST(WsWrapper, WatchdogHeartbeatUsesTheSettingOnTheWire) {
    SdkOptions options;
    options.ams_heartbeat_interval_secs = 1;
    Rig rig{options};
    wrappers::Ws ws{rig.sdk.get()};
    auto& watchdog = ws.managed_watchdog(fast_policy());
    ready_watchdog(rig, watchdog);
    auto& fake = *rig.sockets.at(0);
    std::this_thread::sleep_for(500ms);
    EXPECT_EQ(fake.heartbeats.load(), 0) << "1 s interval: nothing after 0.5 s";
    for (int i = 0; i < 200 && fake.heartbeats.load() < 1; ++i) { std::this_thread::sleep_for(10ms); }
    EXPECT_GE(fake.heartbeats.load(), 1);
    watchdog.disconnect();
}

// ---------------------------------------------------------------------------
// One managed service per SDK instance
// ---------------------------------------------------------------------------

TEST(WsWrapper, TwoWsObjectsOnOneInstanceShareTheServices) {
    Rig rig;
    wrappers::Ws first{rig.sdk.get()};
    wrappers::Ws second{rig.sdk.get()};

    auto& lobby    = first.lobby();
    auto& chat     = first.chat();
    auto& dshub    = first.dshub();
    auto& watchdog = first.managed_watchdog();
    auto const sockets = rig.sockets.size();

    EXPECT_EQ(&second.lobby(), &lobby);
    EXPECT_EQ(&second.chat(), &chat);
    EXPECT_EQ(&second.dshub(), &dshub);
    EXPECT_EQ(&second.managed_watchdog(), &watchdog);
    EXPECT_EQ(&second.watchdog(), &watchdog.managed());
    EXPECT_EQ(rig.sockets.size(), sockets) << "the second Ws must not open another socket";
}

TEST(WsWrapper, PolicyOfTheFirstAskWinsAcrossWsObjects) {
    Rig rig;
    wrappers::Ws first{rig.sdk.get()};
    wrappers::Ws second{rig.sdk.get()};
    WsReconnectPolicy once = fast_policy();
    once.max_attempts = 1;
    auto& lobby = first.lobby(once);
    WsReconnectPolicy never = fast_policy();
    never.max_attempts = 0;
    EXPECT_EQ(&second.lobby(never), &lobby);
    auto& fake = *rig.sockets.at(0);
    lobby.connect();
    fake.fire_connect();
    fake.fire_close();
    for (int i = 0; i < 100 && fake.connects < 2; ++i) { std::this_thread::sleep_for(20ms); }
    EXPECT_GE(fake.connects, 2) << "the first policy (one attempt) is the one in force";
}

TEST(WsWrapper, ServicesOfDifferentInstancesAreSeparate) {
    Rig a;
    Rig b;
    wrappers::Ws wa{a.sdk.get()};
    wrappers::Ws wb{b.sdk.get()};
    EXPECT_NE(static_cast<void*>(&wa.lobby()), static_cast<void*>(&wb.lobby()));
    EXPECT_NE(static_cast<void*>(&wa.managed_watchdog()), static_cast<void*>(&wb.managed_watchdog()));
    EXPECT_EQ(a.sockets.size(), 2u);
    EXPECT_EQ(b.sockets.size(), 2u);
}

// ---------------------------------------------------------------------------
// Massive outage hook gets the measured outage
// ---------------------------------------------------------------------------

TEST(WsWrapper, MassiveOutageHookReceivesTheMeasuredOutage) {
    Rig rig;
    wrappers::Ws ws{rig.sdk.get()};
    WsReconnectPolicy policy = fast_policy();
    policy.initial_delay = 5s;   // keep the connection down; only the outage timer fires
    policy.max_delay = 5s;
    policy.massive_outage_threshold = 100ms;
    auto& lobby = ws.lobby(policy);
    auto& fake  = *rig.sockets.at(0);
    std::atomic<long long> reported_ms{-1};
    lobby.set_on_massive_outage([&reported_ms](std::chrono::milliseconds outage) {
        reported_ms.store(outage.count());
    });
    lobby.connect();
    fake.fire_connect();
    fake.fire_close();
    for (int i = 0; i < 200 && reported_ms.load() < 0; ++i) { std::this_thread::sleep_for(10ms); }
    EXPECT_GE(reported_ms.load(), 90);
    EXPECT_LT(reported_ms.load(), 3000);
    lobby.disconnect();
}
