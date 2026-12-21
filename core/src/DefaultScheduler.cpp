// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "DefaultScheduler.h"

// STL
#include <atomic>
#include <condition_variable>
#include <thread>
#include <vector>

namespace accelbyte {

struct DefaultSchedulerHandle : ISchedulerHandle {
    DefaultSchedulerHandle() = default;
    DefaultSchedulerHandle(DefaultSchedulerHandle const&) = delete;
    DefaultSchedulerHandle(DefaultSchedulerHandle&&) = delete;
    auto operator=(DefaultSchedulerHandle const&) -> DefaultSchedulerHandle& = delete;
    auto operator=(DefaultSchedulerHandle&&) -> DefaultSchedulerHandle& = delete;
    // The worker thread holds a reference to its own handle, so the last
    // reference can be dropped on that very thread: a joinable std::thread
    // destroyed there (or joined there) would terminate / deadlock.
    ~DefaultSchedulerHandle() override {
        if (!thread.joinable()) {
            return;
        }
        if (thread.get_id() == std::this_thread::get_id()) {
            thread.detach();
        } else {
            thread.join();
        }
    }

    std::atomic<bool> active_{true};
    std::condition_variable cv{};
    std::mutex mx{};
    std::thread thread{};

    [[nodiscard]] auto is_active() const -> bool override;
    auto cancel() -> void override;
};

auto DefaultSchedulerHandle::is_active() const -> bool
{
    return active_.load();
}

auto DefaultSchedulerHandle::cancel() -> void
{
    {
        std::lock_guard<std::mutex> lock(mx);
        active_.store(false);
    }
    cv.notify_all();
}

DefaultScheduler::~DefaultScheduler() {
    std::vector<std::shared_ptr<DefaultSchedulerHandle>> snapshot;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto& h : handles_) {
            h->cancel();
        }
        snapshot.assign(handles_.begin(), handles_.end());
    }
    for (auto& h : snapshot) {
        if (h->thread.joinable()) {
            h->thread.join();
        }
    }
}

auto DefaultScheduler::schedule(
    std::chrono::milliseconds interval,
    std::function<void()> tick) -> std::shared_ptr<ISchedulerHandle> {
    auto handle = std::make_shared<DefaultSchedulerHandle>();
    {
        std::lock_guard<std::mutex> lock(mutex_);
        handles_.insert(handle);
    }
    handle->thread = std::thread([handle, interval, tick, this]() {
        while (handle->active_.load()) {
            std::unique_lock<std::mutex> lk(handle->mx);
            handle->cv.wait_for(lk, interval, [&]{ return !handle->active_.load(); });
            bool is_due = handle->active_.load();
            // Run the tick unlocked: cancel() from inside a tick, or from another
            // thread while a tick runs, must not block on handle->mx.
            lk.unlock();
            if (is_due) {
                tick();
            }
        }
        std::lock_guard<std::mutex> lock(mutex_);
        handles_.erase(handle);
    });
    return handle;
}

auto DefaultScheduler::schedule_once(
    std::chrono::milliseconds delay,
    std::function<void()> tick) -> std::shared_ptr<ISchedulerHandle> {
    auto handle = std::make_shared<DefaultSchedulerHandle>();
    {
        std::lock_guard<std::mutex> lock(mutex_);
        handles_.insert(handle);
    }
    handle->thread = std::thread([handle, delay, tick, this]() {
        std::unique_lock<std::mutex> lk(handle->mx);
        handle->cv.wait_for(lk, delay, [&]{ return !handle->active_.load(); });
        bool is_due = handle->active_.load();
        lk.unlock();
        if (is_due) {
            tick();
        }
        handle->active_.store(false);
        std::lock_guard<std::mutex> lock(mutex_);
        handles_.erase(handle);
    });
    return handle;
}

auto DefaultScheduler::cancel(std::shared_ptr<ISchedulerHandle> handle) -> void {
    if (handle) {
        handle->cancel();
    }
}

} // namespace accelbyte
