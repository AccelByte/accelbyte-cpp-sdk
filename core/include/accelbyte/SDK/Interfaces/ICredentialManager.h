// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_ICREDENTIALMANAGER_H_
#define ACCELBYTE_SDK_INTERFACES_ICREDENTIALMANAGER_H_

// AccelByte SDK
#include "accelbyte/SDK/Types/Listeners.h"
#include "accelbyte/SDK/Types/TokenData.h"

// STL
#include <optional>
#include <string>

namespace accelbyte {

class ICredentialManager {
public:
    virtual ~ICredentialManager() = default;

    [[nodiscard]] virtual auto get_valid_token() -> std::string = 0;
    virtual auto store_token(TokenData const& token) -> void = 0;
    virtual auto clear_token() -> void = 0;
    virtual auto set_refresh_fn(RefreshFunc fn) -> void = 0;
    // fn gets &new_token on store_token() and on refresh; nullptr on clear_token() (logout).
    virtual auto add_token_listener(std::string const& id, TokenUpdateListener fn) -> void = 0;
    virtual auto remove_token_listener(std::string const& id) -> void = 0;
    [[nodiscard]] virtual auto load_stored_refresh_token() -> std::optional<std::string> = 0;

    // Cached token, no refresh. nullopt when none is held.
    [[nodiscard]] virtual auto get_current_token() -> std::optional<TokenData> {
        return std::nullopt;
    }

    // Called by the HTTP pipeline when the server answered 401 to a request that
    // carried `rejected_token`. Implementations serialise this into a single
    // refresh (one gate): concurrent callers wait for it and all receive the new
    // access token. Returns an empty string when no usable token could be
    // obtained. The default does nothing, which disables 401 replay.
    [[nodiscard]] virtual auto bearer_auth_rejected(std::string const& rejected_token) -> std::string {
        static_cast<void>(rejected_token);
        return {};
    }
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_ICREDENTIALMANAGER_H_
