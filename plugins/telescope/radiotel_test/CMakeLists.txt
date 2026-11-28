# Radio telescope test tool - requires the Qt SerialPort module
find_package(Qt6 REQUIRED COMPONENTS SerialPort)

qt_add_executable(radiotel_test main.cpp cradiotel.cpp cradiotel.h)
set_target_properties(radiotel_test PROPERTIES AUTOMOC ON)
target_link_libraries(radiotel_test PRIVATE Qt6::Core Qt6::SerialPort)
