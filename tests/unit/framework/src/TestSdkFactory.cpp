// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <TestSdkFactory.h>
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Time/NoOpServerTimeClock.h>
#include <optional>

namespace accelbyte::tests {

auto make_test_sdk() -> TestSdkFixture
{
    auto http_owned  = std::make_unique<MockHttpClient>();
    auto creds_owned = std::make_unique<MockCredentialManager>();

    MockHttpClient*        http_raw  = http_owned.get();
    MockCredentialManager* creds_raw = creds_owned.get();

    // Suppress "uninteresting call" warnings for methods most tests don't assert on.
    using namespace testing;
    ON_CALL(*creds_raw, get_valid_token()).WillByDefault(Return("test-token"));
    ON_CALL(*creds_raw, set_refresh_fn(_)).WillByDefault(Return());
    ON_CALL(*creds_raw, add_token_listener(_, _)).WillByDefault(Return());
    ON_CALL(*creds_raw, remove_token_listener(_)).WillByDefault(Return());
    ON_CALL(*creds_raw, load_stored_refresh_token()).WillByDefault(Return(std::nullopt));

    // One send per call: mocked 5xx responses must not be retried by the pipeline.
    accelbyte::SdkOptions options;
    options.http_retry_max = 0;

    auto sdk = accelbyte::AccelByteConfig{}
        .with_base_url("https://test.accelbyte.io")
        .with_client_id("test-client-id")
        .with_client_secret("test-client-secret")
        .with_namespace("test-namespace")
        .with_options(options)
        .with_http_client(std::move(http_owned))
        .with_credential_manager(std::move(creds_owned))
        // Keep the mock HTTP client free of the post-login server time request.
        .with_server_time_clock(std::make_unique<accelbyte::NoOpServerTimeClock>())
        .build();

    TestSdkFixture fixture;
    fixture.http  = http_raw;
    fixture.creds = creds_raw;
    fixture.sdk   = std::move(sdk);
    return fixture;
}

} // namespace accelbyte::tests
