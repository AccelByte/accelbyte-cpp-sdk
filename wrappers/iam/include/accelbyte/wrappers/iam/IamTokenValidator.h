// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_WRAPPERS_IAM_IAMTOKENVALIDATOR_H_
#define ACCELBYTE_WRAPPERS_IAM_IAMTOKENVALIDATOR_H_

// AccelByte SDK
#include <accelbyte/SDK/Auth/Claims.h>
#include <accelbyte/SDK/Auth/TokenValidator.h>
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/Expected.h>

// STL
#include <functional>
#include <memory>
#include <string>

namespace accelbyte::wrappers {

/// A token validator wired to the AGS IAM and Basic services behind an SDK instance.
///
/// - JWKS and the revocation list use the client credentials of the instance (no token needed).
/// - Role and namespace-context lookups are admin calls and need a bearer token. When the instance holds no
///   token at all, the first such call logs in once with the client_credentials grant (concurrent callers
///   share that login) and proceeds. A failed login fails the call (the validator reports Unavailable, or
///   InsufficientPermissions under FailOpen) and no admin request is sent. A token the instance already holds is
///   used as is, even when expired and not refreshable: the validator never logs in over it and never replaces
///   it; the admin call then fails and the validator reports Unavailable. The client needs the permissions
///   ADMIN:ROLE [READ] and ADMIN:NAMESPACE:{namespace}:NAMESPACE [READ].
/// - Tokens without a permissions claim are rejected (Unauthenticated): IAM refresh and ID tokens omit it. This is
///   always on here; a caller cannot disable it.
/// - ValidateOptions::additional_headers go on every call, JWKS included, except Authorization, which is never
///   overridden.
/// - The provider calls bypass the HTTP response cache and their bodies are limited to 16 MiB.
///
/// The calls use the SDK HTTP layer directly rather than the generated operations: those cannot carry
/// per-request headers, and the revocation list needs exact unsigned 64-bit integers.
///
/// @note The SDK instance must outlive the validator. Provider calls run on detached threads that use the instance's
///       HTTP client, config and credentials; a call that outlives its timeout (or the validator) keeps running, so
///       destroying the instance first is a use after free.
class IamTokenValidator {
public:
    /// Logs the instance in so that an admin token is stored. Called at most once at a time.
    using AdminLogin = std::function<Expected<void, Error>()>;

    /// Builds a validator over the services behind `sdk`. The lazy login is a client_credentials login through the
    /// IAM wrapper.
    [[nodiscard]] static auto create(IAccelByteInstance& sdk, TokenValidatorOptions options = {})
        -> Expected<IamTokenValidator, Error>;

    /// The same with a custom lazy login (used when the client credentials login needs other options, and by tests).
    [[nodiscard]] static auto create(IAccelByteInstance& sdk, TokenValidatorOptions options, AdminLogin login)
        -> Expected<IamTokenValidator, Error>;

    IamTokenValidator(IamTokenValidator const&)                  = delete;
    IamTokenValidator(IamTokenValidator&&) noexcept;
    auto operator=(IamTokenValidator const&) -> IamTokenValidator& = delete;
    auto operator=(IamTokenValidator&&) noexcept -> IamTokenValidator&;
    ~IamTokenValidator();

    /// Validates `token`: signature and claims, revocation, namespace and (when requested) permission.
    /// Never throws: a verdict other than Ok is the error side (see TokenValidator::validate).
    [[nodiscard]] auto validate(std::string const& token, ValidateOptions const& options = {}) const
        -> Expected<Claims, ValidationError>;

private:
    struct State;
    explicit IamTokenValidator(std::unique_ptr<State> state);

    std::unique_ptr<State> state_{};
};

} // namespace accelbyte::wrappers

#endif // !ACCELBYTE_WRAPPERS_IAM_IAMTOKENVALIDATOR_H_
