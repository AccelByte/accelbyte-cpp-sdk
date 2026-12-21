// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/Error.h>
#include <string>

using namespace accelbyte;

// --- Construction ---

TEST(Expected, ValueConstructionHoldsValue) {
    Expected<int, Error> e{42};
    EXPECT_TRUE(static_cast<bool>(e));
}

TEST(Expected, UnexpectedConstructionHoldsError) {
    Expected<int, Error> e{unexpected(Error{"not found", 404, ""})};
    EXPECT_FALSE(static_cast<bool>(e));
}

TEST(Expected, DefaultConstructionIsDeleted) {
    static_assert(
        !std::is_default_constructible_v<Expected<int, Error>>,
        "Expected must not be default-constructible");
}

// --- Value access ---

TEST(Expected, ValueReturnsHeldValue) {
    Expected<std::string, Error> e{std::string("hello")};
    EXPECT_EQ(e.value(), "hello");
}

TEST(Expected, ErrorReturnsHeldError) {
    Expected<int, Error> e{unexpected(Error{"oops", 500, "body"})};
    EXPECT_EQ(e.error().status_code, 500);
    EXPECT_EQ(e.error().message, "oops");
}

// --- operator bool ---

TEST(Expected, OperatorBoolTrueWhenValue) {
    Expected<int, Error> e{1};
    EXPECT_TRUE(e);
}

TEST(Expected, OperatorBoolFalseWhenError) {
    Expected<int, Error> e{unexpected(Error{"", 400, ""})};
    EXPECT_FALSE(e);
}

// --- has_value / has_error exclusivity ---

TEST(Expected, HasValueAndHasErrorAreExclusive) {
    Expected<int, Error> val{42};
    Expected<int, Error> err{unexpected(Error{"", 400, ""})};
    EXPECT_TRUE( val.has_value() && !val.has_error());
    EXPECT_TRUE(!err.has_value() &&  err.has_error());
}

// --- Move semantics ---

TEST(Expected, MoveConstructFromValue) {
    Expected<std::string, Error> a{std::string("move me")};
    Expected<std::string, Error> b{std::move(a)};
    EXPECT_TRUE(b);
    EXPECT_EQ(b.value(), "move me");
}

TEST(Expected, MoveConstructFromError) {
    Expected<int, Error> a{unexpected(Error{"unavailable", 503, ""})};
    Expected<int, Error> b{std::move(a)};
    EXPECT_FALSE(b);
    EXPECT_EQ(b.error().status_code, 503);
}

// --- Copy semantics ---

TEST(Expected, CopyConstructFromValue) {
    Expected<int, Error> a{7};
    Expected<int, Error> b{a};
    EXPECT_TRUE(b);
    EXPECT_EQ(b.value(), 7);
}

TEST(Expected, CopyConstructFromError) {
    Expected<int, Error> a{unexpected(Error{"unauthorized", 401, ""})};
    Expected<int, Error> b{a};
    EXPECT_FALSE(b);
    EXPECT_EQ(b.error().status_code, 401);
}

// --- Non-trivial T ---

TEST(Expected, WorksWithNonTrivialValueType) {
    struct Payload { std::string data; int count{}; };
    Expected<Payload, Error> e{Payload{"abc", 3}};
    EXPECT_TRUE(e);
    EXPECT_EQ(e.value().data, "abc");
    EXPECT_EQ(e.value().count, 3);
}

// --- Expected<void, E> ---

TEST(ExpectedVoid, DefaultConstructedIsSuccess) {
    Expected<void, Error> e{};
    EXPECT_TRUE(e);
    EXPECT_TRUE(e.has_value());
    EXPECT_FALSE(e.has_error());
}

TEST(ExpectedVoid, UnexpectedConstructionHoldsError) {
    Expected<void, Error> e{unexpected(Error{"forbidden", 403, ""})};
    EXPECT_FALSE(e);
    EXPECT_EQ(e.error().status_code, 403);
}
