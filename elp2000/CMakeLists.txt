# ELP2000 lunar theory (Bureau des Longitudes)
# Adds its files to the skytechx_nova target.

target_sources(skytechx_nova PRIVATE
    elp2000.cpp
    elp2000.h
)

target_include_directories(skytechx_nova PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
