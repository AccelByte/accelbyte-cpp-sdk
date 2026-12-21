// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_PROVIDERS_H_
#define ACCELBYTE_SDK_AUTH_PROVIDERS_H_

#include <accelbyte/SDK/Auth/Permission.h>
#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/Expected.h>

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace accelbyte {

// The data sources of the TokenValidator. The core knows no backend: a caller injects its own implementations, or uses
// the IAM/Basic-backed ones of the iam wrapper (IamTokenValidator).
//
// Every call is synchronous and may block; the validator runs it on its own thread under the fetch timeout and shares
// one in-flight call per source, so a provider need not be cancellable. Implementations must be thread-safe.

// Per-call context: headers that a provider adds to its requests (for example trace propagation).
struct ProviderContext {
    std::map<std::string, std::string> additional_headers{};
};

// A user whose tokens issued at or before revoked_at (epoch seconds) are revoked.
struct RevokedUser {
    std::string  id{};
    std::int64_t revoked_at{0};
};

// The raw revocation filter fields as the backend returns them. m absent: m = bits.size() * 64. The words are
// unsigned 64-bit integers and never pass through a floating-point number.
struct BloomParams {
    std::optional<std::uint64_t> m{};
    std::uint64_t                k{0};
    std::vector<std::uint64_t>   bits{};
};

// The revoked-token filter plus the revoked users.
struct RevocationList {
    BloomParams              filter{};
    std::vector<RevokedUser> revoked_users{};
};

class RevocationListProvider {
public:
    RevocationListProvider()                                           = default;
    RevocationListProvider(RevocationListProvider const&)              = delete;
    RevocationListProvider(RevocationListProvider&&)                   = delete;
    auto operator=(RevocationListProvider const&) -> RevocationListProvider& = delete;
    auto operator=(RevocationListProvider&&)      -> RevocationListProvider& = delete;
    virtual ~RevocationListProvider()                                  = default;

    [[nodiscard]] virtual auto get(ProviderContext const& context) -> Expected<RevocationList, Error> = 0;
};

// get_role is the global role (used for namespace "*"); get_role_override is the role as configured in a namespace.
class RolePermissionProvider {
public:
    RolePermissionProvider()                                           = default;
    RolePermissionProvider(RolePermissionProvider const&)              = delete;
    RolePermissionProvider(RolePermissionProvider&&)                   = delete;
    auto operator=(RolePermissionProvider const&) -> RolePermissionProvider& = delete;
    auto operator=(RolePermissionProvider&&)      -> RolePermissionProvider& = delete;
    virtual ~RolePermissionProvider()                                  = default;

    [[nodiscard]] virtual auto get_role(ProviderContext const& context, std::string const& role_id)
        -> Expected<std::vector<Permission>, Error> = 0;
    [[nodiscard]] virtual auto get_role_override(
        ProviderContext const& context, std::string const& namespace_name, std::string const& role_id)
        -> Expected<std::vector<Permission>, Error> = 0;
};

class NamespaceContextProvider {
public:
    NamespaceContextProvider()                                           = default;
    NamespaceContextProvider(NamespaceContextProvider const&)            = delete;
    NamespaceContextProvider(NamespaceContextProvider&&)                 = delete;
    auto operator=(NamespaceContextProvider const&) -> NamespaceContextProvider& = delete;
    auto operator=(NamespaceContextProvider&&)      -> NamespaceContextProvider& = delete;
    virtual ~NamespaceContextProvider()                                  = default;

    [[nodiscard]] virtual auto get(ProviderContext const& context, std::string const& namespace_name)
        -> Expected<NamespaceContext, Error> = 0;
};

// The providers of one validator. revocation is always required; roles and namespace_contexts only when a permission
// is requested. A missing provider that is needed counts as a failed provider.
struct Providers {
    std::shared_ptr<RevocationListProvider>  revocation{};
    std::shared_ptr<RolePermissionProvider>  roles{};
    std::shared_ptr<NamespaceContextProvider> namespace_contexts{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_PROVIDERS_H_
