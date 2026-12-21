// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEADERBOARD_H_
#define ACCELBYTE_LEADERBOARD_H_

#include "LeaderboardsResource.h"
#include "GlobalRankingsResource.h"
#include "UserRankingsResource.h"
#include "VisibilityResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::leaderboard {

// ---------------------------------------------------------------------------
// LeaderboardAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class LeaderboardAdminAccessor {
public:
    explicit LeaderboardAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LeaderboardAdminAccessor(LeaderboardAdminAccessor const&) = delete;
    LeaderboardAdminAccessor(LeaderboardAdminAccessor&&) = default;
    auto operator=(LeaderboardAdminAccessor const&) -> LeaderboardAdminAccessor& = delete;
    auto operator=(LeaderboardAdminAccessor&&) -> LeaderboardAdminAccessor& = default;
    ~LeaderboardAdminAccessor() = default;

    [[nodiscard]] auto leaderboards() -> admin::LeaderboardsResource { return admin::LeaderboardsResource(sdk_); }
    [[nodiscard]] auto global_rankings() -> admin::GlobalRankingsResource { return admin::GlobalRankingsResource(sdk_); }
    [[nodiscard]] auto user_rankings() -> admin::UserRankingsResource { return admin::UserRankingsResource(sdk_); }
    [[nodiscard]] auto visibility() -> admin::VisibilityResource { return admin::VisibilityResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// LeaderboardAccessor — top-level entry point for Leaderboard service.
// Usage:
//   sdk->leaderboard().[resource]().[method](req, on_success, on_error)         // public
//   sdk->leaderboard().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class LeaderboardAccessor {
public:
    explicit LeaderboardAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LeaderboardAccessor(LeaderboardAccessor const&) = delete;
    LeaderboardAccessor(LeaderboardAccessor&&) = default;
    auto operator=(LeaderboardAccessor const&) -> LeaderboardAccessor& = delete;
    auto operator=(LeaderboardAccessor&&) -> LeaderboardAccessor& = default;
    ~LeaderboardAccessor() = default;

    [[nodiscard]] auto leaderboards() -> LeaderboardsResource { return LeaderboardsResource(sdk_); }
    [[nodiscard]] auto global_rankings() -> GlobalRankingsResource { return GlobalRankingsResource(sdk_); }
    [[nodiscard]] auto user_rankings() -> UserRankingsResource { return UserRankingsResource(sdk_); }

    [[nodiscard]] auto admin() -> LeaderboardAdminAccessor { return LeaderboardAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Leaderboard / LeaderboardAdmin instead of the verbose Accessor names.
using Leaderboard = LeaderboardAccessor;
using LeaderboardAdmin = LeaderboardAdminAccessor;

} // namespace accelbyte::leaderboard

#endif // !ACCELBYTE_LEADERBOARD_H_