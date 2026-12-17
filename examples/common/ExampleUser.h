// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Helpers for the examples that need a throw-away player: create one as admin, delete it afterwards.
// The IAM calls are spelled out step by step in iam/user_lifecycle.cpp; this header only packs them
// so the other examples can stay short.

#ifndef ACCELBYTE_EXAMPLES_COMMON_EXAMPLEUSER_H_
#define ACCELBYTE_EXAMPLES_COMMON_EXAMPLEUSER_H_

#include "ExampleConfig.h"

#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <accelbyte/services/Iam/Iam.h>
#include <accelbyte/wrappers/iam/Iam.h>

#include <chrono>
#include <cstdio>
#include <memory>
#include <string>

namespace accelbyte::examples {

// Email and display names carry this prefix, so stray accounts can be found in the admin portal.
inline constexpr char const* k_example_user_prefix = "sdkexample_";
inline constexpr char const* k_example_user_password = "TestPassword1!";   // test value for a throw-away account

[[nodiscard]] inline auto make_run_id() -> std::string
{
    auto const now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return std::to_string(now);
}

// An SDK instance for one identity. Pass an empty secret for a public client.
[[nodiscard]] inline auto make_instance(
    ExampleConfig const& cfg,
    std::string const& client_id,
    std::string const& client_secret) -> std::unique_ptr<AccelByteInstance>
{
    return AccelByteInstance::init()
        .with_base_url(cfg.base_url)
        .with_client_id(client_id)
        .with_client_secret(client_secret)
        .with_namespace(cfg.namespace_)
        .build();
}

// Prints an error without its body (a body can echo request data).
inline auto print_error(char const* what, Error const& error) -> void
{
    std::fprintf(stderr, "%s failed: %s (http %d, ags code '%s')\n",
        what, error.message.c_str(), error.status_code, error.ags_code.c_str());
}

[[nodiscard]] inline auto example_user_email(std::string const& run_id) -> std::string
{
    return std::string{k_example_user_prefix} + run_id + "@example.com";
}

// Creates a test user as admin (the admin instance must be logged in). Returns the new user id, or ""
// on failure (the error is printed).
[[nodiscard]] inline auto create_example_user(AccelByteInstance& admin_sdk, std::string const& run_id) -> std::string
{
    iam::models::AccountCreateUserRequest body;
    body.auth_type         = "EMAILPASSWD";
    body.code              = "";
    body.country           = "ID";
    body.display_name      = std::string{"SDK Example "} + run_id;
    body.email_address     = example_user_email(run_id);
    body.password          = k_example_user_password;
    body.reach_minimum_age = true;

    auto created = admin_sdk.get<iam::Iam>().users().create(iam::UsersCreateRequest(body)).get();
    if (!created.has_value()) {
        print_error("create user", created.error());
        return {};
    }
    return created.value().user_id;
}

// Deletes a user as admin. Best effort: meant for clean-up, so it only reports a failure. Logs the admin
// in again first when its token is gone.
inline auto delete_example_user(AccelByteInstance& admin_sdk, std::string const& user_id) -> void
{
    if (user_id.empty()) {
        return;
    }
    if (admin_sdk.get_credentials()->get_valid_token().empty()) {
        auto relogin = admin_sdk.get<wrappers::Iam>().oauth2().login_client_credentials().get();
        if (!relogin.has_value()) {
            print_error("admin re-login before clean-up", relogin.error());
            return;
        }
    }
    auto deleted = admin_sdk.get<iam::Iam>().admin().users().delete_(iam::admin::UsersDeleteRequest(user_id)).get();
    if (!deleted.has_value()) {
        print_error("delete user", deleted.error());
        return;
    }
    std::printf("Deleted the throw-away user %s.\n", user_id.c_str());
}

} // namespace accelbyte::examples

#endif // !ACCELBYTE_EXAMPLES_COMMON_EXAMPLEUSER_H_
