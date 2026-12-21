// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/TokenCipher.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace accelbyte::token_cipher {

namespace {

constexpr char const* k_alphabet{"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"};
constexpr int k_invalid{-1};

auto xor_with_key(std::string data, std::string const& key) -> std::string {
    if (key.empty()) {
        return data;
    }
    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = static_cast<char>(
            static_cast<unsigned char>(data[i]) ^ static_cast<unsigned char>(key[i % key.size()]));
    }
    return data;
}

auto base64_encode_bytes(std::string const& in) -> std::string {
    std::string out;
    out.reserve(((in.size() + 2) / 3) * 4);
    std::size_t i = 0;
    while (i + 2 < in.size()) {
        auto n = (static_cast<uint32_t>(static_cast<unsigned char>(in[i])) << 16U)
               | (static_cast<uint32_t>(static_cast<unsigned char>(in[i + 1])) << 8U)
               |  static_cast<uint32_t>(static_cast<unsigned char>(in[i + 2]));
        out += k_alphabet[(n >> 18U) & 0x3FU];
        out += k_alphabet[(n >> 12U) & 0x3FU];
        out += k_alphabet[(n >> 6U) & 0x3FU];
        out += k_alphabet[n & 0x3FU];
        i += 3;
    }
    auto rest = in.size() - i;
    if (rest == 1) {
        auto n = static_cast<uint32_t>(static_cast<unsigned char>(in[i])) << 16U;
        out += k_alphabet[(n >> 18U) & 0x3FU];
        out += k_alphabet[(n >> 12U) & 0x3FU];
        out += "==";
    } else if (rest == 2) {
        auto n = (static_cast<uint32_t>(static_cast<unsigned char>(in[i])) << 16U)
               | (static_cast<uint32_t>(static_cast<unsigned char>(in[i + 1])) << 8U);
        out += k_alphabet[(n >> 18U) & 0x3FU];
        out += k_alphabet[(n >> 12U) & 0x3FU];
        out += k_alphabet[(n >> 6U) & 0x3FU];
        out += '=';
    }
    return out;
}

auto decode_table() -> std::array<int, 256> {
    std::array<int, 256> table{};
    table.fill(k_invalid);
    for (int i = 0; i < 64; ++i) {
        table[static_cast<unsigned char>(k_alphabet[i])] = i;
    }
    return table;
}

// Strict: standard alphabet, length multiple of 4, padding only at the end.
auto base64_decode_bytes(std::string const& in) -> std::optional<std::string> {
    static auto const table = decode_table();
    if (in.size() % 4 != 0) {
        return std::nullopt;
    }
    std::string out;
    out.reserve(in.size() / 4 * 3);
    for (std::size_t i = 0; i < in.size(); i += 4) {
        bool is_last = (i + 4 == in.size());
        int pad = 0;
        uint32_t n = 0;
        for (std::size_t j = 0; j < 4; ++j) {
            auto c = static_cast<unsigned char>(in[i + j]);
            if (c == '=') {
                if (!is_last || j < 2) {
                    return std::nullopt;
                }
                ++pad;
                n <<= 6U;
                continue;
            }
            if (pad > 0 || table[c] == k_invalid) {
                return std::nullopt;   // data after padding, or a bad character
            }
            n = (n << 6U) | static_cast<uint32_t>(table[c]);
        }
        out += static_cast<char>((n >> 16U) & 0xFFU);
        if (pad < 2) {
            out += static_cast<char>((n >> 8U) & 0xFFU);
        }
        if (pad < 1) {
            out += static_cast<char>(n & 0xFFU);
        }
    }
    return out;
}

} // namespace

auto encode(std::string const& plaintext, std::string const& key) -> std::string {
    if (plaintext.empty()) {
        return {};
    }
    return base64_encode_bytes(xor_with_key(plaintext, key));
}

auto decode(std::string const& encoded, std::string const& key) -> std::optional<std::string> {
    if (encoded.empty()) {
        return std::string{};
    }
    auto bytes = base64_decode_bytes(encoded);
    if (!bytes) {
        return std::nullopt;
    }
    return xor_with_key(std::move(*bytes), key);
}

} // namespace accelbyte::token_cipher
