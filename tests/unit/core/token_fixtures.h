// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_TESTS_TOKEN_FIXTURES_H_
#define ACCELBYTE_TESTS_TOKEN_FIXTURES_H_

#include <nlohmann/json.hpp>

#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

// The shared token validator fixture (token-validation-fixtures.json), parsed once. nlohmann keeps integers up to
// unsigned 64-bit exact, so bloom words above 2^53 survive the parse.
namespace token_fixtures {

inline auto fixtures() -> nlohmann::json const& {
    static nlohmann::json const doc = []() {
        std::ifstream in{std::string{AB_TEST_DATA_DIR} + "/token-validation-fixtures.json", std::ios::binary};
        if (!in) {
            throw std::runtime_error("cannot open token-validation-fixtures.json");
        }
        std::stringstream buf;
        buf << in.rdbuf();
        return nlohmann::json::parse(buf.str());
    }();
    return doc;
}

inline auto token(std::string const& name) -> nlohmann::json const& {
    for (auto const& t : fixtures().at("tokens")) {
        if (t.at("name").get<std::string>() == name) {
            return t;
        }
    }
    throw std::runtime_error("no fixture token " + name);
}

inline auto jwt(std::string const& name) -> std::string {
    return token(name).at("jwt").get<std::string>();
}

// Base64URL without padding, for building tokens by hand.
inline auto b64url(std::string const& in) -> std::string {
    static constexpr char kAlphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    std::string           out;
    std::uint32_t         acc  = 0;
    int                   bits = 0;
    for (unsigned char c : in) {
        acc = ((acc << 8) | c) & 0xFFFFU;
        bits += 8;
        while (bits >= 6) {
            bits -= 6;
            out.push_back(kAlphabet[(acc >> bits) & 0x3F]);
        }
    }
    if (bits > 0) {
        out.push_back(kAlphabet[(acc << (6 - bits)) & 0x3F]);
    }
    return out;
}

} // namespace token_fixtures

#endif // !ACCELBYTE_TESTS_TOKEN_FIXTURES_H_
