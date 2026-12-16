#include <rclcpp/rclcpp.hpp>
#include "controller/joy_receiver.hpp"
#include "controller/joy_logger.hpp"
#include "controller/joy_processor.hpp"

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);

    auto node_joy_receive = std::make_shared<JoyReceiver>("inject");
    auto node_joy_processor = std::make_shared<JoyProcessorNode>(node_joy_receive);
    auto node_joy_logger = std::make_shared<JoyLogger>(node_joy_processor, 0);

    rclcpp::executors::SingleThreadedExecutor executor;

    executor.add_node(node_joy_receive);
    executor.add_node(node_joy_logger);
    executor.add_node(node_joy_processor);

    executor.spin();

    rclcpp::shutdown();
    return 0;
}