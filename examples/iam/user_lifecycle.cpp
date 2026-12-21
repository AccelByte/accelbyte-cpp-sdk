// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// user_lifecycle: a complete user round trip against a live AGS environment.
//
//   1. the admin client logs in (client credentials, wrapper)
//   2. the admin creates a throw-away test user (generated IAM service)
//   3. the user logs in with email and password (wrapper)
//   4. the user fetches its own account data (generated IAM service)
//   5. the user logs out (wrapper)
//   6. the admin deletes the test user: always, also when a step above failed
//
// It shows how the wrapper (login, token storage, logout) and the generated service (any endpoint)
// work together on one AccelByteInstance.
//
// Setup: copy examples/config.example.json to config.json and fill it in (config.json is git-ignored,
// never commit it). Run from the folder that holds config.json, or pass its path as the first argument,
// or set ACCELBYTE_EXAMPLE_CONFIG. Needs: base_url, namespace, client_id, admin_client_id and
// admin_client_secret. The admin client must be allowed to create and delete users.
//
// Tokens are secrets: this program never prints them.

#include "ExampleConfig.h"
#include "ExampleUser.h"

#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <accelbyte/services/Iam/Iam.h>
#include <accelbyte/wrappers/iam/Iam.h>

#include <cstdio>
#include <memory>
#include <string>

using namespace accelbyte;
using accelbyte::examples::ExampleConfig;

// Steps 1 to 5. Returns true when all of them worked. The created user id is handed back through
// `created_user_id` the moment it exists, so main() can delete it whatever happens afterwards.
static auto run_steps(
    ExampleConfig const& cfg,
    AccelByteInstance& admin_sdk,
    AccelByteInstance& user_sdk,
    std::string const& run_id,
    std::string& created_user_id) -> bool
{
    // Step 1: admin login. The wrapper stores the token in admin_sdk, so the admin calls below are
    // authorized automatically.
    std::printf("1. admin login (client credentials)\n");
    auto admin_login = admin_sdk.get<wrappers::Iam>().oauth2().login_client_credentials().get();
    if (!admin_login.has_value()) {
        examples::print_error("admin login", admin_login.error());
        return false;
    }
    std::printf("   logged in, token valid for %lld seconds\n",
        static_cast<long long>(admin_login.value().expires_in));

    // Step 2: create the test user with the generated IAM service. The path reads
    // sdk.get<iam::Iam>().<group>().<operation>(request). Every call returns a std::future of an
    // Expected: check has_value() before using value().
    std::printf("2. create a test user\n");
    iam::models::AccountCreateUserRequest body;
    body.auth_type         = "EMAILPASSWD";
    body.code              = "";
    body.country           = "ID";
    body.display_name      = std::string{"SDK Example "} + run_id;
    body.email_address     = examples::example_user_email(run_id);
    body.password          = examples::k_example_user_password;
    body.reach_minimum_age = true;

    auto created = admin_sdk.get<iam::Iam>().users().create(iam::UsersCreateRequest(body)).get();
    if (!created.has_value()) {
        examples::print_error("create user", created.error());
        return false;
    }
    created_user_id = created.value().user_id;
    std::printf("   created user %s\n", created_user_id.c_str());

    // Step 3: the user logs in. user_sdk is a second instance built with the public client id: one
    // instance, one identity. login_with_password sends the password grant and stores the token.
    std::printf("3. user login (password)\n");
    auto user_login = user_sdk.get<wrappers::Iam>().oauth2()
        .login_with_password(examples::example_user_email(run_id), examples::k_example_user_password).get();
    if (!user_login.has_value()) {
        examples::print_error("user login", user_login.error());
        return false;
    }
    std::printf("   logged in as %s\n", user_login.value().user_id.c_str());

    // Step 4: the user reads its own account. No token handling here: the stored bearer token is sent
    // for us.
    std::printf("4. user fetches own account data\n");
    auto me = user_sdk.get<iam::Iam>().users().get_my(iam::UsersGetMyRequest{}).get();
    if (!me.has_value()) {
        examples::print_error("get my account", me.error());
        return false;
    }
    if (me.value().user_id != created_user_id) {
        std::fprintf(stderr, "get my account returned user %s, expected %s\n",
            me.value().user_id.c_str(), created_user_id.c_str());
        return false;
    }
    std::printf("   own account is user %s (%s)\n",
        me.value().user_id.c_str(), me.value().display_name.c_str());

    // Step 5: logout revokes the session on the server and clears the local token.
    std::printf("5. user logout\n");
    auto logout = user_sdk.get<wrappers::Iam>().oauth2().logout().get();
    if (!logout.has_value()) {
        examples::print_error("user logout", logout.error());
        return false;
    }
    std::printf("   local token cleared: %s\n",
        user_sdk.get_credentials()->get_valid_token().empty() ? "yes" : "no");
    return true;
}

auto main(int argc, char** argv) -> int
{
    auto const cfg = ExampleConfig::load(argc, argv);
    if (!cfg.has_value()) {
        return 1;
    }

    auto admin_sdk = examples::make_instance(cfg.value(), cfg->admin_client_id, cfg->admin_client_secret);
    auto user_sdk  = examples::make_instance(cfg.value(), cfg->client_id, cfg->client_secret);
    auto const run_id = examples::make_run_id();

    std::string created_user_id;
    bool const ok = run_steps(cfg.value(), *admin_sdk, *user_sdk, run_id, created_user_id);

    // Step 6: clean-up, unconditionally. created_user_id is empty when the user was never created.
    // delete_example_user logs the admin in again if its token is gone, then calls
    // sdk.get<iam::Iam>().admin().users().delete_(...).
    std::printf("6. delete the test user\n");
    if (created_user_id.empty()) {
        std::printf("   nothing to delete\n");
    } else {
        examples::delete_example_user(*admin_sdk, created_user_id);
    }

    std::printf(ok ? "\ndone\n" : "\nfailed\n");
    return ok ? 0 : 1;
}
