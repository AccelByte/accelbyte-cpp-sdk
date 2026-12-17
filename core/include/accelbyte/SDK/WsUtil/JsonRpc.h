// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_WSUTIL_JSONRPC_H_
#define ACCELBYTE_SDK_WSUTIL_JSONRPC_H_

// AccelByte SDK
#include "accelbyte/SDK/Types/JsonRpcEnvelope.h"

// STL
#include <optional>
#include <string>
#include <string_view>

namespace accelbyte::json_rpc {

inline constexpr char const* frame_start = "CaSr";
inline constexpr char const* frame_end   = "CaEd";

[[nodiscard]] auto parse(std::string_view text) -> std::optional<JsonRpcEnvelope>;
[[nodiscard]] auto encode(JsonRpcEnvelope const& env) -> std::string;
[[nodiscard]] auto new_id() -> std::string;

} // namespace accelbyte::json_rpc

#endif // !ACCELBYTE_SDK_WSUTIL_JSONRPC_H_
