#ifndef JOY_RECEIVER_HPP_
#define JOY_RECEIVER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>

#include <memory>
#include <functional>
#include <string>

class JoyReceiver : public rclcpp::Node
{
public:
    // prefix に "inject" を渡すと "/inject/joy" を購読する
    explicit JoyReceiver(const std::string & prefix) : Node("joy_receiver")
    {
        // config/params.yaml の timeout_sec を読む（書いていなければ 0.5 秒）
        timeout_sec_ = this->declare_parameter("timeout_sec", 0.5);

        joy_sub_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "/" + prefix + "/joy",
            10,
            std::bind(
                &JoyReceiver::joy_callback,
                this,
                std::placeholders::_1
            )
        );
    }

    // 最新のJoyデータを取得
    sensor_msgs::msg::Joy get_joy() const {
        return joy_data_;
    }

    // タイムアウトしていたら true を返す
    bool is_timeout() const
    {
        if (!received_) {
            return true;  // まだ一度も届いていない
        }
        return (this->now() - last_time_).seconds() > timeout_sec_;
    }


private:
    void joy_callback(
        const sensor_msgs::msg::Joy::SharedPtr msg
    )
    {
        RCLCPP_INFO(this->get_logger(), "Joy received!");

        joy_data_ = *msg;
        last_time_ = this->now();
        received_ = true;
    }
    
    // Subscription
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;
    // 最新のJoyデータを保存
    sensor_msgs::msg::Joy joy_data_;

    rclcpp::Time last_time_;   // 最後に届いた時刻
    bool received_ = false;    // 一度でも届いたか
    double timeout_sec_;       // タイムアウトまでの秒数（YAML で設定）
};

#endif