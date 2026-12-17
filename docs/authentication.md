# Authentication

The IAM wrapper (`wrappers/iam`, header `<accelbyte/wrappers/iam/Iam.h>`, class `accelbyte::wrappers::Iam`) handles login and the token lifecycle. It wraps the `Iam` and `LoginQueue` services. The wrapper stores the token in the SDK's credential manager, wires automatic refresh, handles the login queue and clears everything on logout.

## Get the login calls

```cpp
#include <accelbyte/wrappers/iam/Iam.h>

auto user_iam = sdk->get<accelbyte::wrappers::Iam>().oauth2();
auto login = user_iam.login_with_password("player@example.com", "player-password").get();
```

Every login returns `std::future<Expected<TokenData, Error>>`. `.get()` waits for it, then check `has_value()` before reading `value()` or `error()`.

One `AccelByteInstance` = one identity. For a backend service, use `login_client_credentials()`. For a player, use the public client id the game ships with.

## Login methods

All on `OAuth2Wrapper` (`sdk->get<accelbyte::wrappers::Iam>().oauth2()`):

- `login_with_password(email, password, options)` -- canonical password grant, `POST /iam/v4/oauth/token`
- `login_with_device_id(options)`
- `login_with_platform(platform_id, platform_token, options)`
- `login_client_credentials(options)`
- `login_with_refresh_token(refresh_token, options)`
- `login_with_stored_refresh_token(options)` -- uses the refresh token the credential manager's token storage holds (device-bound, persisted by an earlier login). Fails with `ErrorKind::AuthError` when nothing is stored.
- `login_with_authorization_code(code, code_verifier, redirect_uri, options)` -- PKCE `code_verifier` and `redirect_uri` are sent only when not empty
- `generate_token_for_headless_account(linking_token, options)` -- `POST /iam/v4/oauth/headless/token`
- `verify_mfa_code(code, factor, mfa_token, remember_device, options)` -- `POST /iam/v4/oauth/mfa/verify`
- `authenticate_with_link(linking_token, username, password, options)` -- `POST /iam/v4/oauth/authenticateWithLink`
- `login_simultaneous(native_platform, native_platform_ticket, simultaneous_platform, simultaneous_ticket, options)` -- `POST /iam/v4/oauth/simultaneousLogin`
- `exchange_token(code, options)` -- `POST /iam/v4/oauth/token/exchange`

The headless-account flows use the same endpoints as the C# wrapper. A 202 login-queue ticket is handled like every other login.

`LoginOptions{true}` (`force`) skips the held-token shortcut only. The login still waits behind a login already in flight and never joins it.

## Idempotency

Every login is idempotent per identity (SHA-256 key of the grant and every credential-bearing parameter, never the raw secrets):

- a token held by the credential manager that this same identity produced, still valid for 30 more seconds, is returned without a grant (skipped with `LoginOptions{true}`);
- concurrent logins with the same identity join one flight and share its result;
- a login with another identity (or a forced one) waits for the login in flight, then runs its own grant and replaces the remembered identity;
- logout ends the session: a login in flight stores nothing and fails with "session ended by logout".

State is shared by every `OAuth2Wrapper` (and `Iam`) created over the same instance.

## Logout

```cpp
auto logout = user_iam.logout().get();
```

Revokes the server-side session and clears local credentials. It always succeeds locally: `clear_token()` is called regardless of HTTP result. Callers cannot distinguish server-side revocation success from failure. Logout ends the login session first (synchronously, before the call returns): logins and refreshes in flight discard their result.

## Login queue

`set_on_queue_update(callback)` is optional. The callback runs on the worker thread each time a login waiting in the login queue is polled, with a `QueueUpdate` (`position`, `estimated_wait_seconds`, `ticket_id`). Without it the queue is waited out silently. `position` 0 means the turn has come.

## Token validation

`set_jwt_validation(enabled)`: client-side RS256 validation of the access token before it is stored (JWKS from `<base_url>/iam/v3/oauth/jwks`, cached for the process). On by default; token refresh never validates. Turn it off only for opaque test tokens.

## Long-lived sessions

`Iam` (the wrapper object) can install automatic background refresh on the credential manager:

```cpp
wrappers::Iam iam{sdk.get()};
iam.wire_auto_refresh();
iam.oauth2().login_with_password(email, pass).get();
// refresh fires automatically while iam is alive; unwired on iam destruction
```

`wire_auto_refresh()` installs the callback once; `unwire_auto_refresh()` removes it. The destructor unwires it if it was wired.

One-shot login without a retained `Iam`: `sdk->get<wrappers::Iam>().oauth2().login_with_password(email, pass).get()`. The login wires its own refresh function; it is cleared when the future returns if the caller does not retain an `Iam` instance.

## Lifetime

The `IAccelByteInstance*` passed to the wrapper must outlive the wrapper and every future it returns. The refresh closure captures a raw pointer to the instance. Do not destroy the instance while a future is outstanding. Futures are not cancelled by the wrapper's destructor.
