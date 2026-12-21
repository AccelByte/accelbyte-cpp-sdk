// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_H_
#define ACCELBYTE_IAM_H_

#include "Oauth2Resource.h"
#include "BansResource.h"
#include "ClientConfigResource.h"
#include "UsersResource.h"
#include "AgeRestrictionsResource.h"
#include "ClientsResource.h"
#include "ConfigResource.h"
#include "CountriesResource.h"
#include "StudioDomainsResource.h"
#include "InputValidationsResource.h"
#include "AllowListResource.h"
#include "PlatformCredentialsResource.h"
#include "SsoCredentialsResource.h"
#include "ProfileUpdateStrategiesResource.h"
#include "RoleOverrideResource.h"
#include "RolesResource.h"
#include "StudioSsoDomainsResource.h"
#include "TagsResource.h"
#include "SsoResource.h"
#include "DevicesResource.h"
#include "UserMfaResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::iam {

// ---------------------------------------------------------------------------
// IamAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class IamAdminAccessor {
public:
    explicit IamAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IamAdminAccessor(IamAdminAccessor const&) = delete;
    IamAdminAccessor(IamAdminAccessor&&) = default;
    auto operator=(IamAdminAccessor const&) -> IamAdminAccessor& = delete;
    auto operator=(IamAdminAccessor&&) -> IamAdminAccessor& = default;
    ~IamAdminAccessor() = default;

    [[nodiscard]] auto oauth2() -> admin::Oauth2Resource { return admin::Oauth2Resource(sdk_); }
    [[nodiscard]] auto bans() -> admin::BansResource { return admin::BansResource(sdk_); }
    [[nodiscard]] auto client_config() -> admin::ClientConfigResource { return admin::ClientConfigResource(sdk_); }
    [[nodiscard]] auto users() -> admin::UsersResource { return admin::UsersResource(sdk_); }
    [[nodiscard]] auto age_restrictions() -> admin::AgeRestrictionsResource { return admin::AgeRestrictionsResource(sdk_); }
    [[nodiscard]] auto clients() -> admin::ClientsResource { return admin::ClientsResource(sdk_); }
    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto countries() -> admin::CountriesResource { return admin::CountriesResource(sdk_); }
    [[nodiscard]] auto studio_domains() -> admin::StudioDomainsResource { return admin::StudioDomainsResource(sdk_); }
    [[nodiscard]] auto input_validations() -> admin::InputValidationsResource { return admin::InputValidationsResource(sdk_); }
    [[nodiscard]] auto allow_list() -> admin::AllowListResource { return admin::AllowListResource(sdk_); }
    [[nodiscard]] auto platform_credentials() -> admin::PlatformCredentialsResource { return admin::PlatformCredentialsResource(sdk_); }
    [[nodiscard]] auto sso_credentials() -> admin::SsoCredentialsResource { return admin::SsoCredentialsResource(sdk_); }
    [[nodiscard]] auto profile_update_strategies() -> admin::ProfileUpdateStrategiesResource { return admin::ProfileUpdateStrategiesResource(sdk_); }
    [[nodiscard]] auto role_override() -> admin::RoleOverrideResource { return admin::RoleOverrideResource(sdk_); }
    [[nodiscard]] auto roles() -> admin::RolesResource { return admin::RolesResource(sdk_); }
    [[nodiscard]] auto studio_sso_domains() -> admin::StudioSsoDomainsResource { return admin::StudioSsoDomainsResource(sdk_); }
    [[nodiscard]] auto tags() -> admin::TagsResource { return admin::TagsResource(sdk_); }
    [[nodiscard]] auto devices() -> admin::DevicesResource { return admin::DevicesResource(sdk_); }
    [[nodiscard]] auto user_mfa() -> admin::UserMfaResource { return admin::UserMfaResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// IamAccessor — top-level entry point for Iam service.
// Usage:
//   sdk->iam().[resource]().[method](req, on_success, on_error)         // public
//   sdk->iam().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class IamAccessor {
public:
    explicit IamAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IamAccessor(IamAccessor const&) = delete;
    IamAccessor(IamAccessor&&) = default;
    auto operator=(IamAccessor const&) -> IamAccessor& = delete;
    auto operator=(IamAccessor&&) -> IamAccessor& = default;
    ~IamAccessor() = default;

    [[nodiscard]] auto oauth2() -> Oauth2Resource { return Oauth2Resource(sdk_); }
    [[nodiscard]] auto users() -> UsersResource { return UsersResource(sdk_); }
    [[nodiscard]] auto age_restrictions() -> AgeRestrictionsResource { return AgeRestrictionsResource(sdk_); }
    [[nodiscard]] auto config() -> ConfigResource { return ConfigResource(sdk_); }
    [[nodiscard]] auto countries() -> CountriesResource { return CountriesResource(sdk_); }
    [[nodiscard]] auto input_validations() -> InputValidationsResource { return InputValidationsResource(sdk_); }
    [[nodiscard]] auto platform_credentials() -> PlatformCredentialsResource { return PlatformCredentialsResource(sdk_); }
    [[nodiscard]] auto profile_update_strategies() -> ProfileUpdateStrategiesResource { return ProfileUpdateStrategiesResource(sdk_); }
    [[nodiscard]] auto roles() -> RolesResource { return RolesResource(sdk_); }
    [[nodiscard]] auto sso() -> SsoResource { return SsoResource(sdk_); }
    [[nodiscard]] auto user_mfa() -> UserMfaResource { return UserMfaResource(sdk_); }

    [[nodiscard]] auto admin() -> IamAdminAccessor { return IamAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Iam / IamAdmin instead of the verbose Accessor names.
using Iam = IamAccessor;
using IamAdmin = IamAdminAccessor;

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_H_