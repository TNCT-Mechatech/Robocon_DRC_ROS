#include <rclcpp/rclcpp.hpp>

#include <memory>

#include "Node/joy_controller.hpp"
#include "Node/omni_controller.hpp"
#include "Node/omni_checker.hpp"
// #include "Node/send_serial_bridge.hpp"

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    // auto serial_controller = std::make_shared<SendSerialBridge>(SERIAL_PATH_01); // ポート名指定
    auto joy_controller = std::make_shared<JoyController>("inject");
    auto omni_controller = std::make_shared<OmniControllerNode>("inject");
    auto omni_checker = std::make_shared<OmniChecker>();

    rclcpp::executors::SingleThreadedExecutor executor;
    // executor.add_node(serial_controller);
    executor.add_node(joy_controller);
    executor.add_node(omni_controller);
    executor.add_node(omni_checker);
    executor.spin();

    rclcpp::shutdown();
    
    return 0;
}



// int main(int argc, char * argv[])
// {
//     rclcpp::init(argc, argv);

//     

//     rclcpp::executors::SingleThreadedExecutor executor;
//     executor.add_node(joy_controller);
//     executor.add_node(omni_controller);
//     executor.add_node(omni_checker);
//     executor.spin();

//     rclcpp::shutdown();
//     return 0;
// }

