// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/Cache/InMemoryCache.h>
#include <accelbyte/SDK/Cache/NoOpCache.h>
#include <accelbyte/SDK/Interfaces/ICacheManager.h>

#include <chrono>
#include <map>
#include <memory>
#include <thread>
#include <vector>

using namespace accelbyte;

// --- InMemoryCache ---

TEST(InMemoryCache, SetAndGetReturnsValue) {
    InMemoryCache cache{};
    cache.set("key1", "value1");
    auto result = cache.get("key1");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), "value1");
}

TEST(InMemoryCache, MissingKeyReturnsNullopt) {
    InMemoryCache cache{};
    EXPECT_FALSE(cache.get("nonexistent").has_value());
}

TEST(InMemoryCache, RemoveDeletesKey) {
    InMemoryCache cache{};
    cache.set("key1", "value1");
    cache.remove("key1");
    EXPECT_FALSE(cache.get("key1").has_value());
}

TEST(InMemoryCache, ClearDeletesAllKeys) {
    InMemoryCache cache{};
    cache.set("a", "1");
    cache.set("b", "2");
    cache.clear();
    EXPECT_FALSE(cache.get("a").has_value());
    EXPECT_FALSE(cache.get("b").has_value());
}

TEST(InMemoryCache, OverwriteUpdatesValue) {
    InMemoryCache cache{};
    cache.set("key", "old");
    cache.set("key", "new");
    EXPECT_EQ(cache.get("key").value(), "new");
}

TEST(InMemoryCache, EvictsTheLeastRecentlyUsedEntryAtTheBound) {
    InMemoryCache cache{{}, 3};
    cache.set("a", "1");
    cache.set("b", "2");
    cache.set("c", "3");
    EXPECT_TRUE(cache.get("a").has_value());  // a is now the most recently used
    cache.set("d", "4");
    EXPECT_EQ(cache.size(), 3u);
    EXPECT_FALSE(cache.get("b").has_value());
    EXPECT_TRUE(cache.get("a").has_value());
    EXPECT_TRUE(cache.get("c").has_value());
    EXPECT_TRUE(cache.get("d").has_value());
}

TEST(InMemoryCache, OverwritingAKeyDoesNotGrowTheCache) {
    InMemoryCache cache{{}, 2};
    for (int i = 0; i < 10; ++i) {
        cache.set("k", std::to_string(i));
    }
    EXPECT_EQ(cache.size(), 1u);
    EXPECT_EQ(cache.get("k").value(), "9");
}

// --- NoOpCache ---

TEST(NoOpCache, GetAlwaysReturnsNullopt) {
    NoOpCache cache{};
    cache.set("key", "value");
    EXPECT_FALSE(cache.get("key").has_value());
}

TEST(NoOpCache, AllOperationsAreNoOps) {
    NoOpCache cache{};
    EXPECT_NO_THROW(cache.set("k", "v"));
    EXPECT_NO_THROW(cache.remove("k"));
    EXPECT_NO_THROW(cache.clear());
}

// --- Swappable section 6: TTL, has, size, bytes ---

namespace {

struct FakeClock {
    InMemoryCache::TimePoint current{InMemoryCache::Clock::now()};
    auto operator()() const -> InMemoryCache::TimePoint { return current; }
};

} // namespace

TEST(InMemoryCacheTtl, EntryExpiresAfterTtl) {
    auto clock = std::make_shared<FakeClock>();
    InMemoryCache cache{[clock] { return (*clock)(); }};
    cache.set("k", "v", std::chrono::milliseconds{1000});
    EXPECT_TRUE(cache.has("k"));
    clock->current += std::chrono::milliseconds{999};
    EXPECT_EQ(cache.get("k").value_or(""), "v");
    clock->current += std::chrono::milliseconds{1};
    EXPECT_FALSE(cache.get("k").has_value());   // missing/expired is not an error
    EXPECT_FALSE(cache.has("k"));
}

TEST(InMemoryCacheTtl, ZeroTtlMeansNoExpiration) {
    auto clock = std::make_shared<FakeClock>();
    InMemoryCache cache{[clock] { return (*clock)(); }};
    cache.set("k", "v", std::chrono::milliseconds{0});
    cache.set("plain", "p");   // existing two-argument set: no expiry
    clock->current += std::chrono::hours{24 * 365};
    EXPECT_TRUE(cache.has("k"));
    EXPECT_TRUE(cache.has("plain"));
}

TEST(InMemoryCacheTtl, OverwriteResetsTtl) {
    auto clock = std::make_shared<FakeClock>();
    InMemoryCache cache{[clock] { return (*clock)(); }};
    cache.set("k", "v1", std::chrono::milliseconds{100});
    cache.set("k", "v2");                        // now permanent
    clock->current += std::chrono::seconds{10};
    EXPECT_EQ(cache.get("k").value_or(""), "v2");
}

TEST(InMemoryCacheTtl, SizeCountsOnlyLiveEntries) {
    auto clock = std::make_shared<FakeClock>();
    InMemoryCache cache{[clock] { return (*clock)(); }};
    EXPECT_EQ(cache.size(), 0U);
    cache.set("a", "1", std::chrono::milliseconds{100});
    cache.set("b", "2", std::chrono::milliseconds{500});
    cache.set("c", "3");
    EXPECT_EQ(cache.size(), 3U);
    clock->current += std::chrono::milliseconds{200};
    EXPECT_EQ(cache.size(), 2U);
    cache.remove("c");
    EXPECT_EQ(cache.size(), 1U);
    cache.clear();
    EXPECT_EQ(cache.size(), 0U);
}

TEST(InMemoryCacheTtl, BytesRoundTripIncludingNulAndHighBytes) {
    InMemoryCache cache{};
    std::vector<uint8_t> bytes{0x00, 0xFF, 0x10, 0x00, 0x80};
    cache.set_bytes("blob", bytes);
    auto loaded = cache.get_bytes("blob");
    ASSERT_TRUE(loaded.has_value());
    EXPECT_EQ(*loaded, bytes);
    EXPECT_FALSE(cache.get_bytes("missing").has_value());

    cache.set_bytes("short", bytes, std::chrono::milliseconds{1});
    std::this_thread::sleep_for(std::chrono::milliseconds{20});
    EXPECT_FALSE(cache.has("short"));
}

TEST(InMemoryCacheTtl, WorksThroughInterfacePointer) {
    InMemoryCache impl{};
    ICacheManager& cache = impl;
    cache.set("k", "v", std::chrono::milliseconds{0});
    EXPECT_TRUE(cache.has("k"));
    EXPECT_EQ(cache.size(), 1U);
}

TEST(NoOpCacheTtl, EverythingIsDiscarded) {
    NoOpCache cache{};
    cache.set("k", "v", std::chrono::milliseconds{1000});
    cache.set_bytes("b", {1, 2, 3});
    EXPECT_FALSE(cache.has("k"));
    EXPECT_FALSE(cache.get_bytes("b").has_value());
    EXPECT_EQ(cache.size(), 0U);
}

TEST(CacheManagerCompat, ExistingImplementationsKeepCompilingWithDefaults) {
    // A cache written against the old four-method interface.
    struct Legacy : ICacheManager {
        std::map<std::string, std::string> items{};
        auto get(std::string const& key) const -> std::optional<std::string> override {
            auto it = items.find(key);
            return it == items.end() ? std::nullopt : std::optional<std::string>{it->second};
        }
        auto set(std::string const& key, std::string const& value) -> void override { items[key] = value; }
        auto remove(std::string const& key) -> void override { items.erase(key); }
        auto clear() -> void override { items.clear(); }
    };
    Legacy cache;
    ICacheManager& iface = cache;
    iface.set("k", "v", std::chrono::milliseconds{5});   // ttl ignored by the default
    EXPECT_TRUE(iface.has("k"));
    EXPECT_EQ(iface.size(), 0U);                          // default: unknown
    EXPECT_EQ(iface.get_bytes("k").value().size(), 1U);
}
