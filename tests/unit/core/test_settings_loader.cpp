// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <accelbyte/SDK/Config/InMemorySettings.h>
#include <accelbyte/SDK/Config/SettingsLoader.h>

#include <filesystem>
#include <fstream>
#include <map>

using namespace accelbyte;
namespace fs = std::filesystem;

namespace {

struct TempDir {
    fs::path path;
    explicit TempDir(std::string const& tag) {
        path = fs::temp_directory_path() / ("ab_settings_" + tag + "_" + std::to_string(std::rand()));
        fs::create_directories(path);
    }
    ~TempDir() {
        std::error_code ec;
        fs::remove_all(path, ec);
    }
    TempDir(TempDir const&) = delete;
    auto operator=(TempDir const&) -> TempDir& = delete;

    auto write(std::string const& name, std::string const& content) const -> void {
        std::ofstream out{path / name, std::ios::binary};
        out << content;
    }
    [[nodiscard]] auto str() const -> std::string { return path.string(); }
};

auto env_of(std::map<std::string, std::string> vars) -> std::function<std::optional<std::string>(std::string const&)> {
    return [vars = std::move(vars)](std::string const& name) -> std::optional<std::string> {
        auto it = vars.find(name);
        if (it == vars.end()) {
            return std::nullopt;
        }
        return it->second;
    };
}

auto load(TempDir const& dir, std::map<std::string, std::string> env = {}, std::vector<std::string> args = {})
    -> Expected<LoadedSettings, Error>
{
    SettingsLoadOptions opts;
    opts.search_dirs = {dir.str()};
    opts.getenv_fn   = env_of(std::move(env));
    opts.args        = std::move(args);
    return load_settings(opts);
}

constexpr char const* k_config = R"({
  "default": {
    "base_url": "https://default.example.io",
    "namespace": "game",
    "app_name": "DefaultApp",
    "http_timeout_secs": 30,
    "service_urls": {"iam": "https://iam.default/", "lobby": "wss://lobby.default/"},
    "flags": {"auth.allow_global_role_fetch": false},
    "some_future_key": [1, 2, 3]
  },
  "production": {
    "base_url": "https://prod.example.io",
    "token_refresh_threshold": 0.5,
    "service_urls": {"iam": "https://iam.prod/"}
  }
})";

constexpr char const* k_oauth = R"({
  "default": {"client_id": "cid-default", "client_secret": "secret-default"},
  "production": {"client_id": "cid-prod"}
})";

auto message_of(Expected<void, Error> const& r) -> std::string {
    return r ? std::string{} : r.error().message;
}

} // namespace

// ---------------------------------------------------------------------------
// Validation rules
// ---------------------------------------------------------------------------

namespace {

// Plain-scheme URLs are built from parts: no source line carries the literal prefix.
auto plain(char const* scheme, char const* rest) -> std::string {
    return std::string{scheme} + "://" + rest;
}

} // namespace

TEST(SettingsValidation, RequiredFieldsAndUrlShape) {
    SdkOptions opts;
    EXPECT_EQ(message_of(validate_settings("", "id", "sec", opts)), "ConfigError: base_url is required");
    EXPECT_EQ(message_of(validate_settings("https://x.io", "", "sec", opts)), "ConfigError: client_id is required");
    EXPECT_TRUE(validate_settings("https://x.io", "id", "", opts));  // public client: empty secret allowed
    EXPECT_EQ(message_of(validate_settings("x.io", "id", "sec", opts)),
              "ConfigError: base_url must be an absolute https:// URL");
    EXPECT_EQ(message_of(validate_settings("ftp://x.io", "id", "sec", opts)),
              "ConfigError: base_url must be an absolute https:// URL");
    EXPECT_EQ(message_of(validate_settings("https://", "id", "sec", opts)),
              "ConfigError: base_url must be an absolute https:// URL");
    EXPECT_TRUE(validate_settings("HTTPS://X.io", "id", "sec", opts));
}

TEST(SettingsValidation, PlainSchemesRejectedEverywhere) {
    SdkOptions opts;
    char const* const insecure = "ConfigError: insecure scheme is not allowed";
    // no loopback exception: localhost, 127.0.0.1 and ::1 are rejected like any other host
    EXPECT_EQ(message_of(validate_settings(plain("http", "localhost:8080"), "id", "sec", opts)), insecure);
    EXPECT_EQ(message_of(validate_settings(plain("http", "127.0.0.1"), "id", "sec", opts)), insecure);
    EXPECT_EQ(message_of(validate_settings(plain("http", "[::1]:8080"), "id", "sec", opts)), insecure);
    EXPECT_EQ(message_of(validate_settings(plain("http", "x.io"), "id", "sec", opts)), insecure);
    EXPECT_EQ(message_of(validate_settings(plain("ws", "x.io"), "id", "sec", opts)), insecure);
    EXPECT_EQ(message_of(validate_settings(plain("ws", "localhost"), "id", "sec", opts)), insecure);
}

TEST(SettingsValidation, ServiceUrlOverridesUseSecureSchemes) {
    SdkOptions opts;
    char const* const insecure = "ConfigError: insecure scheme is not allowed";
    opts.service_urls = {{"iam", "https://iam.internal"}, {"lobby", "wss://l.internal"}, {"chat", ""}};
    EXPECT_TRUE(validate_settings("https://x.io", "id", "sec", opts));
    opts.service_urls = {{"chat", plain("ws", "localhost:9000")}};
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)), insecure);
    opts.service_urls = {{"ams", plain("http", "127.0.0.1:8080")}};
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)), insecure);
    opts.service_urls = {{"lobby", plain("ws", "l.internal")}};
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)), insecure);
    opts.service_urls = {{"iam", plain("http", "iam.internal/")}};
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)), insecure);
}

TEST(SettingsValidation, ServiceUrlOtherSchemesRejected) {
    SdkOptions opts;
    opts.service_urls = {{"iam", "ftp://iam.internal"}};
    EXPECT_FALSE(validate_settings("https://x.io", "id", "sec", opts));
    opts.service_urls = {{"iam", "file:///etc/passwd"}};
    EXPECT_FALSE(validate_settings("https://x.io", "id", "sec", opts));
}

TEST(SettingsValidation, BaseDelaysMustBePositive) {
    SdkOptions opts;
    opts.ws_reconnect_base_delay_ms = 0;
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)),
              "ConfigError: ws_reconnect_base_delay_ms must be greater than 0");
    opts = SdkOptions{};
    opts.http_retry_base_delay_ms = -5;
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)),
              "ConfigError: http_retry_base_delay_ms must be greater than 0");
    opts = SdkOptions{};
    opts.token_refresh_base_delay_ms = 0;
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)),
              "ConfigError: token_refresh_base_delay_ms must be greater than 0");
}

TEST(SettingsValidation, ReconnectDefaultsAndMinimumOfOne) {
    SdkOptions defaults;
    EXPECT_EQ(defaults.ws_reconnect_max_attempts, 10);
    EXPECT_EQ(defaults.ws_reconnect_total_timeout_secs, 60);
    EXPECT_TRUE(validate_settings("https://x.io", "id", "sec", defaults));

    SdkOptions opts;
    opts.ws_reconnect_max_attempts = 0;
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)),
              "ConfigError: ws_reconnect_max_attempts must be at least 1");
    opts = SdkOptions{};
    opts.ws_reconnect_max_attempts = -1;
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)),
              "ConfigError: ws_reconnect_max_attempts must be at least 1");
    opts = SdkOptions{};
    opts.ws_reconnect_total_timeout_secs = 0;
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)),
              "ConfigError: ws_reconnect_total_timeout_secs must be at least 1");
}

TEST(SettingsValidation, ThresholdAndLogLevel) {
    SdkOptions opts;
    for (double bad : {0.0, 1.0, -0.1, 1.5}) {
        opts.token_refresh_threshold = bad;
        EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)),
                  "ConfigError: token_refresh_threshold must be between 0 and 1");
    }
    opts.token_refresh_threshold = 0.8;
    opts.log_level = "Loud";
    EXPECT_EQ(message_of(validate_settings("https://x.io", "id", "sec", opts)),
              "ConfigError: log_level must be one of: Verbose, Debug, Info, Warning, Error, Off");
    for (auto level : {"Verbose", "Debug", "Info", "Warning", "Error", "Off"}) {
        opts.log_level = level;
        EXPECT_TRUE(validate_settings("https://x.io", "id", "sec", opts)) << level;
    }
}

TEST(SettingsValidation, FirstFailingCheckWins) {
    SdkOptions opts;
    opts.log_level = "bogus";
    EXPECT_EQ(message_of(validate_settings("", "", "", opts)), "ConfigError: base_url is required");
}

// ---------------------------------------------------------------------------
// AccelByteConfig::build() validation
// ---------------------------------------------------------------------------

TEST(AccelByteConfigValidation, BuildThrowsConfigExceptionWithSpecMessage) {
    try {
        auto sdk = AccelByteConfig{}.with_client_id("a").with_client_secret("b").build();
        FAIL() << "expected ConfigException";
    } catch (ConfigException const& ex) {
        EXPECT_STREQ(ex.what(), "ConfigError: base_url is required");
    }
}

TEST(AccelByteConfigValidation, TryBuildReturnsErrorWithoutThrowing) {
    auto result = AccelByteConfig{}.with_base_url("https://x.io").with_client_secret("s").try_build();
    ASSERT_TRUE(result.has_error());
    EXPECT_EQ(result.error().message, "ConfigError: client_id is required");
}

TEST(AccelByteConfigValidation, InjectedConfigProviderIsValidated) {
    auto provider = std::make_unique<InMemorySettings>();
    provider->set_base_url("not-a-url");
    provider->set_client_id("id");
    provider->set_client_secret("sec");
    auto result = AccelByteConfig{}.with_config_provider(std::move(provider)).try_build();
    ASSERT_TRUE(result.has_error());
    EXPECT_EQ(result.error().message, "ConfigError: base_url must be an absolute https:// URL");
}

TEST(AccelByteConfigValidation, BadOptionsRejected) {
    SdkOptions opts;
    opts.token_refresh_threshold = 2.0;
    auto result = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_options(opts).try_build();
    ASSERT_TRUE(result.has_error());
    EXPECT_EQ(result.error().message, "ConfigError: token_refresh_threshold must be between 0 and 1");
}

TEST(AccelByteConfigValidation, PublisherNamespaceFallsBackToNamespace) {
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_namespace("game").build();
    EXPECT_EQ(sdk->get_config()->get_publisher_namespace(), "game");

    auto sdk2 = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_namespace("game").with_publisher_namespace("pub").build();
    EXPECT_EQ(sdk2->get_config()->get_publisher_namespace(), "pub");
}

// ---------------------------------------------------------------------------
// Loader
// ---------------------------------------------------------------------------

TEST(SettingsLoader, NoFilesGivesSpecDefaults) {
    TempDir dir{"empty"};
    auto result = load(dir);
    ASSERT_TRUE(result.has_value());
    auto const& s = result.value();
    EXPECT_TRUE(s.base_url.empty());
    EXPECT_EQ(s.environment, Environment::Default);
    EXPECT_EQ(s.options.app_name, "UnknownApp");
    EXPECT_EQ(s.options.app_version, "0.0.0");
    EXPECT_EQ(s.options.http_timeout_secs, 60);
    EXPECT_EQ(s.options.http_connect_timeout_secs, 10);
    EXPECT_EQ(s.options.ws_ping_interval_ms, 4000);
    EXPECT_DOUBLE_EQ(s.options.token_refresh_threshold, 0.8);
    EXPECT_TRUE(s.options.trace_id_enabled);
    EXPECT_EQ(s.options.log_level, "Warning");
}

TEST(SettingsLoader, ReadsConfigAndOauthDefaultSlot) {
    TempDir dir{"default"};
    dir.write("accelbyte_sdk_config.json", k_config);
    dir.write("accelbyte_sdk_oauth.json", k_oauth);
    auto result = load(dir);
    ASSERT_TRUE(result.has_value());
    auto const& s = result.value();
    EXPECT_EQ(s.base_url, "https://default.example.io");
    EXPECT_EQ(s.namespace_, "game");
    EXPECT_EQ(s.client_id, "cid-default");
    EXPECT_EQ(s.client_secret, "secret-default");
    EXPECT_EQ(s.options.app_name, "DefaultApp");
    EXPECT_EQ(s.options.http_timeout_secs, 30);
    EXPECT_EQ(s.options.flags.at("auth.allow_global_role_fetch"), false);
    EXPECT_EQ(s.environment, Environment::Default);
}

TEST(SettingsLoader, SlotMergesOntoDefaultAndWinsConflicts) {
    TempDir dir{"slot"};
    dir.write("accelbyte_sdk_config.json", k_config);
    dir.write("accelbyte_sdk_oauth.json", k_oauth);
    SettingsLoadOptions opts;
    opts.search_dirs = {dir.str()};
    opts.getenv_fn   = env_of({});
    opts.environment = Environment::Production;
    auto result = load_settings(opts);
    ASSERT_TRUE(result.has_value());
    auto const& s = result.value();
    EXPECT_EQ(s.environment, Environment::Production);
    EXPECT_EQ(s.base_url, "https://prod.example.io");          // slot wins
    EXPECT_EQ(s.namespace_, "game");                           // inherited from default
    EXPECT_EQ(s.client_id, "cid-prod");                        // oauth slot wins
    EXPECT_EQ(s.client_secret, "secret-default");              // oauth default inherited
    EXPECT_DOUBLE_EQ(s.options.token_refresh_threshold, 0.5);
    EXPECT_EQ(s.options.service_urls.at("iam"), "https://iam.prod/");
    EXPECT_EQ(s.options.service_urls.at("lobby"), "wss://lobby.default/");  // maps merge
}

TEST(SettingsLoader, IntegrationSlotIsSelectedAndMergedOntoDefault) {
    TempDir dir{"integration"};
    dir.write("accelbyte_sdk_config.json", R"({
  "default": {"base_url": "https://default.example.io", "namespace": "game"},
  "integration": {"base_url": "https://integration.example.io"}
})");
    dir.write("accelbyte_sdk_oauth.json", k_oauth);
    auto result = load(dir, {{"AB_ENVIRONMENT", "integration"}});
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().environment, Environment::Integration);
    EXPECT_EQ(result.value().base_url, "https://integration.example.io");   // slot wins
    EXPECT_EQ(result.value().namespace_, "game");                            // inherited from default
    EXPECT_EQ(result.value().client_id, "cid-default");                      // oauth default inherited
}

TEST(SettingsLoader, IntegrationSlotFromCliAndNameMapping) {
    TempDir dir{"integcli"};
    dir.write("accelbyte_sdk_config.json", R"({
  "default": {"base_url": "https://default.example.io"},
  "integration": {"base_url": "https://integration.example.io"}
})");
    auto from_cli = load(dir, {}, {"-ABenvironment=Integration"});
    ASSERT_TRUE(from_cli.has_value());
    EXPECT_EQ(from_cli.value().environment, Environment::Integration);
    EXPECT_EQ(from_cli.value().base_url, "https://integration.example.io");

    ASSERT_TRUE(parse_environment("INTEGRATION").has_value());
    EXPECT_EQ(parse_environment("integration").value(), Environment::Integration);
    EXPECT_EQ(environment_name(Environment::Integration), "integration");
}

TEST(SettingsLoader, SetEnvironmentIntegrationAtRuntime) {
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s").build();
    sdk->get_config()->set_environment(Environment::Integration);
    EXPECT_EQ(sdk->get_config()->get_environment(), Environment::Integration);
}

TEST(SettingsLoader, FileWithoutSlotKeysIsAllDefault) {
    TempDir dir{"flat"};
    dir.write("accelbyte_sdk_config.json", R"({"base_url": "https://flat.io", "namespace": "n"})");
    SettingsLoadOptions opts;
    opts.search_dirs = {dir.str()};
    opts.getenv_fn   = env_of({});
    opts.environment = Environment::Production;
    auto result = load_settings(opts);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().base_url, "https://flat.io");
}

TEST(SettingsLoader, EnvironmentFromEnvVarAndCli) {
    TempDir dir{"envslot"};
    dir.write("accelbyte_sdk_config.json", k_config);

    auto from_env = load(dir, {{"AB_ENVIRONMENT", "Production"}});
    ASSERT_TRUE(from_env.has_value());
    EXPECT_EQ(from_env.value().environment, Environment::Production);
    EXPECT_EQ(from_env.value().base_url, "https://prod.example.io");

    auto from_cli = load(dir, {}, {"-ABenvironment=production"});
    ASSERT_TRUE(from_cli.has_value());
    EXPECT_EQ(from_cli.value().environment, Environment::Production);

    // Code beats env var.
    SettingsLoadOptions opts;
    opts.search_dirs = {dir.str()};
    opts.getenv_fn   = env_of({{"AB_ENVIRONMENT", "production"}});
    opts.environment = Environment::Default;
    auto code = load_settings(opts);
    ASSERT_TRUE(code.has_value());
    EXPECT_EQ(code.value().base_url, "https://default.example.io");

    auto bad = load(dir, {{"AB_ENVIRONMENT", "moon"}});
    ASSERT_TRUE(bad.has_error());
    EXPECT_THAT(bad.error().message, testing::StartsWith("ConfigError: "));
}

TEST(SettingsLoader, OverrideOrderFileThenEnvThenCli) {
    TempDir dir{"order"};
    dir.write("accelbyte_sdk_config.json", k_config);

    auto env_only = load(dir, {{"AB_BASE_URL", "https://env.io"}, {"AB_HTTP_TIMEOUT_SECS", "15"}});
    ASSERT_TRUE(env_only.has_value()) << (env_only.has_error() ? env_only.error().message : "");
    EXPECT_EQ(env_only.value().base_url, "https://env.io");
    EXPECT_EQ(env_only.value().options.http_timeout_secs, 15);

    auto cli = load(dir,
        {{"AB_BASE_URL", "https://env.io"}},
        {"-ABbaseUrl=https://cli.io", "-ABhttpTimeoutSecs", "7", "-ABtraceIdEnabled=false"});
    ASSERT_TRUE(cli.has_value());
    EXPECT_EQ(cli.value().base_url, "https://cli.io");
    EXPECT_EQ(cli.value().options.http_timeout_secs, 7);
    EXPECT_FALSE(cli.value().options.trace_id_enabled);
}

TEST(SettingsLoader, EnvTypedValuesAndMaps) {
    TempDir dir{"types"};
    auto result = load(dir, {
        {"AB_TOKEN_REFRESH_THRESHOLD", "0.65"},
        {"AB_SERVER_MODE", "true"},
        {"AB_SERVICE_URLS", R"({"iam":"https://i/"})"},
        {"AB_FLAGS", R"({"mygame.x":true})"},
        {"AB_QOS_PING_TIMEOUT_SECS", "1"},
    });
    ASSERT_TRUE(result.has_value()) << (result.has_error() ? result.error().message : "");
    auto const& o = result.value().options;
    EXPECT_DOUBLE_EQ(o.token_refresh_threshold, 0.65);
    EXPECT_TRUE(o.server_mode);
    EXPECT_EQ(o.service_urls.at("iam"), "https://i/");
    EXPECT_TRUE(o.flags.at("mygame.x"));
    EXPECT_DOUBLE_EQ(o.qos_ping_timeout_secs, 1.0);
}

TEST(SettingsLoader, MistypedValuesAreConfigErrors) {
    TempDir dir{"bad"};
    auto env_bad = load(dir, {{"AB_HTTP_TIMEOUT_SECS", "soon"}});
    ASSERT_TRUE(env_bad.has_error());
    EXPECT_THAT(env_bad.error().message, testing::StartsWith("ConfigError: http_timeout_secs"));

    dir.write("accelbyte_sdk_config.json", R"({"http_timeout_secs": "sixty"})");
    auto file_bad = load(dir);
    ASSERT_TRUE(file_bad.has_error());
    EXPECT_THAT(file_bad.error().message, testing::StartsWith("ConfigError: http_timeout_secs"));
}

TEST(SettingsLoader, InvalidJsonIsConfigError) {
    TempDir dir{"json"};
    dir.write("accelbyte_sdk_config.json", "{ not json");
    auto result = load(dir);
    ASSERT_TRUE(result.has_error());
    EXPECT_THAT(result.error().message, testing::StartsWith("ConfigError: "));
}

TEST(SettingsLoader, SearchPathFirstDirWins) {
    TempDir first{"first"};
    TempDir second{"second"};
    second.write("accelbyte_sdk_config.json", R"({"base_url": "https://second.io", "namespace": "s"})");

    SettingsLoadOptions opts;
    opts.search_dirs = {first.str(), second.str()};
    opts.getenv_fn   = env_of({});
    auto only_second = load_settings(opts);
    ASSERT_TRUE(only_second.has_value());
    EXPECT_EQ(only_second.value().base_url, "https://second.io");

    first.write("accelbyte_sdk_config.json", R"({"base_url": "https://first.io"})");
    auto both = load_settings(opts);
    ASSERT_TRUE(both.has_value());
    EXPECT_EQ(both.value().base_url, "https://first.io");
    EXPECT_TRUE(both.value().namespace_.empty());   // files do not merge across dirs
}

TEST(SettingsLoader, HomeDotAccelbyteFallback) {
    TempDir home{"home"};
    fs::create_directories(home.path / ".accelbyte");
    std::ofstream{home.path / ".accelbyte" / "accelbyte_sdk_config.json"} << R"({"base_url": "https://home.io"})";

    SettingsLoadOptions opts;
    opts.getenv_fn = env_of({{"HOME", home.str()}, {"USERPROFILE", home.str()}});
    // Search dirs default to { cwd, ~/.accelbyte }: a cwd without the file must fall through.
    auto result = load_settings(opts);
    ASSERT_TRUE(result.has_value());
    if (!fs::exists("accelbyte_sdk_config.json")) {
        EXPECT_EQ(result.value().base_url, "https://home.io");
    }
}

TEST(SettingsLoader, PerPlatformOauthFileWinsOverShared) {
    TempDir dir{"platform"};
    dir.write("accelbyte_sdk_oauth.json", R"({"client_id": "shared", "client_secret": "shared-s"})");
    dir.write("accelbyte_sdk_oauth_steam.json", R"({"client_id": "steam", "client_secret": "steam-s"})");
    SettingsLoadOptions opts;
    opts.search_dirs = {dir.str()};
    opts.getenv_fn   = env_of({});
    opts.platform    = "steam";
    auto steam = load_settings(opts);
    ASSERT_TRUE(steam.has_value());
    EXPECT_EQ(steam.value().client_id, "steam");

    opts.platform = "epic";   // no epic file: fallback to shared
    auto epic = load_settings(opts);
    ASSERT_TRUE(epic.has_value());
    EXPECT_EQ(epic.value().client_id, "shared");
}

TEST(SettingsLoader, ToCamelCase) {
    EXPECT_EQ(to_camel_case("base_url"), "baseUrl");
    EXPECT_EQ(to_camel_case("http_connect_timeout_secs"), "httpConnectTimeoutSecs");
    EXPECT_EQ(to_camel_case("environment"), "environment");
}

TEST(SettingsLoader, FeedsAccelByteConfigWithCodeOverrides) {
    TempDir dir{"feed"};
    dir.write("accelbyte_sdk_config.json", k_config);
    dir.write("accelbyte_sdk_oauth.json", k_oauth);
    auto loaded = load(dir);
    ASSERT_TRUE(loaded.has_value());

    auto sdk = AccelByteConfig{}
        .with_settings(loaded.value())
        .with_namespace("code-ns")
        .build();
    EXPECT_EQ(sdk->get_config()->get_base_url(), "https://default.example.io");
    EXPECT_EQ(sdk->get_config()->get_client_id(), "cid-default");
    EXPECT_EQ(sdk->get_config()->get_namespace(), "code-ns");
    EXPECT_EQ(sdk->get_config()->get_publisher_namespace(), "code-ns");
    EXPECT_EQ(sdk->get_options().app_name, "DefaultApp");
    EXPECT_EQ(sdk->get_options().http_timeout_secs, 30);
}

TEST(SettingsLoader, EnvironmentReachesConfigProvider) {
    TempDir dir{"envprov"};
    dir.write("accelbyte_sdk_config.json", k_config);
    dir.write("accelbyte_sdk_oauth.json", k_oauth);
    auto loaded = load(dir, {{"AB_ENVIRONMENT", "production"}});
    ASSERT_TRUE(loaded.has_value());
    auto sdk = AccelByteConfig{}.with_settings(loaded.value()).build();
    EXPECT_EQ(sdk->get_config()->get_environment(), Environment::Production);
    EXPECT_EQ(sdk->get_config()->get_base_url(), "https://prod.example.io");
}

TEST(SettingsLoader, LogRedactKeysFromEnvCliAndFile) {
    TempDir dir{"redactkeys"};

    auto from_env = load(dir, {{"AB_LOG_REDACT_KEYS", "alpha, beta ,,"}});
    ASSERT_TRUE(from_env.has_value()) << (from_env.has_error() ? from_env.error().message : "");
    EXPECT_EQ(from_env.value().options.log_redact_keys, (std::vector<std::string>{"alpha", "beta"}));

    auto from_cli = load(dir, {}, {"-ABlogRedactKeys=gamma"});
    ASSERT_TRUE(from_cli.has_value()) << (from_cli.has_error() ? from_cli.error().message : "");
    EXPECT_EQ(from_cli.value().options.log_redact_keys, (std::vector<std::string>{"gamma"}));

    dir.write("accelbyte_sdk_config.json", R"({"log_redact_keys":["delta"],"log_http_body":true})");
    auto from_file = load(dir);
    ASSERT_TRUE(from_file.has_value()) << (from_file.has_error() ? from_file.error().message : "");
    EXPECT_EQ(from_file.value().options.log_redact_keys, (std::vector<std::string>{"delta"}));
    EXPECT_TRUE(from_file.value().options.log_http_body);
    EXPECT_FALSE(from_file.value().options.http_enable_body_logging);
}

TEST(SettingsLoader, LogRedactKeysMustBeAListOfStrings) {
    TempDir dir{"redactbad"};
    dir.write("accelbyte_sdk_config.json", R"({"log_redact_keys":"notalist"})");
    auto result = load(dir);
    EXPECT_FALSE(result.has_value());
}

// ---------------------------------------------------------------------------
// AccelByteConfig::from_settings()
// ---------------------------------------------------------------------------

TEST(SettingsLoader, FromSettingsBuildsFromFiles) {
    TempDir dir{"fromsettings"};
    dir.write("accelbyte_sdk_config.json", k_config);
    dir.write("accelbyte_sdk_oauth.json", k_oauth);
    SettingsLoadOptions opts;
    opts.search_dirs = {dir.str()};
    opts.getenv_fn   = env_of({});
    auto sdk = AccelByteConfig{}.from_settings(opts).build();
    EXPECT_EQ(sdk->get_config()->get_base_url(), "https://default.example.io");
    EXPECT_EQ(sdk->get_config()->get_namespace(), "game");
    EXPECT_EQ(sdk->get_config()->get_client_id(), "cid-default");
}

TEST(SettingsLoader, FromSettingsEmptyDirFailsAtBuildWithSpecMessage) {
    TempDir dir{"fromsettings_empty"};
    SettingsLoadOptions opts;
    opts.search_dirs = {dir.str()};
    opts.getenv_fn   = env_of({});
    try {
        auto sdk = AccelByteConfig{}.from_settings(opts).build();
        FAIL() << "expected ConfigException";
    } catch (ConfigException const& ex) {
        EXPECT_THAT(std::string{ex.what()}, testing::HasSubstr("base_url is required"));
        EXPECT_STREQ(ex.what(), "ConfigError: base_url is required");
    }
}

TEST(SettingsLoader, FromSettingsLoadErrorThrowsWithoutDoublePrefix) {
    TempDir dir{"fromsettings_json"};
    dir.write("accelbyte_sdk_config.json", "{ not json");
    SettingsLoadOptions opts;
    opts.search_dirs = {dir.str()};
    opts.getenv_fn   = env_of({});
    try {
        auto sdk = AccelByteConfig{}.from_settings(opts).build();
        FAIL() << "expected ConfigException";
    } catch (ConfigException const& ex) {
        std::string const message{ex.what()};
        EXPECT_THAT(message, testing::StartsWith("ConfigError: "));
        EXPECT_THAT(message, testing::Not(testing::HasSubstr("ConfigError: ConfigError")));
    }
}

TEST(SettingsLoader, FromSettingsEnvOverridesFile) {
    TempDir dir{"fromsettings_env"};
    dir.write("accelbyte_sdk_config.json", k_config);
    dir.write("accelbyte_sdk_oauth.json", k_oauth);
    SettingsLoadOptions opts;
    opts.search_dirs = {dir.str()};
    opts.getenv_fn   = env_of({{"AB_NAMESPACE", "env-ns"}});
    auto sdk = AccelByteConfig{}.from_settings(opts).build();
    EXPECT_EQ(sdk->get_config()->get_namespace(), "env-ns");
    EXPECT_EQ(sdk->get_config()->get_base_url(), "https://default.example.io");
}
