// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// ChatWsService WebSocket URL with the service_urls override (Settings-Spec section 4), through a real
// AccelByteInstance and its HTTP pipeline. The URL is read from the connection's connect() call.

#include "MockWebSocketConnection.h"

#include <accelbyte/services/Chat/chat_ws_service.h>

#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <MockHttpClient.h>
#include <gtest/gtest.h>

#include <chrono>
#include <memory>
#include <string>

using namespace accelbyte;
using namespace accelbyte::chat;
using namespace accelbyte::tests;

namespace {

auto connect_url(std::string const& base_url, std::map<std::string, std::string> const& service_urls) -> std::string {
    SdkOptions options;
    options.service_urls = service_urls;
    auto sdk = AccelByteConfig{}
        .with_base_url(base_url).with_client_id("i").with_client_secret("s")
        .with_options(options)
        .with_http_client(std::make_unique<MockHttpClient>())
        .build();

    TokenData token{};
    token.access_token  = "a";
    token.refresh_token = "r";
    token.expires_in    = 3600;
    token.issued_at     = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    sdk->get_credentials()->store_token(token);

    MockWebSocketConnection ws{};
    ChatWsService           chat{ws, sdk.get()};
    chat.connect();
    return ws.last_connect_url;
}

} // namespace

TEST(ChatWsServiceUrl, NoOverrideUsesBaseUrlWithWssScheme) {
    EXPECT_EQ(connect_url("https://x.io/", {}), "wss://x.io/chat/");
}

TEST(ChatWsServiceUrl, HttpsOverrideBecomesWss) {
    EXPECT_EQ(connect_url("https://x.io", {{"chat", "https://chat.internal/"}}), "wss://chat.internal/");
}

TEST(ChatWsServiceUrl, WssOverrideKeptAsGiven) {
    EXPECT_EQ(connect_url("https://x.io", {{"chat", "wss://chat.internal/chat-v2/"}}), "wss://chat.internal/chat-v2/");
}

TEST(ChatWsServiceUrl, OtherServiceOverrideDoesNotApply) {
    EXPECT_EQ(connect_url("https://x.io", {{"lobby", "https://l.internal"}}), "wss://x.io/chat/");
}
