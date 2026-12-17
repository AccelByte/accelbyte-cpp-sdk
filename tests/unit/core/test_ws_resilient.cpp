// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <accelbyte/SDK/Interfaces/IDebugger.h>
#include <accelbyte/SDK/WebSocket/DefaultWebSocketClient.h>
#include <accelbyte/SDK/WebSocket/WsReconnectPolicy.h>
#include <accelbyte/SDK/WebSocket/WsResilientConnection.h>

#include <chrono>
#include <deque>
#include <map>
#include <set>
#include <thread>

using namespace accelbyte;
using namespace std::chrono_literals;

namespace {

// Scheduler that never runs anything by itself: tests pop and run tasks.
struct ManualHandle : ISchedulerHandle {
    bool active{true};
    auto is_active() const -> bool override { return active; }
    auto cancel() -> void override { active = false; }
};

struct ManualScheduler : IScheduler {
    struct Task {
        std::chrono::milliseconds delay{};
        std::function<void()> fn{};
        std::shared_ptr<ManualHandle> handle{};
    };
    std::deque<Task> tasks{};

    auto schedule(std::chrono::milliseconds interval, std::function<void()> tick)
        -> std::shared_ptr<ISchedulerHandle> override {
        return schedule_once(interval, std::move(tick));
    }
    auto schedule_once(std::chrono::milliseconds delay, std::function<void()> tick)
        -> std::shared_ptr<ISchedulerHandle> override {
        auto handle = std::make_shared<ManualHandle>();
        tasks.push_back({delay, std::move(tick), handle});
        return handle;
    }
    auto cancel(std::shared_ptr<ISchedulerHandle> handle) -> void override {
        if (handle) {
            handle->cancel();
        }
    }
    // Run the oldest still-active task; false when none.
    auto run_next() -> bool {
        while (!tasks.empty()) {
            auto task = tasks.front();
            tasks.pop_front();
            if (task.handle->active) {
                task.handle->active = false;
                task.fn();
                return true;
            }
        }
        return false;
    }
    [[nodiscard]] auto active_count() const -> int {
        int n = 0;
        for (auto const& t : tasks) {
            n += t.handle->active ? 1 : 0;
        }
        return n;
    }
};

struct FakeWs : IWebSocketConnection {
    int connects{0};
    std::string last_url{};
    Headers last_headers{};
    std::function<void(Error const&)> last_on_error{};
    WSState state{WSState::Disconnected};
    std::map<std::string, WSConnectListener> on_connect{};
    std::map<std::string, WSCloseListener> on_close{};
    std::map<std::string, WSErrorListener> on_err{};
    std::map<std::string, WSMessageListener> on_msg{};

    auto connect(std::string const& url, Headers const& headers,
                 std::function<void(Error const&)> on_error) -> void override {
        ++connects;
        last_url = url;
        last_headers = headers;
        last_on_error = std::move(on_error);
        state = WSState::Connecting;
    }
    auto send(std::string const&) -> bool override { return state == WSState::Connected; }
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
        state = WSState::Connected;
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
    auto fire_error(std::string const& msg = "boom") -> void {
        Error err;
        err.message = msg;
        auto copy = on_err;
        for (auto& [_, fn] : copy) { fn(err); }
        if (last_on_error) { last_on_error(err); }
        if (state == WSState::Connecting) { state = WSState::Disconnected; }
    }
};

struct Rig {
    std::shared_ptr<FakeWs> ws{std::make_shared<FakeWs>()};
    std::shared_ptr<ManualScheduler> scheduler{std::make_shared<ManualScheduler>()};
    std::unique_ptr<WsResilientConnection> conn{};
    int closes{0};

    explicit Rig(WsReconnectPolicy policy) {
        conn = std::make_unique<WsResilientConnection>(ws, scheduler, std::move(policy));
        conn->add_close_listener("test", [this](WSCloseInfo const&) { ++closes; });
    }
    auto start() -> void {
        conn->connect("wss://x/lobby", {{"Authorization", "Bearer t0"}}, nullptr);
        ws->fire_connect();
    }
};

auto small_policy(int max_attempts) -> WsReconnectPolicy {
    WsReconnectPolicy p;
    p.max_attempts = max_attempts;
    p.initial_delay = 100ms;
    p.max_delay = 1s;
    p.massive_outage_threshold = 0ms;
    return p;
}

} // namespace

TEST(WsResilient, AttemptsResetAfterSuccessfulReconnect) {
    Rig rig{small_policy(2)};
    rig.start();

    // Five drop/reconnect cycles with a budget of two: only works if the budget
    // refills after each successful reconnect.
    for (int cycle = 0; cycle < 5; ++cycle) {
        rig.ws->fire_close();
        ASSERT_TRUE(rig.scheduler->run_next()) << "cycle " << cycle;
        rig.ws->fire_connect();
    }
    EXPECT_EQ(rig.ws->connects, 6);
    EXPECT_EQ(rig.closes, 0);
}

TEST(WsResilient, GivesUpAfterMaxAttemptsWithoutSuccess) {
    Rig rig{small_policy(2)};
    rig.start();
    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());   // attempt 1
    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());   // attempt 2
    rig.ws->fire_close();                     // budget gone
    EXPECT_FALSE(rig.scheduler->run_next());
    EXPECT_EQ(rig.closes, 1);
    EXPECT_EQ(rig.ws->connects, 3);
}

TEST(WsResilient, ReconnectedFiresAfterAnAutomaticReconnectOnly) {
    Rig rig{small_policy(100)};
    int reconnected = 0;
    rig.conn->set_reconnected_listener([&reconnected] { ++reconnected; });
    rig.start();
    EXPECT_EQ(reconnected, 0) << "the first connect is not a reconnect";

    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());
    EXPECT_EQ(reconnected, 0) << "not before the handshake completes";
    rig.ws->fire_connect();
    EXPECT_EQ(reconnected, 1);

    // An explicit close followed by connect() starts a fresh session: not a reconnect.
    rig.conn->close();
    rig.start();
    EXPECT_EQ(reconnected, 1);
}

TEST(WsResilient, GaveUpFiresOncePerOutageAfterTheCloseListeners) {
    Rig rig{small_policy(1)};
    int gave_up = 0;
    int closes_seen_at_give_up = -1;
    rig.conn->set_gave_up_listener([&] {
        ++gave_up;
        closes_seen_at_give_up = rig.closes;
    });
    rig.start();
    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());   // attempt 1
    EXPECT_EQ(gave_up, 0);
    rig.ws->fire_close();                     // budget gone
    EXPECT_EQ(gave_up, 1);
    EXPECT_EQ(closes_seen_at_give_up, 1);
    EXPECT_FALSE(rig.scheduler->run_next());
}

TEST(WsResilient, GaveUpFiresForAStopCodeButNotForAnExplicitClose) {
    WsReconnectPolicy policy = small_policy(100);
    policy.stop_codes = {WsReconnectPolicy::k_close_normal};
    Rig rig{policy};
    int gave_up = 0;
    rig.conn->set_gave_up_listener([&gave_up] { ++gave_up; });
    rig.start();
    rig.ws->fire_close(WsReconnectPolicy::k_close_normal);
    EXPECT_EQ(gave_up, 1);

    rig.start();
    rig.conn->close();
    rig.ws->fire_close();
    EXPECT_EQ(gave_up, 1) << "an explicit close is not a give-up";
}

TEST(WsResilient, ReconnectAttemptHookCarriesAttemptAndDelay) {
    Rig rig{small_policy(100)};
    std::vector<WsReconnectAttempt> seen;
    rig.conn->set_reconnect_attempt_listener([&](WsReconnectAttempt const& a) { seen.push_back(a); });
    rig.start();

    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());
    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());
    rig.ws->fire_close();

    ASSERT_EQ(seen.size(), 3U);
    EXPECT_EQ(seen[0].attempt, 1);
    EXPECT_EQ(seen[0].next_delay, 100ms);
    EXPECT_EQ(seen[1].attempt, 2);
    EXPECT_EQ(seen[1].next_delay, 200ms);
    EXPECT_EQ(seen[2].attempt, 3);
    EXPECT_EQ(seen[2].next_delay, 400ms);

    // A successful reconnect restarts the count.
    ASSERT_TRUE(rig.scheduler->run_next());
    rig.ws->fire_connect();
    rig.ws->fire_close();
    ASSERT_EQ(seen.size(), 4U);
    EXPECT_EQ(seen[3].attempt, 1);
}

TEST(WsResilient, TotalTimeoutStopsRetrying) {
    auto policy = small_policy(100);
    policy.total_timeout = 20ms;
    Rig rig{policy};
    rig.start();
    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());
    std::this_thread::sleep_for(40ms);
    rig.ws->fire_close();
    EXPECT_FALSE(rig.scheduler->run_next());
    EXPECT_EQ(rig.closes, 1);
}

TEST(WsResilient, DefaultPolicyGivesUpAfterTenAttempts) {
    auto policy = WsReconnectPolicy::client_default();
    policy.initial_delay = 1ms;
    policy.max_delay = 1ms;
    policy.massive_outage_threshold = 0ms;
    Rig rig{policy};
    rig.start();
    for (int i = 0; i < 10; ++i) {
        rig.ws->fire_close();
        ASSERT_TRUE(rig.scheduler->run_next()) << "attempt " << i + 1;
    }
    rig.ws->fire_close();                     // 11th drop: the budget of 10 is gone
    EXPECT_FALSE(rig.scheduler->run_next());
    EXPECT_EQ(rig.closes, 1);
}

namespace {

// Test seam for the reconnect warnings: records every warn() call.
struct RecordingDebugger : IDebugger {
    struct Entry {
        std::string msg{};
        std::vector<LogField> fields{};
    };
    std::vector<Entry> warnings{};

    auto trace(std::string const&, std::vector<LogField> const&) -> void override {}
    auto debug(std::string const&, std::vector<LogField> const&) -> void override {}
    auto info(std::string const&, std::vector<LogField> const&) -> void override {}
    auto warn(std::string const& msg, std::vector<LogField> const& fields) -> void override {
        warnings.push_back({msg, fields});
    }
    auto error(std::string const&, std::vector<LogField> const&) -> void override {}
    auto set_level(LogLevel) -> void override {}
    [[nodiscard]] auto get_level() const -> LogLevel override { return LogLevel::Trace; }
};

auto field_of(RecordingDebugger::Entry const& entry, std::string const& key) -> std::string {
    for (auto const& f : entry.fields) {
        if (f.key == key) {
            return f.value;
        }
    }
    return "<missing>";
}

} // namespace

TEST(WsResilientLogging, ReconnectAttemptAndGiveUpAreWarnings) {
    auto ws = std::make_shared<FakeWs>();
    auto scheduler = std::make_shared<ManualScheduler>();
    RecordingDebugger log;
    WsResilientConnection conn{ws, scheduler, small_policy(1), &log};
    conn.connect("wss://x/lobby", {}, nullptr);
    ws->fire_connect();
    ws->fire_close(1006);
    ASSERT_TRUE(scheduler->run_next());       // attempt 1
    ws->fire_close(1006);                     // budget gone

    ASSERT_EQ(log.warnings.size(), 2U);
    auto const& attempt = log.warnings[0];
    EXPECT_EQ(attempt.msg, "websocket reconnect attempt");
    EXPECT_EQ(field_of(attempt, "attempt"), "1");
    EXPECT_EQ(field_of(attempt, "max_attempts"), "1");
    EXPECT_EQ(field_of(attempt, "delay_ms"), "100");
    EXPECT_EQ(field_of(attempt, "close_code"), "1006");
    auto const& gave_up = log.warnings[1];
    EXPECT_EQ(gave_up.msg, "websocket reconnect gave up");
    EXPECT_EQ(field_of(gave_up, "reason"), "max_attempts");
}

TEST(WsReconnectPolicy, TotalTimeoutDefaultsToSixtySecondsForEveryPolicy) {
    EXPECT_EQ(WsReconnectPolicy{}.total_timeout, 60s);
    EXPECT_EQ(WsReconnectPolicy::client_default().total_timeout, 60s);
    EXPECT_EQ(WsReconnectPolicy::server_default().total_timeout, 60s);
    EXPECT_EQ(WsReconnectPolicy::from_options(SdkOptions{}).total_timeout, 60s);
    EXPECT_EQ(WsReconnectPolicy::server_from_options(SdkOptions{}).total_timeout, 60s);
}

TEST(WsResilient, MassiveOutageFiresOnceAfterThreshold) {
    auto policy = small_policy(100);
    policy.massive_outage_threshold = 5min;
    Rig rig{policy};
    int outages = 0;
    std::chrono::milliseconds reported{0};
    rig.conn->set_massive_outage_listener([&](std::chrono::milliseconds d) {
        ++outages;
        reported = d;
    });
    rig.start();
    rig.ws->fire_close();   // arms reconnect (100ms) and the outage timer (5min)

    ASSERT_EQ(rig.scheduler->tasks.size(), 2U);
    EXPECT_EQ(rig.scheduler->tasks[1].delay, 5min);

    rig.ws->fire_close();   // a second drop signal must not arm another timer
    EXPECT_EQ(rig.scheduler->tasks.size(), 2U);

    // Run the outage task (second in the queue).
    auto outage_task = rig.scheduler->tasks[1];
    outage_task.fn();
    outage_task.fn();       // reporting is once per outage
    EXPECT_EQ(outages, 1);
    EXPECT_GE(reported.count(), 0);
}

TEST(WsResilient, MassiveOutageReportsTheMeasuredOutageInMilliseconds) {
    auto policy = small_policy(100);
    policy.massive_outage_threshold = 5min;
    Rig rig{policy};
    std::chrono::milliseconds reported{-1};
    rig.conn->set_massive_outage_listener([&](std::chrono::milliseconds d) { reported = d; });
    rig.start();
    rig.ws->fire_close();
    std::this_thread::sleep_for(80ms);   // real time passes between the drop and the outage report
    rig.scheduler->tasks[1].fn();
    EXPECT_GE(reported, 70ms);
    EXPECT_LT(reported, 5s);
}

TEST(WsResilient, ReconnectEndsOutageAndCancelsTimer) {
    auto policy = small_policy(100);
    policy.massive_outage_threshold = 5min;
    Rig rig{policy};
    int outages = 0;
    rig.conn->set_massive_outage_listener([&](std::chrono::milliseconds) { ++outages; });
    rig.start();
    rig.ws->fire_close();
    auto outage_task = rig.scheduler->tasks[1];
    ASSERT_TRUE(rig.scheduler->run_next());   // reconnect attempt
    rig.ws->fire_connect();
    EXPECT_FALSE(outage_task.handle->active);
    outage_task.fn();                          // even if it ran late: not an outage anymore
    EXPECT_EQ(outages, 0);
}

TEST(WsResilient, FailedHandshakeWithoutCloseSchedulesNextAttempt) {
    Rig rig{small_policy(100)};
    std::vector<WsReconnectAttempt> seen;
    rig.conn->set_reconnect_attempt_listener([&](WsReconnectAttempt const& a) { seen.push_back(a); });
    rig.start();
    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());
    rig.ws->fire_error("handshake failed");     // Error only, like IXWebSocket
    ASSERT_EQ(seen.size(), 2U);
    EXPECT_EQ(seen[1].attempt, 2);
    EXPECT_TRUE(rig.scheduler->run_next());
    EXPECT_EQ(rig.ws->connects, 3);
}

TEST(WsResilient, ErrorAndCloseOfSameDropScheduleOnce) {
    Rig rig{small_policy(100)};
    rig.start();
    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());
    rig.ws->fire_error();
    rig.ws->fire_close();
    EXPECT_EQ(rig.scheduler->active_count(), 1);
}

TEST(WsResilient, ErrorOnHealthyConnectionDoesNotReconnect) {
    Rig rig{small_policy(100)};
    rig.start();
    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());
    rig.ws->fire_connect();
    rig.ws->state = WSState::Connected;
    ASSERT_TRUE(rig.ws->last_on_error != nullptr);
    Error err;
    err.message = "late warning";
    rig.ws->last_on_error(err);
    EXPECT_EQ(rig.scheduler->active_count(), 0);
}

TEST(WsResilient, StopCodesAndManualCloseDoNotReconnect) {
    WsReconnectPolicy policy = small_policy(100);
    policy.stop_codes = {WsReconnectPolicy::k_close_normal};
    Rig rig{policy};
    rig.start();
    rig.ws->fire_close(WsReconnectPolicy::k_close_normal);
    EXPECT_EQ(rig.scheduler->active_count(), 0);
    EXPECT_EQ(rig.closes, 1);

    rig.start();
    rig.ws->fire_close();
    ASSERT_EQ(rig.scheduler->active_count(), 1);
    rig.conn->close();
    EXPECT_EQ(rig.scheduler->active_count(), 0);
    rig.ws->fire_close();
    EXPECT_EQ(rig.scheduler->active_count(), 0);
}

TEST(WsResilient, HeadersFactoryRefreshesAuthOnReconnect) {
    Rig rig{small_policy(100)};
    int calls = 0;
    rig.conn->set_headers_factory([&]() -> Headers {
        ++calls;
        return {{"Authorization", "Bearer fresh-" + std::to_string(calls)}};
    });
    rig.start();
    EXPECT_EQ(rig.ws->last_headers.at("Authorization"), "Bearer t0");
    rig.ws->fire_close();
    ASSERT_TRUE(rig.scheduler->run_next());
    EXPECT_EQ(rig.ws->last_headers.at("Authorization"), "Bearer fresh-1");
    EXPECT_EQ(rig.ws->last_url, "wss://x/lobby");
}

TEST(WsResilient, DestructorCancelsPendingWork) {
    auto scheduler = std::make_shared<ManualScheduler>();
    {
        auto ws = std::make_shared<FakeWs>();
        WsResilientConnection conn{ws, scheduler, small_policy(100)};
        conn.connect("wss://x", {}, nullptr);
        ws->fire_connect();
        ws->fire_close();
        ASSERT_EQ(scheduler->active_count(), 1);
    }
    EXPECT_EQ(scheduler->active_count(), 0);
}

// ---------------------------------------------------------------------------
// Policy
// ---------------------------------------------------------------------------

TEST(WsReconnectPolicy, FromOptionsMapsSettings) {
    SdkOptions opts;
    opts.ws_reconnect_max_attempts = 7;
    opts.ws_reconnect_base_delay_ms = 250;
    opts.ws_reconnect_max_delay_ms = 4000;
    opts.ws_reconnect_total_timeout_secs = 90;
    opts.ws_massive_outage_threshold_secs = 60;
    auto p = WsReconnectPolicy::from_options(opts);
    EXPECT_EQ(p.max_attempts, 7);
    EXPECT_EQ(p.initial_delay, 250ms);
    EXPECT_EQ(p.max_delay, 4000ms);
    EXPECT_EQ(p.total_timeout, 90s);
    EXPECT_EQ(p.massive_outage_threshold, 60s);
    EXPECT_GT(p.jitter_factor, 0.0);
    EXPECT_TRUE(p.should_stop(WsReconnectPolicy::k_close_normal));

    SdkOptions defaults;
    auto d = WsReconnectPolicy::from_options(defaults);
    EXPECT_EQ(d.max_attempts, 10);
    EXPECT_EQ(d.total_timeout, 60s);
    EXPECT_EQ(d.massive_outage_threshold, 30s);
}

// The massive-outage timer is a second scheduled task; switch it off so only the reconnect is counted.
static auto without_outage_timer(WsReconnectPolicy p) -> WsReconnectPolicy {
    p.massive_outage_threshold = 0ms;
    return p;
}

TEST(WsReconnectPolicy, DefaultClientPolicy) {
    auto const p = WsReconnectPolicy::client_default();
    EXPECT_EQ(p.max_attempts, 10);
    EXPECT_EQ(p.initial_delay, 1000ms);
    EXPECT_EQ(p.max_delay, 30000ms);
    EXPECT_DOUBLE_EQ(p.jitter_factor, 0.25);
    EXPECT_EQ(p.stop_codes, (std::set<int>{4001, 4002, 4003, 4004}));
}

TEST(WsReconnectPolicy, DefaultServerPolicy) {
    auto const p = WsReconnectPolicy::server_default();
    EXPECT_EQ(p.max_attempts, 10);
    EXPECT_EQ(p.initial_delay, 1000ms);
    EXPECT_EQ(p.max_delay, 30000ms);
    EXPECT_DOUBLE_EQ(p.jitter_factor, 0.25);
    EXPECT_TRUE(p.stop_codes.empty());
}

TEST(WsReconnectPolicy, ClientGivesUpOnStopCodesAndReconnectsOnOthers) {
    for (int code : {4001, 4002, 4003, 4004}) {
        Rig rig{without_outage_timer(WsReconnectPolicy::client_default())};
        rig.start();
        rig.ws->fire_close(code);
        EXPECT_EQ(rig.scheduler->active_count(), 0) << "code " << code << " must not reconnect";
    }
    for (int code : {1006, 4000, 4005}) {
        Rig rig{without_outage_timer(WsReconnectPolicy::client_default())};
        rig.start();
        rig.ws->fire_close(code);
        EXPECT_EQ(rig.scheduler->active_count(), 1) << "code " << code << " must reconnect";
    }
}

TEST(WsReconnectPolicy, ServerReconnectsOnEveryCode) {
    for (int code : {1006, 4000, 4001, 4002, 4003, 4004, 4005}) {
        Rig rig{without_outage_timer(WsReconnectPolicy::server_default())};
        rig.start();
        rig.ws->fire_close(code);
        EXPECT_EQ(rig.scheduler->active_count(), 1) << "code " << code << " must reconnect";
    }
}

TEST(WsReconnectPolicy, FromDefaultOptionsEqualsDefaultClientPolicy) {
    SdkOptions const defaults;
    auto const p = WsReconnectPolicy::from_options(defaults);
    auto const c = WsReconnectPolicy::client_default();
    EXPECT_EQ(p.max_attempts, 10);
    EXPECT_EQ(p.max_attempts, c.max_attempts);
    EXPECT_EQ(p.initial_delay, c.initial_delay);
    EXPECT_EQ(p.max_delay, c.max_delay);
    EXPECT_DOUBLE_EQ(p.jitter_factor, c.jitter_factor);
    EXPECT_EQ(p.stop_codes, c.stop_codes);
}

TEST(WsReconnectPolicy, ExplicitOptionsOverrideDefaults) {
    SdkOptions opts;
    opts.ws_reconnect_max_attempts = 3;
    EXPECT_EQ(WsReconnectPolicy::from_options(opts).max_attempts, 3);
    opts.ws_reconnect_max_attempts = 1;
    EXPECT_EQ(WsReconnectPolicy::from_options(opts).max_attempts, 1);
    opts.ws_reconnect_base_delay_ms = 200;
    opts.ws_reconnect_max_delay_ms = 5000;
    auto const p = WsReconnectPolicy::from_options(opts);
    EXPECT_EQ(p.initial_delay, 200ms);
    EXPECT_EQ(p.max_delay, 5000ms);
}

TEST(WsReconnectPolicy, ServerFromDefaultOptionsEqualsServerDefault) {
    SdkOptions const defaults;
    auto const p = WsReconnectPolicy::server_from_options(defaults);
    auto const s = WsReconnectPolicy::server_default();
    EXPECT_EQ(p.max_attempts, 10);
    EXPECT_EQ(p.initial_delay, s.initial_delay);
    EXPECT_EQ(p.max_delay, s.max_delay);
    EXPECT_EQ(p.total_timeout, 60s);
    EXPECT_DOUBLE_EQ(p.jitter_factor, 0.25);
    EXPECT_TRUE(p.stop_codes.empty());
}

TEST(WsReconnectPolicy, ServerExplicitMaxAttemptsApply) {
    SdkOptions opts;
    opts.ws_reconnect_max_attempts = 3;
    auto const p = WsReconnectPolicy::server_from_options(opts);
    EXPECT_EQ(p.max_attempts, 3);
    EXPECT_TRUE(p.stop_codes.empty());   // still reconnects on every close code
}

TEST(WsReconnectPolicy, ServerExplicitDelaysTimeoutAndOutageThresholdApply) {
    SdkOptions opts;
    opts.ws_reconnect_base_delay_ms = 200;
    opts.ws_reconnect_max_delay_ms = 5000;
    opts.ws_reconnect_total_timeout_secs = 90;
    opts.ws_massive_outage_threshold_secs = 60;
    auto const p = WsReconnectPolicy::server_from_options(opts);
    EXPECT_EQ(p.max_attempts, 10);
    EXPECT_EQ(p.initial_delay, 200ms);
    EXPECT_EQ(p.max_delay, 5000ms);
    EXPECT_EQ(p.total_timeout, 90s);
    EXPECT_EQ(p.massive_outage_threshold, 60s);
}

TEST(WsReconnectPolicy, JitterStaysInBandAndCapsApply) {
    WsReconnectPolicy p;
    p.initial_delay = 1000ms;
    p.max_delay = 30000ms;
    p.jitter_factor = 0.25;
    for (int i = 0; i < 200; ++i) {
        auto d = p.jittered_delay(1).count();   // base 2000ms
        EXPECT_GE(d, 1500);
        EXPECT_LE(d, 2500);
    }
    p.jitter_factor = 0.0;
    EXPECT_EQ(p.jittered_delay(1), 2000ms);
    EXPECT_EQ(p.backoff_delay(30), 30000ms);
}

// ---------------------------------------------------------------------------
// Instance factory / default client
// ---------------------------------------------------------------------------

TEST(AccelByteInstanceWs, CreateConnectionUsesFactoryAndFreshBearer) {
    auto fake = std::make_shared<FakeWs>();
    int made = 0;
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_websocket_factory([&]() -> std::shared_ptr<IWebSocketConnection> { ++made; return fake; })
        .build();
    TokenData token;
    token.access_token = "tok-1";
    token.expires_in = 3600;
    token.issued_at = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    sdk->get_credentials()->store_token(token);

    auto conn = sdk->create_websocket_connection();
    EXPECT_EQ(made, 1);
    conn->connect("wss://x/ws", {}, nullptr);
    fake->fire_connect();
    fake->fire_close();

    // Reconnect picks up the credential manager token.
    // The instance scheduler is real: the attempt runs on its own thread.
    for (int i = 0; i < 100 && fake->connects < 2; ++i) {
        std::this_thread::sleep_for(50ms);
    }
    EXPECT_GE(fake->connects, 2);
    EXPECT_EQ(fake->last_headers.at("Authorization"), "Bearer tok-1");

    auto second = sdk->create_websocket_connection();
    EXPECT_EQ(made, 2);   // one connection per service
}

TEST(DefaultWebSocketClientPublic, ConstructibleWithPingIntervalAndIdleState) {
    DefaultWebSocketClient defaults;
    EXPECT_EQ(defaults.ping_interval(), 4000ms);
    EXPECT_EQ(defaults.get_state(), WSState::Disconnected);
    defaults.close();   // idempotent from Disconnected

    DefaultWebSocketClient custom{1500ms};
    EXPECT_EQ(custom.ping_interval(), 1500ms);
}
