# AccelByte C++ SDK v2

Pure C++17 SDK for AccelByte Game Services (AGS). Zero engine dependency -- builds with CMake on any platform.

Use this SDK directly for server-side C++ applications, dedicated servers, or non-engine game clients. For Unreal Engine, use the AccelByte Unreal SDK, which builds on this one.

## What this is

Modular SDK: `core/` (HTTP client, auth, WebSocket, credential manager; mandatory), one package per AGS service (`services/<svc>`, 26), and `wrappers/` for multi-step flows (IAM login, managed WebSockets).
Every module builds and ships on its own. Module layout, services and the handwritten vs generated boundary: [docs/architecture.md](docs/architecture.md).

## Requirements

- C++17 compiler (MSVC 2019+, GCC 9+, Clang 10+)
- CMake 3.21+
- Conan 2 (dependencies declared in `conanfile.py`)

## Install

With CMake, picking the components you need:

```cmake
find_package(AccelByteSDK REQUIRED COMPONENTS core Iam Session)
target_link_libraries(game PRIVATE AccelByte::SDK)
```

If you add the SDK with `add_subdirectory` instead, also call `find_package(nlohmann_json REQUIRED)` in your own project: the SDK's imported dependency targets are not visible to the parent project.

Per-module CMake packages and Conan packages: [docs/architecture.md#consuming](docs/architecture.md#consuming).

## Quick start

### Create the SDK

```cpp
#include "accelbyte/SDK/Client/AccelByteInstance.h"

auto sdk = accelbyte::AccelByteInstance::init()
    .with_base_url("https://mystudio-myawesomegame.prod.gamingservices.accelbyte.io")
    .with_namespace("mygame")
    .with_client_id("your-client-id")
    .with_client_secret("your-client-secret")
    .build();
```

`base_url` and every `service_urls` entry must be `https`. On Windows, point `CURL_CA_BUNDLE` at a `cacert.pem` first, otherwise every call fails with an SSL error ([examples/README.md](examples/README.md) shows how to find one). Settings can also come from JSON files and `AB_*` env vars: [docs/configuration.md](docs/configuration.md).

### Log in

Login goes through the IAM wrapper. It sends the grant, stores the token on `sdk`, and wires refresh.

```cpp
#include <accelbyte/wrappers/iam/Iam.h>

auto login = sdk->get<accelbyte::wrappers::Iam>().oauth2()
    .login_with_password("player@example.com", "player-password").get();
if (!login.has_value()) {
    // login.error() says why
}
// The token is stored on sdk: later service calls on this instance are authorized.
```

A backend identity uses `login_client_credentials()` instead. All login methods and their rules: [docs/authentication.md](docs/authentication.md).

### Call a service

```cpp
#include <accelbyte/services/Iam/Iam.h>

accelbyte::iam::IamAccessor iam(sdk.get());
auto users = iam.users();           // public endpoints; IamAdminAccessor for admin ones
```

Raw HTTP and the async model: [docs/http-and-errors.md](docs/http-and-errors.md).

## Examples

Runnable programs live in [examples/](examples/); configuration and build steps are in [examples/README.md](examples/README.md).

- `examples/iam/wrapper_login.cpp` -- IAM wrapper logins, reading `TokenData`, refresh, logout.
- `examples/iam/user_lifecycle.cpp` -- admin creates a test user, the user logs in, the admin deletes it.
- `examples/lobby/lobby_ws.cpp` -- managed Lobby WebSocket: connect, hooks, a notification, one request.

## Where to read next

- [docs/configuration.md](docs/configuration.md) -- builder, settings files, `AB_*` env vars, https rule.
- [docs/authentication.md](docs/authentication.md) -- IAM wrapper login methods, idempotency, logout, login queue, refresh.
- [docs/http-and-errors.md](docs/http-and-errors.md) -- async calls, raw HTTP, `Expected` results.
- [docs/websockets.md](docs/websockets.md) -- managed Lobby, Chat, DSHub and Watchdog WebSockets.
- [docs/architecture.md](docs/architecture.md) -- module graph, services, wrappers, handwritten vs generated boundary.
- [docs/build-and-test.md](docs/build-and-test.md) -- build targets, Windows notes, unit tests.

## Build and test

Dependencies (libcurl, nlohmann_json, ixwebsocket, mbedtls) come from Conan 2. `<profile>` is a Conan profile with `build_type=Debug`; on Windows use `tools\conan_profiles\win_msvc_194_ninja` from a Visual Studio developer prompt (Visual Studio 17.10 or newer).

```powershell
conan install . --output-folder=build-conan --build=missing --profile:host=<profile> --profile:build=<profile>
cmake --preset conan-debug
cmake --build build-conan\build\Debug --target accelbyte_sdk_unit_tests
ctest --test-dir build-conan\build\Debug -C Debug -R UnitTests --output-on-failure
```

To build only the modules you need, name them: `cmake --preset conan-debug -DAB_SERVICES="Iam;Session"` (core is always built; names are the folder names, case-sensitive).

Targets, Windows build notes, build subsets and the modularity proof: [docs/build-and-test.md](docs/build-and-test.md). Live tests against a real backend do not belong in this repo; examples read credentials from a git-ignored `config.json`, which must never be committed.

## Generated code

`services/` is generated from the AGS OpenAPI and WebSocket specifications in `spec/`. Do not edit generated files by hand. Details: [docs/architecture.md#generated-code](docs/architecture.md#generated-code).

## License

Copyright (c) 2026 AccelByte, Inc. Licensed under the MIT License. See [LICENSE.md](LICENSE.md).
