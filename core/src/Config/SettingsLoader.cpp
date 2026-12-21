// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Config/SettingsLoader.h>
#include "../UrlScheme.h"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <map>
#include <sstream>
#include <type_traits>
#include <vector>

namespace accelbyte {

namespace {

using Json = nlohmann::json;
using Setter = std::function<void(LoadedSettings&, Json const&)>;

constexpr char const* k_slot_names[] = {
    "default", "development", "certification", "production", "sandbox", "integration", "qa"};

auto make_error(std::string const& detail) -> Error {
    Error err;
    err.message = "ConfigError: " + detail;
    err.kind    = ErrorKind::ConfigError;
    return err;
}

auto to_lower(std::string value) -> std::string {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

auto to_upper(std::string value) -> std::string {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return value;
}

// ---------------------------------------------------------------------------
// Key table
// ---------------------------------------------------------------------------

enum class Kind { String, Int, Double, Bool, StringMap, BoolMap, StringList };

// An optional setting (unset = "not given by the caller") loads like its value type.
template<typename T> struct Unwrapped { using type = T; };
template<typename U> struct Unwrapped<std::optional<U>> { using type = U; };

template<typename T>
constexpr auto kind_of() -> Kind {
    if constexpr (std::is_same_v<T, std::string>) {
        return Kind::String;
    } else if constexpr (std::is_same_v<T, int>) {
        return Kind::Int;
    } else if constexpr (std::is_same_v<T, double>) {
        return Kind::Double;
    } else if constexpr (std::is_same_v<T, bool>) {
        return Kind::Bool;
    } else if constexpr (std::is_same_v<T, std::map<std::string, std::string>>) {
        return Kind::StringMap;
    } else if constexpr (std::is_same_v<T, std::vector<std::string>>) {
        return Kind::StringList;
    } else {
        static_assert(std::is_same_v<T, std::map<std::string, bool>>, "unsupported settings type");
        return Kind::BoolMap;
    }
}

auto matches_kind(Kind kind, Json const& value) -> bool {
    switch (kind) {
    case Kind::String: return value.is_string();
    case Kind::Int:    return value.is_number_integer();
    case Kind::Double: return value.is_number();
    case Kind::Bool:   return value.is_boolean();
    case Kind::StringList:
        return value.is_array() && std::all_of(value.begin(), value.end(),
            [](Json const& v) { return v.is_string(); });
    case Kind::StringMap:
        return value.is_object() && std::all_of(value.begin(), value.end(),
            [](Json const& v) { return v.is_string(); });
    case Kind::BoolMap:
        return value.is_object() && std::all_of(value.begin(), value.end(),
            [](Json const& v) { return v.is_boolean(); });
    }
    return false;
}

struct KeyDef {
    std::string name{};
    Kind        kind{Kind::String};
    Setter      set{};
};

template<typename T>
auto top(std::string name, T LoadedSettings::* member) -> KeyDef {
    return {std::move(name), kind_of<T>(),
        [member](LoadedSettings& s, Json const& v) { s.*member = v.get<T>(); }};
}

template<typename T>
auto opt(std::string name, T SdkOptions::* member) -> KeyDef {
    return {std::move(name), kind_of<typename Unwrapped<T>::type>(),
        [member](LoadedSettings& s, Json const& v) { s.options.*member = v.get<typename Unwrapped<T>::type>(); }};
}

auto key_table() -> std::vector<KeyDef> {
    return {
        // 1-3 identity, namespace, app identity
        top("base_url", &LoadedSettings::base_url),
        top("client_id", &LoadedSettings::client_id),
        top("client_secret", &LoadedSettings::client_secret),
        top("namespace", &LoadedSettings::namespace_),
        top("publisher_namespace", &LoadedSettings::publisher_namespace),
        top("redirect_uri", &LoadedSettings::redirect_uri),
        top("sdk_version", &LoadedSettings::sdk_version),
        top("game_client_version", &LoadedSettings::game_client_version),
        opt("app_name", &SdkOptions::app_name),
        opt("app_version", &SdkOptions::app_version),
        // 4
        opt("service_urls", &SdkOptions::service_urls),
        // 5
        opt("http_timeout_secs", &SdkOptions::http_timeout_secs),
        opt("http_connect_timeout_secs", &SdkOptions::http_connect_timeout_secs),
        opt("http_retry_max", &SdkOptions::http_retry_max),
        opt("http_retry_base_delay_ms", &SdkOptions::http_retry_base_delay_ms),
        opt("http_retry_max_delay_ms", &SdkOptions::http_retry_max_delay_ms),
        opt("http_retry_jitter_factor", &SdkOptions::http_retry_jitter_factor),
        opt("http_enable_cache", &SdkOptions::http_enable_cache),
        opt("http_cache_max_entries", &SdkOptions::http_cache_max_entries),
        opt("http_enable_body_logging", &SdkOptions::http_enable_body_logging),
        // 6
        opt("ws_ping_interval_ms", &SdkOptions::ws_ping_interval_ms),
        opt("ws_reconnect_max_attempts", &SdkOptions::ws_reconnect_max_attempts),
        opt("ws_reconnect_total_timeout_secs", &SdkOptions::ws_reconnect_total_timeout_secs),
        opt("ws_reconnect_base_delay_ms", &SdkOptions::ws_reconnect_base_delay_ms),
        opt("ws_reconnect_max_delay_ms", &SdkOptions::ws_reconnect_max_delay_ms),
        opt("ws_massive_outage_threshold_secs", &SdkOptions::ws_massive_outage_threshold_secs),
        // 7
        opt("token_refresh_threshold", &SdkOptions::token_refresh_threshold),
        opt("token_refresh_max_retries", &SdkOptions::token_refresh_max_retries),
        opt("token_refresh_base_delay_ms", &SdkOptions::token_refresh_base_delay_ms),
        opt("token_refresh_max_delay_ms", &SdkOptions::token_refresh_max_delay_ms),
        // 8
        opt("telemetry_flush_interval_secs", &SdkOptions::telemetry_flush_interval_secs),
        opt("telemetry_presence_interval_secs", &SdkOptions::telemetry_presence_interval_secs),
        opt("telemetry_client_analytics_interval_secs", &SdkOptions::telemetry_client_analytics_interval_secs),
        opt("telemetry_enable_predefined_events", &SdkOptions::telemetry_enable_predefined_events),
        opt("telemetry_enable_cache", &SdkOptions::telemetry_enable_cache),
        // 9
        opt("qos_latency_poll_interval_secs", &SdkOptions::qos_latency_poll_interval_secs),
        opt("qos_ping_timeout_secs", &SdkOptions::qos_ping_timeout_secs),
        opt("qos_auto_poll_disabled", &SdkOptions::qos_auto_poll_disabled),
        // 10
        opt("trace_id_enabled", &SdkOptions::trace_id_enabled),
        opt("trace_id_version", &SdkOptions::trace_id_version),
        opt("flight_id", &SdkOptions::flight_id),
        opt("user_agent_enabled", &SdkOptions::user_agent_enabled),
        // 11
        opt("log_level", &SdkOptions::log_level),
        opt("log_http_body", &SdkOptions::log_http_body),
        opt("log_redact_keys", &SdkOptions::log_redact_keys),
        // 12
        opt("server_mode", &SdkOptions::server_mode),
        opt("ds_id", &SdkOptions::ds_id),
        opt("ams_heartbeat_interval_secs", &SdkOptions::ams_heartbeat_interval_secs),
        opt("statsd_url", &SdkOptions::statsd_url),
        opt("statsd_port", &SdkOptions::statsd_port),
        opt("statsd_metric_interval_secs", &SdkOptions::statsd_metric_interval_secs),
        // 13
        opt("flags", &SdkOptions::flags),
    };
}

// ---------------------------------------------------------------------------
// Value parsing (env vars and CLI args arrive as strings)
// ---------------------------------------------------------------------------

auto string_to_json(Kind kind, std::string const& text) -> std::optional<Json> {
    switch (kind) {
    case Kind::String:
        return Json(text);
    case Kind::Int: {
        char* end{nullptr};
        errno = 0;
        auto value = std::strtoll(text.c_str(), &end, 10);
        if (text.empty() || *end != '\0' || errno != 0) {
            return std::nullopt;
        }
        return Json(value);
    }
    case Kind::Double: {
        char* end{nullptr};
        errno = 0;
        auto value = std::strtod(text.c_str(), &end);
        if (text.empty() || *end != '\0' || errno != 0) {
            return std::nullopt;
        }
        return Json(value);
    }
    case Kind::Bool: {
        auto lower = to_lower(text);
        if (lower == "true" || lower == "1" || lower == "yes") {
            return Json(true);
        }
        if (lower == "false" || lower == "0" || lower == "no") {
            return Json(false);
        }
        return std::nullopt;
    }
    case Kind::StringList: {
        // Comma-separated (env, CLI). Blank items are dropped.
        Json list = Json::array();
        std::istringstream items{text};
        std::string item;
        while (std::getline(items, item, ',')) {
            auto const first = item.find_first_not_of(" \t");
            if (first == std::string::npos) {
                continue;
            }
            list.push_back(item.substr(first, item.find_last_not_of(" \t") - first + 1));
        }
        return list;
    }
    case Kind::StringMap:
    case Kind::BoolMap: {
        auto parsed = Json::parse(text, nullptr, false);
        if (parsed.is_discarded()) {
            return std::nullopt;
        }
        return parsed;
    }
    }
    return std::nullopt;
}

auto apply_value(
    KeyDef const& key, Json const& value, LoadedSettings& out, std::string const& source)
    -> Expected<void, Error>
{
    if (!matches_kind(key.kind, value)) {
        return unexpected(make_error(key.name + " has an invalid value (" + source + ")"));
    }
    key.set(out, value);
    return Expected<void, Error>{};
}

// ---------------------------------------------------------------------------
// Files
// ---------------------------------------------------------------------------

auto read_file(std::string const& path) -> std::optional<std::string> {
    std::ifstream in{path, std::ios::binary};
    if (!in) {
        return std::nullopt;
    }
    std::ostringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

auto join_path(std::string const& dir, std::string const& file) -> std::string {
    if (dir.empty()) {
        return file;
    }
    auto last = dir.back();
    return (last == '/' || last == '\\') ? dir + file : dir + "/" + file;
}

auto is_slot_name(std::string const& name) -> bool {
    return std::any_of(std::begin(k_slot_names), std::end(k_slot_names),
        [&](char const* slot) { return name == slot; });
}

// Recursive object merge: `overlay` wins on conflicts; nested objects merge.
auto merge_objects(Json base, Json const& overlay) -> Json {
    if (!base.is_object() || !overlay.is_object()) {
        return overlay;
    }
    for (auto const& [key, value] : overlay.items()) {
        if (base.contains(key) && base[key].is_object() && value.is_object()) {
            base[key] = merge_objects(base[key], value);
        } else {
            base[key] = value;
        }
    }
    return base;
}

// Active slot merges onto `default`. A file without slot keys is all `default`.
auto resolve_slot(Json const& doc, std::string const& slot) -> Json {
    bool has_slots = false;
    for (auto const& [key, value] : doc.items()) {
        if (is_slot_name(key) && value.is_object()) {
            has_slots = true;
            break;
        }
    }
    if (!has_slots) {
        return doc;
    }
    Json result = Json::object();
    if (doc.contains("default") && doc["default"].is_object()) {
        result = doc["default"];
    }
    if (slot != "default" && doc.contains(slot) && doc[slot].is_object()) {
        result = merge_objects(result, doc[slot]);
    }
    return result;
}

} // namespace

// ============================================================================
// Public helpers
// ============================================================================

auto to_camel_case(std::string const& snake_case) -> std::string {
    std::string out;
    bool upper_next = false;
    for (char c : snake_case) {
        if (c == '_') {
            upper_next = true;
        } else {
            out += upper_next ? static_cast<char>(std::toupper(static_cast<unsigned char>(c))) : c;
            upper_next = false;
        }
    }
    return out;
}

auto parse_environment(std::string const& name) -> std::optional<Environment> {
    auto lower = to_lower(name);
    if (lower == "default")       { return Environment::Default; }
    if (lower == "development")   { return Environment::Development; }
    if (lower == "certification") { return Environment::Certification; }
    if (lower == "production")    { return Environment::Production; }
    if (lower == "sandbox")       { return Environment::Sandbox; }
    if (lower == "integration")   { return Environment::Integration; }
    if (lower == "qa")            { return Environment::QA; }
    return std::nullopt;
}

auto environment_name(Environment env) -> std::string {
    switch (env) {
    case Environment::Development:   return "development";
    case Environment::Certification: return "certification";
    case Environment::Production:    return "production";
    case Environment::Sandbox:       return "sandbox";
    case Environment::Integration:   return "integration";
    case Environment::QA:            return "qa";
    case Environment::Default:       return "default";
    }
    return "default";
}

namespace {

// base_url: absolute https. Plain http or ws (any host, loopback included) is an insecure scheme; anything
// else is not an absolute https URL.
auto check_base_url(std::string const& base_url) -> Expected<void, Error> {
    auto const parsed = url_scheme::parse(base_url);
    if (parsed && parsed->scheme == "https") {
        return Expected<void, Error>{};
    }
    if (parsed && url_scheme::is_plain_scheme(parsed->scheme)) {
        return unexpected(make_error("insecure scheme is not allowed"));
    }
    return unexpected(make_error("base_url must be an absolute https:// URL"));
}

// Overrides: a plain http or ws scheme is rejected on any host. Empty values are not overrides.
auto check_service_urls(std::map<std::string, std::string> const& service_urls) -> Expected<void, Error> {
    for (auto const& entry : service_urls) {
        if (entry.second.empty()) {
            continue;
        }
        auto const parsed = url_scheme::parse(entry.second);
        if (parsed && url_scheme::is_plain_scheme(parsed->scheme)) {
            return unexpected(make_error("insecure scheme is not allowed"));
        }
        // Allowlist: only https or wss; any other scheme (ftp, file, ...) is rejected.
        if (!parsed || (parsed->scheme != "https" && parsed->scheme != "wss")) {
            return unexpected(make_error("service_urls entry must be an absolute https:// or wss:// URL"));
        }
    }
    return Expected<void, Error>{};
}

} // namespace

auto validate_settings(
    std::string const& base_url,
    std::string const& client_id,
    std::string const& client_secret,
    SdkOptions const& options) -> Expected<void, Error>
{
    if (base_url.empty()) {
        return unexpected(make_error("base_url is required"));
    }
    if (client_id.empty()) {
        return unexpected(make_error("client_id is required"));
    }
    // client_secret may be empty: public clients have no secret.
    if (auto checked = check_base_url(base_url); !checked) {
        return checked;
    }
    if (auto checked = check_service_urls(options.service_urls); !checked) {
        return checked;
    }
    if (!(options.token_refresh_threshold > 0.0 && options.token_refresh_threshold < 1.0)) {
        return unexpected(make_error("token_refresh_threshold must be between 0 and 1"));
    }
    if (options.ws_reconnect_max_attempts < 1) {
        return unexpected(make_error("ws_reconnect_max_attempts must be at least 1"));
    }
    if (options.ws_reconnect_total_timeout_secs < 1) {
        return unexpected(make_error("ws_reconnect_total_timeout_secs must be at least 1"));
    }
    if (options.http_retry_base_delay_ms <= 0) {
        return unexpected(make_error("http_retry_base_delay_ms must be greater than 0"));
    }
    if (options.ws_reconnect_base_delay_ms <= 0) {
        return unexpected(make_error("ws_reconnect_base_delay_ms must be greater than 0"));
    }
    if (options.token_refresh_base_delay_ms <= 0) {
        return unexpected(make_error("token_refresh_base_delay_ms must be greater than 0"));
    }
    static constexpr char const* k_levels[] = {"verbose", "debug", "info", "warning", "error", "off"};
    auto level = to_lower(options.log_level);
    if (std::none_of(std::begin(k_levels), std::end(k_levels), [&](char const* l) { return level == l; })) {
        return unexpected(make_error("log_level must be one of: Verbose, Debug, Info, Warning, Error, Off"));
    }
    return Expected<void, Error>{};
}

// ============================================================================
// load_settings
// ============================================================================

auto load_settings(SettingsLoadOptions const& options) -> Expected<LoadedSettings, Error> {
    auto getenv_fn = options.getenv_fn;
    if (!getenv_fn) {
        getenv_fn = [](std::string const& name) -> std::optional<std::string> {
            auto const* value = std::getenv(name.c_str());
            if (value == nullptr) {
                return std::nullopt;
            }
            return std::string{value};
        };
    }

    auto keys = key_table();

    // CLI: -AB<camelCase>=value (or "-ABcamelCase value"); key match is case-insensitive.
    std::map<std::string, std::string> cli;
    for (std::size_t i = 0; i < options.args.size(); ++i) {
        auto const& arg = options.args[i];
        if (arg.rfind("-AB", 0) != 0 || arg.size() <= 3) {
            continue;
        }
        auto body = arg.substr(3);
        auto eq   = body.find('=');
        if (eq != std::string::npos) {
            cli[to_lower(body.substr(0, eq))] = body.substr(eq + 1);
        } else if (i + 1 < options.args.size() && options.args[i + 1].rfind('-', 0) != 0) {
            cli[to_lower(body)] = options.args[i + 1];
            ++i;
        } else {
            cli[to_lower(body)] = "true";
        }
    }

    // Active environment slot: code, then AB_ENVIRONMENT, then -ABenvironment.
    Environment environment = Environment::Default;
    if (options.environment.has_value()) {
        environment = *options.environment;
    } else if (auto env_var = getenv_fn("AB_ENVIRONMENT"); env_var && !env_var->empty()) {
        auto parsed = parse_environment(*env_var);
        if (!parsed) {
            return unexpected(make_error("environment has an invalid value (AB_ENVIRONMENT)"));
        }
        environment = *parsed;
    } else if (auto it = cli.find("environment"); it != cli.end()) {
        auto parsed = parse_environment(it->second);
        if (!parsed) {
            return unexpected(make_error("environment has an invalid value (-ABenvironment)"));
        }
        environment = *parsed;
    }
    auto slot = environment_name(environment);

    // Search path: working directory, then ~/.accelbyte.
    auto dirs = options.search_dirs;
    if (dirs.empty()) {
        dirs.emplace_back("");
        auto home = getenv_fn("USERPROFILE");
        if (!home || home->empty()) {
            home = getenv_fn("HOME");
        }
        if (home && !home->empty()) {
            dirs.push_back(join_path(*home, ".accelbyte"));
        }
    }

    auto find_file = [&](std::string const& name) -> std::optional<std::string> {
        for (auto const& dir : dirs) {
            auto path = join_path(dir, name);
            if (read_file(path).has_value()) {
                return path;
            }
        }
        return std::nullopt;
    };

    LoadedSettings out;
    out.environment = environment;

    auto apply_file = [&](std::string const& path) -> Expected<void, Error> {
        auto text = read_file(path);
        if (!text) {
            return Expected<void, Error>{};
        }
        auto doc = Json::parse(*text, nullptr, false);
        if (doc.is_discarded() || !doc.is_object()) {
            return unexpected(make_error(path + " is not valid JSON"));
        }
        auto flat = resolve_slot(doc, slot);
        for (auto const& key : keys) {
            if (flat.contains(key.name) && !flat[key.name].is_null()) {
                auto applied = apply_value(key, flat[key.name], out, path);
                if (!applied) {
                    return applied;
                }
            }
        }
        return Expected<void, Error>{};
    };

    if (auto path = find_file(options.config_file_name)) {
        auto applied = apply_file(*path);
        if (!applied) {
            return unexpected(applied.error());
        }
    }

    // OAuth file: per-platform file first, then the shared one.
    std::optional<std::string> oauth_path;
    if (!options.platform.empty()) {
        auto stem   = options.oauth_file_name;
        auto dot    = stem.rfind('.');
        auto suffix = "_" + to_lower(options.platform);
        auto name   = dot == std::string::npos ? stem + suffix : stem.substr(0, dot) + suffix + stem.substr(dot);
        oauth_path  = find_file(name);
    }
    if (!oauth_path) {
        oauth_path = find_file(options.oauth_file_name);
    }
    if (oauth_path) {
        auto applied = apply_file(*oauth_path);
        if (!applied) {
            return unexpected(applied.error());
        }
    }

    // Env vars: AB_<UPPER_SNAKE>.
    for (auto const& key : keys) {
        auto env_name = "AB_" + to_upper(key.name);
        auto raw      = getenv_fn(env_name);
        if (!raw) {
            continue;
        }
        auto value = string_to_json(key.kind, *raw);
        if (!value) {
            return unexpected(make_error(key.name + " has an invalid value (" + env_name + ")"));
        }
        auto applied = apply_value(key, *value, out, env_name);
        if (!applied) {
            return unexpected(applied.error());
        }
    }

    // CLI args.
    for (auto const& key : keys) {
        auto it = cli.find(to_lower(to_camel_case(key.name)));
        if (it == cli.end()) {
            continue;
        }
        auto value = string_to_json(key.kind, it->second);
        if (!value) {
            return unexpected(make_error(key.name + " has an invalid value (-AB" + to_camel_case(key.name) + ")"));
        }
        auto applied = apply_value(key, *value, out, "-AB" + to_camel_case(key.name));
        if (!applied) {
            return unexpected(applied.error());
        }
    }

    return out;
}

} // namespace accelbyte
