#ifndef JOY_LOGGER_HPP_
#define JOY_LOGGER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>
#include <functional>
#include <chrono>
#include "joy_receiver.hpp"

class JoyLogger : public rclcpp::Node
{
public:
    JoyLogger(std::shared_ptr<JoyReceiver> node_joy_receive)
        : Node("node_test_01"),
        joy_receive(node_joy_receive)
    {
        timer = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&JoyLogger::timer_callback, this)
        );
    }
    void get_joy()
    {
        joy_data = joy_receive->get_joy();
    }
    void logger_joy()
    {

        // Axisの出力
        for (size_t i = 0; i < joy_data.axes.size(); i++)
        {
            RCLCPP_INFO(
                this->get_logger(),
                "Axis[%zu]: %.3f",
                i,
                joy_data.axes[i]
            );
        }

        // Buttonの出力
        for (size_t i = 0; i < joy_data.buttons.size(); i++)
        {
            RCLCPP_INFO(
                this->get_logger(),
                "Button[%zu]: %d",
                i,
                joy_data.buttons[i]
            );
        }
    }
    
private:
    void timer_callback()
    {
        get_joy();

        if (joy_receive->is_timeout())
        {
            RCLCPP_WARN(
                this->get_logger(),
                "Joy Receiver Timeout!"
            );
            return;
        }

        logger_joy();
    }
    std::shared_ptr<JoyReceiver> joy_receive;
    rclcpp::TimerBase::SharedPtr timer;
    sensor_msgs::msg::Joy joy_data;
};

#endif