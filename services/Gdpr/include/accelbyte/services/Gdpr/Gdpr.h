// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GDPR_H_
#define ACCELBYTE_GDPR_H_

#include "UserDeletionRequestsResource.h"
#include "ConfigResource.h"
#include "PlatformClosureResource.h"
#include "UserAccessRequestsResource.h"
#include "UserDeletionRequestsS2sResource.h"
#include "UserAccessRequestsS2sResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::gdpr {

// ---------------------------------------------------------------------------
// GdprAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class GdprAdminAccessor {
public:
    explicit GdprAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GdprAdminAccessor(GdprAdminAccessor const&) = delete;
    GdprAdminAccessor(GdprAdminAccessor&&) = default;
    auto operator=(GdprAdminAccessor const&) -> GdprAdminAccessor& = delete;
    auto operator=(GdprAdminAccessor&&) -> GdprAdminAccessor& = default;
    ~GdprAdminAccessor() = default;

    [[nodiscard]] auto user_deletion_requests() -> admin::UserDeletionRequestsResource { return admin::UserDeletionRequestsResource(sdk_); }
    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto platform_closure() -> admin::PlatformClosureResource { return admin::PlatformClosureResource(sdk_); }
    [[nodiscard]] auto user_access_requests() -> admin::UserAccessRequestsResource { return admin::UserAccessRequestsResource(sdk_); }
    [[nodiscard]] auto user_deletion_requests_s2s() -> admin::UserDeletionRequestsS2sResource { return admin::UserDeletionRequestsS2sResource(sdk_); }
    [[nodiscard]] auto user_access_requests_s2s() -> admin::UserAccessRequestsS2sResource { return admin::UserAccessRequestsS2sResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// GdprAccessor — top-level entry point for Gdpr service.
// Usage:
//   sdk->gdpr().[resource]().[method](req, on_success, on_error)         // public
//   sdk->gdpr().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class GdprAccessor {
public:
    explicit GdprAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GdprAccessor(GdprAccessor const&) = delete;
    GdprAccessor(GdprAccessor&&) = default;
    auto operator=(GdprAccessor const&) -> GdprAccessor& = delete;
    auto operator=(GdprAccessor&&) -> GdprAccessor& = default;
    ~GdprAccessor() = default;

    [[nodiscard]] auto user_deletion_requests() -> UserDeletionRequestsResource { return UserDeletionRequestsResource(sdk_); }
    [[nodiscard]] auto user_access_requests() -> UserAccessRequestsResource { return UserAccessRequestsResource(sdk_); }

    [[nodiscard]] auto admin() -> GdprAdminAccessor { return GdprAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Gdpr / GdprAdmin instead of the verbose Accessor names.
using Gdpr = GdprAccessor;
using GdprAdmin = GdprAdminAccessor;

} // namespace accelbyte::gdpr

#endif // !ACCELBYTE_GDPR_H_