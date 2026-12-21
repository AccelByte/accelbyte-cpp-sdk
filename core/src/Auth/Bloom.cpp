// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/Bloom.h>

#include <accelbyte/SDK/Auth/Murmur3.h>

#include <string>

namespace accelbyte {

namespace {

auto invalid(std::string message) -> unexpected_t<Error> {
    Error err;
    err.message = "bloom filter: " + std::move(message);
    err.kind    = ErrorKind::ParseError;
    return unexpected(std::move(err));
}

} // namespace

BloomFilter::BloomFilter(std::uint64_t m, std::uint64_t k, std::vector<std::uint64_t> bits)
    : m_{m}
    , k_{k}
    , bits_{std::move(bits)}
{
}

auto BloomFilter::create(std::optional<std::uint64_t> m, std::uint64_t k, std::vector<std::uint64_t> bits)
    -> Expected<BloomFilter, Error> {
    if (bits.empty()) {
        return invalid("empty bits");
    }
    if (k < 1 || k > 64) {
        return invalid("k=" + std::to_string(k) + " out of range 1..64");
    }
    std::uint64_t const size = static_cast<std::uint64_t>(bits.size()) * 64U;
    if (m.has_value() && *m != size) {
        return invalid("m=" + std::to_string(*m) + " does not equal len(bits)*64=" + std::to_string(size));
    }
    return BloomFilter{size, k, std::move(bits)};
}

auto BloomFilter::might_contain(std::string_view token) const -> bool {
    auto const hash = murmur3_sum128(token);
    // Unsigned arithmetic gives the two's-complement wraparound of the server's int64 addition.
    std::uint64_t combined = hash.h1;
    for (std::uint64_t i = 0; i < k_; ++i) {
        std::uint64_t const idx = (combined & 0x7FFFFFFFFFFFFFFFULL) % m_;
        if ((bits_[static_cast<std::size_t>(idx >> 6U)] & (std::uint64_t{1} << (idx & 63U))) == 0) {
            return false;
        }
        combined += hash.h2;
    }
    return true;
}

} // namespace accelbyte
