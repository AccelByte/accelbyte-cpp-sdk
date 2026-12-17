// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Loads the settings the example programs need from a JSON file.
//
// Where the file is looked up (first match wins):
//   1. the first command-line argument:          example.exe path\to\config.json
//   2. the ACCELBYTE_EXAMPLE_CONFIG environment variable
//   3. config.json in the current directory
//
// Copy examples/config.example.json to config.json and fill it in. config.json holds secrets and is
// git-ignored: never commit it.

#ifndef ACCELBYTE_EXAMPLES_COMMON_EXAMPLECONFIG_H_
#define ACCELBYTE_EXAMPLES_COMMON_EXAMPLECONFIG_H_

#include <nlohmann/json.hpp>

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <optional>
#include <string>
#include <vector>

namespace accelbyte::examples {

struct ExampleConfig {
    // Required.
    std::string base_url{};              // https://<your-env>.accelbyte.io
    std::string namespace_{};            // game namespace
    std::string client_id{};             // public IAM client players log in with
    std::string admin_client_id{};       // confidential IAM client (client credentials login)
    std::string admin_client_secret{};

    // Optional.
    std::string client_secret{};         // only when client_id is a confidential client
    std::string admin_username{};        // a real user account, for the password login in wrapper_login
    std::string admin_password{};

    // Loads and validates the config. On any problem prints what is wrong to stderr and returns
    // nullopt: the caller exits with code 1.
    [[nodiscard]] static auto load(int argc, char** argv) -> std::optional<ExampleConfig>
    {
        std::string path{"config.json"};
        if (argc > 1 && argv[1] != nullptr && argv[1][0] != '\0') {
            path = argv[1];
        } else if (char const* env = std::getenv("ACCELBYTE_EXAMPLE_CONFIG"); env != nullptr && env[0] != '\0') {
            path = env;
        }

        std::ifstream file{path};
        if (!file.is_open()) {
            std::fprintf(stderr,
                "Cannot open the config file '%s'.\n"
                "Copy examples/config.example.json to config.json, fill it in, then either run the example\n"
                "from the folder that holds it, pass its path as the first argument, or set the\n"
                "ACCELBYTE_EXAMPLE_CONFIG environment variable. config.json is git-ignored: never commit it.\n",
                path.c_str());
            return std::nullopt;
        }

        nlohmann::json json;
        try {
            json = nlohmann::json::parse(file);
        } catch (nlohmann::json::exception const& e) {
            std::fprintf(stderr, "Config file '%s' is not valid JSON: %s\n", path.c_str(), e.what());
            return std::nullopt;
        }

        ExampleConfig cfg;
        cfg.base_url            = read_string(json, "base_url");
        cfg.namespace_          = read_string(json, "namespace");
        cfg.client_id           = read_string(json, "client_id");
        cfg.client_secret       = read_string(json, "client_secret");
        cfg.admin_client_id     = read_string(json, "admin_client_id");
        cfg.admin_client_secret = read_string(json, "admin_client_secret");
        cfg.admin_username      = read_string(json, "admin_username");
        cfg.admin_password      = read_string(json, "admin_password");

        std::vector<std::string> missing;
        if (cfg.base_url.empty())            missing.emplace_back("base_url");
        if (cfg.namespace_.empty())          missing.emplace_back("namespace");
        if (cfg.client_id.empty())           missing.emplace_back("client_id");
        if (cfg.admin_client_id.empty())     missing.emplace_back("admin_client_id");
        if (cfg.admin_client_secret.empty()) missing.emplace_back("admin_client_secret");
        if (!missing.empty()) {
            std::fprintf(stderr, "Config file '%s' has empty required fields:", path.c_str());
            for (auto const& name : missing) {
                std::fprintf(stderr, " %s", name.c_str());
            }
            std::fprintf(stderr, "\nFill them in (see examples/config.example.json).\n");
            return std::nullopt;
        }
        return cfg;
    }

private:
    // A missing key, a null or a non-string value all read as "".
    [[nodiscard]] static auto read_string(nlohmann::json const& json, char const* key) -> std::string
    {
        if (!json.is_object()) {
            return {};
        }
        auto const it = json.find(key);
        if (it == json.end() || !it->is_string()) {
            return {};
        }
        return it->get<std::string>();
    }
};

} // namespace accelbyte::examples

#endif // !ACCELBYTE_EXAMPLES_COMMON_EXAMPLECONFIG_H_
