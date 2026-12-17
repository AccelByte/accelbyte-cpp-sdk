// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Login idempotency contract: held-token shortcut per identity, one flight per identity key,
// serialization across identities, force, failure, logout.

// project
#include "TestSdkFactory.h"

// wrappers
#include <accelbyte/wrappers/iam/Iam.h>
#include <accelbyte/wrappers/iam/OAuth2Wrapper.h>

// third-party
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

// AccelByte SDK
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Time/NoOpServerTimeClock.h>

// STL
#include <atomic>
#include <chrono>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace testing;

namespace {

using LoginFuture = std::future<Expected<TokenData, Error>>;

// Real credential manager (the held token must live there), mocked HTTP: every grant is counted.
// Users are "alice" and "bob"; the access token names the user and the grant number.
struct LoginIdempotencyTest : ::testing::Test {
    MockHttpClient*                    http{nullptr};
    std::atomic<int>                   grants{0};
    std::atomic<int>                   expires_in{3600};
    std::function<void(std::string const&)> gate{};      // runs inside the grant, may block
    std::function<bool(std::string const&)> fail_for{};  // true = answer 401
    std::mutex                         events_mutex{};
    std::vector<std::string>           events{};
    std::vector<std::string>           revoked{};        // bodies of revoke requests, guarded by events_mutex
    std::unique_ptr<AccelByteInstance> sdk{};            // last: destroyed first

    void SetUp() override
    {
        auto client = std::make_unique<MockHttpClient>();
        http = client.get();
        EXPECT_CALL(*http, send(_)).WillRepeatedly([this](HttpRequest const& req) -> HttpResult {
            return handle(req);
        });
        SdkOptions options;
        options.http_retry_max = 0;
        sdk = AccelByteConfig{}
            .with_base_url("https://test.accelbyte.io")
            .with_client_id("cid")
            .with_client_secret("csec")
            .with_namespace("ns")
            .with_options(options)
            .with_http_client(std::move(client))
            .with_server_time_clock(std::make_unique<NoOpServerTimeClock>())
            .build();
    }

    auto handle(HttpRequest const& req) -> HttpResult
    {
        if (req.url.find("/oauth/revoke") != std::string::npos) {
            std::lock_guard<std::mutex> lock{events_mutex};
            revoked.push_back(req.body);
            return HttpResponse{ 200, {}, "" };
        }
        if (req.url.find("/oauth/token") == std::string::npos) {
            return HttpResponse{ 200, {}, "" };   // logout and anything else
        }
        std::string const user = req.body.find("alice") != std::string::npos ? "alice" : "bob";
        int const number = ++grants;
        record("start:" + user);
        if (gate) {
            gate(user);
        }
        bool const fail = fail_for && fail_for(user);
        record("end:" + user);
        if (fail) {
            return HttpResponse{ 401, {}, R"({"errorCode":20006,"errorMessage":"Unauthorized"})" };
        }
        return HttpResponse{ 200, {}, nlohmann::json{
            {"access_token",  "tok-" + user + "-" + std::to_string(number)},
            {"refresh_token", "refresh-" + user},
            {"expires_in",    expires_in.load()},
            {"token_type",    "Bearer"},
            {"user_id",       "uid-" + user},
            {"namespace",     "ns"},
            {"scope",         "account"},
            {"permissions",   nlohmann::json::array()}
        }.dump() };
    }

    auto record(std::string const& event) -> void
    {
        std::lock_guard<std::mutex> lock{events_mutex};
        events.push_back(event);
    }

    auto revoked_list() -> std::vector<std::string>
    {
        std::lock_guard<std::mutex> lock{events_mutex};
        return revoked;
    }

    auto event_list() -> std::vector<std::string>
    {
        std::lock_guard<std::mutex> lock{events_mutex};
        return events;
    }

    // The wrapper is a temporary per oauth2() call; opaque test tokens need JWT validation off.
    auto oauth2() -> wrappers::OAuth2Wrapper
    {
        auto wrapper = sdk->get<wrappers::Iam>().oauth2();
        wrapper.set_jwt_validation(false);
        return wrapper;
    }

    auto login(std::string const& user, bool force = false) -> LoginFuture
    {
        return oauth2().login_with_password(user, "pw", wrappers::LoginOptions{force});
    }

    auto held_access_token() -> std::string
    {
        auto token = sdk->get_credentials()->get_current_token();
        return token.has_value() ? token->access_token : std::string{};
    }

    auto wait_for_grants(int count) -> bool
    {
        for (int i = 0; i < 500; ++i) {
            if (grants.load() >= count) {
                return true;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        return false;
    }

    static auto let_others_arrive() -> void
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
};

} // namespace

// (a) second same-identity login while the token is valid: no grant, same token.
TEST_F(LoginIdempotencyTest, SameIdentityWhileTokenValid_ReturnsHeldTokenWithoutGrant)
{
    auto first = login("alice").get();
    ASSERT_TRUE(first.has_value());
    auto second = login("alice").get();
    ASSERT_TRUE(second.has_value());

    EXPECT_EQ(grants.load(), 1);
    EXPECT_EQ(second.value().access_token, first.value().access_token);
}

// (b) force skips the shortcut.
TEST_F(LoginIdempotencyTest, Force_GrantsAgain)
{
    auto first = login("alice").get();
    ASSERT_TRUE(first.has_value());
    auto forced = login("alice", true).get();
    ASSERT_TRUE(forced.has_value());

    EXPECT_EQ(grants.load(), 2);
    EXPECT_NE(forced.value().access_token, first.value().access_token);
}

// (c) another identity never gets the held token; the snapshot follows the last login.
TEST_F(LoginIdempotencyTest, DifferentIdentity_GrantsAndReplacesSnapshot)
{
    auto alice = login("alice").get();
    ASSERT_TRUE(alice.has_value());
    auto bob = login("bob").get();
    ASSERT_TRUE(bob.has_value());

    EXPECT_EQ(grants.load(), 2);
    EXPECT_NE(bob.value().access_token, alice.value().access_token);
    EXPECT_EQ(held_access_token(), bob.value().access_token);

    // bob is the held identity now: no grant.
    auto bob_again = login("bob").get();
    ASSERT_TRUE(bob_again.has_value());
    EXPECT_EQ(grants.load(), 2);
    EXPECT_EQ(bob_again.value().access_token, bob.value().access_token);

    // alice is no longer held: grants again.
    auto alice_again = login("alice").get();
    ASSERT_TRUE(alice_again.has_value());
    EXPECT_EQ(grants.load(), 3);
    EXPECT_NE(alice_again.value().access_token, alice.value().access_token);
}

// (d) concurrent same-key logins join one flight.
TEST_F(LoginIdempotencyTest, ConcurrentSameKey_OneGrantSameToken)
{
    std::promise<void> release;
    auto released = release.get_future().share();
    gate = [released](std::string const&) { released.wait(); };

    std::vector<LoginFuture> logins;
    for (int i = 0; i < 10; ++i) {
        logins.push_back(login("alice"));
    }
    EXPECT_TRUE(wait_for_grants(1));
    let_others_arrive();
    release.set_value();

    std::vector<std::string> tokens;
    for (auto& pending : logins) {
        auto result = pending.get();
        EXPECT_TRUE(result.has_value());
        if (result.has_value()) {
            tokens.push_back(result.value().access_token);
        }
    }
    EXPECT_EQ(grants.load(), 1);
    ASSERT_EQ(tokens.size(), 10U);
    for (auto const& token : tokens) {
        EXPECT_EQ(token, tokens.front());
    }
}

// (e) different keys do not join: the second grant starts after the first completes.
TEST_F(LoginIdempotencyTest, ConcurrentDifferentKeys_Serialized)
{
    std::promise<void> release;
    auto released = release.get_future().share();
    gate = [released](std::string const& user) {
        if (user == "alice") {
            released.wait();
        }
    };

    auto alice = login("alice");
    EXPECT_TRUE(wait_for_grants(1));
    auto bob = login("bob");
    let_others_arrive();
    EXPECT_EQ(grants.load(), 1);   // bob waits, it has not started a grant
    release.set_value();

    auto alice_result = alice.get();
    auto bob_result   = bob.get();
    ASSERT_TRUE(alice_result.has_value());
    ASSERT_TRUE(bob_result.has_value());

    EXPECT_EQ(grants.load(), 2);
    EXPECT_EQ(event_list(), (std::vector<std::string>{"start:alice", "end:alice", "start:bob", "end:bob"}));
    EXPECT_EQ(held_access_token(), bob_result.value().access_token);

    // The snapshot is bob's: bob again needs no grant.
    ASSERT_TRUE(login("bob").get().has_value());
    EXPECT_EQ(grants.load(), 2);
}

// (f) a token within 30 s of expiry is not reused.
TEST_F(LoginIdempotencyTest, TokenNearExpiry_GrantsAgain)
{
    expires_in = 20;
    ASSERT_TRUE(login("alice").get().has_value());
    ASSERT_TRUE(login("alice").get().has_value());

    EXPECT_EQ(grants.load(), 2);
}

// (g) a failed login frees the slot and the error reaches the caller unchanged.
TEST_F(LoginIdempotencyTest, FailedLogin_ReleasesTheSlot)
{
    std::atomic<bool> fail_next{true};
    fail_for = [&fail_next](std::string const&) { return fail_next.exchange(false); };

    auto failed = login("alice").get();
    ASSERT_TRUE(failed.has_error());
    EXPECT_EQ(failed.error().status_code, 401);

    auto next = login("alice").get();
    ASSERT_TRUE(next.has_value());
    EXPECT_EQ(grants.load(), 2);
}

// (h) logout while a login is in flight: the login ends with the session-ended error, nothing is stored.
TEST_F(LoginIdempotencyTest, LogoutDuringLogin_EndsLoginAndStoresNothing)
{
    std::promise<void> release;
    auto released = release.get_future().share();
    gate = [released](std::string const&) { released.wait(); };

    auto pending = login("alice");
    EXPECT_TRUE(wait_for_grants(1));
    auto logout = oauth2().logout();   // ends the session before it returns
    release.set_value();

    auto result = pending.get();
    EXPECT_TRUE(logout.get().has_value());
    ASSERT_TRUE(result.has_error());
    EXPECT_EQ(result.error().message, "session ended by logout");
    EXPECT_EQ(result.error().kind, ErrorKind::Cancelled);
    EXPECT_FALSE(sdk->get_credentials()->get_current_token().has_value());

    // The discarded login's refresh token was revoked (logout itself sends no revoke).
    auto const revokes = revoked_list();
    ASSERT_EQ(revokes.size(), 1U);
    EXPECT_NE(revokes.front().find("refresh-alice"), std::string::npos);
}

// (h2) a refresh grant that finishes after logout is discarded: no on_success, its refresh token is revoked.
TEST_F(LoginIdempotencyTest, RefreshFinishingAfterLogout_RevokesAndDoesNotStore)
{
    ASSERT_TRUE(login("alice").get().has_value());
    auto refresh = wrappers::OAuth2Wrapper::make_refresh_fn(sdk.get());   // epoch captured here

    std::promise<void> release;
    auto released = release.get_future().share();
    gate = [released](std::string const&) { released.wait(); };

    std::atomic<bool> succeeded{false};
    std::atomic<bool> failed{false};
    int const grants_before = grants.load();
    std::thread refresher([&]() {
        refresh(
            "refresh-alice",
            [&](TokenData const&) { succeeded = true; },
            [&](std::string const&) { failed = true; });
    });
    EXPECT_TRUE(wait_for_grants(grants_before + 1));
    ASSERT_TRUE(oauth2().logout().get().has_value());
    release.set_value();
    refresher.join();

    EXPECT_FALSE(succeeded.load());
    EXPECT_TRUE(failed.load());
    auto const revokes = revoked_list();
    // logout revokes the held refresh + access token, then the discarded refresh grant revokes its own.
    ASSERT_EQ(revokes.size(), 3U);
    EXPECT_NE(revokes.back().find("refresh-alice"), std::string::npos);
    EXPECT_FALSE(sdk->get_credentials()->get_current_token().has_value());
}

// (i) after logout the next login grants again, even for the same identity.
TEST_F(LoginIdempotencyTest, LoginAfterLogout_GrantsAgain)
{
    auto first = login("alice").get();
    ASSERT_TRUE(first.has_value());
    ASSERT_TRUE(oauth2().logout().get().has_value());

    auto second = login("alice").get();
    ASSERT_TRUE(second.has_value());

    EXPECT_EQ(grants.load(), 2);
    EXPECT_NE(second.value().access_token, first.value().access_token);
}
