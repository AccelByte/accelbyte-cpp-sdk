// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOBBY_H_
#define ACCELBYTE_LOBBY_H_

#include "FriendsResource.h"
#include "BlocksResource.h"
#include "ConfigResource.h"
#include "NotificationsResource.h"
#include "UsersResource.h"
#include "ServiceMessagesResource.h"
#include "PresenceResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::lobby {

// ---------------------------------------------------------------------------
// LobbyAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class LobbyAdminAccessor {
public:
    explicit LobbyAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LobbyAdminAccessor(LobbyAdminAccessor const&) = delete;
    LobbyAdminAccessor(LobbyAdminAccessor&&) = default;
    auto operator=(LobbyAdminAccessor const&) -> LobbyAdminAccessor& = delete;
    auto operator=(LobbyAdminAccessor&&) -> LobbyAdminAccessor& = default;
    ~LobbyAdminAccessor() = default;

    [[nodiscard]] auto friends() -> admin::FriendsResource { return admin::FriendsResource(sdk_); }
    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto notifications() -> admin::NotificationsResource { return admin::NotificationsResource(sdk_); }
    [[nodiscard]] auto users() -> admin::UsersResource { return admin::UsersResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// LobbyAccessor — top-level entry point for Lobby service.
// Usage:
//   sdk->lobby().[resource]().[method](req, on_success, on_error)         // public
//   sdk->lobby().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class LobbyAccessor {
public:
    explicit LobbyAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LobbyAccessor(LobbyAccessor const&) = delete;
    LobbyAccessor(LobbyAccessor&&) = default;
    auto operator=(LobbyAccessor const&) -> LobbyAccessor& = delete;
    auto operator=(LobbyAccessor&&) -> LobbyAccessor& = default;
    ~LobbyAccessor() = default;

    [[nodiscard]] auto friends() -> FriendsResource { return FriendsResource(sdk_); }
    [[nodiscard]] auto blocks() -> BlocksResource { return BlocksResource(sdk_); }
    [[nodiscard]] auto notifications() -> NotificationsResource { return NotificationsResource(sdk_); }
    [[nodiscard]] auto users() -> UsersResource { return UsersResource(sdk_); }
    [[nodiscard]] auto service_messages() -> ServiceMessagesResource { return ServiceMessagesResource(sdk_); }
    [[nodiscard]] auto presence() -> PresenceResource { return PresenceResource(sdk_); }

    [[nodiscard]] auto admin() -> LobbyAdminAccessor { return LobbyAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Lobby / LobbyAdmin instead of the verbose Accessor names.
using Lobby = LobbyAccessor;
using LobbyAdmin = LobbyAdminAccessor;

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_LOBBY_H_