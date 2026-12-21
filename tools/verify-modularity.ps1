<#
.SYNOPSIS
    Proves that core and a service ship individually.

.DESCRIPTION
    1. Builds and installs ONLY core (cmake -S core) into a temp prefix.
    2. Builds and installs ONLY one service (cmake -S services/<name>) against
       that prefix. It sees nothing but installed core headers/libs.
    3. Builds a tiny consumer that does find_package(AccelByte<Name>) and links
       AccelByte::<Name>.

    Any hidden dependency on the monorepo tree, on another service, or a
    missing install rule fails one of these steps.

.PARAMETER Toolchain
    CMake toolchain that provides curl, nlohmann_json, ixwebsocket, mbedtls
    (the Conan-generated conan_toolchain.cmake).

.PARAMETER Service
    Service to verify. Default: iam (header-only). Use lobby to verify a
    service with a WebSocket translation unit.

.EXAMPLE
    .\tools\verify-modularity.ps1 -Service lobby
#>
param(
    [string]$Toolchain = "$PSScriptRoot\..\build-conan\build\generators\conan_toolchain.cmake",
    [string]$Service = "iam",
    [string]$Config = "Debug",
    [string]$Work = (Join-Path ([IO.Path]::GetTempPath()) "ab-modularity")
)

$ErrorActionPreference = "Stop"
$root = (Resolve-Path "$PSScriptRoot\..").Path
$toolchainFile = (Resolve-Path $Toolchain).Path
$prefix = Join-Path $Work "prefix"
$pascal = $Service.Substring(0, 1).ToUpper() + $Service.Substring(1)

function Invoke-Cmake {
    & cmake @args
    if ($LASTEXITCODE -ne 0) { throw "cmake $($args -join ' ') failed ($LASTEXITCODE)" }
}

function Build-Module([string]$name, [string]$source, [string[]]$extra) {
    $build = Join-Path $Work "build-$name"
    Write-Host "== $name (standalone: cmake -S $source)"
    Invoke-Cmake -S $source -B $build -G "Visual Studio 17 2022" -A x64 -T "v143,host=x64" `
        "-DCMAKE_TOOLCHAIN_FILE=$toolchainFile" "-DCMAKE_PREFIX_PATH=$prefix" "-DCMAKE_INSTALL_PREFIX=$prefix" @extra
    Invoke-Cmake --build $build --config $Config -j 4
    Invoke-Cmake --install $build --config $Config
}

if (Test-Path $Work) { Remove-Item -Recurse -Force $Work }
New-Item -ItemType Directory -Path $Work | Out-Null

Build-Module "core" "$root\core" @()
Build-Module $Service "$root\services\$Service" @()

$consumer = Join-Path $Work "consumer"
New-Item -ItemType Directory -Path $consumer | Out-Null
@"
cmake_minimum_required(VERSION 3.21)
project(Consumer CXX)
set(CMAKE_CXX_STANDARD 17)
find_package(AccelByte$pascal REQUIRED)
add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE AccelByte::$pascal)
"@ | Set-Content "$consumer\CMakeLists.txt"
@"
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>
int main() {
    auto sdk = accelbyte::AccelByteInstance::init().with_base_url("https://example.invalid").with_namespace("ns").with_client_id("id").with_client_secret("secret").build();
    return sdk ? 0 : 1;
}
"@ | Set-Content "$consumer\main.cpp"

Write-Host "== consumer (find_package(AccelByte$pascal))"
$cbuild = Join-Path $Work "build-consumer"
Invoke-Cmake -S $consumer -B $cbuild -G "Visual Studio 17 2022" -A x64 -T "v143,host=x64" `
    "-DCMAKE_TOOLCHAIN_FILE=$toolchainFile" "-DCMAKE_PREFIX_PATH=$prefix"
Invoke-Cmake --build $cbuild --config $Config
& "$cbuild\$Config\consumer.exe"
if ($LASTEXITCODE -ne 0) { throw "consumer exited $LASTEXITCODE" }

Write-Host "OK: core and services/$Service built, installed and consumed independently."
