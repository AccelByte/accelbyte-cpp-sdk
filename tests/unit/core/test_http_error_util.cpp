// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>

using namespace accelbyte;

TEST(MakeHttpError, ParsesErrorMessageFromAgsJson) {
    auto e = make_http_error(401, R"({"errorCode":20001,"errorMessage":"unauthorized access"})");
    EXPECT_EQ(e.status_code, 401);
    EXPECT_EQ(e.message, "unauthorized access");
    EXPECT_EQ(e.body, R"({"errorCode":20001,"errorMessage":"unauthorized access"})");
}

TEST(MakeHttpError, FallsBackToStatusMessageWhenNotJson) {
    auto e = make_http_error(502, "Bad Gateway");
    EXPECT_EQ(e.status_code, 502);
    EXPECT_EQ(e.message, "HTTP 502");
    EXPECT_EQ(e.body, "Bad Gateway");
}

TEST(MakeHttpError, FallsBackToStatusMessageWhenErrorMessageMissing) {
    auto e = make_http_error(403, R"({"code":40301,"detail":"forbidden"})");
    EXPECT_EQ(e.status_code, 403);
    EXPECT_EQ(e.message, "HTTP 403");
    EXPECT_EQ(e.body, R"({"code":40301,"detail":"forbidden"})");
}

TEST(MakeHttpError, FallsBackToStatusMessageWhenErrorMessageIsNotString) {
    auto e = make_http_error(400, R"({"errorMessage":null})");
    EXPECT_EQ(e.status_code, 400);
    EXPECT_EQ(e.message, "HTTP 400");
}

TEST(MakeHttpError, HandlesEmptyBody) {
    auto e = make_http_error(404, "");
    EXPECT_EQ(e.status_code, 404);
    EXPECT_EQ(e.message, "HTTP 404");
    EXPECT_TRUE(e.body.empty());
}

TEST(MakeHttpError, BodyAlwaysPreservedEvenWhenParsed) {
    std::string raw = R"({"errorCode":10003,"errorMessage":"token expired","extra":"data"})";
    auto e = make_http_error(401, raw);
    EXPECT_EQ(e.message, "token expired");
    EXPECT_EQ(e.body, raw);
}
