// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Unit tests for ws_json::read_int: WS integer fields accept a JSON number or a numeric string.

#include <accelbyte/SDK/WsUtil/LenientJson.h>
#include <gtest/gtest.h>

using accelbyte::ws_json::read_bool;
using accelbyte::ws_json::read_int;
using nlohmann::json;

TEST(WsLenientJson, Number)
{
    EXPECT_EQ(read_int<int64_t>(json::parse("1792558209")), 1792558209);
    EXPECT_EQ(read_int<int32_t>(json::parse("-5")), -5);
}

TEST(WsLenientJson, NumericString)
{
    EXPECT_EQ(read_int<int64_t>(json::parse("\"1792558209\"")), 1792558209);
    EXPECT_EQ(read_int<int32_t>(json::parse("\"-7\"")), -7);
    EXPECT_EQ(read_int<uint64_t>(json::parse("\"18446744073709551615\"")), 18446744073709551615ULL);
}

TEST(WsLenientJson, EmptyStringThrows)
{
    EXPECT_THROW(read_int<int64_t>(json::parse("\"\"")), json::exception);
}

TEST(WsLenientJson, NonNumericStringThrows)
{
    EXPECT_THROW(read_int<int64_t>(json::parse("\"abc\"")), json::exception);
    EXPECT_THROW(read_int<int64_t>(json::parse("\"12x\"")), json::exception);
    EXPECT_THROW(read_int<int64_t>(json::parse("\"1.5\"")), json::exception);
}

TEST(WsLenientJson, OutOfRangeThrows)
{
    EXPECT_THROW(read_int<int32_t>(json::parse("\"99999999999\"")), json::exception);
    EXPECT_THROW(read_int<uint32_t>(json::parse("\"-1\"")), json::exception);
}

TEST(WsLenientJson, NullAndObjectThrow)
{
    EXPECT_THROW(read_int<int64_t>(json(nullptr)), json::exception);
    EXPECT_THROW(read_int<int64_t>(json::object()), json::exception);
}

TEST(WsLenientJson, BoolFromJsonBoolean)
{
    EXPECT_TRUE(read_bool(json(true)));
    EXPECT_FALSE(read_bool(json(false)));
}

TEST(WsLenientJson, BoolFromText)
{
    EXPECT_TRUE(read_bool(json("true")));
    EXPECT_TRUE(read_bool(json("1")));
    EXPECT_TRUE(read_bool(json("True")));
    EXPECT_TRUE(read_bool(json("TRUE")));
    EXPECT_FALSE(read_bool(json("false")));
    EXPECT_FALSE(read_bool(json("0")));
    EXPECT_FALSE(read_bool(json("False")));
}

TEST(WsLenientJson, BoolThrowsOnAnythingElse)
{
    EXPECT_THROW(read_bool(json("yes")), json::exception);
    EXPECT_THROW(read_bool(json("")), json::exception);
    EXPECT_THROW(read_bool(json(1)), json::exception);
    EXPECT_THROW(read_bool(json::object()), json::exception);
    EXPECT_THROW(read_bool(json(nullptr)), json::exception);
}
