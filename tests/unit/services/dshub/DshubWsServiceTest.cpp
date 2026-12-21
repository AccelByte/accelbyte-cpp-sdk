// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Unit tests for DshubWsService: dispatch routing for server-push notifications.
// Dshub is notification-only; no send_* methods exist.

#include "MockWebSocketConnection.h"

#include <accelbyte/services/Dshub/dshub_ws_service.h>

#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/WsError.h>
#include <gtest/gtest.h>

#include <string>

using namespace accelbyte;
using namespace accelbyte::dshub;
using namespace accelbyte::tests;

// ---------------------------------------------------------------------------
// Helpers — Dshub JSON frames (topic-keyed)
// ---------------------------------------------------------------------------

static auto make_notif(std::string const& topic,
    std::initializer_list<std::pair<char const*, char const*>> fields = {}) -> std::string
{
    // Dshub dispatch uses j.value("topic", ...) — plain JSON object
    std::string out = "{\"topic\":\"" + topic + "\"";
    for (auto const& [k, v] : fields) {
        out += ",\"" + std::string(k) + "\":\"" + std::string(v) + "\"";
    }
    out += "}";
    return out;
}

// ---------------------------------------------------------------------------
// Fixture
// ---------------------------------------------------------------------------

struct DshubWsServiceTest : ::testing::Test {
    MockWebSocketConnection ws{};
    DshubWsService          svc{ws};
};

// ---------------------------------------------------------------------------
// Notification dispatch
// ---------------------------------------------------------------------------

TEST_F(DshubWsServiceTest, DispatchConnectedNotif)
{
    std::string got;
    auto sub = svc.on_connected_notif.subscribe([&](Expected<ConnectedNotif, WsError> const& e) {
        if (e && e.value().connection_id.has_value()) got = e.value().connection_id.value();
    });

    ws.inject(make_notif("DSHUB_CONNECTED", {{"connectionId", "conn-001"}}));

    EXPECT_EQ(got, "conn-001");
}

TEST_F(DshubWsServiceTest, DispatchDisconnectedNotif)
{
    bool fired = false;
    auto sub = svc.on_disconnected_notif.subscribe([&](Expected<DisconnectedNotif, WsError> const& e) {
        if (e.has_value()) fired = true;
    });

    ws.inject(make_notif("DSHUB_DISCONNECTED"));

    EXPECT_TRUE(fired);
}

TEST_F(DshubWsServiceTest, DispatchServerClaimedNotif)
{
    std::string got;
    auto sub = svc.on_server_claimed_notif.subscribe([&](Expected<ServerClaimedNotif, WsError> const& e) {
        if (e && e.value().session_id.has_value()) got = e.value().session_id.value();
    });

    // from_json uses key "session_id" (snake_case)
    ws.inject("{\"topic\":\"serverClaimed\",\"session_id\":\"sess-claim-1\"}");

    EXPECT_EQ(got, "sess-claim-1");
}

TEST_F(DshubWsServiceTest, DispatchSessionEndedNotif)
{
    std::string got;
    auto sub = svc.on_session_ended_notif.subscribe([&](Expected<SessionEndedNotif, WsError> const& e) {
        if (e && e.value().session_id.has_value()) got = e.value().session_id.value();
    });

    // from_json uses key "session_id" (snake_case)
    ws.inject("{\"topic\":\"SESSION_ENDED_NOTIF\",\"session_id\":\"sess-ended-7\"}");

    EXPECT_EQ(got, "sess-ended-7");
}

TEST_F(DshubWsServiceTest, UnknownTopicIsIgnored)
{
    int count = 0;
    auto sub = svc.on_connected_notif.subscribe([&](Expected<ConnectedNotif, WsError> const&) { ++count; });

    ws.inject(make_notif("TOTALLY_UNKNOWN_TOPIC"));

    EXPECT_EQ(count, 0);
}

TEST_F(DshubWsServiceTest, MalformedFrameIsIgnored)
{
    int count = 0;
    auto sub = svc.on_connected_notif.subscribe([&](Expected<ConnectedNotif, WsError> const&) { ++count; });

    ws.inject("this is not json");
    ws.inject("");

    EXPECT_EQ(count, 0);
}

TEST_F(DshubWsServiceTest, MultipleSubscribersAllFire)
{
    int count_a = 0;
    int count_b = 0;

    auto sub_a = svc.on_connected_notif.subscribe([&](Expected<ConnectedNotif, WsError> const&) { ++count_a; });
    auto sub_b = svc.on_connected_notif.subscribe([&](Expected<ConnectedNotif, WsError> const&) { ++count_b; });

    ws.inject(make_notif("DSHUB_CONNECTED"));

    EXPECT_EQ(count_a, 1);
    EXPECT_EQ(count_b, 1);
}
