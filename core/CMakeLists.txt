# AccelByte SDK core module. Every service and wrapper depends on it; it
# depends on no service. Builds either as part of the monorepo (root
# CMakeLists.txt) or standalone: cmake -S core -B build.
cmake_minimum_required(VERSION 3.21)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(AccelByteCore VERSION 0.1.0 LANGUAGES CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    option(AB_INSTALL "Generate install rules" ON)
    find_package(CURL CONFIG REQUIRED)
    find_package(nlohmann_json CONFIG REQUIRED)
    find_package(ixwebsocket CONFIG REQUIRED)
    find_package(MbedTLS CONFIG REQUIRED)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../cmake")
endif()

include(AccelByteModule)

add_library(accelbyte_sdk_core STATIC
    src/Logging/ConsoleDebugger.cpp
    src/Logging/NoOpDebugger.cpp
    src/Cache/InMemoryCache.cpp
    src/Cache/NoOpCache.cpp
    src/Retry/ExponentialRetry.cpp
    src/Retry/LinearRetry.cpp
    src/Retry/NoRetry.cpp
    src/Auth/DefaultCredentialManager.cpp
    src/Auth/Bloom.cpp
    src/Auth/Claims.cpp
    src/Auth/JwtValidator.cpp
    src/Auth/Murmur3.cpp
    src/Auth/Permission.cpp
    src/Auth/TokenCipher.cpp
    src/Auth/TokenValidator.cpp
    src/Http/DefaultHttpClient.cpp
    src/Http/HttpPipeline.cpp
    src/HttpUtil/HttpRequestBuilder.cpp
    src/Types/FilePart.cpp
    src/Client/AccelByteConfig.cpp
    src/Client/AccelByteInstance.cpp
    src/Config/InMemorySettings.cpp
    src/Config/SettingsLoader.cpp
    src/DefaultScheduler.cpp
    src/DefaultWebSocketClient.cpp
    src/WsReconnectPolicy.cpp
    src/WsResilientConnection.cpp
    src/WsUtil/AwesomeFormat.cpp
    src/WsUtil/JsonRpc.cpp
)
add_library(AccelByte::Core ALIAS accelbyte_sdk_core)

target_include_directories(accelbyte_sdk_core
    PUBLIC  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
            "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# nlohmann_json is PUBLIC: HttpErrorUtil.h exposes it. The HTTP/WS/TLS
# libraries stay private; consumers of the installed package get them as
# link-only dependencies.
target_link_libraries(accelbyte_sdk_core
    PUBLIC  nlohmann_json::nlohmann_json
    PRIVATE CURL::libcurl
            ixwebsocket::ixwebsocket
            MbedTLS::mbedtls
)

# DefaultDeviceIdProvider (header-only, instantiated by AccelByteConfig::build)
# calls GetAdaptersInfo on Windows. Link it explicitly instead of relying on a
# transitive dependency of libcurl.
if(WIN32)
    target_link_libraries(accelbyte_sdk_core PRIVATE iphlpapi ws2_32)
endif()

target_compile_features(accelbyte_sdk_core PUBLIC cxx_std_17)

target_precompile_headers(accelbyte_sdk_core PRIVATE
  <nlohmann/json.hpp>
)

if(AB_INSTALL)
    ab_add_core_install()
endif()
