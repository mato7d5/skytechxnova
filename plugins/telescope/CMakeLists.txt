# Telescope drivers and tools
if(SKYTECH_BUILD_ASCOM)
    add_subdirectory(ascom)
endif()
if(SKYTECH_BUILD_RADIOTEL_TEST)
    add_subdirectory(radiotel_test)
endif()
