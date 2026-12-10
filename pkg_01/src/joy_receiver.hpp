#ifndef JOY_RECEIVER_HPP_
#define JOY_RECEIVER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>

#include <memory>
#include <functional>

class JoyReceiver : public rclcpp::Node
{
public:
    JoyReceiver() : Node("joy_receiver")
    {
        joy_sub_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "/inject/joy",
            10,
            std::bind(
                &JoyReceiver::joy_callback,
                this,
                std::placeholders::_1
            )
        );
    }

    // 最新のJoyデータを取得
    sensor_msgs::msg::Joy get_joy() const
    {
        return joy_data_;
    }

private:
    void joy_callback(
        const sensor_msgs::msg::Joy::SharedPtr msg
    )
    {
        joy_data_ = *msg;
    }
    // Subscription
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;

    // 最新のJoyデータを保存
    sensor_msgs::msg::Joy joy_data_;
};

#endif