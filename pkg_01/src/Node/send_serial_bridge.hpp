#ifndef SEND_SERIAL_BRIDGE_HPP_
#define SEND_SERIAL_BRIDGE_HPP_

#include "serialbridge_user/serial_bridge.hpp"
#include <std_msgs/msg/float64_multi_array.hpp>

#define SERIAL_PATH_01 "/dev/serial/by-path/platform-fd500000.pcie-pci-0000:01:00.0-usb-0:1.3:1.2"
#define SERIAL_PATH_02 "/dev/serial/by-path/platform-fd500000.pcie-pci-0000:01:00.0-usb-0:1.4:1.2"
#define SERIAL_PATH_03 "/dev/serial/by-path/platform-fd500000.pcie-pci-0000:01:00.0-usb-0:1.1:1.2"
#define SERIAL_PATH_04 "/dev/serial/by-path/platform-fd500000.pcie-pci-0000:01:00.0-usb-0:1.2:1.2"

class SendSerialBridge : public rclcpp::Node
{
public:
    explicit SendSerialBridge(const char* port)
        : Node("send_serial_bridge"),
          serial_(port)
    {
        subscription_ = this->create_subscription<std_msgs::msg::Float64MultiArray>(
            "/target_wheel_velocities", 10,
            std::bind(
                &SendSerialBridge::wheel_velocity_callback,
                this,
                std::placeholders::_1
            )
        );
    }
private:
    void wheel_velocity_callback(
        const std_msgs::msg::Float64MultiArray::SharedPtr msg)
    {
        SendData01 data{
            msg->data[0],
            msg->data[1],
            msg->data[2],
            msg->data[3]
        };
        serial_.send_01(data);
        RCLCPP_DEBUG(
            this->get_logger(),
            "Sent wheel velocities: [%.3f, %.3f, %.3f, %.3f]",
            data.wheel_0, data.wheel_1, data.wheel_3, data.wheel_4
        );
    }
    SerialBridgeUser serial_;
    rclcpp::Subscription<std_msgs::msg::Float64MultiArray>::SharedPtr subscription_;
};

#endif
