// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_TOKENCIPHER_H_
#define ACCELBYTE_SDK_AUTH_TOKENCIPHER_H_

#include <optional>
#include <string>

// Refresh token obfuscation shared by every SDK port (Porting Guide section 21,
// Swappable-Interfaces section 11):
//
//   encoded[i] = plaintext[i] XOR key[i mod len(key)]      key = UTF-8 device id
//
// and the result is Base64 (standard alphabet, '=' padded). Symmetric: applying
// it twice round-trips. Obfuscation only, not cryptographic security.
namespace accelbyte::token_cipher {

// Empty plaintext -> "". An empty key leaves the bytes unchanged (only Base64).
[[nodiscard]] auto encode(std::string const& plaintext, std::string const& key) -> std::string;

// Empty input -> "" (a value, not an error). Invalid Base64 -> std::nullopt so
// the caller falls back to a fresh login.
[[nodiscard]] auto decode(std::string const& encoded, std::string const& key) -> std::optional<std::string>;

} // namespace accelbyte::token_cipher

#endif // !ACCELBYTE_SDK_AUTH_TOKENCIPHER_H_
