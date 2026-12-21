cmake_minimum_required(VERSION 3.21)
project(AccelByteSDK VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Options ──────────────────────────────────────────────────────────────────
# Every module (core, each service, each wrapper) is independently buildable
# and installable. This root project only wires them together for development
# and for building the SDK as one tree.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(_ab_is_top ON)
else()
    set(_ab_is_top OFF)
endif()

set(AB_SERVICES "ALL" CACHE STRING
    "Services to build: ALL or a ';'-separated list, e.g. iam;session;lobby")
option(AB_BUILD_WRAPPERS "Build wrappers (needs the service each one wraps)" ON)
option(AB_BUILD_SERVICE_CHECKS "Compile every public service header in isolation" ${_ab_is_top})
option(AB_BUILD_TESTS "Build unit tests" ${_ab_is_top})
option(AB_BUILD_EXAMPLES "Build the example programs (they need a backend and a config.json to run)" OFF)
option(AB_INSTALL "Generate install rules" ${_ab_is_top})

find_package(CURL CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(ixwebsocket CONFIG REQUIRED)
find_package(MbedTLS CONFIG REQUIRED)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

if(AB_BUILD_TESTS)
    enable_testing()
endif()

# ── Modules ──────────────────────────────────────────────────────────────────
set(AB_ENABLED_MODULES core)

add_subdirectory(core)
add_subdirectory(services)
if(AB_BUILD_WRAPPERS)
    add_subdirectory(wrappers)
endif()

# AccelByte::SDK: every enabled module in one target, for consumers that do not
# want to pick modules.
add_library(accelbyte_sdk INTERFACE)
add_library(AccelByte::SDK ALIAS accelbyte_sdk)
foreach(_module IN LISTS AB_ENABLED_MODULES)
    string(SUBSTRING "${_module}" 0 1 _first)
    string(TOUPPER "${_first}" _first)
    string(SUBSTRING "${_module}" 1 -1 _rest)
    target_link_libraries(accelbyte_sdk INTERFACE AccelByte::${_first}${_rest})
endforeach()

if(AB_BUILD_TESTS)
    add_subdirectory(tests/unit)
endif()
if(AB_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# ── Umbrella package ─────────────────────────────────────────────────────────
if(AB_INSTALL)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)
    string(REPLACE ";" " " AB_INSTALLED_MODULES "${AB_ENABLED_MODULES}")
    set(_dest "${CMAKE_INSTALL_LIBDIR}/cmake/AccelByteSDK")
    configure_package_config_file(
        cmake/AccelByteSDKConfig.cmake.in
        "${CMAKE_CURRENT_BINARY_DIR}/AccelByteSDKConfig.cmake"
        INSTALL_DESTINATION ${_dest})
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/AccelByteSDKConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMinorVersion)
    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/AccelByteSDKConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/AccelByteSDKConfigVersion.cmake"
        DESTINATION ${_dest})
endif()
