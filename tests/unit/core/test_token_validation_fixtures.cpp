// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "token_fixtures.h"

#include <gtest/gtest.h>

// The fixture is shared byte for byte with every SDK; these counts are the contract (Porting Guide, token validator).
TEST(TokenValidationFixtures, HasTheContractCounts) {
    auto const& f = token_fixtures::fixtures();
    EXPECT_EQ(f.at("tokens").size(), 36u);
    EXPECT_EQ(f.at("failureCases").size(), 19u);
    EXPECT_EQ(f.at("permissionCases").size(), 48u);
    EXPECT_EQ(f.at("bloomVectors").size(), 8u);
    EXPECT_EQ(f.at("bloomInvalid").size(), 5u);
    EXPECT_EQ(f.at("murmur3Vectors").size(), 7u);
}

TEST(TokenValidationFixtures, OutcomeNamesArePinned) {
    auto const& names = token_fixtures::fixtures().at("meta").at("outcomes");
    ASSERT_EQ(names.size(), 7u);
    EXPECT_EQ(names[0], "Ok");
    EXPECT_EQ(names[6], "Unavailable");
}

TEST(TokenValidationFixtures, FileIsByteIdenticalInSize) {
    std::ifstream in{std::string{AB_TEST_DATA_DIR} + "/token-validation-fixtures.json", std::ios::binary | std::ios::ate};
    ASSERT_TRUE(static_cast<bool>(in));
    EXPECT_EQ(static_cast<long long>(in.tellg()), 471310LL);
}
