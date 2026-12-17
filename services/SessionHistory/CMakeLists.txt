# Created once by codegen; safe to edit.
#
# Builds the `session-history` service module (spec: sessionhistory). Depends on AccelByte core only.
#   - in the monorepo build (add_subdirectory from the root): links the in-tree
#     `AccelByte::Core` target.
#   - standalone (cmake -S services/SessionHistory): finds an installed AccelByteCore
#     package via CMAKE_PREFIX_PATH.
cmake_minimum_required(VERSION 3.21)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(AccelByteSdk_session_history VERSION 2.0.0 LANGUAGES CXX)
    find_package(AccelByteCore REQUIRED)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../cmake")
endif()

include(AccelByteModule)
ab_add_service(SessionHistory)
