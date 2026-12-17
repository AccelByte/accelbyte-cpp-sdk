// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <MockHttpClient.h>
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>

using namespace accelbyte;
using namespace accelbyte::tests;

TEST(AccelByteConfig, BuildWithAllFieldsSucceeds) {
    auto sdk = AccelByteConfig{}
        .with_base_url("https://example.io")
        .with_client_id("cid")
        .with_client_secret("csec")
        .with_namespace("ns")
        .with_publisher_namespace("pub-ns")
        .with_redirect_uri("https://example.io/cb")
        .with_sdk_version("0.1.0")
        .with_game_client_version("1.2.3")
        .build();
    ASSERT_NE(sdk, nullptr);
}

TEST(AccelByteConfig, BuildWithNoHttpClientCreatesDefaultHttpClient) {
    auto sdk = AccelByteConfig{}
        .with_base_url("https://example.io")
        .with_client_id("cid")
        .with_client_secret("csec")
        .with_namespace("ns")
        .build();
    ASSERT_NE(sdk, nullptr);
    EXPECT_NE(sdk->get_http_client(), nullptr);
}

TEST(AccelByteConfig, BuildWithMockHttpClientUsesMock) {
    auto mock = std::make_unique<MockHttpClient>();
    MockHttpClient* mock_raw = mock.get();

    auto sdk = AccelByteConfig{}
        .with_base_url("https://example.io")
        .with_client_id("cid")
        .with_client_secret("csec")
        .with_namespace("ns")
        .with_http_client(std::move(mock))
        .build();

    ASSERT_NE(sdk, nullptr);
    // The injected transport sits behind the HTTP pipeline.
    ASSERT_NE(sdk->get_http_pipeline(), nullptr);
    EXPECT_EQ(sdk->get_http_pipeline()->transport(), mock_raw);
}

TEST(AccelByteConfig, BuildWithNoCredentialManagerCreatesDefault) {
    auto sdk = AccelByteConfig{}
        .with_base_url("https://example.io")
        .with_client_id("cid")
        .with_client_secret("csec")
        .with_namespace("ns")
        .build();
    ASSERT_NE(sdk, nullptr);
    EXPECT_NE(sdk->get_credentials(), nullptr);
}
