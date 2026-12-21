# Created once by codegen; safe to edit.
#
# Builds the `csm` service module (spec: csm). Depends on AccelByte core only.
#   - in the monorepo build (add_subdirectory from the root): links the in-tree
#     `AccelByte::Core` target.
#   - standalone (cmake -S services/Csm): finds an installed AccelByteCore
#     package via CMAKE_PREFIX_PATH.
cmake_minimum_required(VERSION 3.21)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(AccelByteSdk_csm VERSION 0.1.0 LANGUAGES CXX)
    find_package(AccelByteCore REQUIRED)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../cmake")
endif()

include(AccelByteModule)
ab_add_service(Csm)
