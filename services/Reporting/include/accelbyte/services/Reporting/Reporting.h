// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_REPORTING_H_
#define ACCELBYTE_REPORTING_H_

#include "ExtensionsResource.h"
#include "ConfigResource.h"
#include "ReasonsResource.h"
#include "ReportsResource.h"
#include "RulesResource.h"
#include "TicketsResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::reporting {

// ---------------------------------------------------------------------------
// ReportingAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class ReportingAdminAccessor {
public:
    explicit ReportingAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ReportingAdminAccessor(ReportingAdminAccessor const&) = delete;
    ReportingAdminAccessor(ReportingAdminAccessor&&) = default;
    auto operator=(ReportingAdminAccessor const&) -> ReportingAdminAccessor& = delete;
    auto operator=(ReportingAdminAccessor&&) -> ReportingAdminAccessor& = default;
    ~ReportingAdminAccessor() = default;

    [[nodiscard]] auto extensions() -> admin::ExtensionsResource { return admin::ExtensionsResource(sdk_); }
    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto reasons() -> admin::ReasonsResource { return admin::ReasonsResource(sdk_); }
    [[nodiscard]] auto reports() -> admin::ReportsResource { return admin::ReportsResource(sdk_); }
    [[nodiscard]] auto rules() -> admin::RulesResource { return admin::RulesResource(sdk_); }
    [[nodiscard]] auto tickets() -> admin::TicketsResource { return admin::TicketsResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// ReportingAccessor — top-level entry point for Reporting service.
// Usage:
//   sdk->reporting().[resource]().[method](req, on_success, on_error)         // public
//   sdk->reporting().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class ReportingAccessor {
public:
    explicit ReportingAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ReportingAccessor(ReportingAccessor const&) = delete;
    ReportingAccessor(ReportingAccessor&&) = default;
    auto operator=(ReportingAccessor const&) -> ReportingAccessor& = delete;
    auto operator=(ReportingAccessor&&) -> ReportingAccessor& = default;
    ~ReportingAccessor() = default;

    [[nodiscard]] auto reasons() -> ReasonsResource { return ReasonsResource(sdk_); }
    [[nodiscard]] auto reports() -> ReportsResource { return ReportsResource(sdk_); }

    [[nodiscard]] auto admin() -> ReportingAdminAccessor { return ReportingAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Reporting / ReportingAdmin instead of the verbose Accessor names.
using Reporting = ReportingAccessor;
using ReportingAdmin = ReportingAdminAccessor;

} // namespace accelbyte::reporting

#endif // !ACCELBYTE_REPORTING_H_