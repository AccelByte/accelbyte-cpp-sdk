// core/include/accelbyte/SDK/WsUtil/EventBus.h
// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_WSUTIL_EVENTBUS_H_
#define ACCELBYTE_SDK_WSUTIL_EVENTBUS_H_

// STL
#include <cstdint>
#include <functional>
#include <mutex>
#include <unordered_map>

namespace accelbyte {

using SubscriptionId = uint64_t;

template<typename EventT> class ScopedSub;

template<typename EventT>
class EventBus {
public:
    EventBus()                               = default;
    EventBus(EventBus const&)                = delete;
    auto operator=(EventBus const&)          -> EventBus& = delete;
    EventBus(EventBus&&)                     = delete;
    auto operator=(EventBus&&)               -> EventBus& = delete;
    ~EventBus()                              = default;

    // Body defined after ScopedSub is complete (mutual dependency).
    [[nodiscard]] auto subscribe(std::function<void(EventT const&)> fn) -> ScopedSub<EventT>;

    auto unsubscribe(SubscriptionId id) -> void
    {
        std::lock_guard<std::mutex> lk{mu_};
        subs_.erase(id);
    }

    auto publish(EventT const& evt) -> void
    {
        std::unordered_map<SubscriptionId, std::function<void(EventT const&)>> snap;
        {
            std::lock_guard<std::mutex> lk{mu_};
            snap = subs_;
        }
        for (auto& [_, fn] : snap) {
            try {
                fn(evt);
            }
            catch (...) {
            }
        }
    }

private:
    std::mutex mu_{};
    SubscriptionId next_id_{1};
    std::unordered_map<SubscriptionId, std::function<void(EventT const&)>> subs_{};
};

template<typename EventT>
class ScopedSub {
public:
    ScopedSub() = default;

    ScopedSub(EventBus<EventT>& bus, SubscriptionId id)
        : bus_{&bus}
        , id_{id}
    {}

    ScopedSub(ScopedSub const&)                    = delete;
    auto operator=(ScopedSub const&)               -> ScopedSub& = delete;

    ScopedSub(ScopedSub&& other) noexcept
        : bus_{other.bus_}
        , id_{other.id_}
    {
        other.bus_ = nullptr;
    }

    auto operator=(ScopedSub&& other) noexcept -> ScopedSub&
    {
        if (this != &other) {
            if (bus_) {
                bus_->unsubscribe(id_);
            }
            bus_   = other.bus_;
            id_    = other.id_;
            other.bus_ = nullptr;
        }
        return *this;
    }

    ~ScopedSub()
    {
        if (bus_) {
            bus_->unsubscribe(id_);
        }
    }

private:
    EventBus<EventT>* bus_{nullptr};
    SubscriptionId    id_{};
};

// Out-of-class definition — ScopedSub is now fully defined.
template<typename EventT>
auto EventBus<EventT>::subscribe(std::function<void(EventT const&)> fn) -> ScopedSub<EventT>
{
    std::lock_guard<std::mutex> lk{mu_};
    auto const id = next_id_++;
    subs_[id] = std::move(fn);
    return ScopedSub<EventT>{*this, id};
}

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_WSUTIL_EVENTBUS_H_
