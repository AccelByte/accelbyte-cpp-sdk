# Unit tests, one executable per module. A module's tests link that module and
# core only, so a hidden dependency on a sibling service fails to build here.
include(AccelByteGTest)

add_library(accelbyte_unit_test_framework STATIC framework/src/TestSdkFactory.cpp)
target_include_directories(accelbyte_unit_test_framework PUBLIC framework/include)
target_link_libraries(accelbyte_unit_test_framework PUBLIC accelbyte_sdk_core gmock)

add_custom_target(accelbyte_sdk_unit_tests)

# ab_add_unit_test(<name> SOURCES <files...> LINK <targets...>)
function(ab_add_unit_test name)
    cmake_parse_arguments(ARG "" "" "SOURCES;LINK" ${ARGN})
    set(_target accelbyte_sdk_unit_tests_${name})
    add_executable(${_target} ${ARG_SOURCES})
    target_link_libraries(${_target} PRIVATE
        accelbyte_unit_test_framework
        ${ARG_LINK}
        gtest_main
        gmock)
    if(MSVC)
        target_compile_options(${_target} PRIVATE /utf-8 /bigobj)
    endif()
    add_test(NAME UnitTests.${name} COMMAND ${_target})
    add_dependencies(accelbyte_sdk_unit_tests ${_target})
endfunction()

# Every core/*.cpp is a core test.
file(GLOB _core_tests CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/core/*.cpp")
ab_add_unit_test(core SOURCES ${_core_tests} LINK accelbyte_sdk_core)
# The token validator tests read the shared fixture (byte-identical across SDKs) from here.
target_compile_definitions(accelbyte_sdk_unit_tests_core PRIVATE
    AB_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/core/testdata")

# services/<name>/ tests build only when that service is enabled.
file(GLOB _service_test_dirs RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/services"
    CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/services/*")
foreach(_name IN LISTS _service_test_dirs)
    if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/services/${_name}" AND TARGET accelbyte_sdk_${_name})
        file(GLOB _sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/services/${_name}/*.cpp")
        ab_add_unit_test(${_name} SOURCES ${_sources} LINK accelbyte_sdk_${_name})
    endif()
endforeach()

# wrappers/<name>/ tests build only when that wrapper is enabled.
file(GLOB _wrapper_test_dirs RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/wrappers"
    CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/wrappers/*")
foreach(_name IN LISTS _wrapper_test_dirs)
    if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/wrappers/${_name}" AND TARGET accelbyte_sdk_wrappers_${_name})
        file(GLOB _sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/wrappers/${_name}/*.cpp")
        ab_add_unit_test(wrappers_${_name} SOURCES ${_sources} LINK accelbyte_sdk_wrappers_${_name})
        if(_name STREQUAL "iam")
            # The IAM token validator flow tests reuse the shared fixture loader of the core tests.
            target_compile_definitions(accelbyte_sdk_unit_tests_wrappers_iam PRIVATE
                AB_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/core/testdata")
        endif()
    endif()
endforeach()
