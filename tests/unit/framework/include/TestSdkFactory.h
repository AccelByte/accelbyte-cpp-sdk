// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#pragma once
#include <memory>
#include <MockHttpClient.h>
#include <MockCredentialManager.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>

namespace accelbyte::tests {

struct TestSdkFixture {
    MockHttpClient*                               http{nullptr};
    MockCredentialManager*                        creds{nullptr};
    std::unique_ptr<accelbyte::AccelByteInstance> sdk{};
};

[[nodiscard]] auto make_test_sdk() -> TestSdkFixture;

} // namespace accelbyte::tests
