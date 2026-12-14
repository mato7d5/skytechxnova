set(plugin_name alpaca_telescope)

qt_add_plugin(${plugin_name} SHARED AlpacaTelescope.cpp AlpacaTelescope.h ${PROJECT_SOURCE_DIR}/include/skytechx/cteleplugininterface.h)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(_ascom_name alpaca_telescope_x64)
else()
    set(_ascom_name alpaca_telescope)
endif()

set_target_properties(${plugin_name} PROPERTIES
    OUTPUT_NAME ${_ascom_name}
    DEBUG_POSTFIX d
    AUTOMOC ON)

target_include_directories(${plugin_name} PRIVATE ${PROJECT_SOURCE_DIR}/include/skytechx)
target_link_libraries(${plugin_name} PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

# The program loads telescope plugins from ./data/plugins/telescope/, so copy the
# built plugin there in the build tree to run the program straight from it.
set(_telescope_plugin_dir ${CMAKE_BINARY_DIR}/data/plugins/telescope)
add_custom_command(TARGET ${plugin_name} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${_telescope_plugin_dir}
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${plugin_name}> ${_telescope_plugin_dir}
    COMMENT "Copying $<TARGET_FILE_NAME:${plugin_name}> into ${_telescope_plugin_dir}")
