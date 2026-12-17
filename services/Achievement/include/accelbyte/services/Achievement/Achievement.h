// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_ACHIEVEMENT_H_
#define ACCELBYTE_ACHIEVEMENT_H_

#include "AchievementsResource.h"
#include "CollaborativeProgressResource.h"
#include "PlatformAchievementsResource.h"
#include "TagsResource.h"
#include "UserProgressResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::achievement {

// ---------------------------------------------------------------------------
// AchievementAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class AchievementAdminAccessor {
public:
    explicit AchievementAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AchievementAdminAccessor(AchievementAdminAccessor const&) = delete;
    AchievementAdminAccessor(AchievementAdminAccessor&&) = default;
    auto operator=(AchievementAdminAccessor const&) -> AchievementAdminAccessor& = delete;
    auto operator=(AchievementAdminAccessor&&) -> AchievementAdminAccessor& = default;
    ~AchievementAdminAccessor() = default;

    [[nodiscard]] auto achievements() -> admin::AchievementsResource { return admin::AchievementsResource(sdk_); }
    [[nodiscard]] auto collaborative_progress() -> admin::CollaborativeProgressResource { return admin::CollaborativeProgressResource(sdk_); }
    [[nodiscard]] auto platform_achievements() -> admin::PlatformAchievementsResource { return admin::PlatformAchievementsResource(sdk_); }
    [[nodiscard]] auto tags() -> admin::TagsResource { return admin::TagsResource(sdk_); }
    [[nodiscard]] auto user_progress() -> admin::UserProgressResource { return admin::UserProgressResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// AchievementAccessor — top-level entry point for Achievement service.
// Usage:
//   sdk->achievement().[resource]().[method](req, on_success, on_error)         // public
//   sdk->achievement().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class AchievementAccessor {
public:
    explicit AchievementAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AchievementAccessor(AchievementAccessor const&) = delete;
    AchievementAccessor(AchievementAccessor&&) = default;
    auto operator=(AchievementAccessor const&) -> AchievementAccessor& = delete;
    auto operator=(AchievementAccessor&&) -> AchievementAccessor& = default;
    ~AchievementAccessor() = default;

    [[nodiscard]] auto achievements() -> AchievementsResource { return AchievementsResource(sdk_); }
    [[nodiscard]] auto collaborative_progress() -> CollaborativeProgressResource { return CollaborativeProgressResource(sdk_); }
    [[nodiscard]] auto tags() -> TagsResource { return TagsResource(sdk_); }
    [[nodiscard]] auto user_progress() -> UserProgressResource { return UserProgressResource(sdk_); }

    [[nodiscard]] auto admin() -> AchievementAdminAccessor { return AchievementAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Achievement / AchievementAdmin instead of the verbose Accessor names.
using Achievement = AchievementAccessor;
using AchievementAdmin = AchievementAdminAccessor;

} // namespace accelbyte::achievement

#endif // !ACCELBYTE_ACHIEVEMENT_H_