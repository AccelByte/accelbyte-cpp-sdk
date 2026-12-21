// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SEASON_PASS_H_
#define ACCELBYTE_SEASON_PASS_H_

#include "SeasonsResource.h"
#include "ProgressResource.h"
#include "UtilitiesResource.h"
#include "PassesResource.h"
#include "RewardsResource.h"
#include "TiersResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::season_pass {

// ---------------------------------------------------------------------------
// SeasonPassAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class SeasonPassAdminAccessor {
public:
    explicit SeasonPassAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SeasonPassAdminAccessor(SeasonPassAdminAccessor const&) = delete;
    SeasonPassAdminAccessor(SeasonPassAdminAccessor&&) = default;
    auto operator=(SeasonPassAdminAccessor const&) -> SeasonPassAdminAccessor& = delete;
    auto operator=(SeasonPassAdminAccessor&&) -> SeasonPassAdminAccessor& = default;
    ~SeasonPassAdminAccessor() = default;

    [[nodiscard]] auto seasons() -> admin::SeasonsResource { return admin::SeasonsResource(sdk_); }
    [[nodiscard]] auto progress() -> admin::ProgressResource { return admin::ProgressResource(sdk_); }
    [[nodiscard]] auto utilities() -> admin::UtilitiesResource { return admin::UtilitiesResource(sdk_); }
    [[nodiscard]] auto passes() -> admin::PassesResource { return admin::PassesResource(sdk_); }
    [[nodiscard]] auto rewards() -> admin::RewardsResource { return admin::RewardsResource(sdk_); }
    [[nodiscard]] auto tiers() -> admin::TiersResource { return admin::TiersResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// SeasonPassAccessor — top-level entry point for SeasonPass service.
// Usage:
//   sdk->season-pass().[resource]().[method](req, on_success, on_error)         // public
//   sdk->season-pass().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class SeasonPassAccessor {
public:
    explicit SeasonPassAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SeasonPassAccessor(SeasonPassAccessor const&) = delete;
    SeasonPassAccessor(SeasonPassAccessor&&) = default;
    auto operator=(SeasonPassAccessor const&) -> SeasonPassAccessor& = delete;
    auto operator=(SeasonPassAccessor&&) -> SeasonPassAccessor& = default;
    ~SeasonPassAccessor() = default;

    [[nodiscard]] auto seasons() -> SeasonsResource { return SeasonsResource(sdk_); }
    [[nodiscard]] auto progress() -> ProgressResource { return ProgressResource(sdk_); }

    [[nodiscard]] auto admin() -> SeasonPassAdminAccessor { return SeasonPassAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use SeasonPass / SeasonPassAdmin instead of the verbose Accessor names.
using SeasonPass = SeasonPassAccessor;
using SeasonPassAdmin = SeasonPassAdminAccessor;

} // namespace accelbyte::season_pass

#endif // !ACCELBYTE_SEASON_PASS_H_