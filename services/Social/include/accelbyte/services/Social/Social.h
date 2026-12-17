// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SOCIAL_H_
#define ACCELBYTE_SOCIAL_H_

#include "GlobalStatValuesResource.h"
#include "StatCyclesResource.h"
#include "UserStatValuesResource.h"
#include "StatDefinitionsResource.h"
#include "UserStatCyclesResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::social {

// ---------------------------------------------------------------------------
// SocialAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class SocialAdminAccessor {
public:
    explicit SocialAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SocialAdminAccessor(SocialAdminAccessor const&) = delete;
    SocialAdminAccessor(SocialAdminAccessor&&) = default;
    auto operator=(SocialAdminAccessor const&) -> SocialAdminAccessor& = delete;
    auto operator=(SocialAdminAccessor&&) -> SocialAdminAccessor& = default;
    ~SocialAdminAccessor() = default;

    [[nodiscard]] auto global_stat_values() -> admin::GlobalStatValuesResource { return admin::GlobalStatValuesResource(sdk_); }
    [[nodiscard]] auto stat_cycles() -> admin::StatCyclesResource { return admin::StatCyclesResource(sdk_); }
    [[nodiscard]] auto user_stat_values() -> admin::UserStatValuesResource { return admin::UserStatValuesResource(sdk_); }
    [[nodiscard]] auto stat_definitions() -> admin::StatDefinitionsResource { return admin::StatDefinitionsResource(sdk_); }
    [[nodiscard]] auto user_stat_cycles() -> admin::UserStatCyclesResource { return admin::UserStatCyclesResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// SocialAccessor — top-level entry point for Social service.
// Usage:
//   sdk->social().[resource]().[method](req, on_success, on_error)         // public
//   sdk->social().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class SocialAccessor {
public:
    explicit SocialAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SocialAccessor(SocialAccessor const&) = delete;
    SocialAccessor(SocialAccessor&&) = default;
    auto operator=(SocialAccessor const&) -> SocialAccessor& = delete;
    auto operator=(SocialAccessor&&) -> SocialAccessor& = default;
    ~SocialAccessor() = default;

    [[nodiscard]] auto global_stat_values() -> GlobalStatValuesResource { return GlobalStatValuesResource(sdk_); }
    [[nodiscard]] auto stat_cycles() -> StatCyclesResource { return StatCyclesResource(sdk_); }
    [[nodiscard]] auto user_stat_values() -> UserStatValuesResource { return UserStatValuesResource(sdk_); }
    [[nodiscard]] auto stat_definitions() -> StatDefinitionsResource { return StatDefinitionsResource(sdk_); }
    [[nodiscard]] auto user_stat_cycles() -> UserStatCyclesResource { return UserStatCyclesResource(sdk_); }

    [[nodiscard]] auto admin() -> SocialAdminAccessor { return SocialAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Social / SocialAdmin instead of the verbose Accessor names.
using Social = SocialAccessor;
using SocialAdmin = SocialAdminAccessor;

} // namespace accelbyte::social

#endif // !ACCELBYTE_SOCIAL_H_