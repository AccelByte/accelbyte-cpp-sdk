# Architecture

Module layout, service packages, wrappers, and the handwritten vs generated boundary. The README links here for the detail.

## Modules

```
core/                                       AccelByteCore        AccelByte::Core
services/<Svc>/                             AccelByte<Svc>       AccelByte::<Svc>
  include/accelbyte/services/<Svc>/         generated public headers
  src/                                      generated translation units (WS services only)
wrappers/<name>/                            AccelByte<Name>Wrapper
  include/accelbyte/wrappers/<name>/
  src/
```

Each module is a directory with its own `CMakeLists.txt`, `include/` tree, `conanfile.py` and CMake package.

`<Svc>` is the PascalCase module directory name (`Iam`, `CloudSave`, `SessionHistory`). REST-only services are header-only; services with a WebSocket spec (Chat, Dshub, Lobby, Watchdog) also build a small static library.

Include paths: `#include <accelbyte/services/Iam/Iam.h>`, `#include <accelbyte/wrappers/iam/OAuth2Wrapper.h>`.

Every module ships on its own: core is the only mandatory piece, a service depends on core and on no other service, and a wrapper depends on core plus the services it wraps.

Core is always present. Reach it from the instance:

```cpp
auto* creds  = sdk->get_credentials();
auto* config = sdk->get_config();
```

### Building a subset

```powershell
# Only core + iam + session, from the monorepo root
cmake --preset conan-debug -DAB_SERVICES="Iam;Session"

# Each module also builds on its own against installed packages
cmake -S core -B build-core
cmake --install build-core --prefix C:\sdk
cmake -S services/Iam -B build-iam -DCMAKE_PREFIX_PATH=C:\sdk
```

Root options: `AB_SERVICES` (`ALL` or `a;b;c`; the names are the module folder names and case-sensitive, `Iam` not `iam`), `AB_BUILD_WRAPPERS`, `AB_BUILD_SERVICE_CHECKS`, `AB_BUILD_TESTS`, `AB_BUILD_EXAMPLES`, `AB_INSTALL`. `wrappers/iam` is built only if both `Iam` and `LoginQueue` are enabled; `wrappers/ws` only if `Lobby`, `Chat`, `Dshub` and `Watchdog` all are. Otherwise CMake prints a warning and skips the wrapper.

### Consuming

CMake, picking exactly what you need:

```cmake
find_package(AccelByteCore REQUIRED)
find_package(AccelByteIam REQUIRED)        # depends on AccelByteCore only
target_link_libraries(game PRIVATE AccelByte::Iam)
```

or the umbrella (`AccelByte::SDK` links every component you ask for):

```cmake
find_package(AccelByteSDK REQUIRED COMPONENTS core Iam Session)
target_link_libraries(game PRIVATE AccelByte::SDK)
```

Conan: one package per module (`accelbyte-sdk-core`, `accelbyte-sdk-iam`, `accelbyte-sdk-wrapper-iam`, ...). Export the shared recipe once with `conan export packaging/conan/accelbyte-sdk-base --name accelbyte-sdk-base --version <version>` (the SDK version in `conanfile.py`), then `conan create` core and the modules you need.

### Proving independent shipping

To prove that core and one service ship independently (core built and installed alone, the service built against that install, a `find_package` consumer linked against it):

```powershell
.\tools\verify-modularity.ps1 -Service lobby -Work C:\abm\v
```

Use a service with a WebSocket translation unit (`lobby`) and a header-only one (`iam`) to cover both shapes.

## Services

Files marked `// Code generated. DO NOT EDIT.` are generated from the AGS OpenAPI specifications. Every file under `services/<name>/include` and `services/<name>/src` is generated; only the module's `CMakeLists.txt` and `conanfile.py` are owned by hand.

Each service module exposes an accessor built from the SDK instance, for example:

```cpp
#include <accelbyte/services/Iam/Iam.h>

accelbyte::iam::IamAccessor iam(sdk.get());
auto users = iam.users();           // public endpoints; IamAdminAccessor for admin ones
```

Services in this repo (26). Module directory name = spec name:

| Module | Transport |
|---|---|
| `Achievement`, `Ams`, `Basic`, `Challenge`, `CloudSave`, `Csm`, `GameTelemetry`, `Gdpr`, `Group`, `Iam`, `Inventory`, `Leaderboard`, `Legal`, `LoginQueue`, `Matchmaking`, `Platform`, `Reporting`, `SeasonPass`, `Session`, `SessionHistory`, `Social`, `Ugc` | REST (header-only) |
| `chat`, `lobby` | REST + WebSocket (static library for the WS part) |
| `dshub`, `watchdog` | WebSocket only (static library) |

## Wrappers

`wrappers/<name>/` contains multi-step orchestration over the services it wraps -- analogous to `src-wrappers/` in the C# SDK. Today there are `wrappers/iam` (login and token lifecycle; wraps `Iam` + `LoginQueue`, see [authentication.md](authentication.md)) and `wrappers/ws` (managed Lobby/Chat/DSHub/Watchdog WebSocket services; wraps those four, see [websockets.md](websockets.md)). Future examples: matchmaking flows, QoS selection.

Rules for wrappers:
- Depend on core and the services they wrap; never on a sibling wrapper
- Zero engine imports
- Chains multiple service calls -- never duplicates endpoint logic
- Handwritten only, never generated

## Generated code

The files under `services/<name>/include` and `services/<name>/src` are generated from the AGS OpenAPI and WebSocket specifications in `spec/`. Each carries the header `// Code generated. DO NOT EDIT.` Do not edit them by hand: a later regeneration overwrites the change. `spec/TIMESTAMP` records when the specifications were last synchronized.

To report a problem in generated code, open an issue; the fix goes into the generator or the specification, then the code is regenerated.

## Handwritten vs generated boundary

| Path | Ownership | Rule |
|---|---|---|
| `core/` | **Handwritten** | Never generated. HTTP, auth, WS infrastructure. |
| `services/<name>/include/`, `services/<name>/src/` | **Generated** | `// Code generated. DO NOT EDIT.` -- never edit by hand. Accessor (`<Name>.h`), `*Resource.h`, `models/` and WS files are all generated. |
| `services/<name>/CMakeLists.txt`, `conanfile.py` | **Created with the module** | Written once when a module is first generated, then maintained by hand; safe to edit. |
| `cmake/`, `packaging/conan/` | **Handwritten** | Shared module logic (`ab_add_service`, ...) and the Conan base recipe. |
| `wrappers/<name>/` | **Handwritten** | Multi-step orchestration over the services it wraps. Currently `iam` (login/token lifecycle) and `ws` (managed WebSockets). |
| `examples/` | **Handwritten** | Example programs. Never generated. |
