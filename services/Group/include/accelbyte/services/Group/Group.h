// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GROUP_H_
#define ACCELBYTE_GROUP_H_

#include "GroupDefinitionsResource.h"
#include "GroupsResource.h"
#include "MembershipResource.h"
#include "RolesResource.h"
#include "RequestsResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::group {

// ---------------------------------------------------------------------------
// GroupAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class GroupAdminAccessor {
public:
    explicit GroupAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GroupAdminAccessor(GroupAdminAccessor const&) = delete;
    GroupAdminAccessor(GroupAdminAccessor&&) = default;
    auto operator=(GroupAdminAccessor const&) -> GroupAdminAccessor& = delete;
    auto operator=(GroupAdminAccessor&&) -> GroupAdminAccessor& = default;
    ~GroupAdminAccessor() = default;

    [[nodiscard]] auto group_definitions() -> admin::GroupDefinitionsResource { return admin::GroupDefinitionsResource(sdk_); }
    [[nodiscard]] auto groups() -> admin::GroupsResource { return admin::GroupsResource(sdk_); }
    [[nodiscard]] auto membership() -> admin::MembershipResource { return admin::MembershipResource(sdk_); }
    [[nodiscard]] auto roles() -> admin::RolesResource { return admin::RolesResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// GroupAccessor — top-level entry point for Group service.
// Usage:
//   sdk->group().[resource]().[method](req, on_success, on_error)         // public
//   sdk->group().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class GroupAccessor {
public:
    explicit GroupAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GroupAccessor(GroupAccessor const&) = delete;
    GroupAccessor(GroupAccessor&&) = default;
    auto operator=(GroupAccessor const&) -> GroupAccessor& = delete;
    auto operator=(GroupAccessor&&) -> GroupAccessor& = default;
    ~GroupAccessor() = default;

    [[nodiscard]] auto groups() -> GroupsResource { return GroupsResource(sdk_); }
    [[nodiscard]] auto membership() -> MembershipResource { return MembershipResource(sdk_); }
    [[nodiscard]] auto roles() -> RolesResource { return RolesResource(sdk_); }
    [[nodiscard]] auto requests() -> RequestsResource { return RequestsResource(sdk_); }

    [[nodiscard]] auto admin() -> GroupAdminAccessor { return GroupAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Group / GroupAdmin instead of the verbose Accessor names.
using Group = GroupAccessor;
using GroupAdmin = GroupAdminAccessor;

} // namespace accelbyte::group

#endif // !ACCELBYTE_GROUP_H_