// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_H_
#define ACCELBYTE_UGC_H_

#include "ChannelsResource.h"
#include "ContentResource.h"
#include "GroupsResource.h"
#include "TagsResource.h"
#include "TypesResource.h"
#include "EngagementsResource.h"
#include "CreatorsResource.h"
#include "ConfigResource.h"
#include "StagingContentResource.h"
#include "StagingResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::ugc {

// ---------------------------------------------------------------------------
// UgcAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class UgcAdminAccessor {
public:
    explicit UgcAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UgcAdminAccessor(UgcAdminAccessor const&) = delete;
    UgcAdminAccessor(UgcAdminAccessor&&) = default;
    auto operator=(UgcAdminAccessor const&) -> UgcAdminAccessor& = delete;
    auto operator=(UgcAdminAccessor&&) -> UgcAdminAccessor& = default;
    ~UgcAdminAccessor() = default;

    [[nodiscard]] auto channels() -> admin::ChannelsResource { return admin::ChannelsResource(sdk_); }
    [[nodiscard]] auto content() -> admin::ContentResource { return admin::ContentResource(sdk_); }
    [[nodiscard]] auto groups() -> admin::GroupsResource { return admin::GroupsResource(sdk_); }
    [[nodiscard]] auto tags() -> admin::TagsResource { return admin::TagsResource(sdk_); }
    [[nodiscard]] auto types() -> admin::TypesResource { return admin::TypesResource(sdk_); }
    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto staging_content() -> admin::StagingContentResource { return admin::StagingContentResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// UgcAccessor — top-level entry point for Ugc service.
// Usage:
//   sdk->ugc().[resource]().[method](req, on_success, on_error)         // public
//   sdk->ugc().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class UgcAccessor {
public:
    explicit UgcAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UgcAccessor(UgcAccessor const&) = delete;
    UgcAccessor(UgcAccessor&&) = default;
    auto operator=(UgcAccessor const&) -> UgcAccessor& = delete;
    auto operator=(UgcAccessor&&) -> UgcAccessor& = default;
    ~UgcAccessor() = default;

    [[nodiscard]] auto channels() -> ChannelsResource { return ChannelsResource(sdk_); }
    [[nodiscard]] auto content() -> ContentResource { return ContentResource(sdk_); }
    [[nodiscard]] auto groups() -> GroupsResource { return GroupsResource(sdk_); }
    [[nodiscard]] auto tags() -> TagsResource { return TagsResource(sdk_); }
    [[nodiscard]] auto types() -> TypesResource { return TypesResource(sdk_); }
    [[nodiscard]] auto engagements() -> EngagementsResource { return EngagementsResource(sdk_); }
    [[nodiscard]] auto creators() -> CreatorsResource { return CreatorsResource(sdk_); }
    [[nodiscard]] auto staging() -> StagingResource { return StagingResource(sdk_); }

    [[nodiscard]] auto admin() -> UgcAdminAccessor { return UgcAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Ugc / UgcAdmin instead of the verbose Accessor names.
using Ugc = UgcAccessor;
using UgcAdmin = UgcAdminAccessor;

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_H_