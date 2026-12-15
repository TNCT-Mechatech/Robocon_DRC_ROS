#include <rclcpp/rclcpp.hpp>
#include "controller/joy_receiver.hpp"
#include "controller/joy_logger.hpp"

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);

    auto node_joy_receive = std::make_shared<JoyReceiver>("inject");
    auto node = std::make_shared<JoyLogger>(node_joy_receive);

    rclcpp::executors::SingleThreadedExecutor executor;

    executor.add_node(node);
    executor.add_node(node_joy_receive);
    executor.spin();

    rclcpp::shutdown();
    return 0;
}