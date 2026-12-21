// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Unit tests for ChatWsService: dispatch routing and request/response correlation.
// All tests use MockWebSocketConnection — no network, no real threads for dispatch.

#include "MockWebSocketConnection.h"

#include <accelbyte/services/Chat/chat_ws_service.h>

#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/WsError.h>
#include <gtest/gtest.h>

#include <chrono>
#include <future>
#include <string>

using namespace accelbyte;
using namespace accelbyte::chat;
using namespace accelbyte::tests;

// ---------------------------------------------------------------------------
// Helpers — JSON-RPC wire frames
//
// Chat uses json_rpc::parse() which strips CaSr/CaEd markers then parses JSON.
// For tests we inject plain JSON directly (no framing needed).
//
// Notification (server push):  {"method":"<m>","params":{...}}
// Response (correlated):       {"id":"<n>","result":{...}}
// ---------------------------------------------------------------------------

static auto make_notif(std::string const& method, std::string const& params_json = "{}") -> std::string
{
    return "{\"method\":\"" + method + "\",\"params\":" + params_json + "}";
}

static auto make_response(std::string const& id_str, std::string const& result_json = "{}") -> std::string
{
    return "{\"id\":\"" + id_str + "\",\"result\":" + result_json + "}";
}

// Extract the "id" string field from a sent JSON-RPC envelope.
static auto extract_sent_id(std::string const& raw) -> std::string
{
    nlohmann::json j;
    try { j = nlohmann::json::parse(raw); } catch (...) { return {}; }
    if (j.contains("id") && j["id"].is_string()) return j["id"].get<std::string>();
    return {};
}

static auto extract_sent_method(std::string const& raw) -> std::string
{
    nlohmann::json j;
    try { j = nlohmann::json::parse(raw); } catch (...) { return {}; }
    if (j.contains("method") && j["method"].is_string()) return j["method"].get<std::string>();
    return {};
}

// ---------------------------------------------------------------------------
// Fixture
// ---------------------------------------------------------------------------

struct ChatWsServiceTest : ::testing::Test {
    MockWebSocketConnection ws{};
    ChatWsService           svc{ws};
};

// ---------------------------------------------------------------------------
// Notification dispatch
// ---------------------------------------------------------------------------

TEST_F(ChatWsServiceTest, DispatchConnectedNotif)
{
    std::string got;
    auto sub = svc.on_connected_notif.subscribe([&](Expected<ConnectedNotif, WsError> const& e) {
        if (e && e.value().session_id.has_value()) got = e.value().session_id.value();
    });

    ws.inject(make_notif("eventConnected", "{\"sessionId\":\"sess-chat-1\"}"));

    EXPECT_EQ(got, "sess-chat-1");
}

TEST_F(ChatWsServiceTest, DispatchNewChatNotif)
{
    std::string got_msg;
    auto sub = svc.on_new_chat_notif.subscribe([&](Expected<NewChatNotif, WsError> const& e) {
        if (e && e.value().message.has_value()) got_msg = e.value().message.value();
    });

    ws.inject(make_notif("eventNewChat", "{\"chatId\":\"c1\",\"message\":\"hello\",\"topicId\":\"t1\",\"from\":\"user-a\"}"));

    EXPECT_EQ(got_msg, "hello");
}

TEST_F(ChatWsServiceTest, UnknownMethodIsIgnored)
{
    int count = 0;
    auto sub = svc.on_connected_notif.subscribe([&](Expected<ConnectedNotif, WsError> const&) { ++count; });

    ws.inject(make_notif("totallyMadeUpMethod", "{}"));

    EXPECT_EQ(count, 0);
}

TEST_F(ChatWsServiceTest, MalformedFrameIsIgnored)
{
    int count = 0;
    auto sub = svc.on_connected_notif.subscribe([&](Expected<ConnectedNotif, WsError> const&) { ++count; });

    ws.inject("this is not json");
    ws.inject("");

    EXPECT_EQ(count, 0);
}

// ---------------------------------------------------------------------------
// Request/response correlation
// ---------------------------------------------------------------------------

TEST_F(ChatWsServiceTest, SendReturnsImmediatelyAndSettlesOnResponse)
{
    auto const start = std::chrono::steady_clock::now();
    auto future      = svc.send_get_user_config();
    auto const took  = std::chrono::steady_clock::now() - start;

    EXPECT_LT(took, std::chrono::seconds{2}) << "send_* must not wait for the response";
    EXPECT_EQ(future.wait_for(std::chrono::seconds{0}), std::future_status::timeout);

    std::string const sent_id = extract_sent_id(ws.get_last_sent());
    ASSERT_FALSE(sent_id.empty());
    ws.inject(make_response(sent_id, "{\"processed\":1}"));

    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    EXPECT_EQ(future.get().processed.value_or(0), 1);
}

TEST_F(ChatWsServiceTest, ResponseAcceptsNumericStringProcessed)
{
    auto future = svc.send_get_user_config();
    std::string const sent_id = extract_sent_id(ws.get_last_sent());
    ASSERT_FALSE(sent_id.empty());
    // Live backend sends int64 "processed" as a JSON string.
    ws.inject(make_response(sent_id, "{\"processed\":\"1792558209\"}"));

    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    EXPECT_EQ(future.get().processed.value_or(0), 1792558209);
}

TEST_F(ChatWsServiceTest, QueryTopicByIdDataIsSingleObject)
{
    auto future = svc.send_query_topic_by_id(QueryTopicByIdRequest{"topic-1"});
    std::string const sent_id = extract_sent_id(ws.get_last_sent());
    ASSERT_FALSE(sent_id.empty());
    // Live backend returns "data" as one topic object, not an array.
    ws.inject(make_response(sent_id,
        "{\"processed\":1,\"data\":{\"topicId\":\"topic-1\",\"name\":\"n\",\"type\":\"GROUP\",\"members\":[\"u1\"]}}"));

    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    auto const resp = future.get();
    ASSERT_TRUE(resp.data.has_value());
    EXPECT_EQ(resp.data->at("topicId").get<std::string>(), "topic-1");
    EXPECT_EQ(resp.data->at("members").size(), 1u);
}

TEST_F(ChatWsServiceTest, SendGetUserConfigResolvesFromResponse)
{
    auto bg = std::async(std::launch::async, [&] {
        return svc.send_get_user_config().get();
    });

    ASSERT_TRUE(ws.wait_for_send()) << "Service did not send a frame";

    std::string const sent   = ws.get_last_sent();
    std::string const sent_id = extract_sent_id(sent);
    ASSERT_FALSE(sent_id.empty());
    EXPECT_EQ(extract_sent_method(sent), "actionGetUserConfig");

    ws.inject(make_response(sent_id, "{\"processed\":1}"));

    auto const resp = bg.get();
    EXPECT_TRUE(resp.processed.has_value());
    EXPECT_EQ(resp.processed.value(), 1);
}

TEST_F(ChatWsServiceTest, SendCreateTopicParamsAreTyped)
{
    // Regression for double-encoding: members must be JSON array, isJoinable bool, shardLimit int
    CreateTopicRequest req;
    req.namespace_ = "ns1";
    req.type       = "GROUP";
    req.members    = {"user-a", "user-b"};
    req.is_joinable = true;
    req.shard_limit = 100;

    auto bg = std::async(std::launch::async, [&] {
        return svc.send_create_topic(req).get();
    });

    ASSERT_TRUE(ws.wait_for_send());

    std::string const sent = ws.get_last_sent();
    EXPECT_EQ(extract_sent_method(sent), "actionCreateTopic");

    // Parse the sent JSON and verify params types
    nlohmann::json j;
    ASSERT_NO_THROW(j = nlohmann::json::parse(sent));
    ASSERT_TRUE(j.contains("params"));
    auto const& params = j["params"];
    EXPECT_TRUE(params.contains("members"));
    EXPECT_TRUE(params["members"].is_array()) << "members must be JSON array, not string";
    EXPECT_TRUE(params.contains("isJoinable"));
    EXPECT_TRUE(params["isJoinable"].is_boolean()) << "isJoinable must be JSON bool, not string";
    EXPECT_TRUE(params.contains("shardLimit"));
    EXPECT_TRUE(params["shardLimit"].is_number()) << "shardLimit must be JSON number, not string";

    std::string const sent_id = extract_sent_id(sent);
    ws.inject(make_response(sent_id, "{\"processed\":1}"));
    bg.get();
}

TEST_F(ChatWsServiceTest, ResponseDoesNotFireNotifBus)
{
    int count = 0;
    auto sub = svc.on_connected_notif.subscribe([&](Expected<ConnectedNotif, WsError> const&) { ++count; });

    auto bg = std::async(std::launch::async, [&] {
        return svc.send_refresh_token(RefreshTokenRequest{"tok-xyz"}).get();
    });

    ASSERT_TRUE(ws.wait_for_send());

    std::string const sent_id = extract_sent_id(ws.get_last_sent());
    ws.inject(make_response(sent_id, "{}"));
    bg.get();

    EXPECT_EQ(count, 0);
}

TEST_F(ChatWsServiceTest, ResponseForUnknownIdIsIgnored)
{
    ws.inject(make_response("99999", "{}"));
    SUCCEED();
}

TEST_F(ChatWsServiceTest, IdCounterIncreasesPerRequest)
{
    auto bg1 = std::async(std::launch::async, [&] {
        return svc.send_refresh_token(RefreshTokenRequest{"t1"}).get();
    });
    ASSERT_TRUE(ws.wait_for_send());
    std::string const id1 = extract_sent_id(ws.get_last_sent());
    ws.inject(make_response(id1, "{}"));
    bg1.get();
    ws.clear_last_sent();

    auto bg2 = std::async(std::launch::async, [&] {
        return svc.send_refresh_token(RefreshTokenRequest{"t2"}).get();
    });
    ASSERT_TRUE(ws.wait_for_send());
    std::string const id2 = extract_sent_id(ws.get_last_sent());
    ws.inject(make_response(id2, "{}"));
    bg2.get();

    EXPECT_NE(id1, id2);
    EXPECT_GT(std::stoll(id2), std::stoll(id1));
}

// ---------------------------------------------------------------------------
// Error responses
// ---------------------------------------------------------------------------

TEST_F(ChatWsServiceTest, ErrorResponseWithIdRejectsPendingRequest)
{
    auto future = svc.send_refresh_token(RefreshTokenRequest{"tok-abc"});
    std::string const sent_id = extract_sent_id(ws.get_last_sent());
    ASSERT_FALSE(sent_id.empty());
    ws.inject("{\"jsonrpc\":\"2.0\",\"id\":\"" + sent_id +
              "\",\"error\":{\"code\":\"-32600\",\"message\":\"PERSONAL topic need members with requester id\"}}");

    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    try {
        (void)future.get();
        FAIL() << "expected the request to be rejected";
    } catch (std::exception const& e) {
        std::string const what = e.what();
        EXPECT_NE(what.find("PERSONAL topic need members with requester id"), std::string::npos) << what;
        EXPECT_NE(what.find("-32600"), std::string::npos) << what;
    }
}

TEST_F(ChatWsServiceTest, ErrorResponseWithoutIdRejectsSoleInFlightRequest)
{
    auto future = svc.send_refresh_token(RefreshTokenRequest{"tok-abc"});
    ws.inject("{\"jsonrpc\":\"2.0\",\"error\":{\"code\":\"-32700\",\"message\":\"proto: unknown field\"}}");

    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    try {
        (void)future.get();
        FAIL() << "expected the request to be rejected";
    } catch (std::exception const& e) {
        EXPECT_NE(std::string{e.what()}.find("proto: unknown field"), std::string::npos) << e.what();
    }
}

TEST_F(ChatWsServiceTest, ErrorResponseWithoutIdIgnoredWhenAmbiguous)
{
    auto f1 = svc.send_get_user_config();
    std::string const id1 = extract_sent_id(ws.get_last_sent());
    auto f2 = svc.send_get_user_config();
    std::string const id2 = extract_sent_id(ws.get_last_sent());
    ws.inject("{\"jsonrpc\":\"2.0\",\"error\":{\"code\":\"-32700\",\"message\":\"proto: unknown field\"}}");
    EXPECT_EQ(f1.wait_for(std::chrono::seconds{0}), std::future_status::timeout);
    EXPECT_EQ(f2.wait_for(std::chrono::seconds{0}), std::future_status::timeout);

    ws.inject(make_response(id1, "{\"processed\":1}"));
    ws.inject(make_response(id2, "{\"processed\":2}"));
    EXPECT_EQ(f1.get().processed.value_or(0), 1);
    EXPECT_EQ(f2.get().processed.value_or(0), 2);
}

// ---------------------------------------------------------------------------
// Boolean fields that arrive as JSON text ("true" / "1") instead of a JSON boolean
// ---------------------------------------------------------------------------

namespace {
auto ban_enable_from(std::string const& enable_json) -> std::optional<bool>
{
    MockWebSocketConnection ws{};
    ChatWsService           svc{ws};
    std::optional<bool>     got;
    bool                    seen = false;
    auto sub = svc.on_ban_chat_notif.subscribe([&](Expected<BanChatNotif, WsError> const& e) {
        seen = true;
        if (e) got = e.value().enable;
    });
    ws.inject(make_notif("eventBanChat", "{\"userId\":\"u1\",\"enable\":" + enable_json + "}"));
    EXPECT_TRUE(seen);
    return got;
}
} // namespace

TEST(ChatWsBooleanTest, BanChatNotifRoutedAndReadsJsonBoolean)
{
    EXPECT_EQ(ban_enable_from("true"), std::optional<bool>(true));
    EXPECT_EQ(ban_enable_from("false"), std::optional<bool>(false));
}

TEST(ChatWsBooleanTest, BanChatNotifReadsTextBoolean)
{
    EXPECT_EQ(ban_enable_from("\"true\""), std::optional<bool>(true));
    EXPECT_EQ(ban_enable_from("\"1\""), std::optional<bool>(true));
    EXPECT_EQ(ban_enable_from("\"false\""), std::optional<bool>(false));
    EXPECT_EQ(ban_enable_from("\"0\""), std::optional<bool>(false));
}

TEST(ChatWsBooleanTest, CreateTopicRequestReadsTextBoolean)
{
    nlohmann::json j = nlohmann::json::parse(R"({"type":"GROUP","members":[],"isJoinable":"true","isChannel":false})");
    CreateTopicRequest r = j.get<CreateTopicRequest>();
    EXPECT_EQ(r.is_joinable, std::optional<bool>(true));
    EXPECT_EQ(r.is_channel, std::optional<bool>(false));
}

TEST(ChatWsBooleanTest, BanChatNotifWithAnUnrecognizedBooleanIsReportedAsAnError)
{
    MockWebSocketConnection ws{};
    ChatWsService           svc{ws};
    bool                    got_error = false;
    bool                    got_value = false;
    auto sub = svc.on_ban_chat_notif.subscribe([&](Expected<BanChatNotif, WsError> const& e) {
        if (e) got_value = true; else got_error = true;
    });
    ws.inject(make_notif("eventBanChat", "{\"userId\":\"u1\",\"enable\":\"maybe\"}"));
    EXPECT_TRUE(got_error);
    EXPECT_FALSE(got_value);
}

TEST(ChatWsBooleanTest, BanChatNotifReadsCapitalizedTextBoolean)
{
    EXPECT_EQ(ban_enable_from("\"True\""), std::optional<bool>(true));
    EXPECT_EQ(ban_enable_from("\"False\""), std::optional<bool>(false));
}
