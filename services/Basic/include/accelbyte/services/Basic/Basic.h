// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_BASIC_H_
#define ACCELBYTE_BASIC_H_

#include "NamespacesResource.h"
#include "ConfigResource.h"
#include "FilesResource.h"
#include "LocaleResource.h"
#include "ProfilesResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::basic {

// ---------------------------------------------------------------------------
// BasicAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class BasicAdminAccessor {
public:
    explicit BasicAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    BasicAdminAccessor(BasicAdminAccessor const&) = delete;
    BasicAdminAccessor(BasicAdminAccessor&&) = default;
    auto operator=(BasicAdminAccessor const&) -> BasicAdminAccessor& = delete;
    auto operator=(BasicAdminAccessor&&) -> BasicAdminAccessor& = default;
    ~BasicAdminAccessor() = default;

    [[nodiscard]] auto namespaces() -> admin::NamespacesResource { return admin::NamespacesResource(sdk_); }
    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto files() -> admin::FilesResource { return admin::FilesResource(sdk_); }
    [[nodiscard]] auto locale() -> admin::LocaleResource { return admin::LocaleResource(sdk_); }
    [[nodiscard]] auto profiles() -> admin::ProfilesResource { return admin::ProfilesResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// BasicAccessor — top-level entry point for Basic service.
// Usage:
//   sdk->basic().[resource]().[method](req, on_success, on_error)         // public
//   sdk->basic().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class BasicAccessor {
public:
    explicit BasicAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    BasicAccessor(BasicAccessor const&) = delete;
    BasicAccessor(BasicAccessor&&) = default;
    auto operator=(BasicAccessor const&) -> BasicAccessor& = delete;
    auto operator=(BasicAccessor&&) -> BasicAccessor& = default;
    ~BasicAccessor() = default;

    [[nodiscard]] auto namespaces() -> NamespacesResource { return NamespacesResource(sdk_); }
    [[nodiscard]] auto files() -> FilesResource { return FilesResource(sdk_); }
    [[nodiscard]] auto locale() -> LocaleResource { return LocaleResource(sdk_); }
    [[nodiscard]] auto profiles() -> ProfilesResource { return ProfilesResource(sdk_); }

    [[nodiscard]] auto admin() -> BasicAdminAccessor { return BasicAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Basic / BasicAdmin instead of the verbose Accessor names.
using Basic = BasicAccessor;
using BasicAdmin = BasicAdminAccessor;

} // namespace accelbyte::basic

#endif // !ACCELBYTE_BASIC_H_