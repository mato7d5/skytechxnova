# Core utilities: math, matrices, files, XML handler, debug helpers
# Adds its files to the skytechx_nova target.

target_sources(skytechx_nova PRIVATE
    vecmath.cpp
    skmatrix.cpp
    plane.cpp
    skcore.cpp
    skutils.cpp
    skxmlhandler.cpp
    skdebug.cpp
    skfile.cpp
    skiconutils.cpp
    vecmath.h
    skmatrix.h
    skcore.h
    plane.h
    bbox.h
    const.h
    skmath.h
    skutils.h
    skxmlhandler.h
    skdebug.h
    skfile.h
    skiconutils.h
)

target_include_directories(skytechx_nova PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
