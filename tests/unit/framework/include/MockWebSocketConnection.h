// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TEST_MOCKWEBSOCKETCONNECTION_H_
#define ACCELBYTE_SDK_TEST_MOCKWEBSOCKETCONNECTION_H_

// STL
#include <atomic>
#include <chrono>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

// AccelByte SDK
#include <accelbyte/SDK/Interfaces/IWebSocketConnection.h>
#include <accelbyte/SDK/Types/WSMessage.h>

namespace accelbyte::tests {

// Minimal manual mock -- no GMock macros. Stores the single "lobby::dispatch"
// message listener registered by LobbyWsService and exposes inject() so tests
// can push raw AwesomeFormat frames into the service synchronously.
class MockWebSocketConnection : public accelbyte::IWebSocketConnection {
public:
    // --- IWebSocketConnection ---

    auto connect(
        std::string const& url,
        std::unordered_map<std::string, std::string> const& headers,
        std::function<void(accelbyte::Error const&)> /*on_error*/) -> void override
    {
        last_connect_url = url;
        last_connect_headers = headers;
    }

    [[nodiscard]] auto send(std::string const& text) -> bool override
    {
        {
            std::lock_guard<std::mutex> lk{send_mu_};
            last_sent = text;
        }
        sent_flag_.store(true, std::memory_order_release);
        send_count.fetch_add(1, std::memory_order_relaxed);
        return is_send_ok.load(std::memory_order_relaxed);
    }

    // Wait until send() is called (or timeout). Returns true if a frame arrived.
    [[nodiscard]] auto wait_for_send(int timeout_ms = 2000) -> bool
    {
        auto const deadline = std::chrono::steady_clock::now()
                              + std::chrono::milliseconds(timeout_ms);
        while (!sent_flag_.load(std::memory_order_acquire)) {
            if (std::chrono::steady_clock::now() >= deadline) return false;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        return true;
    }

    [[nodiscard]] auto get_last_sent() -> std::string
    {
        std::lock_guard<std::mutex> lk{send_mu_};
        return last_sent;
    }

    auto clear_last_sent() -> void
    {
        std::lock_guard<std::mutex> lk{send_mu_};
        last_sent.clear();
        sent_flag_.store(false, std::memory_order_release);
    }

    [[nodiscard]] auto send_binary(std::vector<uint8_t> const& /*data*/) -> bool override
    {
        return true;
    }

    auto close() -> void override { closed = true; }

    [[nodiscard]] auto get_state() const -> accelbyte::WSState override { return accelbyte::WSState::Connected; }

    auto add_connect_listener(std::string const& /*id*/, accelbyte::WSConnectListener /*fn*/) -> void override {}
    auto remove_connect_listener(std::string const& /*id*/) -> void override {}

    auto add_message_listener(std::string const& id, accelbyte::WSMessageListener fn) -> void override
    {
        message_listeners_[id] = std::move(fn);
    }

    auto remove_message_listener(std::string const& id) -> void override
    {
        message_listeners_.erase(id);
    }

    auto add_error_listener(std::string const& /*id*/, accelbyte::WSErrorListener /*fn*/) -> void override {}
    auto remove_error_listener(std::string const& /*id*/) -> void override {}
    auto add_close_listener(std::string const& /*id*/, accelbyte::WSCloseListener /*fn*/) -> void override {}
    auto remove_close_listener(std::string const& /*id*/) -> void override {}

    // --- Test helpers ---

    // Push a raw AwesomeFormat text frame into the registered message listeners.
    // Fires synchronously on the calling thread -- no threading involved.
    auto inject(std::string const& raw) -> void
    {
        accelbyte::WSMessage msg;
        msg.text      = raw;
        msg.is_binary = false;
        for (auto const& [id, fn] : message_listeners_) {
            fn(msg);
        }
    }

    std::string last_connect_url{};
    std::unordered_map<std::string, std::string> last_connect_headers{};
    std::atomic<int>  send_count{0};
    std::atomic<bool> is_send_ok{true};
    bool        closed{false};

    // Keeping last_sent public for backward compat but reads/writes should go through
    // get_last_sent() / clear_last_sent() when cross-thread access is needed.
    std::string last_sent{};

private:
    std::mutex              send_mu_{};
    std::atomic<bool>       sent_flag_{false};
    std::unordered_map<std::string, accelbyte::WSMessageListener> message_listeners_{};
};

} // namespace accelbyte::tests

#endif // !ACCELBYTE_SDK_TEST_MOCKWEBSOCKETCONNECTION_H_
