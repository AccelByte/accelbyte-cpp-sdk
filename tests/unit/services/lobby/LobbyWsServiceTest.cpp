// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Unit tests for LobbyWsService pub-sub dispatch and request/response wiring.
// All tests use MockWebSocketConnection — no network, no threads, deterministic.

#include "MockWebSocketConnection.h"

#include <accelbyte/services/Lobby/lobby_ws_service.h>

#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/WsError.h>
#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <future>
#include <string>
#include <thread>

using namespace accelbyte;
using namespace accelbyte::lobby;
using namespace accelbyte::tests;

// ---------------------------------------------------------------------------
// Helpers — raw AwesomeFormat wire frames
// ---------------------------------------------------------------------------

static auto make_notif(std::string const& type,
    std::initializer_list<std::pair<char const*, char const*>> fields = {}) -> std::string
{
    std::string out = "type: " + type + "\n";
    for (auto const& [k, v] : fields) {
        out += std::string(k) + ": " + std::string(v) + "\n";
    }
    return out;
}

static auto make_response(std::string const& type, int64_t id, int code = 0,
    std::initializer_list<std::pair<char const*, char const*>> fields = {}) -> std::string
{
    std::string out = "type: " + type + "\n";
    out += "id: " + std::to_string(id) + "\n";
    if (code != 0) {
        out += "code: " + std::to_string(code) + "\n";
    }
    for (auto const& [k, v] : fields) {
        out += std::string(k) + ": " + std::string(v) + "\n";
    }
    return out;
}

// Parse the id field out of a sent AwesomeFormat message so we can echo a response.
static auto extract_sent_id(std::string const& raw) -> int64_t
{
    auto pos = raw.find("id: ");
    if (pos == std::string::npos) return -1;
    return std::stoll(raw.substr(pos + 4));
}

// Parse the type field out of a sent message.
static auto extract_sent_type(std::string const& raw) -> std::string
{
    auto pos = raw.find("type: ");
    if (pos == std::string::npos) return {};
    auto end = raw.find('\n', pos);
    return raw.substr(pos + 6, end - pos - 6);
}

// ---------------------------------------------------------------------------
// Fixture
// ---------------------------------------------------------------------------

struct LobbyWsServiceTest : ::testing::Test {
    MockWebSocketConnection ws{};
    LobbyWsService          svc{ws};
};

// ---------------------------------------------------------------------------
// Notification dispatch
// ---------------------------------------------------------------------------

TEST_F(LobbyWsServiceTest, DispatchConnectNotif)
{
    std::string got_session_id;
    auto sub = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const& e) {
        if (e && e.value().lobby_session_id.has_value()) got_session_id = e.value().lobby_session_id.value();
    });

    ws.inject(make_notif("connectNotif", {{"lobbySessionID", "sess-abc"}}));

    EXPECT_EQ(got_session_id, "sess-abc");
}

TEST_F(LobbyWsServiceTest, DispatchRequestFriendsNotif_UsesFriendIdField)
{
    // Regression: server sends "friendId" -> maps to friend_id
    std::string got_friend_id;
    auto sub = svc.on_request_friends_notif.subscribe([&](Expected<RequestFriendsNotif, WsError> const& e) {
        if (e && e.value().friend_id.has_value()) got_friend_id = e.value().friend_id.value();
    });

    ws.inject(make_notif("requestFriendsNotif", {{"friendId", "user-111"}}));

    EXPECT_EQ(got_friend_id, "user-111");
}

TEST_F(LobbyWsServiceTest, DispatchAcceptFriendsNotif)
{
    std::string got_friend_id;
    auto sub = svc.on_accept_friends_notif.subscribe([&](Expected<AcceptFriendsNotif, WsError> const& e) {
        if (e && e.value().friend_id.has_value()) got_friend_id = e.value().friend_id.value();
    });

    ws.inject(make_notif("acceptFriendsNotif", {{"friendId", "user-333"}}));

    EXPECT_EQ(got_friend_id, "user-333");
}

TEST_F(LobbyWsServiceTest, DispatchRejectFriendsNotif)
{
    std::string got_user_id;
    auto sub = svc.on_reject_friends_notif.subscribe([&](Expected<RejectFriendsNotif, WsError> const& e) {
        if (e && e.value().user_id.has_value()) got_user_id = e.value().user_id.value();
    });

    ws.inject(make_notif("rejectFriendsNotif", {{"userId", "user-444"}}));

    EXPECT_EQ(got_user_id, "user-444");
}

TEST_F(LobbyWsServiceTest, DispatchUnfriendNotif)
{
    std::string got_friend_id;
    auto sub = svc.on_unfriend_notif.subscribe([&](Expected<UnfriendNotif, WsError> const& e) {
        if (e && e.value().friend_id.has_value()) got_friend_id = e.value().friend_id.value();
    });

    ws.inject(make_notif("unfriendNotif", {{"friendId", "user-555"}}));

    EXPECT_EQ(got_friend_id, "user-555");
}

TEST_F(LobbyWsServiceTest, DispatchCancelFriendsNotif)
{
    std::string got_user_id;
    auto sub = svc.on_cancel_friends_notif.subscribe([&](Expected<CancelFriendsNotif, WsError> const& e) {
        if (e && e.value().user_id.has_value()) got_user_id = e.value().user_id.value();
    });

    ws.inject(make_notif("cancelFriendsNotif", {{"userId", "user-666"}}));

    EXPECT_EQ(got_user_id, "user-666");
}

TEST_F(LobbyWsServiceTest, UnknownTypeIsIgnored)
{
    int call_count = 0;
    auto sub = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++call_count; });

    ws.inject("type: totallyMadeUpType\nfoo: bar\n");

    EXPECT_EQ(call_count, 0);
}

TEST_F(LobbyWsServiceTest, MalformedFrameIsIgnored)
{
    int call_count = 0;
    auto sub = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++call_count; });

    ws.inject("not awesome format at all");
    ws.inject("");

    EXPECT_EQ(call_count, 0);
}

// ---------------------------------------------------------------------------
// Pub-sub: multiple subscribers
// ---------------------------------------------------------------------------

TEST_F(LobbyWsServiceTest, MultipleSubscribersAllFire)
{
    int count_a = 0;
    int count_b = 0;
    int count_c = 0;

    auto sub_a = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++count_a; });
    auto sub_b = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++count_b; });
    auto sub_c = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++count_c; });

    ws.inject(make_notif("connectNotif", {{"lobbySessionID", "s1"}}));

    EXPECT_EQ(count_a, 1);
    EXPECT_EQ(count_b, 1);
    EXPECT_EQ(count_c, 1);
}

TEST_F(LobbyWsServiceTest, MultipleSubscribersSecondEventFiresAgain)
{
    int count = 0;
    auto sub_a = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++count; });
    auto sub_b = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++count; });

    ws.inject(make_notif("connectNotif", {{"lobbySessionID", "s1"}}));
    ws.inject(make_notif("connectNotif", {{"lobbySessionID", "s2"}}));

    EXPECT_EQ(count, 4); // 2 subscribers x 2 events
}

// ---------------------------------------------------------------------------
// Pub-sub: ScopedSub unsubscribe
// ---------------------------------------------------------------------------

TEST_F(LobbyWsServiceTest, ScopedSubUnsubscribesOnDestruction)
{
    int count = 0;
    {
        auto sub = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++count; });
        ws.inject(make_notif("connectNotif", {{"lobbySessionID", "s1"}}));
        EXPECT_EQ(count, 1);
        // sub goes out of scope here -> unsubscribes
    }
    ws.inject(make_notif("connectNotif", {{"lobbySessionID", "s2"}}));
    EXPECT_EQ(count, 1); // second event must not reach destroyed subscriber
}

TEST_F(LobbyWsServiceTest, ScopedSubMoveTransfersOwnership)
{
    int count = 0;
    ScopedSub<Expected<ConnectNotif, WsError>> outer;
    {
        auto inner = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++count; });
        outer = std::move(inner);
        // inner destroyed but ownership moved — no unsubscribe yet
    }
    ws.inject(make_notif("connectNotif", {{"lobbySessionID", "s1"}}));
    EXPECT_EQ(count, 1); // outer still alive

    outer = ScopedSub<Expected<ConnectNotif, WsError>>{}; // explicit release
    ws.inject(make_notif("connectNotif", {{"lobbySessionID", "s2"}}));
    EXPECT_EQ(count, 1); // unsubscribed
}

TEST_F(LobbyWsServiceTest, UnsubscribeOneKeepsOthers)
{
    int count_a = 0;
    int count_b = 0;

    auto sub_a = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++count_a; });
    {
        auto sub_b = svc.on_connect_notif.subscribe([&](Expected<ConnectNotif, WsError> const&) { ++count_b; });
        ws.inject(make_notif("connectNotif", {{"lobbySessionID", "s1"}}));
        EXPECT_EQ(count_a, 1);
        EXPECT_EQ(count_b, 1);
        // sub_b unsubscribes here
    }
    ws.inject(make_notif("connectNotif", {{"lobbySessionID", "s2"}}));
    EXPECT_EQ(count_a, 2); // still alive
    EXPECT_EQ(count_b, 1); // gone
}

// ---------------------------------------------------------------------------
// Request/response correlation
//
// send_* returns its future at once; the future settles when the response is
// injected (or on timeout / service teardown). Several tests below still run the
// send on a background thread, which is harmless.
// ---------------------------------------------------------------------------

TEST_F(LobbyWsServiceTest, SendReturnsImmediatelyAndSettlesOnResponse)
{
    auto const start = std::chrono::steady_clock::now();
    auto future      = svc.send_request_friends(RequestFriendsRequest{"user-999"});
    auto const took  = std::chrono::steady_clock::now() - start;

    EXPECT_LT(took, std::chrono::seconds{2}) << "send_* must not wait for the response";
    EXPECT_EQ(future.wait_for(std::chrono::seconds{0}), std::future_status::timeout);

    int64_t const sent_id = extract_sent_id(ws.get_last_sent());
    ASSERT_NE(sent_id, -1);
    ws.inject(make_response("requestFriendsResponse", sent_id, 0));

    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    EXPECT_EQ(future.get().id, sent_id);
}

TEST_F(LobbyWsServiceTest, DestroyingServiceFailsPendingRequests)
{
    MockWebSocketConnection local_ws{};
    std::future<RequestFriendsResponse> future;
    {
        LobbyWsService local{local_ws};
        future = local.send_request_friends(RequestFriendsRequest{"user-999"});
    }
    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    EXPECT_THROW(static_cast<void>(future.get()), std::runtime_error);
}

TEST_F(LobbyWsServiceTest, SendRequestFriendsWireFormat)
{
    auto bg = std::async(std::launch::async, [&] {
        return svc.send_request_friends(RequestFriendsRequest{"user-999"}).get();
    });

    ASSERT_TRUE(ws.wait_for_send()) << "Service did not send a frame";

    std::string const sent = ws.get_last_sent();
    int64_t const sent_id = extract_sent_id(sent);
    ASSERT_NE(sent_id, -1);
    EXPECT_EQ(extract_sent_type(sent), "requestFriendsRequest");

    ws.inject(make_response("requestFriendsResponse", sent_id, 0));

    auto const resp = bg.get();
    EXPECT_EQ(resp.code, 0);
    EXPECT_EQ(resp.id, sent_id);
}

TEST_F(LobbyWsServiceTest, SendRequestFriendsNonZeroCode)
{
    auto bg = std::async(std::launch::async, [&] {
        return svc.send_request_friends(RequestFriendsRequest{"self-id"}).get();
    });

    ASSERT_TRUE(ws.wait_for_send());

    int64_t const sent_id = extract_sent_id(ws.get_last_sent());
    ASSERT_NE(sent_id, -1);

    ws.inject(make_response("requestFriendsResponse", sent_id, 422));

    auto const resp = bg.get();
    EXPECT_EQ(resp.code, 422);
}

TEST_F(LobbyWsServiceTest, SendAcceptFriendsWireFormat)
{
    auto bg = std::async(std::launch::async, [&] {
        return svc.send_accept_friends(AcceptFriendsRequest{"user-aaa"}).get();
    });

    ASSERT_TRUE(ws.wait_for_send());

    std::string const sent = ws.get_last_sent();
    int64_t const sent_id = extract_sent_id(sent);
    ASSERT_NE(sent_id, -1);
    EXPECT_EQ(extract_sent_type(sent), "acceptFriendsRequest");

    ws.inject(make_response("acceptFriendsResponse", sent_id, 0));

    EXPECT_EQ(bg.get().code, 0);
}

TEST_F(LobbyWsServiceTest, SendUnfriendWireFormat)
{
    auto bg = std::async(std::launch::async, [&] {
        return svc.send_unfriend(UnfriendRequest{"user-bbb"}).get();
    });

    ASSERT_TRUE(ws.wait_for_send());

    std::string const sent = ws.get_last_sent();
    int64_t const sent_id = extract_sent_id(sent);
    ASSERT_NE(sent_id, -1);
    EXPECT_EQ(extract_sent_type(sent), "unfriendRequest");

    ws.inject(make_response("unfriendResponse", sent_id, 0));

    EXPECT_EQ(bg.get().code, 0);
}

TEST_F(LobbyWsServiceTest, ResponseDoesNotFireNotifBus)
{
    // A correlated response (id >= 0) must not leak into the notification buses
    int notif_count = 0;
    auto sub = svc.on_request_friends_notif.subscribe([&](Expected<RequestFriendsNotif, WsError> const&) {
        ++notif_count;
    });

    auto bg = std::async(std::launch::async, [&] {
        return svc.send_request_friends(RequestFriendsRequest{"user-ccc"}).get();
    });

    ASSERT_TRUE(ws.wait_for_send());

    int64_t const sent_id = extract_sent_id(ws.get_last_sent());
    ws.inject(make_response("requestFriendsResponse", sent_id, 0));
    bg.get();

    EXPECT_EQ(notif_count, 0);
}

TEST_F(LobbyWsServiceTest, IdCounterIncreasesPerRequest)
{
    auto bg1 = std::async(std::launch::async, [&] {
        return svc.send_request_friends(RequestFriendsRequest{"u1"}).get();
    });
    ASSERT_TRUE(ws.wait_for_send());
    int64_t const id1 = extract_sent_id(ws.get_last_sent());
    ws.inject(make_response("requestFriendsResponse", id1));
    bg1.get();

    ws.clear_last_sent();

    auto bg2 = std::async(std::launch::async, [&] {
        return svc.send_request_friends(RequestFriendsRequest{"u2"}).get();
    });
    ASSERT_TRUE(ws.wait_for_send());
    int64_t const id2 = extract_sent_id(ws.get_last_sent());
    ws.inject(make_response("requestFriendsResponse", id2));
    bg2.get();

    EXPECT_GT(id2, id1);
}

TEST_F(LobbyWsServiceTest, ResponseForUnknownIdIsIgnored)
{
    // Inject a response that has no matching pending entry — must not crash
    ws.inject(make_response("requestFriendsResponse", 99999, 0));
    // If we reach here without crash or hang, the test passes
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Wire key spellings. The lobby server (justice-lobby-server, pkg/utils/parser) reads and writes these
// keys case-sensitively and has no aliases: a wrong-case key reads as an empty value, silently.
// ---------------------------------------------------------------------------

TEST_F(LobbyWsServiceTest, SendBlockPlayerWireFormat_UsesBlockedUserId)
{
    BlockPlayerRequest req;
    req.blocked_user_id = "user-777";
    req.namespace_      = "ns";
    auto future = svc.send_block_player(req);
    std::string const sent = ws.get_last_sent();
    EXPECT_EQ(extract_sent_type(sent), "blockPlayerRequest");
    EXPECT_NE(sent.find("blockedUserId: user-777"), std::string::npos) << sent;
    EXPECT_EQ(sent.find("blockUserId"), std::string::npos) << sent;
}

TEST_F(LobbyWsServiceTest, SendPartyJoinAndRejectWireFormat_UsePartyID)
{
    PartyJoinRequest join;
    join.party_id = "party-1";
    auto join_future = svc.send_party_join(join);
    std::string const join_sent = ws.get_last_sent();
    EXPECT_NE(join_sent.find("partyID: party-1"), std::string::npos) << join_sent;
    EXPECT_EQ(join_sent.find("partyId"), std::string::npos) << join_sent;

    ws.clear_last_sent();
    PartyRejectRequest reject;
    reject.party_id = "party-2";
    auto reject_future = svc.send_party_reject(reject);
    std::string const reject_sent = ws.get_last_sent();
    EXPECT_NE(reject_sent.find("partyID: party-2"), std::string::npos) << reject_sent;
    EXPECT_EQ(reject_sent.find("partyId"), std::string::npos) << reject_sent;
}

TEST_F(LobbyWsServiceTest, DispatchPartyJoinNotif_ReadsUserID)
{
    std::string got;
    auto sub = svc.on_party_join_notif.subscribe([&](Expected<PartyJoinNotif, WsError> const& e) {
        if (e && e.value().user_id.has_value()) got = e.value().user_id.value();
    });
    ws.inject(make_notif("partyJoinNotif", {{"userID", "user-1"}}));
    EXPECT_EQ(got, "user-1");

    got.clear();
    ws.inject(make_notif("partyJoinNotif", {{"userId", "user-2"}}));
    EXPECT_TRUE(got.empty()) << "the lobby does not send userId in party notifications";
}

TEST_F(LobbyWsServiceTest, DispatchUserStatusNotif_ReadsUserIDAndStringLastSeenAt)
{
    std::string got_user;
    std::string got_seen;
    auto sub = svc.on_user_status_notif.subscribe([&](Expected<UserStatusNotif, WsError> const& e) {
        if (!e) return;
        if (e.value().user_id.has_value()) got_user = e.value().user_id.value();
        if (e.value().last_seen_at.has_value()) got_seen = e.value().last_seen_at.value();
    });
    ws.inject(make_notif("userStatusNotif", {{"userID", "user-9"}, {"lastSeenAt", "2026-11-04T00:00:00Z"}}));
    EXPECT_EQ(got_user, "user-9");
    EXPECT_EQ(got_seen, "2026-11-04T00:00:00Z");
}

TEST_F(LobbyWsServiceTest, DispatchPartyDataUpdateNotif_StripsBracketsAndBlanksFromLists)
{
    // The lobby joins this list with ", ": the elements must not keep the blank.
    std::vector<std::string> members;
    auto sub = svc.on_party_data_update_notif.subscribe([&](Expected<PartyDataUpdateNotif, WsError> const& e) {
        if (!e) return;
        if (e.value().members.has_value()) members = e.value().members.value();
    });
    ws.inject(make_notif("partyDataUpdateNotif",
        {{"members", "[user-a, user-b, user-c]"}, {"invitees", "user-x"}}));
    ASSERT_EQ(members.size(), 3u);
    EXPECT_EQ(members[0], "user-a");
    EXPECT_EQ(members[1], "user-b");
    EXPECT_EQ(members[2], "user-c");
}

TEST_F(LobbyWsServiceTest, DispatchPartyDataUpdateNotif_ReadsAnObjectSentAsText)
{
    // AwesomeFormat notifications carry every value as text: an object field typed `object` in the spec
    // arrives as JSON text and must be parsed, not dropped.
    std::size_t attribute_count = 0;
    std::string mode;
    auto sub = svc.on_party_data_update_notif.subscribe([&](Expected<PartyDataUpdateNotif, WsError> const& e) {
        if (!e || !e.value().custom_attribute.has_value()) return;
        attribute_count = e.value().custom_attribute.value().size();
        auto const it = e.value().custom_attribute.value().find("mode");
        if (it != e.value().custom_attribute.value().end() && it->second.is_string()) mode = it->second.get<std::string>();
    });
    ws.inject(make_notif("partyDataUpdateNotif", {{"custom_attribute", "{\"mode\":\"ranked\"}"}}));
    EXPECT_EQ(attribute_count, 1u);
    EXPECT_EQ(mode, "ranked");
}

TEST_F(LobbyWsServiceTest, DispatchPartyDataUpdateNotif_AnUnparsableObjectIsSkippedNotAnError)
{
    bool saw_value = false;
    bool saw_error = false;
    auto sub = svc.on_party_data_update_notif.subscribe([&](Expected<PartyDataUpdateNotif, WsError> const& e) {
        if (!e) { saw_error = true; return; }
        saw_value = !e.value().custom_attribute.has_value();
    });
    ws.inject(make_notif("partyDataUpdateNotif", {{"custom_attribute", "not json"}}));
    EXPECT_FALSE(saw_error);
    EXPECT_TRUE(saw_value);
}

// ---------------------------------------------------------------------------
// Boolean fields that arrive as text on the wire
// ---------------------------------------------------------------------------

TEST_F(LobbyWsServiceTest, MatchmakingNotifReadsTextBooleanJoinable)
{
    for (auto const& [wire, expected] : std::initializer_list<std::pair<char const*, bool>>{
             {"true", true}, {"1", true}, {"false", false}, {"0", false}}) {
        MockWebSocketConnection ws2{};
        LobbyWsService          svc2{ws2};
        std::optional<bool>     got;
        auto sub = svc2.on_matchmaking_notif.subscribe([&](Expected<MatchmakingNotif, WsError> const& e) {
            if (e) got = e.value().joinable;
        });
        ws2.inject(make_notif("matchmakingNotif", {{"joinable", wire}}));
        EXPECT_EQ(got, std::optional<bool>(expected)) << "joinable=" << wire;
    }
}

TEST_F(LobbyWsServiceTest, MatchmakingNotifWithAnUnrecognizedBooleanIsReportedAsAnError)
{
    bool got_error = false;
    bool got_value = false;
    auto sub = svc.on_matchmaking_notif.subscribe([&](Expected<MatchmakingNotif, WsError> const& e) {
        if (e) got_value = true; else got_error = true;
    });
    ws.inject(make_notif("matchmakingNotif", {{"joinable", "maybe"}}));
    EXPECT_TRUE(got_error);
    EXPECT_FALSE(got_value);
}
