# libsgp4 - SGP4 satellite orbit propagation
# Adds its files to the skytechx_nova target.

target_sources(skytechx_nova PRIVATE
    CoordGeodetic.cpp
    CoordTopocentric.cpp
    DateTime.cpp
    Eci.cpp
    Globals.cpp
    Observer.cpp
    OrbitalElements.cpp
    SGP4.cpp
    SolarPosition.cpp
    TimeSpan.cpp
    Tle.cpp
    Util.cpp
    Vector.cpp
    CoordGeodetic.h
    CoordTopocentric.h
    DateTime.h
    DecayedException.h
    Eci.h
    Globals.h
    Observer.h
    OrbitalElements.h
    SatelliteException.h
    SGP4.h
    SolarPosition.h
    TimeSpan.h
    Tle.h
    TleException.h
    Util.h
    Vector.h
)

target_include_directories(skytechx_nova PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
