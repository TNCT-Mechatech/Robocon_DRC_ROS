#include <rclcpp/rclcpp.hpp>

#include <memory>

#include "Node/joy_controller.hpp"
#include "Node/omni_controller.hpp"
#include "Node/omni_checker.hpp"

// ここからSerialBridge送信用の仮コード
// 多分動くが未テストであるため保留
//
// #include "serialbridge_user/serial_bridge.hpp"
// #define SERIAL_PATH_01 "/dev/serial/by-path/platform-fd500000.pcie-pci-0000:01:00.0-usb-0:1.3:1.0"
// using namespace std::chrono_literals;
// class SendSerialBridge : public rclcpp::Node
// {
// public:
//     explicit SendSerialBridge(const char* port)
//         : Node("send_serial_bridge"),
//           serial_(port)
//     {
//         timer_ = this->create_wall_timer(
//             100ms,
//             std::bind(&SendSerialBridge::send_data, this)
//         );
//     }
// private:
//     void send_data()
//     {
//         serial_.send_01();
//         serial_.send_02();
//         serial_.send_03();
//         RCLCPP_INFO(
//             this->get_logger(),
//             "SerialBridge: Messages sent"
//         );
//     }
//     SerialBridgeUser serial_;
//     rclcpp::TimerBase::SharedPtr timer_;
// };
// int main(int argc, char * argv[])
// {
//     rclcpp::init(argc, argv);
//     auto node = std::make_shared<SendSerialBridge>("/dev/ttyUSB0");
//     rclcpp::spin(node);
//     rclcpp::shutdown();
//     return 0;
// }



int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto joy_controller = std::make_shared<JoyController>("inject");
    auto omni_controller = std::make_shared<OmniControllerNode>("inject");
    auto omni_checker = std::make_shared<OmniChecker>();

    rclcpp::executors::SingleThreadedExecutor executor;
    executor.add_node(joy_controller);
    executor.add_node(omni_controller);
    executor.add_node(omni_checker);
    executor.spin();

    rclcpp::shutdown();
    return 0;
}

