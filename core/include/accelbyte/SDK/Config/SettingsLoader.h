// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_CONFIG_SETTINGSLOADER_H_
#define ACCELBYTE_SDK_CONFIG_SETTINGSLOADER_H_

#include <accelbyte/SDK/Config/SdkOptions.h>
#include <accelbyte/SDK/Types/Environment.h>
#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/Expected.h>

#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace accelbyte {

// Thrown by AccelByteConfig::build() when validation fails. what() carries the
// Settings-Spec message verbatim, e.g. "ConfigError: base_url is required".
class ConfigException : public std::runtime_error {
public:
    explicit ConfigException(std::string const& message) : std::runtime_error{message} {}
};

// Everything the settings files / env / CLI can carry.
struct LoadedSettings {
    std::string base_url{};
    std::string client_id{};
    std::string client_secret{};
    std::string namespace_{};
    std::string publisher_namespace{};
    std::string redirect_uri{};
    std::string sdk_version{};
    std::string game_client_version{};
    Environment environment{Environment::Default};
    SdkOptions  options{};
};

struct SettingsLoadOptions {
    // Directories searched in order for each file; the first hit wins.
    // Empty = { current working directory, ~/.accelbyte }.
    std::vector<std::string> search_dirs{};
    std::string config_file_name{"accelbyte_sdk_config.json"};
    std::string oauth_file_name{"accelbyte_sdk_oauth.json"};
    // Per-platform OAuth: tries accelbyte_sdk_oauth_<platform>.json first.
    std::string platform{};
    // Environment slot chosen in code (highest priority).
    std::optional<Environment> environment{};
    // Command line, e.g. {"-ABbaseUrl=https://x", "-ABenvironment=production"}.
    // argv[0] is not special: anything not starting with -AB is ignored.
    std::vector<std::string> args{};
    // Override for std::getenv (tests). Return nullopt when unset.
    std::function<std::optional<std::string>(std::string const&)> getenv_fn{};
};

// Load settings: built-in defaults -> JSON files -> AB_* env vars -> -AB* CLI
// args. The active environment slot (code > AB_ENVIRONMENT > -ABenvironment)
// merges onto the `default` slot. Unknown keys are ignored. Fails with
// "ConfigError: ..." on unreadable/invalid JSON or a mistyped value. Required
// fields are checked by validate_settings() / AccelByteConfig::build(), not here.
[[nodiscard]] auto load_settings(SettingsLoadOptions const& options = {})
    -> Expected<LoadedSettings, Error>;

// Settings-Spec "Validation Rules". First failing check wins.
[[nodiscard]] auto validate_settings(
    std::string const& base_url,
    std::string const& client_id,
    std::string const& client_secret,
    SdkOptions const& options) -> Expected<void, Error>;

// "baseUrl" form used by -AB<camelCase> arguments.
[[nodiscard]] auto to_camel_case(std::string const& snake_case) -> std::string;

// Case-insensitive; accepts default/development/certification/production/sandbox/integration/qa.
[[nodiscard]] auto parse_environment(std::string const& name) -> std::optional<Environment>;
[[nodiscard]] auto environment_name(Environment env) -> std::string;

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_CONFIG_SETTINGSLOADER_H_
