// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_WSUTIL_AWESOMEFORMAT_H_
#define ACCELBYTE_SDK_WSUTIL_AWESOMEFORMAT_H_

// AccelByte SDK
#include "accelbyte/SDK/Types/AwesomeMessage.h"

// STL
#include <optional>
#include <string>
#include <string_view>

namespace accelbyte::awesome_format {

[[nodiscard]] auto parse(std::string_view text) -> std::optional<AwesomeMessage>;
[[nodiscard]] auto encode(AwesomeMessage const& msg) -> std::string;
[[nodiscard]] auto next_id() -> int64_t;

} // namespace accelbyte::awesome_format

#endif // !ACCELBYTE_SDK_WSUTIL_AWESOMEFORMAT_H_
