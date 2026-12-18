
#ifndef JOY_RECEIVER_HPP_
#define JOY_RECEIVER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>

#include <functional>
#include <string>

class JoyReceiver
{
public:
    // prefix に "inject" を渡すと "/inject/joy" を購読する
    explicit JoyReceiver(
        rclcpp::Node& node,
        const std::string& prefix
    )
        : node_(node)
    {
        timeout_sec_ = node_.declare_parameter("timeout_sec", 0.5);
        RCLCPP_INFO(
            node_.get_logger(),
            "timeout_sec: %.2f",
            timeout_sec_
        );

        // Subscription
        joy_sub_ = node_.create_subscription<sensor_msgs::msg::Joy>(
            "/" + prefix + "/joy", 10,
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

    // タイムアウトしていたら true を返す
    bool is_timeout() const
    {
        if (!received_) return true;
        return (node_.now() - last_time_).seconds() > timeout_sec_;
    }

private:
    void joy_callback(
        const sensor_msgs::msg::Joy::SharedPtr msg
    )
    {
        joy_data_ = *msg;
        last_time_ = node_.now();
        received_ = true;
    }

    rclcpp::Node& node_;
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;
    sensor_msgs::msg::Joy joy_data_;
    rclcpp::Time last_time_;

    bool received_ = false;

    double timeout_sec_;
};

#endif
