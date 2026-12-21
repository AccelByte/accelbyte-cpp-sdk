// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHALLENGE_H_
#define ACCELBYTE_CHALLENGE_H_

#include "ChallengesResource.h"
#include "UtilitiesResource.h"
#include "GoalsResource.h"
#include "SchedulesResource.h"
#include "AssignmentPluginsResource.h"
#include "ProgressResource.h"
#include "RetentionResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::challenge {

// ---------------------------------------------------------------------------
// ChallengeAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class ChallengeAdminAccessor {
public:
    explicit ChallengeAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ChallengeAdminAccessor(ChallengeAdminAccessor const&) = delete;
    ChallengeAdminAccessor(ChallengeAdminAccessor&&) = default;
    auto operator=(ChallengeAdminAccessor const&) -> ChallengeAdminAccessor& = delete;
    auto operator=(ChallengeAdminAccessor&&) -> ChallengeAdminAccessor& = default;
    ~ChallengeAdminAccessor() = default;

    [[nodiscard]] auto challenges() -> admin::ChallengesResource { return admin::ChallengesResource(sdk_); }
    [[nodiscard]] auto utilities() -> admin::UtilitiesResource { return admin::UtilitiesResource(sdk_); }
    [[nodiscard]] auto goals() -> admin::GoalsResource { return admin::GoalsResource(sdk_); }
    [[nodiscard]] auto schedules() -> admin::SchedulesResource { return admin::SchedulesResource(sdk_); }
    [[nodiscard]] auto assignment_plugins() -> admin::AssignmentPluginsResource { return admin::AssignmentPluginsResource(sdk_); }
    [[nodiscard]] auto progress() -> admin::ProgressResource { return admin::ProgressResource(sdk_); }
    [[nodiscard]] auto retention() -> admin::RetentionResource { return admin::RetentionResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// ChallengeAccessor — top-level entry point for Challenge service.
// Usage:
//   sdk->challenge().[resource]().[method](req, on_success, on_error)         // public
//   sdk->challenge().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class ChallengeAccessor {
public:
    explicit ChallengeAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ChallengeAccessor(ChallengeAccessor const&) = delete;
    ChallengeAccessor(ChallengeAccessor&&) = default;
    auto operator=(ChallengeAccessor const&) -> ChallengeAccessor& = delete;
    auto operator=(ChallengeAccessor&&) -> ChallengeAccessor& = default;
    ~ChallengeAccessor() = default;

    [[nodiscard]] auto challenges() -> ChallengesResource { return ChallengesResource(sdk_); }
    [[nodiscard]] auto goals() -> GoalsResource { return GoalsResource(sdk_); }
    [[nodiscard]] auto schedules() -> SchedulesResource { return SchedulesResource(sdk_); }
    [[nodiscard]] auto progress() -> ProgressResource { return ProgressResource(sdk_); }

    [[nodiscard]] auto admin() -> ChallengeAdminAccessor { return ChallengeAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Challenge / ChallengeAdmin instead of the verbose Accessor names.
using Challenge = ChallengeAccessor;
using ChallengeAdmin = ChallengeAdminAccessor;

} // namespace accelbyte::challenge

#endif // !ACCELBYTE_CHALLENGE_H_