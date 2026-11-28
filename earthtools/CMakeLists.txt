# Earth tools: geographic location and time zone helpers
# Adds its files to the skytechx_nova target.

target_sources(skytechx_nova PRIVATE
    cparse.cpp
    cearthtools.cpp
    cparse.h
    cearthtools.h
)

target_include_directories(skytechx_nova PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
