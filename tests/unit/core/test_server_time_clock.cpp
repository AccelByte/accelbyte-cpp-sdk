// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <MockHttpClient.h>
#include <accelbyte/SDK/Interfaces/IDebugger.h>
#include <accelbyte/SDK/Interfaces/IScheduler.h>
#include <accelbyte/SDK/Time/DefaultServerTimeClock.h>

#include <chrono>
#include <functional>
#include <memory>
#include <string>
#include <vector>

using namespace accelbyte;
using namespace accelbyte::tests;
using namespace testing;

namespace {

auto const k_time_body = std::string{R"({"currentTime":"2026-11-03T10:00:00.000Z"})"};

// Warning text pinned to the spec wording (em dash as UTF-8 bytes).
auto const k_expected_warning = std::string{
    "Server time not synced \xE2\x80\x94 telemetry timestamps and TOTP will be inaccurate"};

struct RecordingDebugger : IDebugger {
    std::vector<std::string> warnings{};
    auto trace(std::string const&, std::vector<LogField> const&) -> void override {}
    auto debug(std::string const&, std::vector<LogField> const&) -> void override {}
    auto info(std::string const&, std::vector<LogField> const&) -> void override {}
    auto warn(std::string const& msg, std::vector<LogField> const&) -> void override { warnings.push_back(msg); }
    auto error(std::string const&, std::vector<LogField> const&) -> void override {}
    auto set_level(LogLevel) -> void override {}
    [[nodiscard]] auto get_level() const -> LogLevel override { return LogLevel::Info; }
};

struct FakeHandle : ISchedulerHandle {
    bool active{true};
    [[nodiscard]] auto is_active() const -> bool override { return active; }
    auto cancel() -> void override { active = false; }
};

// Records every schedule_once; the test fires ticks by hand.
struct FakeScheduler : IScheduler {
    struct Entry {
        std::chrono::milliseconds          delay{};
        std::function<void()>              tick{};
        std::shared_ptr<FakeHandle>        handle{};
    };
    std::vector<Entry> entries{};

    auto schedule(std::chrono::milliseconds, std::function<void()>) -> std::shared_ptr<ISchedulerHandle> override
    {
        return std::make_shared<FakeHandle>();
    }
    auto schedule_once(std::chrono::milliseconds delay, std::function<void()> tick)
        -> std::shared_ptr<ISchedulerHandle> override
    {
        auto handle = std::make_shared<FakeHandle>();
        entries.push_back(Entry{delay, std::move(tick), handle});
        return handle;
    }
    auto cancel(std::shared_ptr<ISchedulerHandle> handle) -> void override
    {
        if (handle) {
            handle->cancel();
        }
    }
};

} // namespace

TEST(ServerTimeClock, NowWarnsOnceWhileUnsynced)
{
    MockHttpClient http;
    RecordingDebugger debugger;
    DefaultServerTimeClock clock{http, &debugger};

    static_cast<void>(clock.now());
    static_cast<void>(clock.now());
    static_cast<void>(clock.now());

    ASSERT_EQ(debugger.warnings.size(), 1U);
    EXPECT_EQ(debugger.warnings[0], k_expected_warning);
    EXPECT_EQ(DefaultServerTimeClock::k_not_synced_warning, k_expected_warning);
}

TEST(ServerTimeClock, NoWarningWhenSynced)
{
    MockHttpClient http;
    http.respond_with(200, k_time_body);
    RecordingDebugger debugger;
    DefaultServerTimeClock clock{http, &debugger};

    ASSERT_TRUE(clock.sync("https://x.io"));
    static_cast<void>(clock.now());
    EXPECT_TRUE(debugger.warnings.empty());
}

TEST(ServerTimeClock, FailedSyncKeepsWarning)
{
    MockHttpClient http;
    http.respond_with(503, "");
    RecordingDebugger debugger;
    DefaultServerTimeClock clock{http, &debugger};

    EXPECT_FALSE(clock.sync("https://x.io"));
    static_cast<void>(clock.now());
    EXPECT_FALSE(clock.is_synced());
    EXPECT_EQ(debugger.warnings.size(), 1U);
}

TEST(ServerTimeClock, NullDebuggerIsSafe)
{
    MockHttpClient http;
    DefaultServerTimeClock clock{http};
    EXPECT_NO_THROW(clock.now());
}

TEST(ServerTimeClock, SuccessfulSyncArmsHourlyResync)
{
    MockHttpClient http;
    http.respond_with(200, k_time_body);
    FakeScheduler scheduler;
    DefaultServerTimeClock clock{http, nullptr, &scheduler};

    ASSERT_TRUE(clock.sync("https://x.io"));
    ASSERT_EQ(scheduler.entries.size(), 1U);
    EXPECT_EQ(scheduler.entries[0].delay, std::chrono::milliseconds{3600000});
    EXPECT_TRUE(scheduler.entries[0].handle->is_active());
}

TEST(ServerTimeClock, ResyncTickSyncsAgainAndRearmsAndCancelsPrevious)
{
    MockHttpClient http;
    EXPECT_CALL(http, send(_)).Times(2).WillRepeatedly([](HttpRequest const& req) -> HttpResult {
        EXPECT_EQ(req.url, "https://x.io/basic/v1/public/misc/time");
        HttpResponse resp{};
        resp.status_code = 200;
        resp.body        = k_time_body;
        return resp;
    });
    FakeScheduler scheduler;
    DefaultServerTimeClock clock{http, nullptr, &scheduler};

    ASSERT_TRUE(clock.sync("https://x.io"));
    ASSERT_EQ(scheduler.entries.size(), 1U);
    auto first_handle = scheduler.entries[0].handle;
    auto tick         = scheduler.entries[0].tick;

    tick();

    EXPECT_FALSE(first_handle->is_active());
    ASSERT_EQ(scheduler.entries.size(), 2U);
    EXPECT_TRUE(scheduler.entries[1].handle->is_active());
    EXPECT_TRUE(clock.is_synced());
}

TEST(ServerTimeClock, FailedResyncStillRearms)
{
    MockHttpClient http;
    http.respond_with(200, k_time_body);
    FakeScheduler scheduler;
    DefaultServerTimeClock clock{http, nullptr, &scheduler};
    ASSERT_TRUE(clock.sync("https://x.io"));

    http.respond_with(503, "");
    // Copy the tick: running it appends to `entries`, which can reallocate and destroy the running callable.
    auto tick = scheduler.entries[0].tick;
    tick();

    EXPECT_EQ(scheduler.entries.size(), 2U);
    EXPECT_TRUE(scheduler.entries[1].handle->is_active());
}

TEST(ServerTimeClock, DestroyedClockCancelsResyncAndStaleTickIsInert)
{
    MockHttpClient http;
    // Exactly one send: the explicit sync. The stale tick after destruction must not send.
    EXPECT_CALL(http, send(_)).Times(1).WillOnce([](HttpRequest const&) -> HttpResult {
        HttpResponse resp{};
        resp.status_code = 200;
        resp.body        = k_time_body;
        return resp;
    });
    FakeScheduler scheduler;
    std::function<void()> stale_tick;
    std::shared_ptr<FakeHandle> handle;
    {
        DefaultServerTimeClock clock{http, nullptr, &scheduler};
        ASSERT_TRUE(clock.sync("https://x.io"));
        stale_tick = scheduler.entries[0].tick;
        handle     = scheduler.entries[0].handle;
    }
    EXPECT_FALSE(handle->is_active());
    EXPECT_NO_THROW(stale_tick());
}

TEST(ServerTimeClock, NoSchedulerMeansNoResyncTimer)
{
    MockHttpClient http;
    http.respond_with(200, k_time_body);
    DefaultServerTimeClock clock{http};
    EXPECT_TRUE(clock.sync("https://x.io"));
    EXPECT_TRUE(clock.is_synced());
}
