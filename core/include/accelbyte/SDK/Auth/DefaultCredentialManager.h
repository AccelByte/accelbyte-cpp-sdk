// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_DEFAULTCREDENTIALMANAGER_H_
#define ACCELBYTE_SDK_AUTH_DEFAULTCREDENTIALMANAGER_H_

// AccelByte SDK
#include <accelbyte/SDK/Interfaces/DeviceIdProvider.h>
#include <accelbyte/SDK/Interfaces/ICredentialManager.h>
#include <accelbyte/SDK/Interfaces/TokenStorage.h>
#include <accelbyte/SDK/Auth/InMemoryTokenStorage.h>
#include <accelbyte/SDK/Types/Listeners.h>
#include <accelbyte/SDK/Types/TokenData.h>

// STL
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <thread>
#include <unordered_map>

namespace accelbyte {

// Background refresh tuning (token_refresh_* options).
struct TokenRefreshOptions {
    double threshold{0.8};            // refresh when elapsed/lifetime >= threshold
    int    max_retries{10};           // consecutive failures before the timer stops
    int    base_delay_ms{30000};      // backoff base
    int    max_delay_ms{3600000};     // backoff cap
};

class DefaultCredentialManager : public ICredentialManager {
public:
    explicit DefaultCredentialManager(TokenStorage* storage = nullptr);
    auto set_token_storage(TokenStorage* storage) -> void;
    // Source of the XOR key for the persisted refresh token. Without one the
    // key is empty (Base64 only).
    auto set_device_id_provider(DeviceIdProvider* provider) -> void;
    auto set_refresh_options(TokenRefreshOptions const& options) -> void;
    ~DefaultCredentialManager() override;

    DefaultCredentialManager(DefaultCredentialManager const&) = delete;
    DefaultCredentialManager(DefaultCredentialManager&&) = delete;
    auto operator=(DefaultCredentialManager const&) -> DefaultCredentialManager& = delete;
    auto operator=(DefaultCredentialManager&&) -> DefaultCredentialManager& = delete;

    [[nodiscard]] auto get_valid_token() -> std::string override;
    auto store_token(TokenData const& token) -> void override;
    auto clear_token() -> void override;
    auto set_refresh_fn(RefreshFunc fn) -> void override;
    auto add_token_listener(std::string const& id, TokenUpdateListener fn) -> void override;
    auto remove_token_listener(std::string const& id) -> void override;
    [[nodiscard]] auto load_stored_refresh_token() -> std::optional<std::string> override;
    [[nodiscard]] auto get_current_token() -> std::optional<TokenData> override;
    [[nodiscard]] auto bearer_auth_rejected(std::string const& rejected_token) -> std::string override;

private:
    auto is_token_valid() const -> bool;
    auto refresh_now(std::unique_lock<std::mutex>& lock) -> std::string;
    auto persist_token(TokenData const& token) -> void;
    auto notify_listeners(TokenData const* token) -> void;
    auto start_refresh_timer() -> void;
    auto stop_refresh_timer() -> void;
    auto refresh_loop() -> void;

    mutable std::mutex                                    mutex_{};
    std::condition_variable                               refresh_cv_{};
    TokenData                                             token_{};
    bool                                                  has_token_{false};
    bool                                                  is_refresh_in_flight_{false};
    std::uint64_t                                         clear_epoch_{0};   // bumped by clear_token(); guarded by mutex_
    RefreshFunc                                           refresh_fn_{};
    std::unordered_map<std::string, TokenUpdateListener>  listeners_{};
    std::thread                                           refresh_thread_{};
    std::atomic<bool>                                     stop_flag_{false};
    InMemoryTokenStorage                                  memory_storage_{};
    TokenStorage*                                         token_storage_{&memory_storage_};
    DeviceIdProvider*                                     device_id_provider_{nullptr};
    TokenRefreshOptions                                   refresh_options_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_DEFAULTCREDENTIALMANAGER_H_
