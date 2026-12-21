// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/WsUtil/AwesomeFormat.h>
#include <accelbyte/SDK/Types/AwesomeMessage.h>

using namespace accelbyte;

// --- parse ---

TEST(AwesomeFormat, ParseMinimalMessageWithTypeOnly) {
    auto result = awesome_format::parse("type: connectNotif\n");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().type, "connectNotif");
}

TEST(AwesomeFormat, ParseMessageWithTypeIdAndCode) {
    std::string text =
        "type: disconnect\n"
        "id: 42\n"
        "code: 4001\n";
    auto result = awesome_format::parse(text);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().type, "disconnect");
    EXPECT_EQ(result.value().id,   42);
    EXPECT_EQ(result.value().code, 4001);
}

TEST(AwesomeFormat, ParseMessageWithExtraFields) {
    std::string text =
        "type: channelChatNotif\n"
        "channelSlug: general\n"
        "from: user123\n";
    auto result = awesome_format::parse(text);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().fields.at("channelSlug"), "general");
    EXPECT_EQ(result.value().fields.at("from"),        "user123");
}

TEST(AwesomeFormat, ParseReturnsNulloptWhenTypeMissing) {
    auto result = awesome_format::parse("id: 1\ncode: 0\n");
    EXPECT_FALSE(result.has_value());
}

TEST(AwesomeFormat, ParseHandlesWindowsLineEndings) {
    auto result = awesome_format::parse("type: ping\r\nid: 1\r\n");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().type, "ping");
    EXPECT_EQ(result.value().id,   1);
}

TEST(AwesomeFormat, ParseReturnsNulloptForEmptyInput) {
    auto result = awesome_format::parse("");
    EXPECT_FALSE(result.has_value());
}

// --- encode ---

TEST(AwesomeFormat, EncodeTypeOnly) {
    AwesomeMessage msg;
    msg.type = "connectNotif";
    std::string encoded = awesome_format::encode(msg);
    EXPECT_NE(encoded.find("type: connectNotif"), std::string::npos);
}

TEST(AwesomeFormat, EncodeIncludesIdWhenNonNegative) {
    AwesomeMessage msg;
    msg.type = "ping";
    msg.id   = 7;
    std::string encoded = awesome_format::encode(msg);
    EXPECT_NE(encoded.find("id: 7"), std::string::npos);
}

TEST(AwesomeFormat, EncodeOmitsIdWhenNegative) {
    AwesomeMessage msg;
    msg.type = "ping";
    msg.id   = -1;
    std::string encoded = awesome_format::encode(msg);
    EXPECT_EQ(encoded.find("id:"), std::string::npos);
}

TEST(AwesomeFormat, EncodeIncludesCodeWhenNonZero) {
    AwesomeMessage msg;
    msg.type = "disconnect";
    msg.code = 4001;
    std::string encoded = awesome_format::encode(msg);
    EXPECT_NE(encoded.find("code: 4001"), std::string::npos);
}

TEST(AwesomeFormat, EncodeOmitsCodeWhenZero) {
    AwesomeMessage msg;
    msg.type = "ping";
    msg.code = 0;
    std::string encoded = awesome_format::encode(msg);
    EXPECT_EQ(encoded.find("code:"), std::string::npos);
}

// --- round-trip ---

TEST(AwesomeFormat, ParseEncodeRoundTrip) {
    AwesomeMessage original;
    original.type         = "friendStatusNotif";
    original.id           = 99;
    original.fields["to"] = "player456";

    std::string encoded   = awesome_format::encode(original);
    auto        parsed    = awesome_format::parse(encoded);
    ASSERT_TRUE(parsed.has_value());
    EXPECT_EQ(parsed.value().type,            original.type);
    EXPECT_EQ(parsed.value().id,              original.id);
    EXPECT_EQ(parsed.value().fields.at("to"), original.fields.at("to"));
}

// --- next_id ---

TEST(AwesomeFormat, NextIdIsMonotonicallyIncreasing) {
    auto id1 = awesome_format::next_id();
    auto id2 = awesome_format::next_id();
    EXPECT_LT(id1, id2);
}
