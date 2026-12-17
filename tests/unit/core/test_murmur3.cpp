// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/Murmur3.h>

#include "token_fixtures.h"

#include <gtest/gtest.h>

#include <cstdio>
#include <set>
#include <utility>
#include <string>

using namespace accelbyte;

namespace {

auto hex16(std::uint64_t v) -> std::string {
    char buf[17];
    std::snprintf(buf, sizeof(buf), "%016llx", static_cast<unsigned long long>(v));
    return buf;
}

} // namespace

TEST(Murmur3, MatchesEveryFixtureVector) {
    for (auto const& v : token_fixtures::fixtures().at("murmur3Vectors")) {
        auto const input = v.at("input").get<std::string>();
        auto const hash  = murmur3_sum128(input);
        EXPECT_EQ(hex16(hash.h1), v.at("h1").get<std::string>()) << "h1 of input length " << input.size();
        EXPECT_EQ(hex16(hash.h2), v.at("h2").get<std::string>()) << "h2 of input length " << input.size();
    }
}

TEST(Murmur3, EveryLengthAroundTheBlockBoundariesGivesADistinctHash) {
    // Lengths 0..33 cover the empty input, every tail size 1..15 and two full blocks.
    std::string s;
    std::set<std::pair<std::uint64_t, std::uint64_t>> seen;
    for (int i = 0; i < 34; ++i) {
        auto const hash = murmur3_sum128(s);
        EXPECT_TRUE(seen.insert({hash.h1, hash.h2}).second) << "length " << i;
        s.push_back(static_cast<char>('a' + i % 26));
    }
}

TEST(Murmur3, HighBytesAreHashedAsUnsignedBytes) {
    std::string high(20, static_cast<char>(0xFF));
    std::string other = high;
    other[19] = static_cast<char>(0xFE);
    auto const a = murmur3_sum128(high);
    auto const b = murmur3_sum128(other);
    EXPECT_TRUE(a.h1 != b.h1 || a.h2 != b.h2);
}
