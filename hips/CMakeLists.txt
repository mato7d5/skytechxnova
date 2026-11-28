# HiPS (Hierarchical Progressive Surveys) download and rendering
# Adds its files to the skytechx_nova target.

target_sources(skytechx_nova PRIVATE
    hipsmanager.cpp
    urlfiledownload.cpp
    hipsrenderer.cpp
    hipsmanager.h
    urlfiledownload.h
    hips.h
    hipsrenderer.h
)

target_include_directories(skytechx_nova PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
