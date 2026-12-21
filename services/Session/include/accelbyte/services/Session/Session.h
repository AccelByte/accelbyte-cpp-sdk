// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_H_
#define ACCELBYTE_SESSION_H_

#include "ConfigResource.h"
#include "AlertsResource.h"
#include "TemplatesResource.h"
#include "GameSessionsResource.h"
#include "PartiesResource.h"
#include "StorageResource.h"
#include "PlatformCredentialsResource.h"
#include "RecentUsersResource.h"
#include "UsersResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::session {

// ---------------------------------------------------------------------------
// SessionAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class SessionAdminAccessor {
public:
    explicit SessionAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SessionAdminAccessor(SessionAdminAccessor const&) = delete;
    SessionAdminAccessor(SessionAdminAccessor&&) = default;
    auto operator=(SessionAdminAccessor const&) -> SessionAdminAccessor& = delete;
    auto operator=(SessionAdminAccessor&&) -> SessionAdminAccessor& = default;
    ~SessionAdminAccessor() = default;

    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto alerts() -> admin::AlertsResource { return admin::AlertsResource(sdk_); }
    [[nodiscard]] auto templates() -> admin::TemplatesResource { return admin::TemplatesResource(sdk_); }
    [[nodiscard]] auto game_sessions() -> admin::GameSessionsResource { return admin::GameSessionsResource(sdk_); }
    [[nodiscard]] auto parties() -> admin::PartiesResource { return admin::PartiesResource(sdk_); }
    [[nodiscard]] auto storage() -> admin::StorageResource { return admin::StorageResource(sdk_); }
    [[nodiscard]] auto platform_credentials() -> admin::PlatformCredentialsResource { return admin::PlatformCredentialsResource(sdk_); }
    [[nodiscard]] auto recent_users() -> admin::RecentUsersResource { return admin::RecentUsersResource(sdk_); }
    [[nodiscard]] auto users() -> admin::UsersResource { return admin::UsersResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// SessionAccessor — top-level entry point for Session service.
// Usage:
//   sdk->session().[resource]().[method](req, on_success, on_error)         // public
//   sdk->session().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class SessionAccessor {
public:
    explicit SessionAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SessionAccessor(SessionAccessor const&) = delete;
    SessionAccessor(SessionAccessor&&) = default;
    auto operator=(SessionAccessor const&) -> SessionAccessor& = delete;
    auto operator=(SessionAccessor&&) -> SessionAccessor& = default;
    ~SessionAccessor() = default;

    [[nodiscard]] auto game_sessions() -> GameSessionsResource { return GameSessionsResource(sdk_); }
    [[nodiscard]] auto parties() -> PartiesResource { return PartiesResource(sdk_); }
    [[nodiscard]] auto storage() -> StorageResource { return StorageResource(sdk_); }
    [[nodiscard]] auto recent_users() -> RecentUsersResource { return RecentUsersResource(sdk_); }
    [[nodiscard]] auto users() -> UsersResource { return UsersResource(sdk_); }

    [[nodiscard]] auto admin() -> SessionAdminAccessor { return SessionAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Session / SessionAdmin instead of the verbose Accessor names.
using Session = SessionAccessor;
using SessionAdmin = SessionAdminAccessor;

} // namespace accelbyte::session

#endif // !ACCELBYTE_SESSION_H_