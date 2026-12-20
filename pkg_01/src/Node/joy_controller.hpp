
#ifndef JOY_CONTROLLER_HPP_
#define JOY_CONTROLLER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>

#include <string>
#include <chrono>
#include <functional>

#include "controller/joy_receiver.hpp"
#include "controller/joy_processor.hpp"

class JoyController : public rclcpp::Node
{
public:
    explicit JoyController(const std::string& prefix)
    : Node("joy_controller"),
      joy_receive(*this, prefix),
      processor(*this)
    {
        // Publisher
        publisher = this->create_publisher<sensor_msgs::msg::Joy>(
            "/" + prefix + "/joy_processed", 10
        );

        // /inject/joy_processed 
        //  ➤ injectの加工後コントローラ値

        // Timer
        timer = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&JoyController::timer_callback, this)
        );
    }

private:
    void timer_callback()
    {
        if (joy_receive.is_timeout())
        {
            RCLCPP_WARN_THROTTLE(
                this->get_logger(), *this->get_clock(), 5000,
                "Joy Receiver Timeout! Publishing zero input."
            );
            publisher->publish(processor.zero());
            return;
        }

        sensor_msgs::msg::Joy input = joy_receive.get_joy();
        sensor_msgs::msg::Joy output = processor.process(input);

        publisher->publish(output);
    }

    JoyReceiver joy_receive;
    JoyProcessor processor;

    rclcpp::Publisher<sensor_msgs::msg::Joy>::SharedPtr publisher;
    rclcpp::TimerBase::SharedPtr timer;
};

#endif
