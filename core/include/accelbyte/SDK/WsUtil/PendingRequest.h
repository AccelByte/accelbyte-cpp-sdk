// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_WSUTIL_PENDINGREQUEST_H_
#define ACCELBYTE_SDK_WSUTIL_PENDINGREQUEST_H_

// Third-party
#include <nlohmann/json.hpp>

// STL
#include <chrono>
#include <condition_variable>
#include <exception>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>

namespace accelbyte {

namespace ws_detail {

template <typename TResponse>
struct PendingState {
    std::promise<TResponse> promise{};
    std::mutex              mutex{};
    std::condition_variable settled_cv{};
    bool                    is_settled{false};

    // True for exactly one caller: whoever settles the promise first.
    [[nodiscard]] auto claim() -> bool {
        std::lock_guard<std::mutex> lock{mutex};
        if (is_settled) {
            return false;
        }
        is_settled = true;
        return true;
    }
};

} // namespace ws_detail

// One in-flight WS request awaiting its correlated response.
//
// create() hands back the future immediately; nothing blocks the caller. The exchange settles exactly
// once: resolve() (response arrived, parsed with the response type's from_json on the thread that
// calls resolve), reject() (service going away) or the timeout. The timeout runs on a short-lived
// helper thread that holds only the shared state, never the owning service, and ends as soon as the
// request settles.
class PendingRequest {
public:
    PendingRequest() = default;

    template <typename TResponse>
    [[nodiscard]] static auto create(
        std::chrono::milliseconds const timeout,
        std::string const&              timeout_message) -> std::pair<PendingRequest, std::future<TResponse>> {
        auto state  = std::make_shared<ws_detail::PendingState<TResponse>>();
        auto future = state->promise.get_future();

        PendingRequest pending;
        pending.resolve_fn = [state](nlohmann::json const& json) {
            if (!state->claim()) {
                return;
            }
            try {
                TResponse response{};
                from_json(json, response);
                state->promise.set_value(std::move(response));
            } catch (...) {
                state->promise.set_exception(std::current_exception());
            }
            state->settled_cv.notify_all();
        };
        pending.reject_fn = [state](std::exception_ptr const& error) {
            if (!state->claim()) {
                return;
            }
            state->promise.set_exception(error);
            state->settled_cv.notify_all();
        };
        pending.settled_fn = [state]() {
            std::lock_guard<std::mutex> lock{state->mutex};
            return state->is_settled;
        };

        std::thread{[state, timeout, timeout_message]() {
            std::unique_lock<std::mutex> lock{state->mutex};
            bool const is_done = state->settled_cv.wait_for(lock, timeout, [&state] { return state->is_settled; });
            if (is_done) {
                return;
            }
            state->is_settled = true;
            lock.unlock();
            state->promise.set_exception(std::make_exception_ptr(std::runtime_error{timeout_message}));
        }}.detach();

        return {std::move(pending), std::move(future)};
    }

    auto resolve(nlohmann::json const& json) const -> void {
        if (resolve_fn) {
            resolve_fn(json);
        }
    }

    auto reject(std::exception_ptr const& error) const -> void {
        if (reject_fn) {
            reject_fn(error);
        }
    }

    [[nodiscard]] auto is_settled() const -> bool {
        return settled_fn ? settled_fn() : true;
    }

private:
    std::function<void(nlohmann::json const&)> resolve_fn{};
    std::function<void(std::exception_ptr const&)> reject_fn{};
    std::function<bool()> settled_fn{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_WSUTIL_PENDINGREQUEST_H_
