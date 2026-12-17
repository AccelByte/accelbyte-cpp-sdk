# Examples

Runnable programs that show how to use the C++ SDK against a real AGS environment. Each one is a single `main()` with step-by-step comments. They are examples for developers, not tests: live integration tests do not live in this repo.

| Program | Target | Shows |
|---|---|---|
| `iam/wrapper_login.cpp` | `accelbyte_example_iam_wrapper_login` | The IAM wrapper (`wrappers::Iam`, `oauth2()`): `login_client_credentials`, `login_with_password`, `login_with_refresh_token`, reading the returned `TokenData` (`user_id`, `expires_in`, `bans` with `end_date`), `logout`. |
| `iam/user_lifecycle.cpp` | `accelbyte_example_iam_user_lifecycle` | Admin logs in, creates a throw-away test user, the user logs in and fetches its own account, logs out, and the admin deletes the user (also when a step fails). |
| `lobby/lobby_ws.cpp` | `accelbyte_example_lobby_ws` | The managed Lobby WebSocket (`wrappers::Ws::lobby()`): `connect`, the reconnect hooks (`set_on_reconnect_attempt`, `set_on_reconnected`, `set_on_gave_up`, `set_on_massive_outage`), `get_state` / `is_connected`, a `ConnectNotif` subscription, one request, `disconnect`. |

`common/ExampleConfig.h` loads the config file; `common/ExampleUser.h` packs the create/delete test user calls for the Lobby example.

## Configure

1. Copy `config.example.json` to `config.json` (in this folder, or anywhere you like).
2. Fill it in:

| Field | Required | Meaning |
|---|---|---|
| `base_url` | yes | Your AGS environment, e.g. `https://<your-env>.accelbyte.io`. Must be `https`: plain `http` (even `localhost`) is a config error |
| `namespace` | yes | Game namespace |
| `client_id` | yes | Public IAM client players log in with |
| `client_secret` | no | Only if `client_id` is a confidential client |
| `admin_client_id` | yes | Confidential IAM client; must be allowed to create and delete users |
| `admin_client_secret` | yes | Secret of that client |
| `admin_username` | no | A real user account; `wrapper_login` uses it for the password and refresh token logins |
| `admin_password` | no | Its password |

The program looks for the file in this order: the first command-line argument, the `ACCELBYTE_EXAMPLE_CONFIG` environment variable, then `config.json` in the current directory. If the file is missing or a required field is empty it prints what to fix and exits with code 1.

**`config.json` holds secrets. It is git-ignored (`examples/config.json`, `examples/**/config.json`): never commit it.** Programs never print tokens.

## Build and run

Examples are off by default. Configure with `-DAB_BUILD_EXAMPLES=ON` (a target is built only when the modules it needs are enabled):

```powershell
cmake -S . -B build-conan\build -DAB_BUILD_EXAMPLES=ON
cmake --build build-conan\build --config Debug --target accelbyte_example_iam_wrapper_login accelbyte_example_iam_user_lifecycle accelbyte_example_lobby_ws

# run from the folder that holds config.json, or pass the path
.\build-conan\build\examples\Debug\accelbyte_example_iam_wrapper_login.exe examples\config.json
```

Exit codes: `0` success, `1` bad config or a failed step.

**Windows and TLS:** the HTTP and WebSocket clients have no operating-system certificate store on Windows. Without a CA bundle every
call fails with `SSL peer certificate or SSH remote key was not OK`. Point `CURL_CA_BUNDLE` at a `cacert.pem` before you run an example,
for example `$env:CURL_CA_BUNDLE = "C:\path\to\cacert.pem"` (a conan cache usually has one: `Get-ChildItem $env:USERPROFILE\.conan2 -Recurse -Filter cacert.pem`).

`user_lifecycle` and `lobby_ws` create a user named `sdkexample_<timestamp>@example.com` and delete it at the end. If a run is killed in the middle, search for the `sdkexample_` prefix in the admin portal.
