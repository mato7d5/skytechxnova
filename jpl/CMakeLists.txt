# JPL ephemeris reader
# Adds its files to the skytechx_nova target.

target_sources(skytechx_nova PRIVATE
    jpl_eph.cpp
    jpl_eph.h
    jpl_int.h
)

target_include_directories(skytechx_nova PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
