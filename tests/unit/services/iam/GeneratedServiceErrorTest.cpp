// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// project
#include "TestSdkFactory.h"

// AccelByte SDK — services
#include <accelbyte/services/Iam/Iam.h>

// third-party
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace testing;

// Errors from generated services carry the request method (so is_retryable() works)
// and a malformed 2xx body is a ParseError, never an exception.

struct GeneratedServiceErrorTest : ::testing::Test {
    TestSdkFixture f;
    void SetUp() override { f = make_test_sdk(); }
};

TEST_F(GeneratedServiceErrorTest, Get503IsRetryable)
{
    EXPECT_CALL(*f.http, send(_)).WillRepeatedly([](HttpRequest const&) -> HttpResult {
        return HttpResponse{ 503, {}, R"({"errorMessage":"down"})" };
    });
    auto r = f.sdk->get<iam::Iam>().countries().list(iam::CountriesListRequest{}).get();
    ASSERT_FALSE(r.has_value());
    EXPECT_EQ(r.error().kind, ErrorKind::ServerError);
    EXPECT_EQ(r.error().method, "GET");
    EXPECT_TRUE(r.error().is_retryable());
}

TEST_F(GeneratedServiceErrorTest, MalformedBodyIsParseError)
{
    EXPECT_CALL(*f.http, send(_)).WillOnce([](HttpRequest const&) -> HttpResult {
        return HttpResponse{ 200, {}, "<html>not json</html>" };
    });
    auto r = f.sdk->get<iam::Iam>().countries().list(iam::CountriesListRequest{}).get();
    ASSERT_FALSE(r.has_value());
    EXPECT_EQ(r.error().kind, ErrorKind::ParseError);
    EXPECT_FALSE(r.error().is_retryable());
}
