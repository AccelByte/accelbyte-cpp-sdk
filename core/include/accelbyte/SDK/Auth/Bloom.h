// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_BLOOM_H_
#define ACCELBYTE_SDK_AUTH_BLOOM_H_

#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/Expected.h>

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace accelbyte {

// Read-only view of the IAM revocation bloom filter. Bit i is word i >> 6, bit i & 63 (least significant first).
// The k indexes come from murmur3 Sum128 (seed 0) over the raw token bytes, combined as the IAM server does:
// combined = int64(h1); idx = (combined & 0x7FFF...F) % m; combined += int64(h2) (wraparound).
class BloomFilter {
public:
    // m absent: m = bits.size() * 64. m present: it must equal bits.size() * 64. k must be 1..64 and bits must not
    // be empty; otherwise an error of kind ParseError (the provider result is invalid).
    [[nodiscard]] static auto create(std::optional<std::uint64_t> m, std::uint64_t k, std::vector<std::uint64_t> bits)
        -> Expected<BloomFilter, Error>;

    // False positives are possible, false negatives are not.
    [[nodiscard]] auto might_contain(std::string_view token) const -> bool;

    [[nodiscard]] auto bit_count() const noexcept -> std::uint64_t { return m_; }

private:
    BloomFilter(std::uint64_t m, std::uint64_t k, std::vector<std::uint64_t> bits);

    std::uint64_t              m_{0};
    std::uint64_t              k_{0};
    std::vector<std::uint64_t> bits_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_BLOOM_H_
