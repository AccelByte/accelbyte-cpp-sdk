// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Internal (not installed). Scheme rules of the Settings-Spec (section 4 rule 6, Validation Rules): only
// secure schemes, no loopback exception. The scheme is compared as a parsed
// token; no source file needs the plain-scheme prefix as a literal.

#ifndef ACCELBYTE_SDK_SRC_URLSCHEME_H_
#define ACCELBYTE_SDK_SRC_URLSCHEME_H_

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <optional>
#include <string>

namespace accelbyte::url_scheme {

struct ParsedUrl {
    std::string scheme{};       // lower-case scheme token
    std::string host{};         // lower-case host; IPv6 keeps its brackets; userinfo and port removed
    std::size_t separator{0};   // index of the "://" separator in the original text
};

inline auto lower(std::string value) -> std::string {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

// Splits an absolute URL. nullopt when there is no separator, the scheme is empty or not alphanumeric,
// or the host is empty.
inline auto parse(std::string const& url) -> std::optional<ParsedUrl> {
    auto const sep = url.find("://");
    if (sep == std::string::npos || sep == 0) {
        return std::nullopt;
    }
    ParsedUrl out;
    out.separator = sep;
    out.scheme    = lower(url.substr(0, sep));
    if (!std::all_of(out.scheme.begin(), out.scheme.end(), [](char c) {
            return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '+' || c == '-' || c == '.';
        })) {
        return std::nullopt;
    }
    auto const start = sep + 3;
    auto const end   = url.find_first_of("/?#", start);
    std::string authority = url.substr(start, end == std::string::npos ? std::string::npos : end - start);
    auto const at = authority.rfind('@');
    if (at != std::string::npos) {
        authority = authority.substr(at + 1);
    }
    if (!authority.empty() && authority.front() == '[') {
        auto const close = authority.find(']');
        out.host = lower(authority.substr(0, close == std::string::npos ? std::string::npos : close + 1));
    } else {
        out.host = lower(authority.substr(0, authority.find(':')));
    }
    if (out.host.empty()) {
        return std::nullopt;
    }
    return out;
}

// The two plain schemes; never allowed in base_url or service_urls.
inline auto is_plain_scheme(std::string const& scheme) -> bool {
    return scheme == "http" || scheme == "ws";
}

// Replaces the scheme token of `url` (which parsed to `parsed`) and keeps everything after "://".
inline auto with_scheme(std::string const& url, ParsedUrl const& parsed, char const* scheme) -> std::string {
    return std::string{scheme} + url.substr(parsed.separator);
}

} // namespace accelbyte::url_scheme

#endif // !ACCELBYTE_SDK_SRC_URLSCHEME_H_
