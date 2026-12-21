// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_WSUTIL_LENIENTJSON_H_
#define ACCELBYTE_SDK_WSUTIL_LENIENTJSON_H_

// Third-party
#include <nlohmann/json.hpp>

// STL
#include <cctype>
#include <cstdint>
#include <exception>
#include <string>
#include <type_traits>

namespace accelbyte::ws_json {

/// Read an integer WS field that the server may send as a JSON number or as a numeric string
/// (e.g. Chat sends "processed":"1792558209" although the spec says int64).
/// Throws nlohmann::json::type_error for anything else (empty/non-numeric string, bool, object...).
template <typename T>
auto read_int(nlohmann::json const& j) -> T
{
    static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>, "read_int requires an integer type");
    if (j.is_string()) {
        auto const& s = j.get_ref<std::string const&>();
        std::size_t pos = 0;
        try {
            if constexpr (std::is_signed_v<T>) {
                auto const v = std::stoll(s, &pos);
                if (pos == s.size() && static_cast<long long>(static_cast<T>(v)) == v) return static_cast<T>(v);
            } else {
                if (!s.empty() && s.front() != '-' && s.front() != '+' && !std::isspace(static_cast<unsigned char>(s.front()))) {
                    auto const v = std::stoull(s, &pos);
                    if (pos == s.size() && static_cast<unsigned long long>(static_cast<T>(v)) == v) return static_cast<T>(v);
                }
            }
        } catch (std::exception const&) {
        }
        // Not a valid integer string: let nlohmann raise its usual type_error.302.
        return j.get<T>();
    }
    return j.get<T>();
}

/// Read a boolean WS field that the server may send as a JSON boolean or as text ("true"/"false",
/// "1"/"0", case-insensitive). Throws nlohmann::json::type_error for anything else (any other string,
/// a number, an object...), so a format change on the server is reported instead of read as false.
inline auto read_bool(nlohmann::json const& j) -> bool
{
    if (j.is_string()) {
        auto s = j.get<std::string>();
        for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (s == "true" || s == "1") return true;
        if (s == "false" || s == "0") return false;
    }
    return j.get<bool>();
}

}  // namespace accelbyte::ws_json

#endif  // ACCELBYTE_SDK_WSUTIL_LENIENTJSON_H_
