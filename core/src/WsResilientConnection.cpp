// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/WebSocket/WsResilientConnection.h>
#include <accelbyte/SDK/Interfaces/IDebugger.h>

#include <string>
#include <utility>
#include <vector>

namespace accelbyte {

namespace {

constexpr int k_close_abnormal{1006};

// Warning log for the reconnect path. Never throws into the connection.
auto log_warn(IDebugger* debugger, std::string const& msg, std::vector<LogField> const& fields) -> void {
    if (debugger == nullptr) {
        return;
    }
    try {
        debugger->warn(msg, fields);
    }
    catch (...) {
    }
}

// Run a user callback without letting it break the connection. The exception text is not logged
// (it may carry user data): only the fact that a listener threw.
template<typename Fn, typename... Args>
auto safe_call(IDebugger* debugger, Fn const& fn, Args const&... args) -> void {
    if (!fn) {
        return;
    }
    try {
        fn(args...);
    }
    catch (...) {
        log_warn(debugger, "websocket listener threw; ignored", {});
    }
}

auto cancel_outside_lock(std::shared_ptr<ISchedulerHandle> const& handle) -> void {
    if (handle) {
        handle->cancel();
    }
}

} // namespace

WsResilientConnection::WsResilientConnection(
    std::shared_ptr<IWebSocketConnection> inner,
    std::shared_ptr<IScheduler>           scheduler,
    WsReconnectPolicy                     policy,
    IDebugger*                            debugger)
    : inner_(std::move(inner))
    , scheduler_(std::move(scheduler))
    , policy_(std::move(policy))
    , debugger_(debugger)
{
    // Wire close listener — namespaced to avoid collision with service listeners
    inner_->add_close_listener("resilient::close", [this](WSCloseInfo const& info) {
        on_inner_close(info);
    });
    // A (re)connect resets the retry budget and the outage clock.
    inner_->add_connect_listener("resilient::connect", [this]() {
        on_inner_connect();
    });
    // Pass message/error through to our own listeners.
    // Snapshot under lock, fire outside to avoid holding listener_mutex_ while calling user code.
    inner_->add_message_listener("resilient::message", [this](WSMessage const& msg) {
        std::map<std::string, WSMessageListener> snap;
        {
            std::lock_guard<std::mutex> lock(listener_mutex_);
            snap = message_listeners_;
        }
        for (auto& [_, fn] : snap) {
            safe_call(debugger_, fn, msg);
        }
    });
    inner_->add_error_listener("resilient::error", [this](Error const& err) {
        std::map<std::string, WSErrorListener> snap;
        {
            std::lock_guard<std::mutex> lock(listener_mutex_);
            snap = error_listeners_;
        }
        for (auto& [_, fn] : snap) {
            safe_call(debugger_, fn, err);
        }
    });
}

WsResilientConnection::~WsResilientConnection()
{
    is_manual_close_.store(true);
    std::shared_ptr<ISchedulerHandle> reconnect;
    std::shared_ptr<ISchedulerHandle> outage;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        reconnect = std::move(reconnect_handle_);
        outage    = std::move(outage_handle_);
    }
    cancel_outside_lock(reconnect);
    cancel_outside_lock(outage);
    inner_->remove_close_listener("resilient::close");
    inner_->remove_connect_listener("resilient::connect");
    inner_->remove_message_listener("resilient::message");
    inner_->remove_error_listener("resilient::error");
}

auto WsResilientConnection::set_headers_factory(std::function<Headers()> factory) -> void
{
    std::lock_guard<std::mutex> lock(mutex_);
    headers_factory_ = std::move(factory);
}

auto WsResilientConnection::set_reconnect_attempt_listener(WsReconnectAttemptListener listener) -> void
{
    std::lock_guard<std::mutex> lock(mutex_);
    attempt_listener_ = std::move(listener);
}

auto WsResilientConnection::set_massive_outage_listener(WsMassiveOutageListener listener) -> void
{
    std::lock_guard<std::mutex> lock(mutex_);
    outage_listener_ = std::move(listener);
}

auto WsResilientConnection::set_reconnected_listener(WsReconnectedListener listener) -> void
{
    std::lock_guard<std::mutex> lock(mutex_);
    reconnected_listener_ = std::move(listener);
}

auto WsResilientConnection::set_gave_up_listener(WsGaveUpListener listener) -> void
{
    std::lock_guard<std::mutex> lock(mutex_);
    gave_up_listener_ = std::move(listener);
}

auto WsResilientConnection::connect(
    std::string const& url,
    Headers const& headers,
    std::function<void(Error const&)> on_error) -> void
{
    std::shared_ptr<ISchedulerHandle> reconnect;
    std::shared_ptr<ISchedulerHandle> outage;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        is_manual_close_.store(false);
        attempts_             = 0;
        is_reconnect_pending_ = false;
        is_reconnecting_      = false;
        disconnected_since_.reset();
        is_outage_reported_   = false;
        last_url_             = url;
        last_headers_         = headers;
        last_on_error_        = on_error;
        reconnect             = std::move(reconnect_handle_);
        outage                = std::move(outage_handle_);
    }
    cancel_outside_lock(reconnect);
    cancel_outside_lock(outage);
    inner_->connect(url, headers, on_error);
}

auto WsResilientConnection::send(std::string const& text) -> bool
{
    return inner_->send(text);
}

auto WsResilientConnection::send_binary(std::vector<uint8_t> const& data) -> bool
{
    return inner_->send_binary(data);
}

auto WsResilientConnection::close() -> void
{
    is_manual_close_.store(true);
    std::shared_ptr<ISchedulerHandle> reconnect;
    std::shared_ptr<ISchedulerHandle> outage;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        is_reconnect_pending_ = false;
        ++close_generation_;
        reconnect             = std::move(reconnect_handle_);
        outage                = std::move(outage_handle_);
    }
    // Cancel outside the lock: a running tick may be waiting for mutex_.
    cancel_outside_lock(reconnect);
    cancel_outside_lock(outage);
    inner_->close();
}

auto WsResilientConnection::get_state() const -> WSState
{
    if (inner_->get_state() == WSState::Connected) {
        return WSState::Connected;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    if (is_reconnect_pending_) {
        return WSState::Connecting;
    }
    return inner_->get_state();
}

auto WsResilientConnection::notify_close(WSCloseInfo const& info) -> void
{
    // Snapshot close listeners first — fire outside all locks to prevent inversion
    std::map<std::string, WSCloseListener> close_snap;
    {
        std::lock_guard<std::mutex> lock(listener_mutex_);
        close_snap = close_listeners_;
    }
    for (auto& [_, fn] : close_snap) {
        safe_call(debugger_, fn, info);
    }
}

auto WsResilientConnection::give_up(WSCloseInfo const& info, char const* reason) -> void
{
    WsGaveUpListener listener;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        listener = gave_up_listener_;
    }
    log_warn(debugger_, "websocket reconnect gave up", {
        {"reason", reason},
        {"close_code", std::to_string(info.code)},
    });
    notify_close(info);
    safe_call(debugger_, listener);
}

auto WsResilientConnection::on_inner_connect() -> void
{
    // A successful (re)connect gives the next drop a fresh retry budget and
    // ends the outage.
    std::shared_ptr<ISchedulerHandle> outage;
    WsReconnectedListener reconnected;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        attempts_             = 0;
        is_reconnect_pending_ = false;
        if (is_reconnecting_) {
            is_reconnecting_ = false;
            reconnected      = reconnected_listener_;
        }
        disconnected_since_.reset();
        is_outage_reported_   = false;
        outage                = std::move(outage_handle_);
    }
    cancel_outside_lock(outage);

    std::map<std::string, WSConnectListener> snap;
    {
        std::lock_guard<std::mutex> lock(listener_mutex_);
        snap = connect_listeners_;
    }
    for (auto& [_, fn] : snap) {
        safe_call(debugger_, fn);
    }
    safe_call(debugger_, reconnected);
}

auto WsResilientConnection::on_inner_close(WSCloseInfo const& info) -> void
{
    if (is_manual_close_.load()) {
        notify_close(info);
        return;
    }
    if (policy_.should_stop(info.code)) {
        give_up(info, "stop_code");
        return;
    }
    schedule_or_give_up(info);
}

auto WsResilientConnection::on_connect_failed(Error const& err) -> void
{
    if (is_manual_close_.load() || inner_->get_state() == WSState::Connected) {
        return;
    }
    WSCloseInfo info;
    info.code      = k_close_abnormal;
    info.reason    = err.message;
    info.was_clean = false;
    schedule_or_give_up(info);
}

auto WsResilientConnection::schedule_or_give_up(WSCloseInfo const& info) -> void
{
    WsReconnectAttemptListener attempt_listener;
    WsReconnectAttempt attempt;
    bool is_give_up = false;
    bool is_arm_outage = false;
    bool is_schedule = false;
    char const* give_up_reason = "max_attempts";
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (is_reconnect_pending_) {
            return;   // an Error and a Close for the same drop: one retry only
        }
        auto now = Clock::now();
        if (!disconnected_since_.has_value()) {
            disconnected_since_ = now;
            is_arm_outage = policy_.massive_outage_threshold.count() > 0;
        }

        bool is_timed_out = (now - *disconnected_since_) >= policy_.total_timeout;
        bool is_max_reached = attempts_ >= policy_.max_attempts;
        if (is_timed_out || is_max_reached) {
            is_give_up = true;
            give_up_reason = is_timed_out ? "total_timeout" : "max_attempts";
        } else {
            auto delay = policy_.jittered_delay(attempts_);
            ++attempts_;
            attempt.attempt    = attempts_;
            attempt.next_delay = delay;
            attempt_listener   = attempt_listener_;
            is_reconnect_pending_ = true;
            is_schedule = true;
        }
    }

    // Schedule outside the lock: a scheduler may run the tick inline.
    if (is_schedule) {
        auto handle = scheduler_->schedule_once(attempt.next_delay, [this]() {
            attempt_reconnect();
        });
        std::lock_guard<std::mutex> lock(mutex_);
        if (is_reconnect_pending_) {
            reconnect_handle_ = std::move(handle);
        }
    }

    if (is_arm_outage && !is_give_up) {
        auto handle = scheduler_->schedule_once(policy_.massive_outage_threshold, [this]() {
            report_massive_outage();
        });
        std::shared_ptr<ISchedulerHandle> previous;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            previous       = std::move(outage_handle_);
            outage_handle_ = std::move(handle);
        }
        cancel_outside_lock(previous);
    }

    if (is_give_up) {
        give_up(info, give_up_reason);
        return;
    }
    log_warn(debugger_, "websocket reconnect attempt", {
        {"attempt", std::to_string(attempt.attempt)},
        {"max_attempts", std::to_string(policy_.max_attempts)},
        {"delay_ms", std::to_string(attempt.next_delay.count())},
        {"close_code", std::to_string(info.code)},
    });
    safe_call(debugger_, attempt_listener, attempt);
}

auto WsResilientConnection::attempt_reconnect() -> void
{
    std::string url;
    Headers headers;
    std::function<void(Error const&)> on_error;
    std::function<Headers()> factory;
    std::uint64_t generation{0};
    {
        std::lock_guard<std::mutex> lock(mutex_);
        is_reconnect_pending_ = false;
        if (is_manual_close_.load()) {
            return;
        }
        generation       = close_generation_;
        is_reconnecting_ = true;
        url      = last_url_;
        headers  = last_headers_;
        on_error = last_on_error_;
        factory  = headers_factory_;
    }
    if (factory) {
        // Outside the lock: building fresh headers may refresh a token.
        try {
            for (auto& [k, v] : factory()) {
                headers[k] = v;
            }
        }
        catch (...) {
        }
    }
    // Failures of this attempt (handshake error, no Close event) schedule the next one.
    inner_->connect(url, headers, [this, on_error](Error const& err) {
        safe_call(debugger_, on_error, err);
        on_connect_failed(err);
    });

    // close() may have run between the check above and inner_->connect(): it would have been reopened.
    bool is_closed_meanwhile = false;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        is_closed_meanwhile = generation != close_generation_ && is_manual_close_.load();
    }
    if (is_closed_meanwhile) {
        inner_->close();
    }
}

auto WsResilientConnection::report_massive_outage() -> void
{
    WsMassiveOutageListener listener;
    std::chrono::milliseconds outage{0};
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!disconnected_since_.has_value() || is_outage_reported_ || is_manual_close_.load()) {
            return;
        }
        is_outage_reported_ = true;
        outage   = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - *disconnected_since_);
        listener = outage_listener_;
    }
    log_warn(debugger_, "websocket massive outage", {
        {"outage_ms", std::to_string(outage.count())},
    });
    safe_call(debugger_, listener, outage);
}

// Listener pass-through

auto WsResilientConnection::add_connect_listener(std::string const& id, WSConnectListener fn) -> void
{
    std::lock_guard<std::mutex> lock(listener_mutex_);
    connect_listeners_[id] = fn;
}

auto WsResilientConnection::add_message_listener(std::string const& id, WSMessageListener fn) -> void
{
    std::lock_guard<std::mutex> lock(listener_mutex_);
    message_listeners_[id] = fn;
}

auto WsResilientConnection::add_error_listener(std::string const& id, WSErrorListener fn) -> void
{
    std::lock_guard<std::mutex> lock(listener_mutex_);
    error_listeners_[id] = fn;
}

auto WsResilientConnection::add_close_listener(std::string const& id, WSCloseListener fn) -> void
{
    std::lock_guard<std::mutex> lock(listener_mutex_);
    close_listeners_[id] = fn;
}

auto WsResilientConnection::remove_connect_listener(std::string const& id) -> void
{
    std::lock_guard<std::mutex> lock(listener_mutex_);
    connect_listeners_.erase(id);
}

auto WsResilientConnection::remove_message_listener(std::string const& id) -> void
{
    std::lock_guard<std::mutex> lock(listener_mutex_);
    message_listeners_.erase(id);
}

auto WsResilientConnection::remove_error_listener(std::string const& id) -> void
{
    std::lock_guard<std::mutex> lock(listener_mutex_);
    error_listeners_.erase(id);
}

auto WsResilientConnection::remove_close_listener(std::string const& id) -> void
{
    std::lock_guard<std::mutex> lock(listener_mutex_);
    close_listeners_.erase(id);
}

} // namespace accelbyte
