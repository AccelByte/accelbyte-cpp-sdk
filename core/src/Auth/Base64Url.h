// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_BASE64URL_H_
#define ACCELBYTE_SDK_AUTH_BASE64URL_H_

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace accelbyte::detail {

// Base64URL (also accepts '+' and '/'), padding optional; nullopt on any other character. Internal to the auth code.
[[nodiscard]] inline auto base64url_decode(std::string_view in) -> std::optional<std::string> {
    auto value = [](char c) -> int {
        if (c >= 'A' && c <= 'Z') return c - 'A';
        if (c >= 'a' && c <= 'z') return c - 'a' + 26;
        if (c >= '0' && c <= '9') return c - '0' + 52;
        if (c == '-' || c == '+') return 62;
        if (c == '_' || c == '/') return 63;
        return -1;
    };
    std::string   out;
    std::uint32_t acc  = 0;
    int           bits = 0;
    for (char c : in) {
        if (c == '=') {
            break;
        }
        int const v = value(c);
        if (v < 0) {
            return std::nullopt;
        }
        acc = ((acc << 6) | static_cast<std::uint32_t>(v)) & 0xFFFFU;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(static_cast<char>((acc >> bits) & 0xFF));
        }
    }
    return out;
}

} // namespace accelbyte::detail

#endif // !ACCELBYTE_SDK_AUTH_BASE64URL_H_
