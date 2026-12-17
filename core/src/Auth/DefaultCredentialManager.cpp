// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/DefaultCredentialManager.h>
#include <accelbyte/SDK/Auth/TokenCipher.h>

// STL
#include <algorithm>
#include <chrono>
#include <future>
#include <limits>
#include <thread>

namespace {
constexpr char const* k_storage_key{"default"};
} // namespace

namespace accelbyte {

DefaultCredentialManager::DefaultCredentialManager(TokenStorage* storage)
    : token_storage_{storage ? storage : &memory_storage_}
{}

auto DefaultCredentialManager::set_token_storage(TokenStorage* storage) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    token_storage_ = storage ? storage : &memory_storage_;
}

auto DefaultCredentialManager::set_device_id_provider(DeviceIdProvider* provider) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    device_id_provider_ = provider;
}

auto DefaultCredentialManager::set_refresh_options(TokenRefreshOptions const& options) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    refresh_options_ = options;
}

// Persist the XOR+Base64 refresh token (Porting Guide section 21). Runs outside
// the credential lock: storage and device id lookups may touch the disk.
auto DefaultCredentialManager::persist_token(TokenData const& token) -> void {
    if (token.refresh_token.empty()) {
        return;
    }
    TokenStorage*     storage;
    DeviceIdProvider* provider;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        storage  = token_storage_;
        provider = device_id_provider_;
    }
    auto key = provider ? provider->get_device_id() : std::string{};
    StoredTokenData data;
    data.encoded_refresh_token = token_cipher::encode(token.refresh_token, key);
    // 0 = the server did not say how long the refresh token lives.
    data.expires_at_unix = token.refresh_expires_in > 0 ? token.issued_at + token.refresh_expires_in : 0;
    storage->save(k_storage_key, data);
}

DefaultCredentialManager::~DefaultCredentialManager() {
    stop_refresh_timer();
}

auto DefaultCredentialManager::is_token_valid() const -> bool {
    if (!has_token_) {
        return false;
    }
    auto now     = std::chrono::duration_cast<std::chrono::seconds>(
                       std::chrono::system_clock::now().time_since_epoch()).count();
    auto elapsed = now - token_.issued_at;
    return elapsed < token_.expires_in;
}

auto DefaultCredentialManager::get_valid_token() -> std::string {
    std::unique_lock<std::mutex> lock(mutex_);
    if (is_token_valid()) {
        return token_.access_token;
    }

    if (is_refresh_in_flight_) {
        refresh_cv_.wait(lock, [this] { return !is_refresh_in_flight_; });
        return is_token_valid() ? token_.access_token : "";
    }

    return refresh_now(lock);
}

auto DefaultCredentialManager::get_current_token() -> std::optional<TokenData> {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!has_token_) {
        return std::nullopt;
    }
    return token_;
}

// Single refresh gate for 401 replay. Callers that hit 401 with the same
// rejected token park here while one refresh runs, then all get the new token.
auto DefaultCredentialManager::bearer_auth_rejected(std::string const& rejected_token) -> std::string {
    std::unique_lock<std::mutex> lock(mutex_);
    if (is_refresh_in_flight_) {
        refresh_cv_.wait(lock, [this] { return !is_refresh_in_flight_; });
    }
    if (has_token_ && token_.access_token != rejected_token && is_token_valid()) {
        // Somebody already replaced the rejected token.
        return token_.access_token;
    }
    return refresh_now(lock);
}

// Precondition: lock held, no refresh in flight. Releases the lock while the
// refresh function runs and returns with it re-acquired.
auto DefaultCredentialManager::refresh_now(std::unique_lock<std::mutex>& lock) -> std::string {
    if (!refresh_fn_ || !has_token_) {
        return "";
    }

    is_refresh_in_flight_ = true;
    std::string refresh_token_str = token_.refresh_token;
    auto fn = refresh_fn_;
    auto const epoch = clear_epoch_;
    lock.unlock();

    auto promise = std::make_shared<std::promise<std::string>>();
    auto future  = promise->get_future();

    try {
        fn(refresh_token_str,
            [this, promise, epoch](TokenData const& td) {
                bool is_cleared;
                {
                    std::lock_guard<std::mutex> guard(mutex_);
                    is_cleared = epoch != clear_epoch_;
                }
                if (is_cleared) {
                    promise->set_value("");   // logged out meanwhile: drop the stale result
                    return;
                }
                store_token(td);
                promise->set_value(td.access_token);
            },
            [promise](std::string const&) {
                promise->set_value("");
            });
    }
    catch (...) {
        // fn threw before completing: release waiters with an error result. Already-set promise is fine.
        try {
            promise->set_value("");
        }
        catch (...) {
        }
    }

    std::string result = future.get();

    lock.lock();
    is_refresh_in_flight_ = false;
    refresh_cv_.notify_all();
    return result;
}

auto DefaultCredentialManager::store_token(TokenData const& token) -> void {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        token_     = token;
        has_token_ = true;
    }
    persist_token(token);
    notify_listeners(&token);
    start_refresh_timer();
}

auto DefaultCredentialManager::clear_token() -> void {
    stop_refresh_timer();
    TokenStorage* storage;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        token_     = {};
        has_token_ = false;
        ++clear_epoch_;
        storage    = token_storage_;
    }
    // Logout must not leave an auto-login token behind.
    storage->remove(k_storage_key);
    notify_listeners(nullptr);
}

auto DefaultCredentialManager::set_refresh_fn(RefreshFunc fn) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    refresh_fn_ = std::move(fn);
}

auto DefaultCredentialManager::add_token_listener(std::string const& id, TokenUpdateListener fn) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    listeners_[id] = std::move(fn);
}

auto DefaultCredentialManager::remove_token_listener(std::string const& id) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    listeners_.erase(id);
}

auto DefaultCredentialManager::load_stored_refresh_token() -> std::optional<std::string> {
    TokenStorage*     storage;
    DeviceIdProvider* provider;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        storage  = token_storage_;
        provider = device_id_provider_;
    }
    auto stored = storage->load(k_storage_key);
    if (!stored.has_value() || stored->encoded_refresh_token.empty()) {
        return std::nullopt;
    }
    // Expiry is checked before decoding.
    if (stored->expires_at_unix > 0) {
        auto now = std::chrono::duration_cast<std::chrono::seconds>(
                       std::chrono::system_clock::now().time_since_epoch()).count();
        if (now >= stored->expires_at_unix) {
            storage->remove(k_storage_key);
            return std::nullopt;
        }
    }
    auto key     = provider ? provider->get_device_id() : std::string{};
    auto decoded = token_cipher::decode(stored->encoded_refresh_token, key);
    if (!decoded.has_value() || decoded->empty()) {
        return std::nullopt;   // corrupt or wrong device: fresh login, not an error
    }
    return decoded;
}

// nullptr = the token was cleared. Copy under the lock, call outside it.
auto DefaultCredentialManager::notify_listeners(TokenData const* token) -> void {
    std::unordered_map<std::string, TokenUpdateListener> copy;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        copy = listeners_;
    }
    // A throwing listener must not break the refresh chain or the other listeners.
    // No debugger is reachable from here, so the failure is contained, not logged.
    for (auto& [id, fn] : copy) {
        if (!fn) {
            continue;
        }
        try {
            fn(token);
        }
        catch (...) {
        }
    }
}

auto DefaultCredentialManager::start_refresh_timer() -> void {
    stop_refresh_timer();
    stop_flag_ = false;
    refresh_thread_ = std::thread(&DefaultCredentialManager::refresh_loop, this);
}

auto DefaultCredentialManager::stop_refresh_timer() -> void {
    {
        // The flag is the wait predicate of refresh_cv_: set it under the same mutex the waiter holds while it
        // checks the predicate, or the notify can land between the check and the block (lost wakeup, join() hangs).
        std::lock_guard<std::mutex> lock(mutex_);
        stop_flag_ = true;
    }
    refresh_cv_.notify_all();
    if (refresh_thread_.joinable()) {
        refresh_thread_.join();
    }
}

auto DefaultCredentialManager::refresh_loop() -> void {
    int retries = 0;
    while (!stop_flag_) {
        int sleep_sec;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (!has_token_) {
                return;
            }
            auto raw = static_cast<int64_t>(static_cast<double>(token_.expires_in) * refresh_options_.threshold);
            sleep_sec = static_cast<int>(std::min(raw, static_cast<int64_t>(std::numeric_limits<int>::max())));
        }

        {
            std::unique_lock<std::mutex> lock(mutex_);
            refresh_cv_.wait_for(lock, std::chrono::seconds(sleep_sec),
                                [this] { return stop_flag_.load(); });
        }

        if (stop_flag_) {
            return;
        }

        std::string refresh_token_str;
        RefreshFunc fn;
        std::uint64_t epoch{0};
        {
            // Share the refresh gate with on-demand refreshes (get_valid_token,
            // bearer_auth_rejected) so only one refresh runs at a time.
            std::unique_lock<std::mutex> lock(mutex_);
            refresh_cv_.wait(lock, [this] { return !is_refresh_in_flight_ || stop_flag_.load(); });
            if (stop_flag_ || !has_token_ || !refresh_fn_) {
                return;
            }
            is_refresh_in_flight_ = true;
            refresh_token_str     = token_.refresh_token;
            fn                    = refresh_fn_;
            epoch                 = clear_epoch_;
        }

        auto promise = std::make_shared<std::promise<bool>>();
        auto future  = promise->get_future();

        try {
            fn(refresh_token_str,
               [this, promise, epoch](TokenData const& td) {
                   // Do NOT call store_token here — it calls start_refresh_timer →
                   // stop_refresh_timer → join(), which would join this thread from itself.
                   {
                       std::lock_guard<std::mutex> lock(mutex_);
                       if (epoch != clear_epoch_) {
                           // Logged out meanwhile: drop the stale result.
                           promise->set_value(false);
                           return;
                       }
                       token_     = td;
                       has_token_ = true;
                   }
                   persist_token(td);
                   notify_listeners(&td);
                   promise->set_value(true);
               },
               [promise](std::string const&) {
                   promise->set_value(false);
               });
        }
        catch (...) {
            try {
                promise->set_value(false);
            }
            catch (...) {
            }
        }

        bool is_success = future.get();
        {
            std::lock_guard<std::mutex> lock(mutex_);
            is_refresh_in_flight_ = false;
        }
        refresh_cv_.notify_all();

        if (is_success) {
            retries = 0;
            continue;
        }

        std::unique_lock<std::mutex> lock(mutex_);
        auto const options = refresh_options_;
        if (++retries >= options.max_retries) {
            return;
        }
        // Doubling backoff from the base, capped; the shift is bounded so it cannot overflow.
        auto backoff_ms = static_cast<int64_t>(options.base_delay_ms) << std::min(retries - 1, 30);
        backoff_ms = std::min(backoff_ms, static_cast<int64_t>(options.max_delay_ms));
        refresh_cv_.wait_for(lock, std::chrono::milliseconds(backoff_ms),
                            [this] { return stop_flag_.load(); });
    }
}

} // namespace accelbyte
