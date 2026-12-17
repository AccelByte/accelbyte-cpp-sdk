// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/Permission.h>

#include <algorithm>
#include <cctype>

namespace accelbyte {

namespace {

auto replace_all(std::string text, std::string const& from, std::string const& to) -> std::string {
    std::size_t pos = 0;
    while ((pos = text.find(from, pos)) != std::string::npos) {
        text.replace(pos, from.size(), to);
        pos += to.size();
    }
    return text;
}

auto split(std::string const& text, char sep) -> std::vector<std::string> {
    std::vector<std::string> parts;
    std::size_t              start = 0;
    for (;;) {
        auto const at = text.find(sep, start);
        if (at == std::string::npos) {
            parts.push_back(text.substr(start));
            return parts;
        }
        parts.push_back(text.substr(start, at - start));
        start = at + 1;
    }
}

auto has_prefix(std::string const& text, std::string const& prefix) -> bool {
    return text.size() >= prefix.size() && text.compare(0, prefix.size(), prefix) == 0;
}

auto has_suffix(std::string const& text, char suffix) -> bool {
    return !text.empty() && text.back() == suffix;
}

auto equals_ignore_ascii_case(std::string const& a, std::string const& b) -> bool {
    return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [](char x, char y) {
        return std::tolower(static_cast<unsigned char>(x)) == std::tolower(static_cast<unsigned char>(y));
    });
}

auto action_granted(std::int64_t granted, std::int64_t wanted) -> bool {
    return wanted != 0 && (granted & wanted) == wanted;
}

} // namespace

auto replace_resource(std::string resource, std::string const& namespace_name, std::string const& user_id)
    -> std::string {
    if (!namespace_name.empty()) {
        resource = replace_all(std::move(resource), "{namespace}", namespace_name);
    }
    if (!user_id.empty()) {
        resource = replace_all(std::move(resource), "{userId}", user_id);
    }
    return resource;
}

auto match_permissions(std::vector<Permission> const& granted, std::string const& resource, std::int64_t action,
    std::map<std::string, NamespaceContext> const& contexts) -> bool {
    auto const required = split(resource, ':');
    for (auto const& permission : granted) {
        auto const has = split(permission.resource, ':');
        std::size_t const hl = has.size();
        std::size_t const rl = required.size();
        std::size_t const min_len = std::min(hl, rl);

        bool matches = true;
        for (std::size_t i = 0; i < min_len; ++i) {
            std::string const& s1 = has[i];
            std::string const& s2 = required[i];
            if (s1 == s2 || s1 == "*") {
                continue;
            }
            if (has_suffix(s1, '-') && i > 0 && has[i - 1] == "NAMESPACE") {
                if (s2.find('-') != std::string::npos) {
                    if (split(s2, '-').size() == 2 && has_prefix(s2, s1)) {
                        continue;
                    }
                }
                if (s1 == s2 + "-") {
                    continue;
                }
                auto const it = contexts.find(s2);
                if (it != contexts.end() && equals_ignore_ascii_case(it->second.type, "game")
                    && !it->second.studio_namespace.empty() && has_prefix(s1, it->second.studio_namespace)) {
                    continue;
                }
            }
            matches = false;
            break;
        }
        if (!matches) {
            continue;
        }
        if (hl < rl) {
            if (has[hl - 1] != "*") {
                continue;
            }
            if (hl < 2) {
                if (action_granted(permission.action, action)) {
                    return true;
                }
                continue;
            }
            std::string const& segment = has[hl - 2];
            if (segment == "NAMESPACE" || segment == "USER") {
                continue;
            }
        } else if (hl > rl) {
            bool extra_ok = true;
            for (std::size_t i = rl; i < hl; ++i) {
                if (has[i] != "*") {
                    extra_ok = false;
                    break;
                }
            }
            if (!extra_ok) {
                continue;
            }
        }
        if (action_granted(permission.action, action)) {
            return true;
        }
    }
    return false;
}

} // namespace accelbyte
