// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/WsUtil/PendingRequest.h>

#include <gtest/gtest.h>

#include <chrono>
#include <future>
#include <stdexcept>
#include <string>

namespace {

struct Reply {
    int value{0};
};

auto from_json(nlohmann::json const& json, Reply& reply) -> void
{
    json.at("value").get_to(reply.value);
}

} // namespace

using accelbyte::PendingRequest;

TEST(PendingRequestTest, ResolveSettlesFutureWithParsedResponse) {
    auto [pending, future] = PendingRequest::create<Reply>(std::chrono::seconds{5}, "timed out");

    EXPECT_EQ(future.wait_for(std::chrono::seconds{0}), std::future_status::timeout);
    EXPECT_FALSE(pending.is_settled());

    pending.resolve(nlohmann::json{{"value", 7}});

    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    EXPECT_EQ(future.get().value, 7);
    EXPECT_TRUE(pending.is_settled());
}

TEST(PendingRequestTest, ParseFailureSettlesFutureWithException) {
    auto [pending, future] = PendingRequest::create<Reply>(std::chrono::seconds{5}, "timed out");

    pending.resolve(nlohmann::json{{"other", 1}});

    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    EXPECT_THROW(static_cast<void>(future.get()), std::exception);
}

TEST(PendingRequestTest, TimeoutSettlesFutureWithoutBlockingTheCaller) {
    auto const start = std::chrono::steady_clock::now();
    auto [pending, future] = PendingRequest::create<Reply>(std::chrono::milliseconds{50}, "ping timed out");
    EXPECT_LT(std::chrono::steady_clock::now() - start, std::chrono::seconds{1});

    ASSERT_EQ(future.wait_for(std::chrono::seconds{3}), std::future_status::ready);
    try {
        static_cast<void>(future.get());
        FAIL() << "expected a timeout";
    } catch (std::runtime_error const& e) {
        EXPECT_STREQ(e.what(), "ping timed out");
    }
    EXPECT_TRUE(pending.is_settled());

    // A late response is ignored, not a second settle.
    EXPECT_NO_THROW(pending.resolve(nlohmann::json{{"value", 1}}));
}

TEST(PendingRequestTest, RejectSettlesOnceAndWinsOverTimeout) {
    auto [pending, future] = PendingRequest::create<Reply>(std::chrono::seconds{5}, "timed out");

    pending.reject(std::make_exception_ptr(std::runtime_error{"service destroyed"}));
    pending.resolve(nlohmann::json{{"value", 1}});

    ASSERT_EQ(future.wait_for(std::chrono::seconds{2}), std::future_status::ready);
    EXPECT_THROW(static_cast<void>(future.get()), std::runtime_error);
}

TEST(PendingRequestTest, DroppedFutureDoesNotBlock) {
    auto const start = std::chrono::steady_clock::now();
    {
        auto [pending, future] = PendingRequest::create<Reply>(std::chrono::seconds{5}, "timed out");
        static_cast<void>(future);
    }
    EXPECT_LT(std::chrono::steady_clock::now() - start, std::chrono::seconds{1});
}
