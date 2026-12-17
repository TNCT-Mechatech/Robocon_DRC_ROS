#include <rclcpp/rclcpp.hpp>
#include <memory>

#include "Node/joy_controller.hpp"

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto controller = std::make_shared<JoyController>("inject");
    rclcpp::spin(controller);
    rclcpp::shutdown();
    return 0;
}