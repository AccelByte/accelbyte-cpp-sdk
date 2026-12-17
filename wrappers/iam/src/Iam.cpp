// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/wrappers/iam/Iam.h>

// AccelByte SDK — core
#include <accelbyte/SDK/Interfaces/ICredentialManager.h>

namespace accelbyte::wrappers {

Iam::Iam(IAccelByteInstance* sdk)
    : sdk{sdk}
{
}

Iam::~Iam()
{
    unwire_auto_refresh();
}

auto Iam::wire_auto_refresh() -> void
{
    if (is_refresh_wired) {
        return;
    }
    sdk->get_credentials()->set_refresh_fn(OAuth2Wrapper::make_refresh_fn(sdk));
    is_refresh_wired = true;
}

auto Iam::unwire_auto_refresh() -> void
{
    if (!is_refresh_wired) {
        return;
    }
    sdk->get_credentials()->set_refresh_fn(nullptr);
    is_refresh_wired = false;
}

auto Iam::oauth2() -> OAuth2Wrapper
{
    return OAuth2Wrapper{sdk};
}

} // namespace accelbyte::wrappers
