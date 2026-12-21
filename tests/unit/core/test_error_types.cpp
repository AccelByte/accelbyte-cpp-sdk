// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/Types/Error.h>

using namespace accelbyte;

TEST(ErrorTypes, DefaultConstructedHasZeroStatusCode) {
    Error e{};
    EXPECT_EQ(e.status_code, 0);
    EXPECT_TRUE(e.message.empty());
    EXPECT_TRUE(e.body.empty());
}

TEST(ErrorTypes, FieldsPopulatedCorrectly) {
    Error e{"Not Found", 404, R"({"errorCode":11000})"};
    EXPECT_EQ(e.status_code, 404);
    EXPECT_EQ(e.message, "Not Found");
    EXPECT_EQ(e.body, R"({"errorCode":11000})");
}

TEST(ErrorTypes, CopyProducesIdenticalError) {
    Error original{"Unauthorized", 401, "body"};
    Error copy = original;
    EXPECT_EQ(copy.status_code, original.status_code);
    EXPECT_EQ(copy.message,     original.message);
    EXPECT_EQ(copy.body,        original.body);
}
