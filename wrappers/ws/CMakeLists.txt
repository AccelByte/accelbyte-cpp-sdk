# Handwritten. Do not generate.
# Managed WebSocket wrapper module (Porting Guide 6a): Lobby, Chat, DSHub and Watchdog over a
# reconnecting connection.
#   - monorepo build: links the in-tree AccelByte::Core and the four WS services.
#   - standalone (cmake -S wrappers/ws): finds installed AccelByteCore and service packages via
#     CMAKE_PREFIX_PATH.
cmake_minimum_required(VERSION 3.21)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(AccelByteWsWrapper VERSION 2.0.0 LANGUAGES CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    option(AB_INSTALL "Generate install rules" ON)
    find_package(AccelByteCore REQUIRED)
    find_package(AccelByteLobby REQUIRED)
    find_package(AccelByteChat REQUIRED)
    find_package(AccelByteDshub REQUIRED)
    find_package(AccelByteWatchdog REQUIRED)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../cmake")
endif()

include(AccelByteModule)
ab_add_wrapper(ws REQUIRES Lobby Chat Dshub Watchdog)
