// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TIME_DEFAULTSERVERTIMECLOCK_H_
#define ACCELBYTE_SDK_TIME_DEFAULTSERVERTIMECLOCK_H_

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/ServerTimeClock.h"
#include "accelbyte/SDK/Interfaces/IDebugger.h"
#include "accelbyte/SDK/Interfaces/IHttpClient.h"
#include "accelbyte/SDK/Interfaces/IScheduler.h"
#include "accelbyte/SDK/Types/HttpRequest.h"
#include "accelbyte/SDK/Types/HttpResult.h"

// Thirdparties
#include <nlohmann/json.hpp>

// STL
#include <chrono>
#include <cstdio>
#include <ctime>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <variant>

namespace accelbyte {

// Server-corrected clock. Valid for k_sync_ttl after a successful sync(); after that now() falls back to local
// time. When constructed with a scheduler, every sync() (success or failure) arms a one-shot re-sync k_sync_ttl
// later, so the clock re-syncs hourly. Without a scheduler no re-sync is armed; call sync() yourself.
// The debugger and scheduler are non-owning and must outlive the clock. AccelByteConfig passes the instance's
// own debugger and scheduler, which the instance destroys after the clock.
class DefaultServerTimeClock : public ServerTimeClock {
public:
    static constexpr std::chrono::seconds k_sync_ttl{3600};
    static constexpr char const k_not_synced_warning[] =
        "Server time not synced \xE2\x80\x94 telemetry timestamps and TOTP will be inaccurate";

    explicit DefaultServerTimeClock(IHttpClient& http, IDebugger* debugger = nullptr, IScheduler* scheduler = nullptr)
        : http_{http}
        , debugger_{debugger}
        , scheduler_{scheduler}
        , guard_{std::make_shared<ResyncGuard>()}
    {
        guard_->clock = this;
    }

    DefaultServerTimeClock(DefaultServerTimeClock const&) = delete;
    DefaultServerTimeClock(DefaultServerTimeClock&&) = delete;
    auto operator=(DefaultServerTimeClock const&) -> DefaultServerTimeClock& = delete;
    auto operator=(DefaultServerTimeClock&&) -> DefaultServerTimeClock& = delete;

    ~DefaultServerTimeClock() override
    {
        std::shared_ptr<ISchedulerHandle> handle;
        {
            std::lock_guard<std::mutex> lock{mu_};
            handle = std::move(resync_handle_);
        }
        if (handle && scheduler_) {
            scheduler_->cancel(handle);
        }
        // A re-sync tick that is already running holds guard_->mu while it syncs; wait for it, then close.
        std::lock_guard<std::mutex> lock{guard_->mu};
        guard_->closed = true;
        guard_->clock  = nullptr;
    }

    auto now() -> std::chrono::system_clock::time_point override
    {
        auto local = std::chrono::system_clock::now();
        bool warn  = false;
        {
            std::lock_guard<std::mutex> lock{mu_};
            if (is_synced_ && (local - synced_at_) < k_sync_ttl) {
                auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(local - local_at_sync_);
                return server_at_sync_ + elapsed;
            }
            // One warning per unsynced period; a successful sync() starts a new period.
            if (!warned_unsynced_) {
                warned_unsynced_ = true;
                warn             = true;
            }
        }
        if (warn && debugger_) {
            try {
                debugger_->warn(k_not_synced_warning);
            } catch (...) {
                // Logging must never break now().
            }
        }
        return local;
    }

    auto sync(std::string const& base_url) -> bool override
    {
        {
            std::lock_guard<std::mutex> lock{mu_};
            base_url_ = base_url;
        }
        auto ok = sync_once(base_url);
        arm_resync();
        return ok;
    }

    auto is_synced() const -> bool override
    {
        std::lock_guard<std::mutex> lock{mu_};
        return is_synced_;
    }

    auto last_synced_at() const -> std::optional<std::chrono::system_clock::time_point> override
    {
        std::lock_guard<std::mutex> lock{mu_};
        if (!is_synced_) {
            return std::nullopt;
        }
        return synced_at_;
    }

private:
    // Shared with scheduled ticks so a tick that fires after the clock is gone finds `closed` and does nothing.
    struct ResyncGuard {
        std::mutex               mu{};
        bool                     closed{false};
        DefaultServerTimeClock*  clock{nullptr};
    };

    // Called from the scheduler: sync against the last base URL (which re-arms the next re-sync).
    auto on_resync_due() -> void
    {
        std::string url;
        {
            std::lock_guard<std::mutex> lock{mu_};
            url = base_url_;
        }
        try {
            static_cast<void>(sync(url));
        } catch (...) {
            // A failed re-sync must not escape the scheduler thread.
        }
    }

    // Replace the pending re-sync with a fresh one k_sync_ttl from now.
    auto arm_resync() -> void
    {
        if (!scheduler_) {
            return;
        }
        auto guard = guard_;
        auto tick  = [guard]() {
            std::lock_guard<std::mutex> lock{guard->mu};
            if (!guard->closed && guard->clock) {
                guard->clock->on_resync_due();
            }
        };
        auto handle = scheduler_->schedule_once(
            std::chrono::duration_cast<std::chrono::milliseconds>(k_sync_ttl), std::move(tick));
        std::shared_ptr<ISchedulerHandle> previous;
        {
            std::lock_guard<std::mutex> lock{mu_};
            previous       = std::move(resync_handle_);
            resync_handle_ = std::move(handle);
        }
        if (previous) {
            scheduler_->cancel(previous);
        }
    }

    auto sync_once(std::string const& base_url) -> bool
    {
        HttpRequest req;
        req.method = "GET";
        req.url    = base_url + "/basic/v1/public/misc/time";

        auto result    = http_.send(req);
        auto local_now = std::chrono::system_clock::now();
        auto* resp     = std::get_if<HttpResponse>(&result);
        if (!resp || resp->status_code < 200 || resp->status_code >= 300) {
            return false;
        }

        try {
            auto j        = nlohmann::json::parse(resp->body);
            auto time_str = j.at("currentTime").get<std::string>();

            std::tm tm{};
            auto scanned = std::sscanf(
                time_str.c_str(), "%d-%d-%dT%d:%d:%d",
                &tm.tm_year, &tm.tm_mon, &tm.tm_mday,
                &tm.tm_hour, &tm.tm_min, &tm.tm_sec);
            if (scanned != 6) {
                return false;
            }
            tm.tm_year -= 1900;
            tm.tm_mon  -= 1;
            tm.tm_isdst = 0;

#if defined(_WIN32)
            auto tt = _mkgmtime(&tm);
#else
            auto tt = timegm(&tm);
#endif
            std::lock_guard<std::mutex> lock{mu_};
            server_at_sync_  = std::chrono::system_clock::from_time_t(tt);
            local_at_sync_   = local_now;
            synced_at_       = local_now;
            is_synced_       = true;
            warned_unsynced_ = false;
        } catch (...) {
            return false;
        }
        return true;
    }

    IHttpClient&                                           http_;
    IDebugger*                                             debugger_{nullptr};
    IScheduler*                                            scheduler_{nullptr};
    mutable std::mutex                                     mu_{};
    bool                                                   is_synced_{false};
    bool                                                   warned_unsynced_{false};
    std::chrono::system_clock::time_point                  server_at_sync_{};
    std::chrono::system_clock::time_point                  local_at_sync_{};
    std::chrono::system_clock::time_point                  synced_at_{};
    std::string                                            base_url_{};
    std::shared_ptr<ISchedulerHandle>                      resync_handle_{};
    std::shared_ptr<ResyncGuard>                           guard_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TIME_DEFAULTSERVERTIMECLOCK_H_
