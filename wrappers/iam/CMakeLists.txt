# Handwritten. Do not generate.
# IAM wrapper module: login/token lifecycle on top of the iam service.
#   - monorepo build: links the in-tree AccelByte::Core, AccelByte::Iam and AccelByte::Loginqueue.
#   - standalone (cmake -S wrappers/iam): finds installed AccelByteCore, AccelByteIam and
#     AccelByteLoginqueue packages via CMAKE_PREFIX_PATH (one find_package per service in REQUIRES).
cmake_minimum_required(VERSION 3.21)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(AccelByteIamWrapper VERSION 2.0.0 LANGUAGES CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    option(AB_INSTALL "Generate install rules" ON)
    find_package(AccelByteCore REQUIRED)
    find_package(AccelByteIam REQUIRED)
    find_package(AccelByteLoginQueue REQUIRED)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../cmake")
endif()

include(AccelByteModule)
ab_add_wrapper(iam REQUIRES Iam LoginQueue)
