// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/Murmur3.h>

#include <cstddef>

namespace accelbyte {

namespace {

constexpr std::uint64_t kC1 = 0x87c37b91114253d5ULL;
constexpr std::uint64_t kC2 = 0x4cf5ad432745937fULL;

constexpr auto rotl64(std::uint64_t value, unsigned bits) -> std::uint64_t {
    return (value << bits) | (value >> (64U - bits));
}

constexpr auto fmix64(std::uint64_t k) -> std::uint64_t {
    k ^= k >> 33U;
    k *= 0xff51afd7ed558ccdULL;
    k ^= k >> 33U;
    k *= 0xc4ceb9fe1a85ec53ULL;
    k ^= k >> 33U;
    return k;
}

// Little-endian load of up to 8 bytes, assembled byte by byte (no pointer cast, no host byte order).
auto load_le(std::string_view data, std::size_t offset, std::size_t count) -> std::uint64_t {
    std::uint64_t value = 0;
    for (std::size_t i = 0; i < count; ++i) {
        value |= static_cast<std::uint64_t>(static_cast<unsigned char>(data[offset + i])) << (8U * i);
    }
    return value;
}

} // namespace

auto murmur3_sum128(std::string_view data) -> Murmur3Hash {
    std::uint64_t h1 = 0;
    std::uint64_t h2 = 0;

    std::size_t const length  = data.size();
    std::size_t const nblocks = length / 16;
    for (std::size_t i = 0; i < nblocks; ++i) {
        std::uint64_t k1 = load_le(data, i * 16, 8);
        std::uint64_t k2 = load_le(data, i * 16 + 8, 8);

        k1 *= kC1;
        k1 = rotl64(k1, 31);
        k1 *= kC2;
        h1 ^= k1;
        h1 = rotl64(h1, 27);
        h1 += h2;
        h1 = h1 * 5 + 0x52dce729ULL;

        k2 *= kC2;
        k2 = rotl64(k2, 33);
        k2 *= kC1;
        h2 ^= k2;
        h2 = rotl64(h2, 31);
        h2 += h1;
        h2 = h2 * 5 + 0x38495ab5ULL;
    }

    std::size_t const tail_offset = nblocks * 16;
    std::size_t const tail_length = length - tail_offset;
    if (tail_length > 8) {
        std::uint64_t k2 = load_le(data, tail_offset + 8, tail_length - 8);
        k2 *= kC2;
        k2 = rotl64(k2, 33);
        k2 *= kC1;
        h2 ^= k2;
    }
    if (tail_length > 0) {
        std::uint64_t k1 = load_le(data, tail_offset, tail_length > 8 ? 8 : tail_length);
        k1 *= kC1;
        k1 = rotl64(k1, 31);
        k1 *= kC2;
        h1 ^= k1;
    }

    h1 ^= static_cast<std::uint64_t>(length);
    h2 ^= static_cast<std::uint64_t>(length);
    h1 += h2;
    h2 += h1;
    h1 = fmix64(h1);
    h2 = fmix64(h2);
    h1 += h2;
    h2 += h1;
    return Murmur3Hash{h1, h2};
}

} // namespace accelbyte
