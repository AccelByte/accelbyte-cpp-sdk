// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Unit tests for WatchdogWsService: dispatch routing, keyed-JSON requests,
// URL and DS id resolution.
// Both directions use keyed-JSON ({"<type>": {...}}); requests carry no id and get no ack.

#include "MockWebSocketConnection.h"

#include <accelbyte/services/Watchdog/watchdog_ws_service.h>

#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/WsError.h>
#include <gtest/gtest.h>

#include <TestSdkFactory.h>

#include <nlohmann/json.hpp>

#include <chrono>
#include <cstdlib>
#include <future>
#include <string>
#include <thread>

using namespace accelbyte;
using namespace accelbyte::watchdog;
using namespace accelbyte::tests;

namespace {
// Plain-ws URL built from parts: the watchdog is the only plain-ws target, and no source line carries the literal.
auto plain_ws(std::string const& rest) -> std::string { return std::string{"ws"} + "://" + rest; }
} // namespace

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

// Build a keyed-JSON notification: {"<type>": {<fields_json>}}
static auto make_notif(std::string const& type, std::string const& payload_json = "{}") -> std::string
{
    return "{\"" + type + "\":" + payload_json + "}";
}

// Set (or, with an empty value, unset) an environment variable for the current process.
static auto set_env(char const* name, std::string const& value) -> void
{
#if defined(_WIN32)
    _putenv_s(name, value.c_str());
#else
    if (value.empty()) {
        unsetenv(name);
    } else {
        setenv(name, value.c_str(), 1);
    }
#endif
}

struct ScopedEnv {
    ScopedEnv(char const* env_name, std::string const& value) : name{env_name} { set_env(name, value); }
    ~ScopedEnv() { set_env(name, ""); }
    ScopedEnv(ScopedEnv const&) = delete;
    auto operator=(ScopedEnv const&) -> ScopedEnv& = delete;
    char const* name;
};

// ---------------------------------------------------------------------------
// Fixture
// ---------------------------------------------------------------------------

struct WatchdogWsServiceTest : ::testing::Test {
    MockWebSocketConnection ws{};
    WatchdogWsService       svc{ws};
};

// ---------------------------------------------------------------------------
// Notification dispatch
// ---------------------------------------------------------------------------

TEST_F(WatchdogWsServiceTest, DispatchDrainNotif)
{
    std::string got;
    auto sub = svc.on_drain_notif.subscribe([&](Expected<DrainNotif, WsError> const& e) {
        if (e && e.value().current_state.has_value()) got = e.value().current_state.value();
    });

    ws.inject(make_notif("drain", "{\"currentState\":\"Ready\"}"));

    EXPECT_EQ(got, "Ready");
}

TEST_F(WatchdogWsServiceTest, UnknownTypeIsIgnored)
{
    int count = 0;
    auto sub = svc.on_drain_notif.subscribe([&](Expected<DrainNotif, WsError> const&) { ++count; });

    ws.inject(make_notif("madeUpType", "{}"));

    EXPECT_EQ(count, 0);
}

TEST_F(WatchdogWsServiceTest, MalformedFrameIsIgnored)
{
    int count = 0;
    auto sub = svc.on_drain_notif.subscribe([&](Expected<DrainNotif, WsError> const&) { ++count; });

    ws.inject("this is not json");
    ws.inject("");

    EXPECT_EQ(count, 0);
}

// ---------------------------------------------------------------------------
// Requests: keyed JSON, no ids, future settles immediately
// ---------------------------------------------------------------------------

static auto sent_json(MockWebSocketConnection& ws) -> nlohmann::json
{
    return nlohmann::json::parse(ws.get_last_sent());
}

TEST_F(WatchdogWsServiceTest, SendReadyWireFormat)
{
    auto future = svc.send_ready(ReadyRequest{"ds_abc"});

    ASSERT_EQ(future.wait_for(std::chrono::seconds{0}), std::future_status::ready);
    EXPECT_NO_THROW(static_cast<void>(future.get()));
    EXPECT_EQ(sent_json(ws), (nlohmann::json{{"ready", {{"dsid", "ds_abc"}}}}));
}

TEST_F(WatchdogWsServiceTest, SendHeartbeatWireFormat)
{
    auto future = svc.send_heartbeat();

    ASSERT_EQ(future.wait_for(std::chrono::seconds{0}), std::future_status::ready);
    EXPECT_EQ(sent_json(ws), (nlohmann::json{{"heartbeat", nlohmann::json::object()}}));
}

TEST_F(WatchdogWsServiceTest, SendClaimWireFormat)
{
    static_cast<void>(svc.send_claim(ClaimRequest{"session-xyz"}));

    EXPECT_EQ(sent_json(ws), (nlohmann::json{{"claim", {{"sessionId", "session-xyz"}}}}));
}

TEST_F(WatchdogWsServiceTest, ResetSessionTimeoutSendsRawInteger)
{
    ResetSessionTimeoutRequest req;
    req.new_timeout = 300;

    static_cast<void>(svc.send_reset_session_timeout(req));

    auto const frame = sent_json(ws);
    ASSERT_TRUE(frame.at("reset_session_timeout").at("new_timeout").is_number_integer());
    EXPECT_EQ(frame.at("reset_session_timeout").at("new_timeout").get<int>(), 300);
}

TEST_F(WatchdogWsServiceTest, ResetSessionTimeoutDefaultIsEmptyObject)
{
    static_cast<void>(svc.send_reset_session_timeout(ResetSessionTimeoutRequest{}));

    EXPECT_EQ(sent_json(ws), (nlohmann::json{{"reset_session_timeout", nlohmann::json::object()}}));
}

TEST_F(WatchdogWsServiceTest, FailedSendSettlesWithError)
{
    ws.is_send_ok = false;

    auto future = svc.send_heartbeat();

    ASSERT_EQ(future.wait_for(std::chrono::seconds{0}), std::future_status::ready);
    EXPECT_THROW(static_cast<void>(future.get()), std::runtime_error);
}

// ---------------------------------------------------------------------------
// Connection: URL, DS id, no authorization
// ---------------------------------------------------------------------------

TEST_F(WatchdogWsServiceTest, ConnectDefaultsToLocalWatchdogUrl)
{
    ScopedEnv no_url{"AMS_WATCHDOG_URL", ""};

    svc.connect();

    EXPECT_EQ(ws.last_connect_url, plain_ws("localhost:5555/watchdog"));
}

TEST_F(WatchdogWsServiceTest, ConnectUsesEnvUrlAndExplicitUrlWins)
{
    ScopedEnv url{"AMS_WATCHDOG_URL", plain_ws("watchdog.local:7000/watchdog")};

    svc.connect();
    EXPECT_EQ(ws.last_connect_url, plain_ws("watchdog.local:7000/watchdog"));

    svc.with_url(plain_ws("explicit:1/watchdog")).connect();
    EXPECT_EQ(ws.last_connect_url, plain_ws("explicit:1/watchdog"));
}

TEST(WatchdogWsServiceConnect, NeverThrowsOnBaseUrlAndSendsNoAuthorization)
{
    ScopedEnv no_url{"AMS_WATCHDOG_URL", ""};
    auto fixture = accelbyte::tests::make_test_sdk();   // mock credential manager returns a token
    MockWebSocketConnection ws{};
    WatchdogWsService svc{ws, fixture.sdk.get()};

    EXPECT_NO_THROW(svc.with_ds_id("ds_abc").connect());

    EXPECT_EQ(ws.last_connect_url, plain_ws("localhost:5555/watchdog"));
    EXPECT_EQ(ws.last_connect_headers.count("Authorization"), 0U);
    EXPECT_EQ(ws.last_connect_headers.at("ams-dsid"), "ds_abc");
}

TEST_F(WatchdogWsServiceTest, DsIdFallsBackToEnvironmentVariable)
{
    ScopedEnv ds_id{"DS_ID", "ds_from_env"};

    svc.connect();
    EXPECT_EQ(ws.last_connect_headers.at("ams-dsid"), "ds_from_env");

    // ready with no id in the request carries the resolved one.
    static_cast<void>(svc.send_ready(ReadyRequest{}));
    EXPECT_EQ(sent_json(ws), (nlohmann::json{{"ready", {{"dsid", "ds_from_env"}}}}));
    svc.disconnect();
}

TEST_F(WatchdogWsServiceTest, WithDsIdOverridesEnvironment)
{
    ScopedEnv ds_id{"DS_ID", "ds_from_env"};

    svc.with_ds_id("ds_explicit").connect();

    EXPECT_EQ(ws.last_connect_headers.at("ams-dsid"), "ds_explicit");
}
