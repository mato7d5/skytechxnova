# SkytechX Nova - CMake build
#
# Configure and build (MSVC + Ninja):
#   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=<Qt6>/msvc2022_64
#   cmake --build build
#
# The executable expects its catalogue folder at ./data relative to the
# working directory.

cmake_minimum_required(VERSION 3.21)

project(SkytechXNova
    VERSION 0.1.0
    DESCRIPTION "SkytechX Nova - planetarium and sky charting program"
    LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(SKYTECH_BUILD_PLUGINS "Build the DSO catalogue plugins" ON)
option(COPY_QT_LIBS "Copy the required Qt runtime libraries next to the executable" OFF)

if(COPY_QT_LIBS AND NOT WIN32)
    message(FATAL_ERROR "COPY_QT_LIBS is supported only on Windows")
endif()

find_package(Qt6 6.2 REQUIRED COMPONENTS
    Core Gui Widgets Network Xml Sql PrintSupport Multimedia Charts Qml)
find_package(Qt6 QUIET COMPONENTS LinguistTools)
find_package(OpenMP REQUIRED COMPONENTS CXX)

qt_standard_project_setup()

# Source layout: src/skytechx/ (*.cpp), include/skytechx/ (*.h), ui/ (Qt Designer forms),
# plus files directly in src/ and include/ (added below).
# Bundled libraries keep their own folders. Every folder has its own
# CMakeLists.txt; src/skytechx/ defines the skytechx_nova target and the others add
# their files to it, so src/skytechx must come first.
add_subdirectory(src/skytechx)
add_subdirectory(include/skytechx)

# Sources in src/ outside src/skytechx/. They are listed by hand: add every new
# .cpp file here. Headers are found through the include directories below.
set(SKYTECH_TOP_SOURCES
    ${PROJECT_SOURCE_DIR}/src/AppConfig.cpp
    ${PROJECT_SOURCE_DIR}/src/Alpaca/ASCOMAlpaca.cpp
    ${PROJECT_SOURCE_DIR}/src/Alpaca/AlpacaServer.cpp
    ${PROJECT_SOURCE_DIR}/src/Alpaca/AlpacaDevice.cpp
    ${PROJECT_SOURCE_DIR}/src/Alpaca/AlpacaController.cpp
    ${PROJECT_SOURCE_DIR}/src/Alpaca/AlpacaTelescopeController.cpp
    ${PROJECT_SOURCE_DIR}/src/Global.cpp
)
target_sources(skytechx_nova PRIVATE
    ${SKYTECH_TOP_SOURCES}
    # Headers with Q_OBJECT must be listed: AUTOMOC does not find them through
    # the include directories when they are not next to their .cpp file.
    ${PROJECT_SOURCE_DIR}/include/Alpaca/ASCOMAlpaca.h
    ${PROJECT_SOURCE_DIR}/include/Alpaca/AlpacaDevice.h
    ${PROJECT_SOURCE_DIR}/include/Alpaca/AlpacaServer.h
    ${PROJECT_SOURCE_DIR}/include/Alpaca/AlpacaTelescopeController.h
    ${PROJECT_SOURCE_DIR}/include/Alpaca/AlpacaController.h
)
target_include_directories(skytechx_nova PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

add_subdirectory(ui)
add_subdirectory(core)
add_subdirectory(de404)
add_subdirectory(earthtools)
add_subdirectory(libsgp4)
add_subdirectory(vsop87)
add_subdirectory(elp2000)
add_subdirectory(jpl)
add_subdirectory(hips)

# Plugins (option SKYTECH_BUILD_PLUGINS)
add_subdirectory(plugins)
