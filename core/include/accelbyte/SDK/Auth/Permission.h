// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_PERMISSION_H_
#define ACCELBYTE_SDK_AUTH_PERMISSION_H_

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace accelbyte {

// Action bits of Permission::action.
inline constexpr std::int64_t kActionCreate = 1;
inline constexpr std::int64_t kActionRead   = 2;
inline constexpr std::int64_t kActionUpdate = 4;
inline constexpr std::int64_t kActionDelete = 8;

// A resource pattern with an action bitmask.
struct Permission {
    std::string  resource{};
    std::int64_t action{0};
};

// Where a namespace sits in the publisher / studio / game tree. The backend sends type as "Publisher", "Studio" or
// "Game"; the permission engine compares it case-insensitively.
struct NamespaceContext {
    std::string namespace_name{};
    std::string type{};
    std::string publisher_namespace{};
    std::string studio_namespace{};
};

// Substitutes {namespace} and {userId} in resource. An empty value leaves its placeholder untouched.
[[nodiscard]] auto replace_resource(std::string resource, std::string const& namespace_name, std::string const& user_id)
    -> std::string;

// True when any granted permission covers `resource` with `action`. A port of Go SDK v0.87.1 validatePermissions with
// one deliberate change: the action must be fully granted ((granted & wanted) == wanted, wanted != 0), also for a lone
// "*" resource. `contexts` maps a namespace to its context for the "studio-" prefix rule of Game namespaces; a Game
// context with an empty studio namespace never matches that rule.
[[nodiscard]] auto match_permissions(std::vector<Permission> const& granted, std::string const& resource,
    std::int64_t action, std::map<std::string, NamespaceContext> const& contexts) -> bool;

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_PERMISSION_H_
