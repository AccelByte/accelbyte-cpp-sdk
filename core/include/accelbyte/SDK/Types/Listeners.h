// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_LISTENERS_H_
#define ACCELBYTE_SDK_TYPES_LISTENERS_H_

// STL
#include <functional>
#include <string>

// AccelByte SDK
#include "accelbyte/SDK/Types/Environment.h"
#include "accelbyte/SDK/Types/Error.h"
#include "accelbyte/SDK/Types/TokenData.h"
#include "accelbyte/SDK/Types/WSMessage.h"

namespace accelbyte {

// Config
using ConfigUpdateListener = std::function<void(Environment)>;

// Credential
using RefreshFunc = std::function<void(
    std::string const& refresh_token,
    std::function<void(TokenData const&)> on_success,
    std::function<void(std::string const& error_msg)> on_error)>;

// Token update: the new token on store and refresh; nullptr when the token was cleared (logout).
using TokenUpdateListener = std::function<void(TokenData const*)>;

// WebSocket
using WSConnectListener = std::function<void()>;
using WSMessageListener = std::function<void(WSMessage const&)>;
using WSErrorListener = std::function<void(Error const&)>;
using WSCloseListener = std::function<void(WSCloseInfo const&)>;

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_LISTENERS_H_
