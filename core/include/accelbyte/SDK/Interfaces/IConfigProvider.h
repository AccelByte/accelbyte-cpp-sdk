// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_ICONFIGPROVIDER_H_
#define ACCELBYTE_SDK_INTERFACES_ICONFIGPROVIDER_H_

// STL
#include <string>

// AccelByte SDK
#include "accelbyte/SDK/Types/Environment.h"
#include "accelbyte/SDK/Types/Listeners.h"

namespace accelbyte {

class IConfigProvider {
public:
    virtual ~IConfigProvider() = default;

    [[nodiscard]] virtual auto get_base_url() const -> std::string = 0;
    [[nodiscard]] virtual auto get_client_id() const -> std::string = 0;
    [[nodiscard]] virtual auto get_client_secret() const -> std::string = 0;
    [[nodiscard]] virtual auto get_namespace() const -> std::string = 0;
    [[nodiscard]] virtual auto get_publisher_namespace() const -> std::string = 0;
    [[nodiscard]] virtual auto get_redirect_uri() const -> std::string = 0;
    [[nodiscard]] virtual auto get_sdk_version() const -> std::string = 0;
    [[nodiscard]] virtual auto get_game_client_version() const -> std::string = 0;
    virtual auto set_environment(Environment env) -> void = 0;
    [[nodiscard]] virtual auto get_environment() const -> Environment = 0;
    virtual auto add_config_listener(std::string const& id, ConfigUpdateListener fn) -> void = 0;
    virtual auto remove_config_listener(std::string const& id) -> void = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_ICONFIGPROVIDER_H_
