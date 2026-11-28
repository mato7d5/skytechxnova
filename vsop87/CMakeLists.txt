# VSOP87 planetary theory (Bureau des Longitudes)
# Adds its files to the skytechx_nova target.

target_sources(skytechx_nova PRIVATE
    venus_vsop87.cpp
    vsop87.cpp
    earth_vsop87.cpp
    mercury_vsop87.cpp
    jupiter_vsop87.cpp
    mars_vsop87.cpp
    neptune_vsop87.cpp
    saturn_vsop87.cpp
    uranus_vsop87.cpp
    vsop87.h
)

target_include_directories(skytechx_nova PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
