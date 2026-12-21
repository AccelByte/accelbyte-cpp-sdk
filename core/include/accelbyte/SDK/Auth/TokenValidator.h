// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_TOKENVALIDATOR_H_
#define ACCELBYTE_SDK_AUTH_TOKENVALIDATOR_H_

#include <accelbyte/SDK/Auth/Claims.h>
#include <accelbyte/SDK/Auth/JwtValidator.h>
#include <accelbyte/SDK/Auth/Providers.h>
#include <accelbyte/SDK/Interfaces/IDebugger.h>
#include <accelbyte/SDK/Types/Expected.h>

#include <chrono>
#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace accelbyte {

// The result class of TokenValidator::validate. A verdict is a normal result, never an exception.
enum class Outcome {
    Ok,
    Unauthenticated,          // malformed, bad signature, expired, iat in the future, wrong issuer or audience, JWKS outage
    NamespaceMismatch,        // token extend_namespace differs from the server namespace
    InsufficientPermissions,  // the requested permission is not held (also: a role or context lookup failed under FailOpen)
    TokenRevoked,             // the token is in the revocation filter
    UserRevoked,              // the user was revoked at or after the token's iat
    Unavailable,              // a required provider failed and the policy is FailClosed
};

// "Ok", "Unauthenticated", "NamespaceMismatch", "InsufficientPermissions", "TokenRevoked", "UserRevoked",
// "Unavailable".
[[nodiscard]] auto outcome_name(Outcome outcome) -> std::string_view;

// The error side of validate for every outcome except Ok. message never contains the token.
struct ValidationError {
    Outcome     outcome{Outcome::Unauthenticated};
    std::string message{};
};

// What happens when a provider fails and no cached value within its TTL plus stale grace exists.
enum class FailurePolicy {
    FailClosed, // default: the result is Unavailable
    FailOpen,   // revocation only: the token is treated as not revoked. A failed role or namespace-context lookup
                // never grants anything: it contributes no grant (InsufficientPermissions).
};

struct TokenValidatorOptions {
    using Clock = std::function<std::chrono::steady_clock::time_point()>;

    std::string expected_issuer{};   // opt-in: exact match on iss
    std::string expected_audience{}; // opt-in: must equal or be contained in aud
    // opt-in: reject a token without a permissions claim (JSON null counts as present). IAM omits the claim on refresh
    // and ID tokens, which share the access token signing key. Default false (backend-agnostic); the IAM wrapper enables it.
    bool require_permissions_claim{false};

    // A non-positive duration selects the default.
    std::chrono::seconds      revocation_ttl{300};
    std::chrono::seconds      role_permission_ttl{3600};
    std::chrono::seconds      namespace_context_ttl{3600};
    // Past its TTL a cached value is still served while its refresh fails: while age < ttl + stale_grace.
    std::chrono::seconds      stale_grace{600};
    // Bounds every provider call, independent of any caller.
    std::chrono::milliseconds fetch_timeout{30000};
    FailurePolicy             failure_policy{FailurePolicy::FailClosed};

    // Clock for cache TTL and stale grace only (JWT exp and iat keep the JwtValidator behaviour). Default: steady.
    Clock now{};
};

struct ValidateOptions {
    // When set with a non-empty resource, the token must hold it.
    std::optional<Permission> permission{};
    // The namespace of the server doing the check: compared with the token's extend_namespace and substituted for
    // {namespace} in the requested resource. Not a filter on the token's own namespace.
    std::string namespace_name{};
    // Only substituted for {userId} in the requested resource; not compared with the token subject.
    std::string user_id{};
    // Handed to the providers (for example trace propagation).
    std::map<std::string, std::string> additional_headers{};
};

// Validates access tokens locally: signature and times (JwtValidator), issuer/audience, revocation, namespace and
// permissions. The core knows no backend: all data comes from the providers. Safe for concurrent use. Caches are lazy
// and TTL-based (no background timers); concurrent callers share one in-flight provider call per source, and a call
// that outlives fetch_timeout is abandoned (its thread finishes in the background) so a hung provider never blocks
// callers for ever. A shared call uses the ProviderContext of the caller that started it.
//
// Check order: signature/exp/iat, iss/aud, revocation (token, then user: revoked_at >= iat), extend_namespace,
// permission.
class TokenValidator {
public:
    // log may be null (no logging). Every degraded decision (stale value served, fail-open) is logged at warn.
    TokenValidator(JwtValidator jwt, Providers providers, TokenValidatorOptions options = {},
        std::shared_ptr<IDebugger> log = {});
    TokenValidator(TokenValidator const&)                  = delete;
    TokenValidator(TokenValidator&&) noexcept;
    auto operator=(TokenValidator const&) -> TokenValidator& = delete;
    auto operator=(TokenValidator&&) noexcept -> TokenValidator&;
    ~TokenValidator();

    // Never throws: malformed tokens are Unauthenticated; provider failures and unexpected internal failures are Unavailable.
    [[nodiscard]] auto validate(std::string const& token, ValidateOptions const& options = {}) const
        -> Expected<Claims, ValidationError>;

    // Callers that so far waited on a revocation fetch (observability for tests).
    [[nodiscard]] auto revocation_joined_for_testing() const -> std::size_t;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// Ok for a value, the error's outcome otherwise.
[[nodiscard]] auto outcome_of(Expected<Claims, ValidationError> const& result) -> Outcome;

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_TOKENVALIDATOR_H_
