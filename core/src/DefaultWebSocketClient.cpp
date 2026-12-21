// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/WebSocket/DefaultWebSocketClient.h>

// Third-party
#include <ixwebsocket/IXNetSystem.h>
#include <ixwebsocket/IXWebSocket.h>

// STL
#include <cstdlib>

namespace {
constexpr int k_ws_close_normal{1000};
} // namespace

namespace accelbyte {

DefaultWebSocketClient::DefaultWebSocketClient(std::chrono::milliseconds ping_interval)
    : ws_{std::make_unique<ix::WebSocket>()}
    , ping_interval_{ping_interval} {
    ix::initNetSystem();
}

DefaultWebSocketClient::~DefaultWebSocketClient() {
    close();
    ix::uninitNetSystem();
}

auto DefaultWebSocketClient::connect(
    std::string const& url,
    std::unordered_map<std::string, std::string> const& headers,
    std::function<void(Error const&)> on_error) -> void {
    // A previous run (closed or failed handshake) leaves its thread joinable and
    // start() would be a no-op: stop first so reconnecting works. Not called from
    // the socket thread (reconnect is scheduled), so the join cannot self-deadlock.
    ws_->stop();

    state_.store(WSState::Connecting);
    ws_->setUrl(url);

    ix::WebSocketHttpHeaders ws_headers;
    for (auto& [k, v] : headers) {
        ws_headers[k] = v;
    }
    ws_->setExtraHeaders(ws_headers);

    ws_->disableAutomaticReconnection();

    // Heartbeat: ixwebsocket pings in whole seconds (0 = off).
    if (ping_interval_.count() > 0) {
        constexpr long long k_ms_per_sec{1000};
        auto secs = (ping_interval_.count() + k_ms_per_sec - 1) / k_ms_per_sec;
        ws_->setPingInterval(static_cast<int>(secs));
    } else {
        ws_->setPingInterval(0);
    }

    // Apply CA bundle for MbedTLS (ixwebsocket does not read CURL_CA_BUNDLE automatically).
    // Read the same env var as libcurl so a single config covers both HTTP and WS TLS.
    if (const char* ca = std::getenv("CURL_CA_BUNDLE")) {
        ix::SocketTLSOptions tls;
        tls.caFile = ca;
        ws_->setTLSOptions(tls);
    }

    ws_->setOnMessageCallback([this, on_error](ix::WebSocketMessagePtr const& msg) {
        switch (msg->type) {
            case ix::WebSocketMessageType::Open: {
                state_.store(WSState::Connected);
                fire_connect();
                break;
            }
            case ix::WebSocketMessageType::Message: {
                WSMessage m;
                m.text = msg->str;
                m.is_binary = msg->binary;
                if (msg->binary) {
                    m.binary = msg->str;
                }
                fire_message(m);
                break;
            }
            case ix::WebSocketMessageType::Error: {
                // A failed handshake produces an Error and no Close: leave the
                // Connecting state so callers and reconnect logic can see it.
                auto expected = WSState::Connecting;
                state_.compare_exchange_strong(expected, WSState::Disconnected);
                Error err;
                err.message = msg->errorInfo.reason;
                err.status_code = static_cast<int32_t>(msg->errorInfo.http_status);
                fire_error(err);
                if (on_error) {
                    try {
                        on_error(err);
                    }
                    catch (...) {
                    }
                }
                break;
            }
            case ix::WebSocketMessageType::Close: {
                state_.store(WSState::Disconnected);
                WSCloseInfo info;
                info.code = static_cast<int32_t>(msg->closeInfo.code);
                info.reason = msg->closeInfo.reason;
                info.was_clean = (msg->closeInfo.code == k_ws_close_normal);
                fire_close(info);
                break;
            }
            default:
                break;
        }
    });

    ws_->start();
}

auto DefaultWebSocketClient::send(std::string const& text) -> bool {
    auto result = ws_->send(text);
    return result.success;
}

auto DefaultWebSocketClient::send_binary(std::vector<uint8_t> const& data) -> bool {
    auto result = ws_->sendBinary(std::string(data.begin(), data.end()));
    return result.success;
}

auto DefaultWebSocketClient::close() -> void {
    if (state_.load() != WSState::Disconnected) {
        state_.store(WSState::Closing);
        ws_->stop();
    }
}

auto DefaultWebSocketClient::ping_interval() const -> std::chrono::milliseconds {
    return ping_interval_;
}

auto DefaultWebSocketClient::get_state() const -> WSState {
    return state_.load();
}

auto DefaultWebSocketClient::add_connect_listener(std::string const& id, WSConnectListener fn) -> void {
    std::lock_guard<std::mutex> l(listener_mutex_);
    connect_listeners_[id] = fn;
}

auto DefaultWebSocketClient::add_message_listener(std::string const& id, WSMessageListener fn) -> void {
    std::lock_guard<std::mutex> l(listener_mutex_);
    message_listeners_[id] = fn;
}

auto DefaultWebSocketClient::add_error_listener(std::string const& id, WSErrorListener fn) -> void {
    std::lock_guard<std::mutex> l(listener_mutex_);
    error_listeners_[id] = fn;
}

auto DefaultWebSocketClient::add_close_listener(std::string const& id, WSCloseListener fn) -> void {
    std::lock_guard<std::mutex> l(listener_mutex_);
    close_listeners_[id] = fn;
}

auto DefaultWebSocketClient::remove_connect_listener(std::string const& id) -> void {
    std::lock_guard<std::mutex> l(listener_mutex_);
    connect_listeners_.erase(id);
}

auto DefaultWebSocketClient::remove_message_listener(std::string const& id) -> void {
    std::lock_guard<std::mutex> l(listener_mutex_);
    message_listeners_.erase(id);
}

auto DefaultWebSocketClient::remove_error_listener(std::string const& id) -> void {
    std::lock_guard<std::mutex> l(listener_mutex_);
    error_listeners_.erase(id);
}

auto DefaultWebSocketClient::remove_close_listener(std::string const& id) -> void {
    std::lock_guard<std::mutex> l(listener_mutex_);
    close_listeners_.erase(id);
}

auto DefaultWebSocketClient::fire_connect() -> void {
    std::map<std::string, WSConnectListener> snapshot;
    {
        std::lock_guard<std::mutex> l(listener_mutex_);
        snapshot = connect_listeners_;
    }
    for (auto& [_, fn] : snapshot) {
        try {
            fn();
        }
        catch (...) {
        }
    }
}

auto DefaultWebSocketClient::fire_message(WSMessage const& msg) -> void {
    std::map<std::string, WSMessageListener> snapshot;
    {
        std::lock_guard<std::mutex> l(listener_mutex_);
        snapshot = message_listeners_;
    }
    for (auto& [_, fn] : snapshot) {
        try {
            fn(msg);
        }
        catch (...) {
        }
    }
}

auto DefaultWebSocketClient::fire_error(Error const& err) -> void {
    std::map<std::string, WSErrorListener> snapshot;
    {
        std::lock_guard<std::mutex> l(listener_mutex_);
        snapshot = error_listeners_;
    }
    for (auto& [_, fn] : snapshot) {
        try {
            fn(err);
        }
        catch (...) {
        }
    }
}

auto DefaultWebSocketClient::fire_close(WSCloseInfo const& info) -> void {
    std::map<std::string, WSCloseListener> snapshot;
    {
        std::lock_guard<std::mutex> l(listener_mutex_);
        snapshot = close_listeners_;
    }
    for (auto& [_, fn] : snapshot) {
        try {
            fn(info);
        }
        catch (...) {
        }
    }
}

} // namespace accelbyte
