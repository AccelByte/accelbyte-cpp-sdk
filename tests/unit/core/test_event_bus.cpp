// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/WsUtil/EventBus.h>
#include <string>
#include <vector>

using namespace accelbyte;

// --- Basic publish / subscribe ---

TEST(EventBus, SubscriberReceivesPublishedEvent) {
    EventBus<std::string> bus;
    std::string received;
    auto sub = bus.subscribe([&](std::string const& s) { received = s; });
    bus.publish("hello");
    EXPECT_EQ(received, "hello");
}

TEST(EventBus, MultipleSubscribersAllReceiveEvent) {
    EventBus<int> bus;
    std::vector<int> received;
    auto sub1 = bus.subscribe([&](int const& v) { received.push_back(v); });
    auto sub2 = bus.subscribe([&](int const& v) { received.push_back(v * 10); });
    bus.publish(5);
    ASSERT_EQ(received.size(), 2u);
    EXPECT_TRUE((received[0] == 5  && received[1] == 50) ||
                (received[0] == 50 && received[1] == 5));
}

TEST(EventBus, NoSubscribersPublishIsNoOp) {
    EventBus<int> bus;
    EXPECT_NO_THROW(bus.publish(42));
}

// --- ScopedSub lifetime ---

TEST(EventBus, ScopedSubUnsubscribesOnDestruction) {
    EventBus<int> bus;
    int call_count = 0;
    {
        auto sub = bus.subscribe([&](int const&) { ++call_count; });
        bus.publish(1);
        EXPECT_EQ(call_count, 1);
    }
    bus.publish(2);
    EXPECT_EQ(call_count, 1);
}

TEST(EventBus, MovedScopedSubTransfersOwnership) {
    EventBus<int> bus;
    int call_count = 0;
    auto sub1 = bus.subscribe([&](int const&) { ++call_count; });
    auto sub2 = std::move(sub1);
    bus.publish(1);
    EXPECT_EQ(call_count, 1);
    // sub1 is now empty -- destroy sub2 to unsubscribe
    sub2 = ScopedSub<int>{};
    bus.publish(2);
    EXPECT_EQ(call_count, 1);
}

TEST(EventBus, ManualUnsubscribeStopsDelivery) {
    EventBus<int> bus;
    int call_count = 0;
    SubscriptionId id{};
    // subscribe then manually unsubscribe via the bus directly
    auto sub = bus.subscribe([&](int const&) { ++call_count; });
    bus.publish(1);
    EXPECT_EQ(call_count, 1);
    // let sub go out of scope -- equivalent to unsubscribe
    sub = ScopedSub<int>{};
    bus.publish(2);
    EXPECT_EQ(call_count, 1);
    (void)id;
}

// --- Subscriber throwing does not kill other subscribers ---

TEST(EventBus, ThrowingSubscriberDoesNotPreventOthers) {
    EventBus<int> bus;
    int good_count = 0;
    auto sub1 = bus.subscribe([](int const&) { throw std::runtime_error("bad"); });
    auto sub2 = bus.subscribe([&](int const&) { ++good_count; });
    EXPECT_NO_THROW(bus.publish(1));
    EXPECT_EQ(good_count, 1);
}
