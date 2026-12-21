// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/JwtValidator.h>

#include "token_fixtures.h"

#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>

using namespace accelbyte;
using namespace std::chrono_literals;

namespace {

// A monotonic clock the test moves by hand.
class FakeClock {
public:
    auto now() const -> std::chrono::steady_clock::time_point {
        std::lock_guard<std::mutex> lock{mutex_};
        return base_ + offset_;
    }
    void advance(std::chrono::seconds by) {
        std::lock_guard<std::mutex> lock{mutex_};
        offset_ += by;
    }

private:
    mutable std::mutex                mutex_{};
    std::chrono::steady_clock::time_point base_{std::chrono::steady_clock::time_point{} + std::chrono::hours{1}};
    std::chrono::seconds              offset_{0};
};

auto fixture_key() -> JsonWebKey {
    auto const& k = token_fixtures::fixtures().at("jwks").at("keys").at(0);
    return JsonWebKey{k.at("kid").get<std::string>(), k.at("n").get<std::string>(), k.at("e").get<std::string>()};
}

struct Rig {
    FakeClock                  clock{};
    std::atomic<int>           fetches{0};
    std::atomic<bool>          fail{false};
    std::vector<JsonWebKey>    keys{fixture_key()};
    std::shared_ptr<JwksCache> cache{std::make_shared<JwksCache>(std::chrono::seconds{30}, [this]() { return clock.now(); })};

    auto fetcher() -> JwksFetcher {
        return [this]() -> Expected<std::vector<JsonWebKey>, Error> {
            ++fetches;
            if (fail) {
                Error err;
                err.message = "down";
                return unexpected(err);
            }
            return keys;
        };
    }
};

} // namespace

TEST(JwksHardening, AKidLongerThan256CharsIsRejectedWithoutAFetch) {
    Rig rig;
    auto r = rig.cache->find(std::string(257, 'k'), rig.fetcher());
    ASSERT_TRUE(r.has_error());
    EXPECT_EQ(rig.fetches.load(), 0);
    // 256 is still allowed to fetch.
    EXPECT_TRUE(rig.cache->find(std::string(256, 'k'), rig.fetcher()).has_error());
    EXPECT_EQ(rig.fetches.load(), 1);
}

TEST(JwksHardening, AFloodOfRandomKidsCostsOneRefetchPerWindowAndNoMemory) {
    Rig rig;
    ASSERT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());  // cold fetch
    EXPECT_EQ(rig.fetches.load(), 1);
    for (int i = 0; i < 2000; ++i) {
        EXPECT_TRUE(rig.cache->find("forged-" + std::to_string(i), rig.fetcher()).has_error());
    }
    EXPECT_EQ(rig.fetches.load(), 2);          // cold fetch + exactly one miss-triggered refetch
    EXPECT_EQ(rig.cache->key_count(), 1u);     // unknown kids are not remembered

    rig.clock.advance(std::chrono::seconds{29});
    EXPECT_TRUE(rig.cache->find("forged-x", rig.fetcher()).has_error());
    EXPECT_EQ(rig.fetches.load(), 2);          // still inside the 30 s window

    rig.clock.advance(std::chrono::seconds{2});
    EXPECT_TRUE(rig.cache->find("forged-y", rig.fetcher()).has_error());
    EXPECT_EQ(rig.fetches.load(), 3);          // the window reopened: one more
}

TEST(JwksHardening, ARotatedKeyResolvesAfterTheWindowAtTheLatest) {
    Rig rig;
    ASSERT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());
    EXPECT_TRUE(rig.cache->find("new-key", rig.fetcher()).has_error());  // takes the window
    rig.keys.push_back(JsonWebKey{"new-key", "AQAB", "AQAB"});
    EXPECT_TRUE(rig.cache->find("new-key", rig.fetcher()).has_error());  // inside the window: no fetch
    rig.clock.advance(std::chrono::seconds{31});
    EXPECT_TRUE(rig.cache->find("new-key", rig.fetcher()).has_value());
}

TEST(JwksHardening, AFailedRefetchDoesNotConsumeTheWindow) {
    Rig rig;
    ASSERT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());
    rig.fail = true;
    EXPECT_TRUE(rig.cache->find("new-key", rig.fetcher()).has_error());
    EXPECT_EQ(rig.fetches.load(), 2);
    rig.fail = false;
    rig.keys.push_back(JsonWebKey{"new-key", "AQAB", "AQAB"});
    // The outage did not use up the window, so the valid new kid is fetched at once.
    EXPECT_TRUE(rig.cache->find("new-key", rig.fetcher()).has_value());
    EXPECT_EQ(rig.fetches.load(), 3);
}

TEST(JwksHardening, ACachedKidIsServedWithoutAFetchEvenAfterTheWindowIsUsed) {
    Rig rig;
    ASSERT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());
    EXPECT_TRUE(rig.cache->find("x", rig.fetcher()).has_error());
    EXPECT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());
    EXPECT_EQ(rig.fetches.load(), 2);
}

TEST(JwksHardening, ConcurrentMissesWaitForTheInFlightRefetchAndReadTheNewKeys) {
    Rig rig;
    ASSERT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());
    rig.keys.push_back(JsonWebKey{"rotated", "AQAB", "AQAB"});

    std::mutex              gate_mutex;
    std::condition_variable gate;
    bool                    release = false;
    std::atomic<int>        slow_fetches{0};
    JwksFetcher slow = [&]() -> Expected<std::vector<JsonWebKey>, Error> {
        ++slow_fetches;
        std::unique_lock<std::mutex> lock{gate_mutex};
        gate.wait(lock, [&]() { return release; });
        return rig.keys;
    };

    std::atomic<int>         found{0};
    std::vector<std::thread> threads;
    for (int i = 0; i < 8; ++i) {
        threads.emplace_back([&]() {
            if (rig.cache->find("rotated", slow).has_value()) {
                ++found;
            }
        });
    }
    std::this_thread::sleep_for(150ms);  // let the leader start and the others queue behind its fetch
    {
        std::lock_guard<std::mutex> lock{gate_mutex};
        release = true;
    }
    gate.notify_all();
    for (auto& t : threads) {
        t.join();
    }
    EXPECT_EQ(slow_fetches.load(), 1);
    EXPECT_EQ(found.load(), 8);
}

TEST(JwksHardening, ACachedKeyIsNotBlockedByAnotherKidsRefetchInFlight) {
    Rig rig;
    ASSERT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());

    std::mutex              gate_mutex;
    std::condition_variable gate;
    bool                    release = false;
    std::atomic<bool>       started{false};
    JwksFetcher slow = [&]() -> Expected<std::vector<JsonWebKey>, Error> {
        started = true;
        std::unique_lock<std::mutex> lock{gate_mutex};
        gate.wait(lock, [&]() { return release; });
        return rig.keys;
    };
    std::thread miss{[&]() { (void)rig.cache->find("unknown", slow); }};
    while (!started) {
        std::this_thread::sleep_for(5ms);
    }
    EXPECT_TRUE(rig.cache->find("test-key-1", slow).has_value());  // returns at once, no waiting for the refetch
    {
        std::lock_guard<std::mutex> lock{gate_mutex};
        release = true;
    }
    gate.notify_all();
    miss.join();
}

TEST(JwksHardening, AFailedColdFetchIsNotCached) {
    Rig rig;
    rig.fail = true;
    EXPECT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_error());
    EXPECT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_error());
    EXPECT_EQ(rig.fetches.load(), 2);
    rig.fail = false;
    EXPECT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());
}

TEST(JwksHardening, AThrowingFetcherIsAnErrorAndFreesTheSlot) {
    Rig rig;
    JwksFetcher thrower = []() -> Expected<std::vector<JsonWebKey>, Error> { throw std::runtime_error("boom"); };
    EXPECT_TRUE(rig.cache->find("test-key-1", thrower).has_error());
    EXPECT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());
}

TEST(JwksHardening, TheKidIsNeverEchoedUnsanitised) {
    Rig rig;
    ASSERT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());
    std::string const nasty = "evil\n\x1b[31mred\r\n" + std::string(200, 'z');
    auto r = rig.cache->find(nasty, rig.fetcher());
    ASSERT_TRUE(r.has_error());
    auto const& msg = r.error().message;
    EXPECT_EQ(msg.find('\n'), std::string::npos);
    EXPECT_EQ(msg.find('\r'), std::string::npos);
    EXPECT_EQ(msg.find('\x1b'), std::string::npos);
    EXPECT_LT(msg.size(), 120u);
}

TEST(JwksHardening, ValidatorMapsALongKidToKeyUnavailableWithoutAFetch) {
    Rig rig;
    std::string const header = token_fixtures::b64url(R"({"alg":"RS256","typ":"JWT","kid":")" + std::string(300, 'k') + R"("})");
    std::string const token  = header + "." + token_fixtures::b64url("{}") + ".c2ln";
    JwtValidator v{rig.cache, rig.fetcher(), []() -> int64_t { return 1800000000; }};
    auto r = v.validate(token);
    ASSERT_TRUE(r.has_error());
    EXPECT_EQ(r.error().kind, JwtFailureKind::KeyUnavailable);
    EXPECT_EQ(rig.fetches.load(), 0);
}

TEST(JwksHardening, AnAnswerWithoutAnyUsableKeyKeepsTheOldSetAndTheWindow) {
    Rig rig;
    ASSERT_TRUE(rig.cache->find("test-key-1", rig.fetcher()).has_value());
    auto const before = rig.cache->key_count();

    std::atomic<int> empty_fetches{0};
    JwksFetcher empty = [&empty_fetches]() -> Expected<std::vector<JsonWebKey>, Error> {
        ++empty_fetches;
        return std::vector<JsonWebKey>{};
    };
    EXPECT_TRUE(rig.cache->find("new-key", empty).has_error());
    EXPECT_EQ(empty_fetches.load(), 1);
    EXPECT_EQ(rig.cache->key_count(), before);
    EXPECT_TRUE(rig.cache->find("test-key-1", empty).has_value());  // the old key is still served

    // The empty answer did not use up the miss window: the valid new kid is fetched at once.
    rig.keys.push_back(JsonWebKey{"new-key", "AQAB", "AQAB"});
    EXPECT_TRUE(rig.cache->find("new-key", rig.fetcher()).has_value());
}
