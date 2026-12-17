# Handwritten. Do not generate.
# Each wrappers/<name>/ is its own module: it depends on core plus the
# services it wraps, and is installed as its own package (AccelByte<Name>Wrapper).
cmake_minimum_required(VERSION 3.21)

if(TARGET accelbyte_sdk_iam AND TARGET accelbyte_sdk_loginqueue)
    add_subdirectory(iam)
    list(APPEND AB_ENABLED_MODULES iamWrapper)
else()
    message(WARNING "wrappers/iam skipped: it needs the services 'Iam' and 'LoginQueue', and AB_SERVICES is case-sensitive. Add both to AB_SERVICES, or set AB_BUILD_WRAPPERS=OFF.")
endif()

if(TARGET accelbyte_sdk_lobby AND TARGET accelbyte_sdk_chat AND TARGET accelbyte_sdk_dshub AND TARGET accelbyte_sdk_watchdog)
    add_subdirectory(ws)
    list(APPEND AB_ENABLED_MODULES wsWrapper)
else()
    message(WARNING "wrappers/ws skipped: it needs the services 'Lobby', 'Chat', 'Dshub' and 'Watchdog', and AB_SERVICES is case-sensitive. Add all four to AB_SERVICES, or set AB_BUILD_WRAPPERS=OFF.")
endif()

set(AB_ENABLED_MODULES ${AB_ENABLED_MODULES} PARENT_SCOPE)
