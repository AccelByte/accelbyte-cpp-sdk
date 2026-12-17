// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SRC_DEFAULTSCHEDULER_H_
#define ACCELBYTE_SRC_DEFAULTSCHEDULER_H_

// STL
#include <chrono>
#include <functional>
#include <memory>
#include <mutex>
#include <set>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IScheduler.h"

namespace accelbyte {

struct DefaultSchedulerHandle;

class DefaultScheduler : public IScheduler {
public:
    DefaultScheduler() = default;
    DefaultScheduler(DefaultScheduler const&) = delete;
    DefaultScheduler(DefaultScheduler&&) = delete;
    auto operator=(DefaultScheduler const&) -> DefaultScheduler& = delete;
    auto operator=(DefaultScheduler&&) -> DefaultScheduler& = delete;
    ~DefaultScheduler() override;

    [[nodiscard]] auto schedule(
        std::chrono::milliseconds interval,
        std::function<void()> tick) -> std::shared_ptr<ISchedulerHandle> override;

    [[nodiscard]] auto schedule_once(
        std::chrono::milliseconds delay,
        std::function<void()> tick) -> std::shared_ptr<ISchedulerHandle> override;

    auto cancel(std::shared_ptr<ISchedulerHandle> handle) -> void override;

private:
    std::mutex mutex_{};
    std::set<std::shared_ptr<DefaultSchedulerHandle>> handles_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SRC_DEFAULTSCHEDULER_H_
