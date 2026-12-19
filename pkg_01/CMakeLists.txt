cmake_minimum_required(VERSION 3.8)
project(pkg_01)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(tester
    src/main.cpp
    SerialBridge/src/source/CobsSerial.cpp
    SerialBridge/src/source/Message.cpp
    SerialBridge/src/source/SerialBridge.cpp
    SerialBridge/src/source/LinuxHardwareSerial.cpp
    SerialBridge/src/source/cobs.cpp
)

add_executable(topic_viewer
    src/topic_viewer_main.cpp
)

# SerialBridge のヘッダは src/ に配置されている。
target_include_directories(tester PRIVATE
    src
    ${CMAKE_CURRENT_SOURCE_DIR}/SerialBridge/src
)

ament_target_dependencies(tester
    rclcpp
    sensor_msgs
    std_msgs
)

ament_target_dependencies(topic_viewer
    rclcpp
    sensor_msgs
    std_msgs
)

install(TARGETS
    tester
    topic_viewer
    DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
    config
    DESTINATION share/${PROJECT_NAME}
)

ament_package()
