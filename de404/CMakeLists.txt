# PLAN404 / DE404 planetary and lunar theory (S. L. Moshier)
# Adds its files to the skytechx_nova target.

target_sources(skytechx_nova PRIVATE
    VEN404.cpp
    URA404.cpp
    SAT404.cpp
    NEP404.cpp
    MER404.cpp
    MAR404.cpp
    JUP404.cpp
    EAR404.cpp
    de404.cpp
    moon.cpp
    plantbl.h
)

target_include_directories(skytechx_nova PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
