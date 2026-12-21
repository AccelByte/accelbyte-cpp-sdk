// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_ISCHEDULER_H_
#define ACCELBYTE_SDK_INTERFACES_ISCHEDULER_H_

// STL
#include <chrono>
#include <functional>
#include <memory>

namespace accelbyte {

struct ISchedulerHandle {
    virtual ~ISchedulerHandle() = default;

    [[nodiscard]] virtual auto is_active() const -> bool = 0;
    virtual auto cancel() -> void = 0;
};

struct IScheduler {
    virtual ~IScheduler() = default;

    [[nodiscard]] virtual auto schedule(
        std::chrono::milliseconds interval,
        std::function<void()> tick) -> std::shared_ptr<ISchedulerHandle> = 0;

    [[nodiscard]] virtual auto schedule_once(
        std::chrono::milliseconds delay,
        std::function<void()> tick) -> std::shared_ptr<ISchedulerHandle> = 0;

    virtual auto cancel(std::shared_ptr<ISchedulerHandle> handle) -> void = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_ISCHEDULER_H_
