// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_H_
#define ACCELBYTE_AMS_H_

#include "FleetCommanderResource.h"
#include "AccountResource.h"
#include "ArtifactsResource.h"
#include "DevServerConfigResource.h"
#include "FleetsResource.h"
#include "DedicatedServersResource.h"
#include "ImagesResource.h"
#include "QosResource.h"
#include "InfoResource.h"
#include "WatchdogsResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::ams {

// ---------------------------------------------------------------------------
// AmsAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class AmsAdminAccessor {
public:
    explicit AmsAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AmsAdminAccessor(AmsAdminAccessor const&) = delete;
    AmsAdminAccessor(AmsAdminAccessor&&) = default;
    auto operator=(AmsAdminAccessor const&) -> AmsAdminAccessor& = delete;
    auto operator=(AmsAdminAccessor&&) -> AmsAdminAccessor& = default;
    ~AmsAdminAccessor() = default;

    [[nodiscard]] auto account() -> admin::AccountResource { return admin::AccountResource(sdk_); }
    [[nodiscard]] auto artifacts() -> admin::ArtifactsResource { return admin::ArtifactsResource(sdk_); }
    [[nodiscard]] auto dev_server_config() -> admin::DevServerConfigResource { return admin::DevServerConfigResource(sdk_); }
    [[nodiscard]] auto fleets() -> admin::FleetsResource { return admin::FleetsResource(sdk_); }
    [[nodiscard]] auto dedicated_servers() -> admin::DedicatedServersResource { return admin::DedicatedServersResource(sdk_); }
    [[nodiscard]] auto images() -> admin::ImagesResource { return admin::ImagesResource(sdk_); }
    [[nodiscard]] auto qos() -> admin::QosResource { return admin::QosResource(sdk_); }
    [[nodiscard]] auto info() -> admin::InfoResource { return admin::InfoResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// AmsAccessor — top-level entry point for Ams service.
// Usage:
//   sdk->ams().[resource]().[method](req, on_success, on_error)         // public
//   sdk->ams().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class AmsAccessor {
public:
    explicit AmsAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AmsAccessor(AmsAccessor const&) = delete;
    AmsAccessor(AmsAccessor&&) = default;
    auto operator=(AmsAccessor const&) -> AmsAccessor& = delete;
    auto operator=(AmsAccessor&&) -> AmsAccessor& = default;
    ~AmsAccessor() = default;

    [[nodiscard]] auto fleet_commander() -> FleetCommanderResource { return FleetCommanderResource(sdk_); }
    [[nodiscard]] auto account() -> AccountResource { return AccountResource(sdk_); }
    [[nodiscard]] auto dedicated_servers() -> DedicatedServersResource { return DedicatedServersResource(sdk_); }
    [[nodiscard]] auto info() -> InfoResource { return InfoResource(sdk_); }
    [[nodiscard]] auto watchdogs() -> WatchdogsResource { return WatchdogsResource(sdk_); }

    [[nodiscard]] auto admin() -> AmsAdminAccessor { return AmsAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Ams / AmsAdmin instead of the verbose Accessor names.
using Ams = AmsAccessor;
using AmsAdmin = AmsAdminAccessor;

} // namespace accelbyte::ams

#endif // !ACCELBYTE_AMS_H_