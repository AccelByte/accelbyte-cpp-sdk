// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_MURMUR3_H_
#define ACCELBYTE_SDK_AUTH_MURMUR3_H_

#include <cstdint>
#include <string_view>

namespace accelbyte {

// The two 64-bit halves of a MurmurHash3 x64 128-bit hash.
struct Murmur3Hash {
    std::uint64_t h1{0};
    std::uint64_t h2{0};
};

// MurmurHash3 x64 128-bit with seed 0 over the raw bytes, identical to spaolacci/murmur3 Sum128 (the hash the IAM
// revocation filter uses). Implemented in-tree so the SDK takes no hash library; the result is the same on every
// host byte order.
[[nodiscard]] auto murmur3_sum128(std::string_view data) -> Murmur3Hash;

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_MURMUR3_H_
