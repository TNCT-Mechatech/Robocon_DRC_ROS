cmake_minimum_required(VERSION 3.8)
project(pkg_01)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)

add_executable(tester
    src/main.cpp
)

# ヘッダファイルのパス指定（SerialBridgeのヘッダがある場所も必要に応じて追加）
target_include_directories(tester PRIVATE
    src
    ${CMAKE_CURRENT_SOURCE_DIR}/SerialBridge/include
)

ament_target_dependencies(tester
    rclcpp
    sensor_msgs
)

# add_executable の後に記述し、ターゲット名を tester にする
target_link_libraries(tester
    ${CMAKE_CURRENT_SOURCE_DIR}/SerialBridge/bin/libSerialBridge.a
)

install(TARGETS
    tester
    DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
    config
    DESTINATION share/${PROJECT_NAME}
)

ament_package()
