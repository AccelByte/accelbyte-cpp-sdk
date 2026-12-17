# Handwritten. Example programs, built with -DAB_BUILD_EXAMPLES=ON (default OFF).
# Each example is only built when the modules it needs exist (see AB_SERVICES / AB_BUILD_WRAPPERS).
# They are programs for developers to read and run against a real backend, not tests.

# ab_add_example(<target> <source> LINK <targets...>)
function(ab_add_example target source)
    cmake_parse_arguments(ARG "" "" "LINK" ${ARGN})
    add_executable(${target} ${source})
    target_include_directories(${target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common)
    target_link_libraries(${target} PRIVATE ${ARG_LINK} nlohmann_json::nlohmann_json)
    if(MSVC)
        target_compile_options(${target} PRIVATE /utf-8 /bigobj)
    endif()
endfunction()

if(TARGET accelbyte_sdk_wrappers_iam)
    ab_add_example(accelbyte_example_iam_wrapper_login iam/wrapper_login.cpp
        LINK accelbyte_sdk_wrappers_iam)
else()
    message(STATUS "example iam/wrapper_login skipped: needs the iam wrapper")
endif()

if(TARGET accelbyte_sdk_wrappers_iam AND TARGET accelbyte_sdk_iam)
    ab_add_example(accelbyte_example_iam_user_lifecycle iam/user_lifecycle.cpp
        LINK accelbyte_sdk_wrappers_iam accelbyte_sdk_iam)
else()
    message(STATUS "example iam/user_lifecycle skipped: needs service iam and the iam wrapper")
endif()

if(TARGET accelbyte_sdk_wrappers_iam AND TARGET accelbyte_sdk_iam AND TARGET accelbyte_sdk_lobby AND TARGET accelbyte_sdk_wrappers_ws)
    ab_add_example(accelbyte_example_lobby_ws lobby/lobby_ws.cpp
        LINK accelbyte_sdk_wrappers_ws accelbyte_sdk_wrappers_iam accelbyte_sdk_iam accelbyte_sdk_lobby)
else()
    message(STATUS "example lobby/lobby_ws skipped: needs services iam + lobby and the iam and ws wrappers")
endif()
