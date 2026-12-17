# Helpers shared by every AccelByte SDK module (core, services, wrappers).
#
# A module is the unit of shipping: it has its own include/ tree, its own CMake
# package (AccelByte<Name>Config.cmake) and its own version. Services and
# wrappers depend on AccelByteCore only (wrappers additionally on the one
# service they wrap); nothing depends on a sibling service.
#
#   ab_add_core_install()          install/export the core module
#   ab_add_service(<name>)         add + install services/<name>
#   ab_add_wrapper(<name> REQUIRES <service>...)
#                                  add + install wrappers/<name>

include_guard(GLOBAL)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# A module built standalone (cmake -S services/<svc>) has no root project that
# defines the options, so default install rules on. The monorepo root defines
# AB_INSTALL itself.
if(NOT DEFINED AB_INSTALL)
    set(AB_INSTALL ON)
endif()


# Iam -> Iam, CloudSave -> CloudSave (the module directory is already PascalCase)
function(_ab_pascal out name)
    string(SUBSTRING "${name}" 0 1 _first)
    string(TOUPPER "${_first}" _first)
    string(SUBSTRING "${name}" 1 -1 _rest)
    set(${out} "${_first}${_rest}" PARENT_SCOPE)
endfunction()

# _ab_install_module(<target> <ExportName> <Package> <include-dir>
#                    [DEPENDENCIES <find_dependency args>...])
# Each DEPENDENCIES entry is one find_dependency() argument string, e.g.
# "AccelByteCore CONFIG" or "nlohmann_json CONFIG".
function(_ab_install_module target export_name package include_dir)
    cmake_parse_arguments(ARG "" "" "DEPENDENCIES" ${ARGN})

    string(TOUPPER "${export_name}" _upper)
    if(DEFINED AB_${_upper}_VERSION)
        set(_version "${AB_${_upper}_VERSION}")
    else()
        set(_version "${PROJECT_VERSION}")
    endif()

    set_target_properties(${target} PROPERTIES EXPORT_NAME ${export_name})

    install(TARGETS ${target}
        EXPORT ${package}Targets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
    install(DIRECTORY "${include_dir}/" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

    set(_dest "${CMAKE_INSTALL_LIBDIR}/cmake/${package}")
    install(EXPORT ${package}Targets
        NAMESPACE AccelByte::
        DESTINATION ${_dest})

    set(AB_PACKAGE_NAME "${package}")
    set(AB_FIND_DEPENDENCY_LINES "")
    foreach(_dep IN LISTS ARG_DEPENDENCIES)
        string(APPEND AB_FIND_DEPENDENCY_LINES "find_dependency(${_dep})\n")
    endforeach()

    configure_package_config_file(
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/AccelByteModuleConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/${package}Config.cmake"
        INSTALL_DESTINATION ${_dest})
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/${package}ConfigVersion.cmake"
        VERSION ${_version}
        COMPATIBILITY SameMinorVersion)
    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/${package}Config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${package}ConfigVersion.cmake"
        DESTINATION ${_dest})
endfunction()

# One compile-check TU per top-level public header: proves every header is
# self-contained and only reaches core + its own module (the check target sees
# nothing but the module's usage requirements).
function(_ab_add_header_checks target include_dir header_dir)
    file(GLOB _headers CONFIGURE_DEPENDS "${include_dir}/${header_dir}/*.h")
    set(_content "")
    foreach(_header IN LISTS _headers)
        get_filename_component(_name "${_header}" NAME)
        string(APPEND _content "#include <${header_dir}/${_name}>\n")
    endforeach()
    if(_content)
        set(_cpp "${CMAKE_CURRENT_BINARY_DIR}/${target}_check.cpp")
        file(WRITE "${_cpp}" "${_content}")
        add_library(${target}_check OBJECT "${_cpp}")
        target_link_libraries(${target}_check PRIVATE ${target})
    endif()
endfunction()

function(ab_add_core_install)
    set(_core_deps
        "nlohmann_json CONFIG"
        "CURL CONFIG"
        "ixwebsocket CONFIG"
        "MbedTLS CONFIG")
    _ab_install_module(accelbyte_sdk_core Core AccelByteCore
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        DEPENDENCIES ${_core_deps})
endfunction()

function(ab_add_service name)
    # <name> is the module directory in PascalCase (CloudSave); targets stay lowercase.
    _ab_pascal(_pascal "${name}")
    string(TOLOWER "${name}" _lower)
    set(_target accelbyte_sdk_${_lower})
    set(_include_dir "${CMAKE_CURRENT_SOURCE_DIR}/include")

    # REST-only services are header-only; services with a WS spec also own
    # translation units under src/.
    file(GLOB_RECURSE _sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
    if(_sources)
        add_library(${_target} STATIC ${_sources})
        set(_scope PUBLIC)
    else()
        add_library(${_target} INTERFACE)
        set(_scope INTERFACE)
    endif()
    add_library(AccelByte::${_pascal} ALIAS ${_target})

    target_include_directories(${_target} ${_scope}
        "$<BUILD_INTERFACE:${_include_dir}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
    target_link_libraries(${_target} ${_scope}
        AccelByte::Core
        nlohmann_json::nlohmann_json)
    target_compile_features(${_target} ${_scope} cxx_std_17)
    if(MSVC AND _sources)
        target_compile_options(${_target} PRIVATE /utf-8 /bigobj)
    endif()

    if(AB_BUILD_SERVICE_CHECKS)
        _ab_add_header_checks(${_target} "${_include_dir}" "accelbyte/services/${name}")
    endif()

    if(AB_INSTALL)
        _ab_install_module(${_target} ${_pascal} AccelByte${_pascal} "${_include_dir}"
            DEPENDENCIES "AccelByteCore CONFIG" "nlohmann_json CONFIG")
    endif()
endfunction()

function(ab_add_wrapper name)
    cmake_parse_arguments(ARG "" "" "REQUIRES" ${ARGN})
    _ab_pascal(_pascal "${name}")
    set(_service_targets)
    set(_service_deps)
    foreach(_service IN LISTS ARG_REQUIRES)
        _ab_pascal(_service_pascal "${_service}")
        list(APPEND _service_targets AccelByte::${_service_pascal})
        list(APPEND _service_deps "AccelByte${_service_pascal} CONFIG")
    endforeach()
    set(_target accelbyte_sdk_wrappers_${name})
    set(_export ${_pascal}Wrapper)
    set(_include_dir "${CMAKE_CURRENT_SOURCE_DIR}/include")

    file(GLOB_RECURSE _sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
    add_library(${_target} STATIC ${_sources})
    add_library(AccelByte::${_export} ALIAS ${_target})

    target_include_directories(${_target} PUBLIC
        "$<BUILD_INTERFACE:${_include_dir}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
    target_link_libraries(${_target} PUBLIC
        AccelByte::Core
        ${_service_targets})
    target_compile_features(${_target} PUBLIC cxx_std_17)
    if(MSVC)
        target_compile_options(${_target} PRIVATE /utf-8 /bigobj)
    endif()

    if(AB_INSTALL)
        _ab_install_module(${_target} ${_export} AccelByte${_export} "${_include_dir}"
            DEPENDENCIES
                "AccelByteCore CONFIG"
                ${_service_deps})
    endif()
endfunction()
