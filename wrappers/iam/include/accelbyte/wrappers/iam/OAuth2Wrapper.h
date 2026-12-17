// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_WRAPPERS_IAM_OAUTH2WRAPPER_H_
#define ACCELBYTE_WRAPPERS_IAM_OAUTH2WRAPPER_H_

// AccelByte SDK
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/Listeners.h>
#include <accelbyte/SDK/Types/TokenData.h>

// STL
#include <cstdint>
#include <functional>
#include <future>
#include <string>
#include <vector>

namespace accelbyte::iam {
struct Oauth2GrantTokenRequest;
struct Oauth2GrantByPlatformRequest;
} // namespace accelbyte::iam

namespace accelbyte::iam::models {
struct OauthmodelTokenResponse;
struct OauthmodelTokenWithDeviceCookieResponse;
} // namespace accelbyte::iam::models

namespace accelbyte::wrappers {

/// Where a login stands in the login queue.
///
/// Delivered to the on-queue-update callback each time the ticket is polled (Porting Guide section 10).
struct QueueUpdate {
    /// Position in the queue; 0 = the turn has come.
    int32_t     position{0};
    /// Estimated wait in seconds; 0 if unknown.
    int32_t     estimated_wait_seconds{0};
    /// Id of the login-queue ticket being polled.
    std::string ticket_id{};
};

/// Callback invoked with a QueueUpdate each time a queued login is polled. See OAuth2Wrapper::set_on_queue_update.
using QueueUpdateCallback = std::function<void(QueueUpdate const&)>;

/// Per-call login options.
struct LoginOptions {
    /// When true, skips the held-token shortcut only: the login still waits behind a login already in
    /// flight and never joins it. Default false.
    bool force{false};
};

/// OAuth2 login, logout and token-refresh helpers over the generated IAM service.
///
/// Every login method returns a future that settles with the stored TokenData or an Error. See
/// login_with_password() for the idempotency, login-queue and logout rules shared by all logins.
///
/// @warning Lifetime: the `IAccelByteInstance*` passed to the constructor must outlive this object and
///          all futures it returns. All async lambdas capture the raw pointer (same contract as the core
///          HTTP thread model). Do not destroy the AccelByteInstance while a future is outstanding.
class OAuth2Wrapper {
public:
    /// Creates the wrapper over an SDK instance.
    /// @param sdk Instance to use; must outlive this object and all futures it returns.
    explicit OAuth2Wrapper(IAccelByteInstance* sdk);
    /// Not copyable.
    OAuth2Wrapper(OAuth2Wrapper const&)                    = delete;
    /// Movable.
    OAuth2Wrapper(OAuth2Wrapper&&)                         = default;
    /// Not copy-assignable.
    auto operator=(OAuth2Wrapper const&) -> OAuth2Wrapper& = delete;
    /// Move-assignable.
    auto operator=(OAuth2Wrapper&&)      -> OAuth2Wrapper& = default;
    /// Destroys the wrapper.
    ~OAuth2Wrapper();

    /// Enables or disables client-side RS256 validation of the access token before it is stored.
    ///
    /// @param enabled true to validate (the default), false to skip validation.
    /// @note The JWKS is fetched from `<base_url>/iam/v3/oauth/jwks` and cached for the process (Porting Guide section 19).
    /// @note Token refresh never validates.
    /// @warning Turn validation off only for opaque test tokens.
    auto set_jwt_validation(bool enabled) -> void;

    /// Sets an optional callback for login-queue progress.
    ///
    /// @param callback Called on the worker thread each time a login waiting in the login queue is polled.
    /// @note Without a callback the queue is waited out silently.
    auto set_on_queue_update(QueueUpdateCallback callback) -> void;

    /// Logs in with the canonical password grant: `POST /iam/v4/oauth/token`.
    ///
    /// A 202 login-queue ticket is polled until its turn comes (generated loginqueue service, ticket as
    /// bearer), then claimed with the `login_queue_ticket` grant.
    ///
    /// @param email Account email.
    /// @param password Account password.
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note Every login in this class is idempotent per identity (SHA-256 key of the grant and every
    ///       credential-bearing parameter, never the raw secrets):
    ///       - a token held by the credential manager that this same identity produced, still valid for
    ///         30 more seconds, is returned without a grant (skipped with `LoginOptions{true}`);
    ///       - concurrent logins with the same identity join one flight and share its result;
    ///       - a login with another identity (or a forced one) waits for the login in flight, then runs
    ///         its own grant and replaces the remembered identity;
    ///       - logout ends the session: a login in flight stores nothing and fails with "session ended by logout".
    /// @note State is shared by every OAuth2Wrapper (and Iam) created over the same instance.
    [[nodiscard]] auto login_with_password(
        std::string const& email,
        std::string const& password,
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    /// Logs in with the device id from the instance's device id provider.
    ///
    /// Goes through the platform grant with platform id `device`.
    ///
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error. Fails with ErrorKind::ConfigError ("device id
    ///         unavailable") when the provider is missing or returns an empty id; no id is made up, as it
    ///         would create a new anonymous account on every login.
    /// @note Same idempotency, login-queue and logout rules as login_with_password().
    [[nodiscard]] auto login_with_device_id(
        LoginOptions const& options = LoginOptions{})
        -> std::future<Expected<TokenData, Error>>;

    /// Logs in with a third-party platform token (platform grant).
    ///
    /// @param platform_id Platform id.
    /// @param platform_token Token issued by that platform.
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note Same idempotency, login-queue and logout rules as login_with_password().
    [[nodiscard]] auto login_with_platform(
        std::string const& platform_id,
        std::string const& platform_token,
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    /// Logs in with the `client_credentials` grant (the configured client, no user).
    ///
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note The token carries no refresh token: "refresh" is a fresh `client_credentials` grant.
    /// @note Same idempotency, login-queue and logout rules as login_with_password().
    [[nodiscard]] auto login_client_credentials(
        LoginOptions const& options = LoginOptions{})
        -> std::future<Expected<TokenData, Error>>;

    /// Logs in with the `refresh_token` grant.
    ///
    /// The refresh function is wired like a password login.
    ///
    /// @param refresh_token Refresh token to exchange.
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note Same idempotency, login-queue and logout rules as login_with_password().
    [[nodiscard]] auto login_with_refresh_token(
        std::string const& refresh_token,
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    /// Logs in with the refresh token the credential manager's token storage holds.
    ///
    /// The stored token is device-bound and persisted by an earlier login.
    ///
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error. Fails with ErrorKind::AuthError when nothing
    ///         is stored.
    /// @note Same identity as login_with_refresh_token() with that token.
    [[nodiscard]] auto login_with_stored_refresh_token(
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    /// Logs in with the `authorization_code` grant.
    ///
    /// @param code Authorization code.
    /// @param code_verifier PKCE code verifier; sent only when not empty.
    /// @param redirect_uri Redirect URI; sent only when not empty.
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note Same idempotency, login-queue and logout rules as login_with_password().
    [[nodiscard]] auto login_with_authorization_code(
        std::string const& code,
        std::string const& code_verifier = {},
        std::string const& redirect_uri = {},
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    // Headless-account flows, same endpoints as the C# wrapper (canonical v4 operations, a 202 login-queue
    // ticket is handled like every login above). Each identity key is the flow's own grant label plus every
    // credential-bearing parameter.

    /// Creates a headless account from a linking token: `POST /iam/v4/oauth/headless/token`.
    ///
    /// @param linking_token Linking token.
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note Same endpoint as the C# wrapper. Same idempotency, login-queue and logout rules as
    ///       login_with_password().
    [[nodiscard]] auto generate_token_for_headless_account(
        std::string const& linking_token,
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    /// Completes a login with a 2FA code: `POST /iam/v4/oauth/mfa/verify`.
    ///
    /// @param code The 2FA code.
    /// @param factor The 2FA factor.
    /// @param mfa_token MFA token of the login being completed.
    /// @param remember_device Whether to remember the device.
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note Same idempotency, login-queue and logout rules as login_with_password().
    [[nodiscard]] auto verify_mfa_code(
        std::string const& code,
        std::string const& factor,
        std::string const& mfa_token,
        bool remember_device,
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    /// Authenticates a user and links the platform account: `POST /iam/v4/oauth/authenticateWithLink`.
    ///
    /// @param linking_token Linking token.
    /// @param username Account username.
    /// @param password Account password.
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note Sends the configured client id.
    /// @note Same idempotency, login-queue and logout rules as login_with_password().
    [[nodiscard]] auto authenticate_with_link(
        std::string const& linking_token,
        std::string const& username,
        std::string const& password,
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    /// Authenticates on two platforms at once: `POST /iam/v4/oauth/simultaneousLogin`.
    ///
    /// @param native_platform Native platform id.
    /// @param native_platform_ticket Ticket of the native platform.
    /// @param simultaneous_platform Second platform id.
    /// @param simultaneous_ticket Ticket of the second platform.
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note Same idempotency, login-queue and logout rules as login_with_password().
    [[nodiscard]] auto login_simultaneous(
        std::string const& native_platform,
        std::string const& native_platform_ticket,
        std::string const& simultaneous_platform,
        std::string const& simultaneous_ticket,
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    /// Exchanges a one-time code for a token: `POST /iam/v4/oauth/token/exchange`.
    ///
    /// @param code One-time code.
    /// @param options Per-call options (see LoginOptions).
    /// @return Future of the stored TokenData, or an Error.
    /// @note Same idempotency, login-queue and logout rules as login_with_password().
    [[nodiscard]] auto exchange_token(
        std::string const& code,
        LoginOptions const& options = LoginOptions{}) -> std::future<Expected<TokenData, Error>>;

    /// Revokes the server-side session and clears local credentials.
    ///
    /// @return Future of void or an Error.
    /// @note Always succeeds locally: clear_token() is called regardless of HTTP result.
    ///       Callers cannot distinguish server-side revocation success from failure.
    /// @note Ends the login session first (synchronously, before this call returns): logins and
    ///       refreshes in flight discard their result.
    [[nodiscard]] auto logout() -> std::future<Expected<void, Error>>;

    /// Converts a token response (with device cookie) to TokenData.
    ///
    /// @param resp Generated IAM token response.
    /// @return TokenData filled from the response; `issued_at` is the current time in seconds since the epoch.
    ///         Optional response fields that are absent become empty or 0.
    [[nodiscard]] static auto to_token_data(
        iam::models::OauthmodelTokenWithDeviceCookieResponse const& resp)
        -> TokenData;

    /// Converts a token response to TokenData.
    ///
    /// @param resp Generated IAM token response.
    /// @return TokenData filled from the response; `issued_at` is the current time in seconds since the epoch.
    ///         Optional response fields that are absent become empty or 0.
    [[nodiscard]] static auto to_token_data(
        iam::models::OauthmodelTokenResponse const& resp)
        -> TokenData;

    /// Builds the refresh function the credential manager calls to renew a user token.
    ///
    /// @param sdk_ptr Instance the function captures as a raw pointer; it must outlive the function.
    /// @return The refresh function.
    [[nodiscard]] static auto make_refresh_fn(IAccelByteInstance* sdk_ptr) -> RefreshFunc;
    /// Builds the refresh function for client-credentials sessions.
    ///
    /// Client-credentials tokens carry no refresh token: "refresh" is a fresh `client_credentials` grant.
    ///
    /// @param sdk_ptr Instance the function captures as a raw pointer; it must outlive the function.
    /// @return The refresh function.
    [[nodiscard]] static auto make_refresh_fn_client_credentials(IAccelByteInstance* sdk_ptr) -> RefreshFunc;

private:

    // Both call the canonical (latest) generated operation and run the shared login path (queue, JWT
    // validation, store, refresh wiring). `key` = identity key of the login, `force` = skip the
    // held-token shortcut, `client_credentials` = the session has no refresh token (refresh repeats the grant).
    [[nodiscard]] auto grant(
        iam::Oauth2GrantTokenRequest const& req,
        std::string const& key,
        bool force,
        bool client_credentials) -> std::future<Expected<TokenData, Error>>;

    [[nodiscard]] auto grant_by_platform(
        iam::Oauth2GrantByPlatformRequest const& req,
        std::string const& key,
        bool force) -> std::future<Expected<TokenData, Error>>;

    [[nodiscard]] auto identity_key(
        std::string const& grant_type,
        std::vector<std::string> const& credentials) const -> std::string;

    IAccelByteInstance*  sdk{nullptr};
    QueueUpdateCallback  on_queue_update{};
    bool                 jwt_validation{true};
};

} // namespace accelbyte::wrappers

#endif // !ACCELBYTE_WRAPPERS_IAM_OAUTH2WRAPPER_H_
