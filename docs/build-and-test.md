# Build and test

Dependencies (libcurl, nlohmann_json, ixwebsocket, mbedtls) come from Conan 2. The repository root builds every module in one tree.

```powershell
$conan = "conan"   # your Conan 2 executable
$profile = ".\tools\conan_profiles\win_msvc_194_ninja"

& $conan install . --output-folder=build-conan --build=missing `
    --profile:host=$profile --profile:build=$profile

# Run inside a VS Developer prompt (or source vcvars64.bat first)
cmake --preset conan-debug
cmake --build build-conan\build\Debug --target accelbyte_sdk_core
```

## Windows notes (Visual Studio generator)

- Pass `-T v143,host=x64`. The default 32-bit compiler host runs out of heap (`C1060`) on the generated model headers.
- Keep the build directory path short. Long paths break MSBuild file tracking (`FTK1011`) and PDB writes.

## Targets

- `accelbyte_sdk_<svc>`: one service.
- `accelbyte_sdk_<svc>_check`: compiles every public header of that service against core only.
- `accelbyte_sdk_unit_tests`: every unit-test executable.

## Unit tests

Unit tests are one executable per module, so a module's tests link that module and core only:

```powershell
cmake --build build-conan\build\Debug --target accelbyte_sdk_unit_tests
ctest --test-dir build-conan\build\Debug -C Debug -R UnitTests --output-on-failure
```

Live tests against a real backend do not belong in this repository. Examples read credentials from a git-ignored `config.json`; never commit it.

## Build subsets and the modularity proof

See [architecture.md](architecture.md#modules). `tools\verify-modularity.ps1 -Service <svc>` builds and installs core alone, builds the service against that install, and links a `find_package` consumer.
