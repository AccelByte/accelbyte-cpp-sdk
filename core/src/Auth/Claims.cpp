// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/Claims.h>

#include "Base64Url.h"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <limits>

namespace accelbyte {

namespace {

using Json = nlohmann::json;

// A claim of the wrong type. Internal only: parse_claims_json turns it into an Error value.
struct ClaimError {
    std::string message;
};

auto ascii_lower(std::string text) -> std::string {
    std::transform(text.begin(), text.end(), text.begin(), [](char c) {
        return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    });
    return text;
}

// Exact-case key first, then the first case-insensitive match. JSON null counts as absent.
auto find_key(Json const& object, std::string const& name) -> Json const* {
    auto const exact = object.find(name);
    if (exact != object.end()) {
        return exact->is_null() ? nullptr : &*exact;
    }
    auto const folded = ascii_lower(name);
    for (auto it = object.begin(); it != object.end(); ++it) {
        if (ascii_lower(it.key()) == folded) {
            return it->is_null() ? nullptr : &*it;
        }
    }
    return nullptr;
}

// Key presence, JSON null included: the same matching as find_key (exact case first, then case-insensitive).
auto has_key(Json const& object, std::string const& name) -> bool {
    if (object.contains(name)) {
        return true;
    }
    auto const folded = ascii_lower(name);
    for (auto it = object.begin(); it != object.end(); ++it) {
        if (ascii_lower(it.key()) == folded) {
            return true;
        }
    }
    return false;
}

auto get_string(Json const& object, std::string const& name) -> std::string {
    auto const* v = find_key(object, name);
    if (v == nullptr) {
        return {};
    }
    if (!v->is_string()) {
        throw ClaimError{"claim '" + name + "' is not a string"};
    }
    return v->get<std::string>();
}

auto get_integer(Json const& object, std::string const& name, bool allow_float) -> std::int64_t {
    auto const* v = find_key(object, name);
    if (v == nullptr) {
        return 0;
    }
    if (v->is_number_unsigned()) {
        auto const u = v->get<std::uint64_t>();
        if (u > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
            throw ClaimError{"claim '" + name + "' is out of range"};
        }
        return static_cast<std::int64_t>(u);
    }
    if (v->is_number_integer()) {
        return v->get<std::int64_t>();
    }
    if (allow_float && v->is_number_float()) {
        double const d = v->get<double>();
        if (!std::isfinite(d) || d >= 9.223372036854775807E18 || d <= -9.223372036854775808E18) {
            throw ClaimError{"claim '" + name + "' is out of range"};
        }
        return static_cast<std::int64_t>(d);
    }
    throw ClaimError{"claim '" + name + "' is not a number"};
}

// An array claim; absent or null is empty.
auto get_array(Json const& object, std::string const& name) -> Json const* {
    auto const* v = find_key(object, name);
    if (v == nullptr) {
        return nullptr;
    }
    if (!v->is_array()) {
        throw ClaimError{"claim '" + name + "' is not an array"};
    }
    return v;
}

auto get_string_list(Json const& object, std::string const& name) -> std::vector<std::string> {
    std::vector<std::string> out;
    auto const* arr = get_array(object, name);
    if (arr == nullptr) {
        return out;
    }
    for (auto const& item : *arr) {
        if (!item.is_string()) {
            throw ClaimError{"claim '" + name + "' is not an array of strings"};
        }
        out.push_back(item.get<std::string>());
    }
    return out;
}

auto parse_object(Json const& payload) -> Claims {
    if (!payload.is_object()) {
        throw ClaimError{"payload is not a JSON object"};
    }
    Claims c;
    c.namespace_name   = get_string(payload, "namespace");
    c.parent_namespace = get_string(payload, "parent_namespace");
    c.subject          = get_string(payload, "sub");
    c.jti              = get_string(payload, "jti");
    c.issued_at        = get_integer(payload, "iat", true);
    c.expires_at       = get_integer(payload, "exp", true);
    c.roles            = get_string_list(payload, "roles");
    c.extend_namespace = get_string(payload, "extend_namespace");
    c.scope            = get_string(payload, "scope");
    c.client_id        = get_string(payload, "client_id");
    c.issuer           = get_string(payload, "iss");

    if (auto const* aud = find_key(payload, "aud"); aud != nullptr) {
        if (aud->is_string()) {
            c.audience.push_back(aud->get<std::string>());
        } else if (aud->is_array()) {
            for (auto const& item : *aud) {
                if (!item.is_string()) {
                    throw ClaimError{"claim 'aud' is neither a string nor an array of strings"};
                }
                c.audience.push_back(item.get<std::string>());
            }
        } else {
            throw ClaimError{"claim 'aud' is neither a string nor an array of strings"};
        }
    }

    c.has_permissions_claim = has_key(payload, "permissions");
    if (auto const* perms = get_array(payload, "permissions"); perms != nullptr) {
        for (auto const& entry : *perms) {
            if (entry.is_null()) {
                c.permissions.push_back(Permission{});
                continue;
            }
            if (!entry.is_object()) {
                throw ClaimError{"claim 'permissions' has a non-object entry"};
            }
            c.permissions.push_back(Permission{get_string(entry, "Resource"), get_integer(entry, "Action", false)});
        }
    }
    if (auto const* roles = get_array(payload, "namespace_roles"); roles != nullptr) {
        for (auto const& entry : *roles) {
            if (entry.is_null()) {
                c.namespace_roles.push_back(NamespaceRole{});
                continue;
            }
            if (!entry.is_object()) {
                throw ClaimError{"claim 'namespace_roles' has a non-object entry"};
            }
            c.namespace_roles.push_back(NamespaceRole{get_string(entry, "roleId"), get_string(entry, "namespace")});
        }
    }
    return c;
}

auto parse_failure(std::string message) -> unexpected_t<Error> {
    Error err;
    err.message = "access token: " + std::move(message);
    err.kind    = ErrorKind::ParseError;
    return unexpected(std::move(err));
}

} // namespace

auto parse_claims_json(std::string_view payload_json) -> Expected<Claims, Error> {
    try {
        auto payload = Json::parse(payload_json.begin(), payload_json.end(), nullptr, false);
        if (payload.is_discarded()) {
            return parse_failure("payload is not valid JSON");
        }
        return parse_object(payload);
    } catch (ClaimError const& e) {
        return parse_failure(e.message);
    } catch (std::exception const& e) {
        return parse_failure(e.what());
    } catch (...) {
        return parse_failure("unexpected failure while decoding the payload");
    }
}

auto parse_access_token(std::string_view token) -> Expected<Claims, Error> {
    auto const first  = token.find('.');
    auto const second = first == std::string_view::npos ? std::string_view::npos : token.find('.', first + 1);
    if (second == std::string_view::npos || token.find('.', second + 1) != std::string_view::npos) {
        return parse_failure("expected 3 dot-separated parts");
    }
    auto const payload = detail::base64url_decode(token.substr(first + 1, second - first - 1));
    if (!payload.has_value()) {
        return parse_failure("payload is not valid base64url");
    }
    return parse_claims_json(*payload);
}

} // namespace accelbyte
