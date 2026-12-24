#include <rclcpp/rclcpp.hpp>

#include <memory>

#include "Node/joy_controller.hpp"
#include "Node/omni_controller.hpp"
#include "Node/omni_checker.hpp"
#include "serialbridge_user/serial_bridge.hpp"

// ここからSerialBridge送信用の仮コード
// 多分動くが未テストであるため保留

#define SERIAL_PATH_01 "/dev/serial/by-path/platform-fd500000.pcie-pci-0000:01:00.0-usb-0:1.3:1.2"
#define SERIAL_PATH_02 "/dev/serial/by-path/platform-fd500000.pcie-pci-0000:01:00.0-usb-0:1.4:1.2"
#define SERIAL_PATH_03 "/dev/serial/by-path/platform-fd500000.pcie-pci-0000:01:00.0-usb-0:1.1:1.2"
#define SERIAL_PATH_04 "/dev/serial/by-path/platform-fd500000.pcie-pci-0000:01:00.0-usb-0:1.2:1.2"

using namespace std::chrono_literals;

class SendSerialBridge : public rclcpp::Node
{
public:
    explicit SendSerialBridge(const char* port)
        : Node("send_serial_bridge"),
          serial_(port)
    {
        timer_ = this->create_wall_timer(
            100ms,
            std::bind(&SendSerialBridge::send_data, this)
        );
    }
private:
    void send_data()
    {
        SendData01 data{
            1.0,
            2.0,
            3.0,
            4.0
        };
        serial_.send_01(data);
        RCLCPP_INFO(
            this->get_logger(),
            "SerialBridge: Messages sent"
        );
    }
    SerialBridgeUser serial_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<SendSerialBridge>(SERIAL_PATH_01); // ポート名指定
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}



// int main(int argc, char * argv[])
// {
//     rclcpp::init(argc, argv);

//     auto joy_controller = std::make_shared<JoyController>("inject");
//     auto omni_controller = std::make_shared<OmniControllerNode>("inject");
//     auto omni_checker = std::make_shared<OmniChecker>();

//     rclcpp::executors::SingleThreadedExecutor executor;
//     executor.add_node(joy_controller);
//     executor.add_node(omni_controller);
//     executor.add_node(omni_checker);
//     executor.spin();

//     rclcpp::shutdown();
//     return 0;
// }

