// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_CONFIG_INMEMORYSETTINGS_H_
#define ACCELBYTE_SDK_CONFIG_INMEMORYSETTINGS_H_

// STL
#include <mutex>
#include <string>
#include <unordered_map>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IConfigProvider.h"
#include "accelbyte/SDK/Types/Environment.h"
#include "accelbyte/SDK/Types/Listeners.h"

namespace accelbyte {

class InMemorySettings : public IConfigProvider {
public:
    InMemorySettings() = default;
    InMemorySettings(InMemorySettings const&) = delete;
    InMemorySettings(InMemorySettings&&) = delete;
    auto operator=(InMemorySettings const&) -> InMemorySettings& = delete;
    auto operator=(InMemorySettings&&) -> InMemorySettings& = delete;
    ~InMemorySettings() override = default;

    // Setters (used by AccelByteConfig builder)
    auto set_base_url(std::string const& value) -> void;
    auto set_client_id(std::string const& value) -> void;
    auto set_client_secret(std::string const& value) -> void;
    auto set_namespace(std::string const& value) -> void;
    auto set_publisher_namespace(std::string const& value) -> void;
    auto set_redirect_uri(std::string const& value) -> void;
    auto set_sdk_version(std::string const& value) -> void;
    auto set_game_client_version(std::string const& value) -> void;

    // IConfigProvider
    [[nodiscard]] auto get_base_url() const -> std::string override;
    [[nodiscard]] auto get_client_id() const -> std::string override;
    [[nodiscard]] auto get_client_secret() const -> std::string override;
    [[nodiscard]] auto get_namespace() const -> std::string override;
    [[nodiscard]] auto get_publisher_namespace() const -> std::string override;
    [[nodiscard]] auto get_redirect_uri() const -> std::string override;
    [[nodiscard]] auto get_sdk_version() const -> std::string override;
    [[nodiscard]] auto get_game_client_version() const -> std::string override;
    auto set_environment(Environment env) -> void override;
    [[nodiscard]] auto get_environment() const -> Environment override;
    auto add_config_listener(std::string const& id, ConfigUpdateListener fn) -> void override;
    auto remove_config_listener(std::string const& id) -> void override;

private:
    mutable std::mutex mutex_{};
    std::string base_url_{};
    std::string client_id_{};
    std::string client_secret_{};
    std::string namespace_{};
    std::string publisher_namespace_{};
    std::string redirect_uri_{};
    std::string sdk_version_{};
    std::string game_client_version_{};
    Environment env_{Environment::Development};
    std::unordered_map<std::string, ConfigUpdateListener> listeners_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_CONFIG_INMEMORYSETTINGS_H_
