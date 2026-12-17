// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// wrapper_login: the IAM wrapper (accelbyte::wrappers::Iam) and its oauth2() login calls.
//
// The generated IAM service gives raw access to every endpoint. The wrapper is the easy path on top of
// it: it sends the right grant, stores the token in the SDK's credential manager, wires the automatic
// token refresh, handles the login queue and clears everything on logout. This program walks through:
//
//   1. login_client_credentials   a backend identity (confidential client id + secret)
//   2. login_with_password        a user account (only when admin_username / admin_password are set)
//   3. login_with_refresh_token   trade the refresh token for a fresh token pair
//   4. reading the returned TokenData: user_id, expires_in, bans (with end_date)
//   5. logout                     revoke the session on the server and clear the local token
//
// Setup: copy examples/config.example.json to config.json and fill it in (config.json is git-ignored,
// never commit it). Run from the folder that holds config.json, or pass its path as the first argument,
// or set ACCELBYTE_EXAMPLE_CONFIG. Needs: base_url, namespace, admin_client_id, admin_client_secret and,
// for steps 2 and 3, client_id plus admin_username / admin_password.
//
// Tokens are secrets: this program never prints them.

#include "ExampleConfig.h"
#include "ExampleUser.h"

#include <accelbyte/SDK/Types/TokenData.h>
#include <accelbyte/wrappers/iam/Iam.h>

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <string>

using namespace accelbyte;
using accelbyte::examples::ExampleConfig;

// Step 4: what a login returns. TokenData also carries access_token / refresh_token, which stay unprinted.
static auto print_token_summary(char const* label, TokenData const& token) -> void
{
    std::printf("  %s\n", label);
    // user_id is empty for a client-credentials token (no user behind it).
    std::printf("    user_id          : %s\n", token.user_id.empty() ? "(none: client token)" : token.user_id.c_str());
    std::printf("    namespace        : %s\n", token.namespace_.empty() ? "(unknown)" : token.namespace_.c_str());
    std::printf("    token_type       : %s\n", token.token_type.c_str());
    // expires_in: seconds the access token lives, counted from issued_at (epoch seconds).
    std::printf("    expires_in       : %lld seconds\n", static_cast<long long>(token.expires_in));
    std::printf("    has refresh token: %s\n", token.refresh_token.empty() ? "no" : "yes");

    // bans: the bans the access token carries. end_date is epoch seconds; empty means permanent.
    if (token.bans.empty()) {
        std::printf("    bans             : none\n");
        return;
    }
    auto const now = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    for (auto const& ban : token.bans) {
        if (ban.end_date.has_value()) {
            std::printf("    ban              : %s (enabled=%s, ends at epoch %lld, in %lld seconds)\n",
                ban.ban.c_str(), ban.enabled ? "true" : "false",
                static_cast<long long>(ban.end_date.value()),
                static_cast<long long>(ban.end_date.value() - now));
        } else {
            std::printf("    ban              : %s (enabled=%s, permanent)\n",
                ban.ban.c_str(), ban.enabled ? "true" : "false");
        }
    }
}

auto main(int argc, char** argv) -> int
{
    // Step 0: read the config. Prints what is wrong and returns nullopt when it cannot be used.
    auto const cfg = ExampleConfig::load(argc, argv);
    if (!cfg.has_value()) {
        return 1;
    }

    // Step 1: client credentials login.
    //
    // One AccelByteInstance = one identity. This one uses the confidential admin client, as a backend
    // service would. sdk->get<wrappers::Iam>() is the wrapper; oauth2() hands out the login calls.
    // Every login returns a std::future<Expected<TokenData, Error>>: .get() waits for it, then check
    // has_value() before reading value() or error(). The wrapper has already stored the token in the
    // SDK, so later service calls on this instance are authorized without any extra code.
    auto admin_sdk = examples::make_instance(cfg.value(), cfg->admin_client_id, cfg->admin_client_secret);

    std::printf("1. login_client_credentials as the admin client\n");
    auto admin_login = admin_sdk->get<wrappers::Iam>().oauth2().login_client_credentials().get();
    if (!admin_login.has_value()) {
        examples::print_error("login_client_credentials", admin_login.error());
        return 1;
    }
    print_token_summary("client token", admin_login.value());

    // Logins are idempotent: a second call with the same identity returns the held token without a new
    // grant. LoginOptions{true} (force) skips that shortcut and always asks the server.

    if (cfg->admin_username.empty() || cfg->admin_password.empty()) {
        std::printf("\nadmin_username / admin_password are empty in the config: skipping the password and\n"
                    "refresh token logins. Set them to a real user account to see steps 2 and 3.\n");
    } else {
        // Step 2: password login.
        //
        // A player's instance is built with the public client id the game ships with (a secret only if
        // that client is confidential). login_with_password(email, password) sends the password grant;
        // if the environment has a login queue the wrapper waits its turn (see set_on_queue_update).
        auto user_sdk = examples::make_instance(cfg.value(), cfg->client_id, cfg->client_secret);
        auto user_iam = user_sdk->get<wrappers::Iam>().oauth2();

        std::printf("\n2. login_with_password as the configured user\n");
        auto user_login = user_iam.login_with_password(cfg->admin_username, cfg->admin_password).get();
        if (!user_login.has_value()) {
            examples::print_error("login_with_password", user_login.error());
            return 1;
        }
        print_token_summary("user token", user_login.value());

        // Step 3: refresh token login.
        //
        // The wrapper already refreshes the token on its own in the background. This call is the
        // explicit form, for example with a refresh token your game saved from an earlier session.
        // force=true makes it ask the server even though a token is already held.
        std::printf("\n3. login_with_refresh_token with the refresh token from step 2\n");
        if (user_login.value().refresh_token.empty()) {
            std::printf("  the login returned no refresh token: skipped\n");
        } else {
            auto refreshed = user_iam.login_with_refresh_token(
                user_login.value().refresh_token, wrappers::LoginOptions{true}).get();
            if (!refreshed.has_value()) {
                examples::print_error("login_with_refresh_token", refreshed.error());
                return 1;
            }
            print_token_summary("refreshed token", refreshed.value());
        }

        // Step 5 (user): logout revokes the session on the server and clears the local token. It
        // always clears locally, even when the server call fails.
        std::printf("\n5. logout the user\n");
        auto logout = user_iam.logout().get();
        if (!logout.has_value()) {
            examples::print_error("logout", logout.error());
        }
        std::printf("  local token cleared: %s\n",
            user_sdk->get_credentials()->get_valid_token().empty() ? "yes" : "no");
    }

    // Step 5 (admin): same for the client session.
    std::printf("\n5. logout the admin client\n");
    auto admin_logout = admin_sdk->get<wrappers::Iam>().oauth2().logout().get();
    if (!admin_logout.has_value()) {
        examples::print_error("logout", admin_logout.error());
    }
    std::printf("  local token cleared: %s\n",
        admin_sdk->get_credentials()->get_valid_token().empty() ? "yes" : "no");

    std::printf("\ndone\n");
    return 0;
}
