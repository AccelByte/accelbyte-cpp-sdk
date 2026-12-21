// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/Bloom.h>

#include "token_fixtures.h"

#include <gtest/gtest.h>

using namespace accelbyte;

namespace {

auto words_of(nlohmann::json const& bits) -> std::vector<std::uint64_t> {
    std::vector<std::uint64_t> out;
    for (auto const& w : bits) {
        // Exact unsigned 64-bit: never through a double.
        EXPECT_TRUE(w.is_number_unsigned() || (w.is_number_integer() && w.get<std::int64_t>() >= 0)) << w.dump();
        out.push_back(w.get<std::uint64_t>());
    }
    return out;
}

// "m" may be null or absent: both mean the filter does not state its size.
auto m_of(nlohmann::json const& v) -> std::optional<std::uint64_t> {
    if (!v.contains("m") || v.at("m").is_null()) {
        return std::nullopt;
    }
    return v.at("m").get<std::uint64_t>();
}

} // namespace

TEST(Bloom, VectorsMatchMembershipAndTheServerParameters) {
    for (auto const& v : token_fixtures::fixtures().at("bloomVectors")) {
        auto const name   = v.at("name").get<std::string>();
        auto const filter = BloomFilter::create(m_of(v), v.at("k").get<std::uint64_t>(), words_of(v.at("bits")));
        ASSERT_TRUE(filter.has_value()) << name;
        for (auto const& probe : v.at("probes")) {
            auto const token = probe.at("token").get<std::string>();
            EXPECT_EQ(filter.value().might_contain(token), probe.at("expected").get<bool>())
                << name << ": " << token.substr(0, 40);
        }
    }
}

TEST(Bloom, WordsAboveTwoToThe53AndTheUint64EdgeAreKeptExactly) {
    std::vector<std::uint64_t> bits(4, 0);
    bits[0] = 0x8000000000000001ULL;  // top bit and bit 0
    bits[1] = 0xFFFFFFFFFFFFFFFFULL;
    bits[3] = 9007199254740993ULL;    // 2^53 + 1: a double would round it
    auto const filter = BloomFilter::create(std::nullopt, 1, bits);
    ASSERT_TRUE(filter.has_value());
    EXPECT_EQ(filter.value().bit_count(), 256u);
}

TEST(Bloom, InvalidParametersAreRejected) {
    for (auto const& v : token_fixtures::fixtures().at("bloomInvalid")) {
        auto const filter = BloomFilter::create(m_of(v), v.at("k").get<std::uint64_t>(), words_of(v.at("bits")));
        EXPECT_FALSE(filter.has_value()) << v.at("name").get<std::string>();
    }
}

TEST(Bloom, AbsentMIsDerivedFromTheWordCount) {
    auto const filter = BloomFilter::create(std::nullopt, 13, std::vector<std::uint64_t>(6, 0));
    ASSERT_TRUE(filter.has_value());
    EXPECT_EQ(filter.value().bit_count(), 384u);
    EXPECT_FALSE(filter.value().might_contain("anything"));
}

TEST(Bloom, KBoundsAreOneToSixtyFour) {
    std::vector<std::uint64_t> bits(2, 0);
    EXPECT_FALSE(BloomFilter::create(std::nullopt, 0, bits).has_value());
    EXPECT_TRUE(BloomFilter::create(std::nullopt, 1, bits).has_value());
    EXPECT_TRUE(BloomFilter::create(std::nullopt, 64, bits).has_value());
    EXPECT_FALSE(BloomFilter::create(std::nullopt, 65, bits).has_value());
}
