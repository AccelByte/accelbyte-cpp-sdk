// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_DETAIL_HMACSHA1_H_
#define ACCELBYTE_SDK_AUTH_DETAIL_HMACSHA1_H_

// Internal: SHA-1 and HMAC-SHA1 for DefaultDeviceIdProvider (Swappable-Interfaces
// section 10). Self-contained so the core takes no new crypto dependency.
// Not part of the public API; SHA-1 is used here only as a keyed hash of the MAC.

// STL
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace accelbyte::detail {

// SHA-1 digest of `message` as 20 raw bytes.
[[nodiscard]] inline auto sha1_raw(std::string const& message) -> std::string
{
    auto rotl = [](uint32_t value, unsigned int shift) -> uint32_t {
        return (value << shift) | (value >> (32U - shift));
    };

    uint32_t h0 = 0x67452301U;
    uint32_t h1 = 0xEFCDAB89U;
    uint32_t h2 = 0x98BADCFEU;
    uint32_t h3 = 0x10325476U;
    uint32_t h4 = 0xC3D2E1F0U;

    // Padding: 0x80, zeros up to 56 mod 64, then the message bit length as 64-bit big-endian.
    std::string padded = message;
    uint64_t const bit_length = static_cast<uint64_t>(message.size()) * 8U;
    padded.push_back(static_cast<char>(0x80));
    while (padded.size() % 64U != 56U) {
        padded.push_back('\0');
    }
    for (int i = 7; i >= 0; --i) {
        auto byte = static_cast<unsigned char>((bit_length >> (static_cast<unsigned int>(i) * 8U)) & 0xFFU);
        padded.push_back(static_cast<char>(byte));
    }

    for (std::size_t offset = 0; offset < padded.size(); offset += 64U) {
        std::array<uint32_t, 80> w{};
        for (std::size_t i = 0; i < 16U; ++i) {
            auto at = [&](std::size_t k) {
                return static_cast<uint32_t>(static_cast<unsigned char>(padded[offset + i * 4U + k]));
            };
            w[i] = (at(0) << 24U) | (at(1) << 16U) | (at(2) << 8U) | at(3);
        }
        for (std::size_t i = 16U; i < 80U; ++i) {
            w[i] = rotl(w[i - 3U] ^ w[i - 8U] ^ w[i - 14U] ^ w[i - 16U], 1U);
        }

        uint32_t a = h0;
        uint32_t b = h1;
        uint32_t c = h2;
        uint32_t d = h3;
        uint32_t e = h4;
        for (std::size_t i = 0; i < 80U; ++i) {
            uint32_t f{};
            uint32_t k{};
            if (i < 20U) {
                f = (b & c) | (~b & d);
                k = 0x5A827999U;
            } else if (i < 40U) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1U;
            } else if (i < 60U) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDCU;
            } else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6U;
            }
            auto temp = static_cast<uint32_t>(rotl(a, 5U) + f + e + k + w[i]);
            e = d;
            d = c;
            c = rotl(b, 30U);
            b = a;
            a = temp;
        }
        h0 = static_cast<uint32_t>(h0 + a);
        h1 = static_cast<uint32_t>(h1 + b);
        h2 = static_cast<uint32_t>(h2 + c);
        h3 = static_cast<uint32_t>(h3 + d);
        h4 = static_cast<uint32_t>(h4 + e);
    }

    std::array<uint32_t, 5> const state{h0, h1, h2, h3, h4};
    std::string digest;
    digest.reserve(20U);
    for (auto word : state) {
        for (unsigned int k = 0; k < 4U; ++k) {
            digest.push_back(static_cast<char>(static_cast<unsigned char>((word >> (24U - 8U * k)) & 0xFFU)));
        }
    }
    return digest;
}

// Lower-case hex of raw bytes, no separators.
[[nodiscard]] inline auto to_lower_hex(std::string const& bytes) -> std::string
{
    static constexpr char const* k_digits{"0123456789abcdef"};
    std::string out;
    out.reserve(bytes.size() * 2U);
    for (char c : bytes) {
        auto byte = static_cast<unsigned char>(c);
        out.push_back(k_digits[byte >> 4U]);
        out.push_back(k_digits[byte & 0x0FU]);
    }
    return out;
}

// HMAC-SHA1 (RFC 2104) of `message` keyed with `key`, lower-case hex output.
[[nodiscard]] inline auto hmac_sha1_hex(std::string const& message, std::string key) -> std::string
{
    constexpr std::size_t k_block_size{64U};
    if (key.size() > k_block_size) {
        key = sha1_raw(key);
    }
    key.resize(k_block_size, '\0');

    std::string inner_pad(k_block_size, '\0');
    std::string outer_pad(k_block_size, '\0');
    for (std::size_t i = 0; i < k_block_size; ++i) {
        auto byte = static_cast<unsigned char>(key[i]);
        inner_pad[i] = static_cast<char>(byte ^ 0x36U);
        outer_pad[i] = static_cast<char>(byte ^ 0x5CU);
    }

    auto inner_digest = sha1_raw(inner_pad + message);
    return to_lower_hex(sha1_raw(outer_pad + inner_digest));
}

} // namespace accelbyte::detail

#endif // !ACCELBYTE_SDK_AUTH_DETAIL_HMACSHA1_H_
