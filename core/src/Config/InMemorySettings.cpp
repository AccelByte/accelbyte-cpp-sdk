// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Config/InMemorySettings.h"

// STL
#include <utility>

namespace accelbyte {

// Setters
auto InMemorySettings::set_base_url(std::string const& value) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    base_url_ = value;
}

auto InMemorySettings::set_client_id(std::string const& value) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    client_id_ = value;
}

auto InMemorySettings::set_client_secret(std::string const& value) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    client_secret_ = value;
}

auto InMemorySettings::set_namespace(std::string const& value) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    namespace_ = value;
}

auto InMemorySettings::set_publisher_namespace(std::string const& value) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    publisher_namespace_ = value;
}

auto InMemorySettings::set_redirect_uri(std::string const& value) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    redirect_uri_ = value;
}

auto InMemorySettings::set_sdk_version(std::string const& value) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    sdk_version_ = value;
}

auto InMemorySettings::set_game_client_version(std::string const& value) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    game_client_version_ = value;
}

// Getters
auto InMemorySettings::get_base_url() const -> std::string {
    std::lock_guard<std::mutex> lock(mutex_);
    return base_url_;
}

auto InMemorySettings::get_client_id() const -> std::string {
    std::lock_guard<std::mutex> lock(mutex_);
    return client_id_;
}

auto InMemorySettings::get_client_secret() const -> std::string {
    std::lock_guard<std::mutex> lock(mutex_);
    return client_secret_;
}

auto InMemorySettings::get_namespace() const -> std::string {
    std::lock_guard<std::mutex> lock(mutex_);
    return namespace_;
}

auto InMemorySettings::get_publisher_namespace() const -> std::string {
    std::lock_guard<std::mutex> lock(mutex_);
    // Settings-Spec: publisher_namespace falls back to namespace when unset.
    return publisher_namespace_.empty() ? namespace_ : publisher_namespace_;
}

auto InMemorySettings::get_redirect_uri() const -> std::string {
    std::lock_guard<std::mutex> lock(mutex_);
    return redirect_uri_;
}

auto InMemorySettings::get_sdk_version() const -> std::string {
    std::lock_guard<std::mutex> lock(mutex_);
    return sdk_version_;
}

auto InMemorySettings::get_game_client_version() const -> std::string {
    std::lock_guard<std::mutex> lock(mutex_);
    return game_client_version_;
}

// Environment methods
auto InMemorySettings::set_environment(Environment env) -> void {
    std::unordered_map<std::string, ConfigUpdateListener> copy;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        env_ = env;
        copy = listeners_;
    }
    for (auto& [id, fn] : copy) {
        fn(env);
    }
}

auto InMemorySettings::get_environment() const -> Environment {
    std::lock_guard<std::mutex> lock(mutex_);
    return env_;
}

// Listener methods
auto InMemorySettings::add_config_listener(std::string const& id, ConfigUpdateListener fn) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    listeners_[id] = std::move(fn);
}

auto InMemorySettings::remove_config_listener(std::string const& id) -> void {
    std::lock_guard<std::mutex> lock(mutex_);
    listeners_.erase(id);
}

} // namespace accelbyte
