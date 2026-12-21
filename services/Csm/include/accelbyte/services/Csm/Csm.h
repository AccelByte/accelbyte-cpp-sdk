// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_H_
#define ACCELBYTE_CSM_H_

#include "AppUiResource.h"
#include "AppsResource.h"
#include "FilesResource.h"
#include "SecurityAssessmentResource.h"
#include "ServiceMessagesResource.h"
#include "TopicsResource.h"
#include "KeyValueResource.h"
#include "NosqlResource.h"
#include "SqlResource.h"
#include "DebugResource.h"
#include "AppLogsResource.h"
#include "DeploymentsResource.h"
#include "ImagesResource.h"
#include "ConfigResource.h"
#include "SubscriptionsResource.h"
#include "ResourceLimitsResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::csm {

// ---------------------------------------------------------------------------
// CsmAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class CsmAdminAccessor {
public:
    explicit CsmAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CsmAdminAccessor(CsmAdminAccessor const&) = delete;
    CsmAdminAccessor(CsmAdminAccessor&&) = default;
    auto operator=(CsmAdminAccessor const&) -> CsmAdminAccessor& = delete;
    auto operator=(CsmAdminAccessor&&) -> CsmAdminAccessor& = default;
    ~CsmAdminAccessor() = default;

    [[nodiscard]] auto app_ui() -> admin::AppUiResource { return admin::AppUiResource(sdk_); }
    [[nodiscard]] auto apps() -> admin::AppsResource { return admin::AppsResource(sdk_); }
    [[nodiscard]] auto files() -> admin::FilesResource { return admin::FilesResource(sdk_); }
    [[nodiscard]] auto security_assessment() -> admin::SecurityAssessmentResource { return admin::SecurityAssessmentResource(sdk_); }
    [[nodiscard]] auto topics() -> admin::TopicsResource { return admin::TopicsResource(sdk_); }
    [[nodiscard]] auto key_value() -> admin::KeyValueResource { return admin::KeyValueResource(sdk_); }
    [[nodiscard]] auto nosql() -> admin::NosqlResource { return admin::NosqlResource(sdk_); }
    [[nodiscard]] auto sql() -> admin::SqlResource { return admin::SqlResource(sdk_); }
    [[nodiscard]] auto debug() -> admin::DebugResource { return admin::DebugResource(sdk_); }
    [[nodiscard]] auto app_logs() -> admin::AppLogsResource { return admin::AppLogsResource(sdk_); }
    [[nodiscard]] auto deployments() -> admin::DeploymentsResource { return admin::DeploymentsResource(sdk_); }
    [[nodiscard]] auto images() -> admin::ImagesResource { return admin::ImagesResource(sdk_); }
    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto subscriptions() -> admin::SubscriptionsResource { return admin::SubscriptionsResource(sdk_); }
    [[nodiscard]] auto resource_limits() -> admin::ResourceLimitsResource { return admin::ResourceLimitsResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// CsmAccessor — top-level entry point for Csm service.
// Usage:
//   sdk->csm().[resource]().[method](req, on_success, on_error)         // public
//   sdk->csm().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class CsmAccessor {
public:
    explicit CsmAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CsmAccessor(CsmAccessor const&) = delete;
    CsmAccessor(CsmAccessor&&) = default;
    auto operator=(CsmAccessor const&) -> CsmAccessor& = delete;
    auto operator=(CsmAccessor&&) -> CsmAccessor& = default;
    ~CsmAccessor() = default;

    [[nodiscard]] auto service_messages() -> ServiceMessagesResource { return ServiceMessagesResource(sdk_); }

    [[nodiscard]] auto admin() -> CsmAdminAccessor { return CsmAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Csm / CsmAdmin instead of the verbose Accessor names.
using Csm = CsmAccessor;
using CsmAdmin = CsmAdminAccessor;

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_H_