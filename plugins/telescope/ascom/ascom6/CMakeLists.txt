# ASCOM 6 telescope plugin - requires the Qt ActiveQt (AxContainer) module
find_package(Qt6 REQUIRED COMPONENTS AxContainer)

qt_add_plugin(ascom6_plugin SHARED ascom6.cpp ascom6.h ${PROJECT_SOURCE_DIR}/include/skytechx/cteleplugininterface.h)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(_ascom_name ascom6_x64)
else()
    set(_ascom_name ascom6)
endif()

set_target_properties(ascom6_plugin PROPERTIES
    OUTPUT_NAME ${_ascom_name}
    DEBUG_POSTFIX d
    AUTOMOC ON)

target_include_directories(ascom6_plugin PRIVATE ${PROJECT_SOURCE_DIR}/include/skytechx)
target_link_libraries(ascom6_plugin PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::AxContainer)
