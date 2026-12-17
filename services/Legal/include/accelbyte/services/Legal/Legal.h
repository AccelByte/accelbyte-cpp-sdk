// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEGAL_H_
#define ACCELBYTE_LEGAL_H_

#include "AgreementsResource.h"
#include "BasePoliciesResource.h"
#include "LocalizedVersionsResource.h"
#include "VersionsResource.h"
#include "PoliciesResource.h"
#include "EligibilitiesResource.h"
#include "UtilityResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::legal {

// ---------------------------------------------------------------------------
// LegalAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class LegalAdminAccessor {
public:
    explicit LegalAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LegalAdminAccessor(LegalAdminAccessor const&) = delete;
    LegalAdminAccessor(LegalAdminAccessor&&) = default;
    auto operator=(LegalAdminAccessor const&) -> LegalAdminAccessor& = delete;
    auto operator=(LegalAdminAccessor&&) -> LegalAdminAccessor& = default;
    ~LegalAdminAccessor() = default;

    [[nodiscard]] auto agreements() -> admin::AgreementsResource { return admin::AgreementsResource(sdk_); }
    [[nodiscard]] auto base_policies() -> admin::BasePoliciesResource { return admin::BasePoliciesResource(sdk_); }
    [[nodiscard]] auto localized_versions() -> admin::LocalizedVersionsResource { return admin::LocalizedVersionsResource(sdk_); }
    [[nodiscard]] auto versions() -> admin::VersionsResource { return admin::VersionsResource(sdk_); }
    [[nodiscard]] auto policies() -> admin::PoliciesResource { return admin::PoliciesResource(sdk_); }
    [[nodiscard]] auto eligibilities() -> admin::EligibilitiesResource { return admin::EligibilitiesResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// LegalAccessor — top-level entry point for Legal service.
// Usage:
//   sdk->legal().[resource]().[method](req, on_success, on_error)         // public
//   sdk->legal().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class LegalAccessor {
public:
    explicit LegalAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LegalAccessor(LegalAccessor const&) = delete;
    LegalAccessor(LegalAccessor&&) = default;
    auto operator=(LegalAccessor const&) -> LegalAccessor& = delete;
    auto operator=(LegalAccessor&&) -> LegalAccessor& = default;
    ~LegalAccessor() = default;

    [[nodiscard]] auto agreements() -> AgreementsResource { return AgreementsResource(sdk_); }
    [[nodiscard]] auto localized_versions() -> LocalizedVersionsResource { return LocalizedVersionsResource(sdk_); }
    [[nodiscard]] auto policies() -> PoliciesResource { return PoliciesResource(sdk_); }
    [[nodiscard]] auto eligibilities() -> EligibilitiesResource { return EligibilitiesResource(sdk_); }
    [[nodiscard]] auto utility() -> UtilityResource { return UtilityResource(sdk_); }

    [[nodiscard]] auto admin() -> LegalAdminAccessor { return LegalAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Legal / LegalAdmin instead of the verbose Accessor names.
using Legal = LegalAccessor;
using LegalAdmin = LegalAdminAccessor;

} // namespace accelbyte::legal

#endif // !ACCELBYTE_LEGAL_H_