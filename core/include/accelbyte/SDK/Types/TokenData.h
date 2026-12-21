// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_TOKENDATA_H_
#define ACCELBYTE_SDK_TYPES_TOKENDATA_H_

// STL
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace accelbyte {

// A ban carried by the access token (the IAM JWT `bans` claim).
struct TokenBan {
    std::string ban{};                    // ban type, e.g. CHAT_SEND, MATCHMAKING
    std::optional<int64_t> end_date{};    // epoch seconds (like TokenData::issued_at); empty = permanent
    bool enabled{true};
};

struct TokenData {
    std::string access_token{};
    std::string refresh_token{};
    int64_t expires_in{};
    int64_t refresh_expires_in{};
    std::string token_type{};
    std::string user_id{};
    int64_t issued_at{};
    std::vector<TokenBan> bans{};
    std::string namespace_{};   // namespace carried by the token response; empty = unknown
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_TOKENDATA_H_
