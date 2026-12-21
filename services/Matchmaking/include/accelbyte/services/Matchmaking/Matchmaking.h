// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_H_
#define ACCELBYTE_MATCHMAKING_H_

#include "ConfigResource.h"
#include "FeatureFlagsResource.h"
#include "XrayConfigResource.h"
#include "BackfillResource.h"
#include "MatchFunctionsResource.h"
#include "MatchPoolsResource.h"
#include "MatchTicketsResource.h"
#include "RuleSetsResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::matchmaking {

// ---------------------------------------------------------------------------
// MatchmakingAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class MatchmakingAdminAccessor {
public:
    explicit MatchmakingAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    MatchmakingAdminAccessor(MatchmakingAdminAccessor const&) = delete;
    MatchmakingAdminAccessor(MatchmakingAdminAccessor&&) = default;
    auto operator=(MatchmakingAdminAccessor const&) -> MatchmakingAdminAccessor& = delete;
    auto operator=(MatchmakingAdminAccessor&&) -> MatchmakingAdminAccessor& = default;
    ~MatchmakingAdminAccessor() = default;

    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto feature_flags() -> admin::FeatureFlagsResource { return admin::FeatureFlagsResource(sdk_); }
    [[nodiscard]] auto xray_config() -> admin::XrayConfigResource { return admin::XrayConfigResource(sdk_); }
    [[nodiscard]] auto backfill() -> admin::BackfillResource { return admin::BackfillResource(sdk_); }
    [[nodiscard]] auto match_functions() -> admin::MatchFunctionsResource { return admin::MatchFunctionsResource(sdk_); }
    [[nodiscard]] auto match_pools() -> admin::MatchPoolsResource { return admin::MatchPoolsResource(sdk_); }
    [[nodiscard]] auto rule_sets() -> admin::RuleSetsResource { return admin::RuleSetsResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// MatchmakingAccessor — top-level entry point for Matchmaking service.
// Usage:
//   sdk->matchmaking().[resource]().[method](req, on_success, on_error)         // public
//   sdk->matchmaking().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class MatchmakingAccessor {
public:
    explicit MatchmakingAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    MatchmakingAccessor(MatchmakingAccessor const&) = delete;
    MatchmakingAccessor(MatchmakingAccessor&&) = default;
    auto operator=(MatchmakingAccessor const&) -> MatchmakingAccessor& = delete;
    auto operator=(MatchmakingAccessor&&) -> MatchmakingAccessor& = default;
    ~MatchmakingAccessor() = default;

    [[nodiscard]] auto config() -> ConfigResource { return ConfigResource(sdk_); }
    [[nodiscard]] auto backfill() -> BackfillResource { return BackfillResource(sdk_); }
    [[nodiscard]] auto match_pools() -> MatchPoolsResource { return MatchPoolsResource(sdk_); }
    [[nodiscard]] auto match_tickets() -> MatchTicketsResource { return MatchTicketsResource(sdk_); }

    [[nodiscard]] auto admin() -> MatchmakingAdminAccessor { return MatchmakingAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Matchmaking / MatchmakingAdmin instead of the verbose Accessor names.
using Matchmaking = MatchmakingAccessor;
using MatchmakingAdmin = MatchmakingAdminAccessor;

} // namespace accelbyte::matchmaking

#endif // !ACCELBYTE_MATCHMAKING_H_