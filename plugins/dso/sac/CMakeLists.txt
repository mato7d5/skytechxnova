# SAC deep-sky catalogue plugin (loaded from ./data/plugins/dso/)
qt_add_plugin(sac_plugin SHARED sac.cpp sac.h)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(_sac_name sac_x64)
else()
    set(_sac_name sac)
endif()

set_target_properties(sac_plugin PROPERTIES
    OUTPUT_NAME ${_sac_name}
    DEBUG_POSTFIX d
    AUTOMOC ON)

target_include_directories(sac_plugin PRIVATE ${PROJECT_SOURCE_DIR}/include/skytechx)
target_link_libraries(sac_plugin PRIVATE Qt6::Core)
