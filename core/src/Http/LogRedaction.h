// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_HTTP_LOGREDACTION_H_
#define ACCELBYTE_SDK_HTTP_LOGREDACTION_H_

// Internal to the core (not part of the public API). Redacts request headers, URLs and bodies before they
// reach IDebugger (Settings-Spec section 5, "Body logging and redaction"). Header-only.

// JSON (the core already depends on nlohmann::json)
#include <nlohmann/json.hpp>

// STL
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace accelbyte::log_redaction {

inline auto ascii_lower(std::string value) -> std::string {
    for (auto& c : value) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return value;
}

inline auto hex_value(char const c) -> int {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

// Decodes %XX sequences (used only to compare parameter names, never to print them).
inline auto decode_percent(std::string const& in) -> std::string {
    std::string out;
    out.reserve(in.size());
    for (std::size_t i = 0; i < in.size(); ++i) {
        if (in[i] == '%' && i + 2 < in.size()) {
            int const hi = hex_value(in[i + 1]);
            int const lo = hex_value(in[i + 2]);
            if (hi >= 0 && lo >= 0) {
                out += static_cast<char>(hi * 16 + lo);
                i += 2;
                continue;
            }
        }
        out += in[i];
    }
    return out;
}

// Header value for logging. Names are compared case-insensitively. Authorization keeps its scheme
// (Bearer / Basic); any other scheme is masked whole.
inline auto redact_header_value(std::string const& name, std::string const& value) -> std::string {
    auto const lower = ascii_lower(name);
    if (lower == "authorization") {
        auto const space = value.find(' ');
        if (space != std::string::npos) {
            auto const scheme = ascii_lower(value.substr(0, space));
            if (scheme == "bearer") {
                return "Bearer ***";
            }
            if (scheme == "basic") {
                return "Basic ***";
            }
        }
        return "***";
    }
    if (lower == "proxy-authorization" || lower == "cookie" || lower == "set-cookie"
        || lower == "x-api-key" || lower == "x-auth-token") {
        return "***";
    }
    return value;
}

// "Name=value, Name=value" with the names in sorted order (case-insensitive, then exact).
inline auto redacted_headers(std::unordered_map<std::string, std::string> const& headers) -> std::string {
    using Map = std::unordered_map<std::string, std::string>;
    std::vector<Map::const_iterator> items;
    items.reserve(headers.size());
    for (auto it = headers.begin(); it != headers.end(); ++it) {
        items.push_back(it);
    }
    std::sort(items.begin(), items.end(), [](Map::const_iterator a, Map::const_iterator b) {
        auto const la = ascii_lower(a->first);
        auto const lb = ascii_lower(b->first);
        return la != lb ? la < lb : a->first < b->first;
    });
    std::string out;
    bool first = true;
    for (auto const& it : items) {
        if (!first) {
            out += ", ";
        }
        first = false;
        out += it->first + "=" + redact_header_value(it->first, it->second);
    }
    return out;
}

inline auto is_sensitive_query_param(std::string const& name) -> bool {
    static std::vector<std::string> const k_keys{
        "access_token", "refresh_token", "id_token", "token", "code", "code_verifier",
        "client_secret", "password", "api_key", "signature",
    };
    auto const lower = ascii_lower(decode_percent(name));
    return std::find(k_keys.begin(), k_keys.end(), lower) != k_keys.end();
}

// Sensitive query values become "***", the fragment is dropped. Everything else is kept as given.
inline auto redact_url(std::string const& url) -> std::string {
    auto const hash = url.find('#');
    auto const base = hash == std::string::npos ? url : url.substr(0, hash);
    auto const query = base.find('?');
    if (query == std::string::npos) {
        return base;
    }
    std::string out = base.substr(0, query + 1);
    std::size_t pos = query + 1;
    bool first = true;
    while (true) {
        auto const amp = base.find('&', pos);
        auto const part = base.substr(pos, amp == std::string::npos ? std::string::npos : amp - pos);
        if (!first) {
            out += '&';
        }
        first = false;
        auto const name = part.substr(0, part.find('='));
        if (is_sensitive_query_param(name)) {
            out += name + "=***";
        } else {
            out += part;
        }
        if (amp == std::string::npos) {
            break;
        }
        pos = amp + 1;
    }
    return out;
}

// ---------------------------------------------------------------------------
// Bodies. Settings-Spec section 5, "Body logging and redaction". Called only at Trace with body logging on;
// the result follows "body=" in the trace line. Never returns the raw body.
// ---------------------------------------------------------------------------

inline constexpr std::size_t k_body_log_cap{4096};
inline constexpr char const* k_masked{"***"};

// Compare form of a key: lower case, '_' and '-' dropped ("client_secret", "clientSecret", "Client-Secret").
inline auto normalize_key(std::string const& key) -> std::string {
    std::string out;
    out.reserve(key.size());
    for (char const c : key) {
        if (c != '_' && c != '-') {
            out += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    return out;
}

// Built-in masked keys (the minimum list of the spec), in compare form.
inline auto builtin_redact_keys() -> std::vector<std::string> const& {
    static std::vector<std::string> const k_keys{
        // Credentials
        "password", "newpassword", "clientsecret", "accesstoken", "refreshtoken", "idtoken", "token",
        "code", "codeverifier", "secret", "apikey", "privatekey", "otp", "mfacode",
        "ticket", "loginqueueticket", "linkingtoken", "mfatoken",
        // Personal data
        "email", "emailaddress", "phonenumber", "dateofbirth", "birthdate", "address", "username",
        "displayname", "uniquedisplayname", "ip", "ipaddress", "deviceid",
    };
    return k_keys;
}

// Compare-form keys for one body: the built-in list plus the consumer's log_redact_keys (additive only).
inline auto redact_keys_for(std::vector<std::string> const& extra) -> std::vector<std::string> {
    auto keys = builtin_redact_keys();
    for (auto const& key : extra) {
        auto const norm = normalize_key(key);
        if (!norm.empty()) {
            keys.push_back(norm);
        }
    }
    return keys;
}

inline auto is_redacted_key(std::string const& key, std::vector<std::string> const& keys) -> bool {
    auto const norm = normalize_key(key);
    return std::find(keys.begin(), keys.end(), norm) != keys.end();
}

// Lower-case media type without parameters: "Application/JSON; charset=utf-8" -> "application/json".
inline auto media_type(std::string const& content_type) -> std::string {
    auto const type  = ascii_lower(content_type.substr(0, content_type.find(';')));
    auto const first = type.find_first_not_of(" \t");
    if (first == std::string::npos) {
        return {};
    }
    return type.substr(first, type.find_last_not_of(" \t") - first + 1);
}

// Case-insensitive header lookup. Empty when absent.
inline auto header_value(std::unordered_map<std::string, std::string> const& headers, std::string const& name)
    -> std::string
{
    auto const wanted = ascii_lower(name);
    for (auto const& [key, value] : headers) {
        if (ascii_lower(key) == wanted) {
            return value;
        }
    }
    return {};
}

// Login, token, revoke and logout endpoints: the path (no query, no fragment) contains /oauth/ or /logout.
inline auto is_oauth_or_logout_url(std::string const& url) -> bool {
    auto const path = ascii_lower(url.substr(0, url.find_first_of("?#")));
    return path.find("/oauth/") != std::string::npos || path.find("/logout") != std::string::npos;
}

// Value of every redacted key becomes "***", at any depth; arrays are walked.
inline auto redact_json(nlohmann::json& node, std::vector<std::string> const& keys) -> void {
    if (node.is_object()) {
        for (auto it = node.begin(); it != node.end(); ++it) {
            if (is_redacted_key(it.key(), keys)) {
                it.value() = std::string{k_masked};
            } else {
                redact_json(it.value(), keys);
            }
        }
    } else if (node.is_array()) {
        for (auto& item : node) {
            redact_json(item, keys);
        }
    }
}

// application/x-www-form-urlencoded: the value of a redacted name becomes "***". Names and separators are kept.
inline auto redact_form(std::string const& body, std::vector<std::string> const& keys) -> std::string {
    std::string out;
    out.reserve(body.size());
    std::size_t pos = 0;
    while (true) {
        auto const amp  = body.find('&', pos);
        auto const part = body.substr(pos, amp == std::string::npos ? std::string::npos : amp - pos);
        auto const eq   = part.find('=');
        if (eq != std::string::npos && is_redacted_key(decode_percent(part.substr(0, eq)), keys)) {
            out += part.substr(0, eq) + "=" + k_masked;
        } else {
            out += part;
        }
        if (amp == std::string::npos) {
            break;
        }
        out += '&';
        pos = amp + 1;
    }
    return out;
}

// At most k_body_log_cap bytes; the rest becomes a marker that gives the full body size. Never splits UTF-8.
inline auto cap_body(std::string const& text, std::size_t const total) -> std::string {
    if (text.size() <= k_body_log_cap) {
        return text;
    }
    std::size_t cut = k_body_log_cap;
    while (cut > 0 && (static_cast<unsigned char>(text[cut]) & 0xC0U) == 0x80U) {
        --cut;
    }
    return text.substr(0, cut) + "...(truncated, " + std::to_string(total) + " bytes)";
}

// Text to log for one non-empty body. Order of the rules: path, content type, parse, redact, cap.
inline auto body_for_log(
    std::string const& body,
    std::string const& content_type,
    std::string const& url,
    std::vector<std::string> const& extra_redact_keys) -> std::string
{
    auto const size = std::to_string(body.size());
    if (is_oauth_or_logout_url(url)) {
        return "<" + size + " bytes>";
    }
    auto const type    = media_type(content_type);
    bool const is_form = type == "application/x-www-form-urlencoded";
    bool const is_json = type == "application/json"
        || (type.size() > 5 && type.compare(type.size() - 5, 5, "+json") == 0);
    if (!is_form && !is_json) {
        return "<" + size + " bytes, content-type>";
    }
    auto const keys = redact_keys_for(extra_redact_keys);
    if (is_form) {
        return cap_body(redact_form(body, keys), body.size());
    }
    auto doc = nlohmann::json::parse(body, nullptr, false);
    if (doc.is_discarded()) {
        return "<" + size + " bytes, unparsed>";
    }
    redact_json(doc, keys);
    return cap_body(doc.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace), body.size());
}

} // namespace accelbyte::log_redaction

#endif // !ACCELBYTE_SDK_HTTP_LOGREDACTION_H_
