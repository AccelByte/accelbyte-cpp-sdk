// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/Auth/DefaultCredentialManager.h>
#include <accelbyte/SDK/Types/TokenData.h>
#include <chrono>
#include <future>
#include <stdexcept>
#include <string>
#include <thread>
#include <tuple>
#include <vector>

using namespace accelbyte;
using namespace std::chrono;

static auto now_epoch_seconds() -> int64_t
{
    return duration_cast<seconds>(system_clock::now().time_since_epoch()).count();
}

static auto make_token(std::string const& access, int expires_in = 3600) -> TokenData
{
    TokenData t{};
    t.access_token  = access;
    t.refresh_token = "refresh-" + access;
    t.expires_in    = expires_in;
    t.issued_at     = now_epoch_seconds();
    return t;
}

TEST(DefaultCredentialManager, StoreAndRetrieveToken) {
    DefaultCredentialManager mgr;
    mgr.store_token(make_token("access-abc"));
    EXPECT_EQ(mgr.get_valid_token(), "access-abc");
}

TEST(DefaultCredentialManager, ClearTokenMakesGetValidTokenReturnEmpty) {
    DefaultCredentialManager mgr;
    mgr.store_token(make_token("access-abc"));
    mgr.clear_token();
    EXPECT_EQ(mgr.get_valid_token(), "");
}

TEST(DefaultCredentialManager, ThrowingListenerDoesNotBreakOthers) {
    DefaultCredentialManager mgr;
    int calls = 0;
    mgr.add_token_listener("a-throws", [](TokenData const*) { throw std::runtime_error("boom"); });
    mgr.add_token_listener("b-ok", [&](TokenData const*) { ++calls; });
    mgr.add_token_listener("c-throws", [](TokenData const*) { throw 1; });
    EXPECT_NO_THROW(mgr.store_token(make_token("access-t")));
    EXPECT_EQ(calls, 1);
}

TEST(DefaultCredentialManager, ListenerNotifiedOnStoreToken) {
    DefaultCredentialManager mgr;
    std::string received_token;
    mgr.add_token_listener("listener-1", [&](TokenData const* t) {
        ASSERT_NE(t, nullptr);
        received_token = t->access_token;
    });
    mgr.store_token(make_token("access-xyz"));
    EXPECT_EQ(received_token, "access-xyz");
}

// A listener gets a non-null pointer to the stored token on store_token.
TEST(DefaultCredentialManager, ListenerSeesNonNullTokenOnStore) {
    DefaultCredentialManager mgr;
    std::vector<std::string> events;
    mgr.add_token_listener("store-events", [&](TokenData const* t) {
        events.push_back(t != nullptr ? "token:" + t->access_token : std::string{"null"});
    });
    mgr.store_token(make_token("access-stored"));
    ASSERT_EQ(events.size(), 1U);
    EXPECT_EQ(events[0], "token:access-stored");
}

// Logout: clear_token notifies every listener with nullptr, after the token is gone.
TEST(DefaultCredentialManager, ListenerSeesNullOnClear) {
    DefaultCredentialManager mgr;
    std::vector<std::string> events;
    mgr.add_token_listener("clear-events", [&](TokenData const* t) {
        events.push_back(t != nullptr ? "token:" + t->access_token : std::string{"null"});
    });
    mgr.store_token(make_token("access-before-clear"));
    mgr.clear_token();
    ASSERT_EQ(events.size(), 2U);
    EXPECT_EQ(events[0], "token:access-before-clear");
    EXPECT_EQ(events[1], "null");
    EXPECT_EQ(mgr.get_valid_token(), "");
}

// A listener removed before clear_token is not called with nullptr.
TEST(DefaultCredentialManager, RemovedListenerNotNotifiedOnClear) {
    DefaultCredentialManager mgr;
    int call_count = 0;
    mgr.add_token_listener("gone", [&](TokenData const*) { ++call_count; });
    mgr.remove_token_listener("gone");
    mgr.clear_token();
    EXPECT_EQ(call_count, 0);
}

TEST(DefaultCredentialManager, RemovedListenerNotNotified) {
    DefaultCredentialManager mgr;
    int call_count = 0;
    mgr.add_token_listener("l1", [&](TokenData const*) { ++call_count; });
    mgr.remove_token_listener("l1");
    mgr.store_token(make_token("access-123"));
    EXPECT_EQ(call_count, 0);
}

TEST(DefaultCredentialManager, RefreshFnCalledWhenTokenExpired) {
    DefaultCredentialManager mgr;
    bool refresh_called = false;
    TokenData expired    = make_token("old-token", 0);
    expired.issued_at    = now_epoch_seconds() - 3601;
    mgr.store_token(expired);
    mgr.set_refresh_fn([&](std::string const&, auto on_success, auto) {
        refresh_called = true;
        on_success(make_token("new-token", 3600));
    });
    std::ignore = mgr.get_valid_token();
    std::this_thread::sleep_for(milliseconds{50});
    EXPECT_TRUE(refresh_called);
}

// Regression: stopping the refresh thread right after it started must not hang. The stop flag has to be set under
// the mutex the refresh thread waits with, otherwise the notify can be lost and join() blocks for the sleep length.
TEST(DefaultCredentialManager, RestartingTheRefreshTimerNeverHangs) {
    auto done = std::async(std::launch::async, [] {
        for (int i = 0; i < 3000; ++i) {
            DefaultCredentialManager mgr;
            mgr.store_token(make_token("a"));
            mgr.store_token(make_token("b"));   // restarts the timer: stop + join + start
            mgr.clear_token();
        }
    });
    ASSERT_EQ(done.wait_for(seconds(60)), std::future_status::ready) << "refresh timer stop/start deadlocked";
}
