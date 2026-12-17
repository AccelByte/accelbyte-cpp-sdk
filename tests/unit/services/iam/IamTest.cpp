// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// project
#include "TestSdkFactory.h"

// AccelByte SDK — services
#include <accelbyte/services/Iam/Iam.h>

// third-party
#include <gtest/gtest.h>

using namespace accelbyte;
using namespace accelbyte::tests;

// Iam and IamAdmin are value types that hold a raw IAccelByteInstance*.
// These tests verify that get<Iam>() constructs without crashing and that
// resource methods return valid service instances.

TEST(IamTest, GetIamFromSdkConstructsPublicScope)
{
    auto f = make_test_sdk();
    auto iam = f.sdk->get<iam::Iam>();
    (void)iam.oauth2();
    (void)iam.users();
    (void)iam.roles();
}

TEST(IamTest, GetIamAdminViaAdminMethod)
{
    auto f = make_test_sdk();
    auto admin = f.sdk->get<iam::Iam>().admin();
    (void)admin.oauth2();
    (void)admin.users();
    (void)admin.bans();
    (void)admin.roles();
}

TEST(IamTest, AdminMethodOnIamReturnsIamAdmin)
{
    auto f = make_test_sdk();
    auto iam = f.sdk->get<iam::Iam>();
    auto admin = iam.admin();
    (void)admin.clients();
}

TEST(IamTest, IamIsMovable)
{
    auto f = make_test_sdk();
    auto a = f.sdk->get<iam::Iam>();
    iam::Iam b(std::move(a));
    (void)b.oauth2();
}

TEST(IamTest, IamAdminIsMovable)
{
    auto f = make_test_sdk();
    iam::IamAdmin a(f.sdk.get());
    iam::IamAdmin b(std::move(a));
    (void)b.oauth2();
}
