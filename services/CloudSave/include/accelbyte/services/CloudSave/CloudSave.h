// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CLOUD_SAVE_H_
#define ACCELBYTE_CLOUD_SAVE_H_

#include "GameRecordsProtectedResource.h"
#include "GameFilesResource.h"
#include "GameRecordsResource.h"
#include "PluginConfigResource.h"
#include "TagsResource.h"
#include "UserRecordsProtectedResource.h"
#include "UserRecordsResource.h"
#include "UserFilesResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::cloud_save {

// ---------------------------------------------------------------------------
// CloudSaveAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class CloudSaveAdminAccessor {
public:
    explicit CloudSaveAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CloudSaveAdminAccessor(CloudSaveAdminAccessor const&) = delete;
    CloudSaveAdminAccessor(CloudSaveAdminAccessor&&) = default;
    auto operator=(CloudSaveAdminAccessor const&) -> CloudSaveAdminAccessor& = delete;
    auto operator=(CloudSaveAdminAccessor&&) -> CloudSaveAdminAccessor& = default;
    ~CloudSaveAdminAccessor() = default;

    [[nodiscard]] auto game_records_protected() -> admin::GameRecordsProtectedResource { return admin::GameRecordsProtectedResource(sdk_); }
    [[nodiscard]] auto game_files() -> admin::GameFilesResource { return admin::GameFilesResource(sdk_); }
    [[nodiscard]] auto game_records() -> admin::GameRecordsResource { return admin::GameRecordsResource(sdk_); }
    [[nodiscard]] auto plugin_config() -> admin::PluginConfigResource { return admin::PluginConfigResource(sdk_); }
    [[nodiscard]] auto tags() -> admin::TagsResource { return admin::TagsResource(sdk_); }
    [[nodiscard]] auto user_records_protected() -> admin::UserRecordsProtectedResource { return admin::UserRecordsProtectedResource(sdk_); }
    [[nodiscard]] auto user_records() -> admin::UserRecordsResource { return admin::UserRecordsResource(sdk_); }
    [[nodiscard]] auto user_files() -> admin::UserFilesResource { return admin::UserFilesResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// CloudSaveAccessor — top-level entry point for CloudSave service.
// Usage:
//   sdk->cloud-save().[resource]().[method](req, on_success, on_error)         // public
//   sdk->cloud-save().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class CloudSaveAccessor {
public:
    explicit CloudSaveAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CloudSaveAccessor(CloudSaveAccessor const&) = delete;
    CloudSaveAccessor(CloudSaveAccessor&&) = default;
    auto operator=(CloudSaveAccessor const&) -> CloudSaveAccessor& = delete;
    auto operator=(CloudSaveAccessor&&) -> CloudSaveAccessor& = default;
    ~CloudSaveAccessor() = default;

    [[nodiscard]] auto game_files() -> GameFilesResource { return GameFilesResource(sdk_); }
    [[nodiscard]] auto game_records() -> GameRecordsResource { return GameRecordsResource(sdk_); }
    [[nodiscard]] auto tags() -> TagsResource { return TagsResource(sdk_); }
    [[nodiscard]] auto user_records() -> UserRecordsResource { return UserRecordsResource(sdk_); }
    [[nodiscard]] auto user_files() -> UserFilesResource { return UserFilesResource(sdk_); }

    [[nodiscard]] auto admin() -> CloudSaveAdminAccessor { return CloudSaveAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use CloudSave / CloudSaveAdmin instead of the verbose Accessor names.
using CloudSave = CloudSaveAccessor;
using CloudSaveAdmin = CloudSaveAdminAccessor;

} // namespace accelbyte::cloud_save

#endif // !ACCELBYTE_CLOUD_SAVE_H_