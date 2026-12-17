// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_CLAIMS_H_
#define ACCELBYTE_SDK_AUTH_CLAIMS_H_

#include <accelbyte/SDK/Auth/Permission.h>
#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/Expected.h>

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace accelbyte {

// A role granted in a namespace ("*" = all namespaces).
struct NamespaceRole {
    std::string role_id{};
    std::string namespace_name{};
};

// The decoded access token payload. JWT wire keys: namespace, parent_namespace, sub, jti, iat, exp, roles,
// permissions[].Resource / .Action, namespace_roles[].roleId / .namespace, extend_namespace, scope, client_id, iss,
// aud (string or list).
struct Claims {
    std::string                namespace_name{};
    std::string                parent_namespace{};
    std::string                subject{};
    std::string                jti{};
    std::int64_t               issued_at{0};
    std::int64_t               expires_at{0};
    std::vector<std::string>   roles{};
    std::vector<Permission>    permissions{};
    // The payload has the key permissions at all (JSON null counts as present). IAM omits it on refresh and ID tokens.
    bool                       has_permissions_claim{false};
    std::vector<NamespaceRole> namespace_roles{};
    std::string                extend_namespace{};
    std::string                scope{};
    std::string                client_id{};
    std::string                issuer{};
    std::vector<std::string>   audience{};
};

// Decodes the payload of a JWT WITHOUT verifying the signature. Never throws: any malformed input (not three parts,
// bad base64, non-JSON or non-object payload, a wrongly typed claim, a number outside int64) is an error of kind
// ParseError. Keys are matched exact-case first, then case-insensitively. Booleans and strings are never accepted for
// numeric claims; iat and exp may be fractional (truncated), every other number must be an integer.
[[nodiscard]] auto parse_access_token(std::string_view token) -> Expected<Claims, Error>;

// The same decoding for an already decoded payload JSON text (the one a verified JwtValidator result carries).
[[nodiscard]] auto parse_claims_json(std::string_view payload_json) -> Expected<Claims, Error>;

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_CLAIMS_H_
