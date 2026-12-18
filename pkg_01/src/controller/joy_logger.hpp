#ifndef JOY_LOGGER_HPP_
#define JOY_LOGGER_HPP_

// 使わないヘッダ

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>

#include <functional>
#include <chrono>
#include <memory>
#include <cstddef>

#include "joy_processor.hpp"

class JoyLogger : public rclcpp::Node
{
public:
    JoyLogger(std::shared_ptr<JoyProcessorNode> node_joy_processor, int flg_)
        : Node("node_test_01"),
          joy_processor(node_joy_processor)
    {
        flg = flg_;
        timer = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&JoyLogger::timer_callback, this)
        );
    }

    void get_joy()
    {
        input_data = joy_processor->GetInput();
        output_data = joy_processor->GetOutput();
    }

    void logger_joy()
    {
        if(flg == 0 || flg == 2){
            // 加工前のAxis
            RCLCPP_INFO(this->get_logger(), "===== Before Processing =====");

            for (std::size_t i = 0; i < input_data.axes.size(); i++)
            {
                RCLCPP_INFO(
                    this->get_logger(),
                    "Axis[%zu]: %.3f",
                    i,
                    input_data.axes[i]
                );
            }

            // 加工後のAxis
            RCLCPP_INFO(this->get_logger(), "===== After Processing =====");

            for (std::size_t i = 0; i < output_data.axes.size(); i++)
            {
                RCLCPP_INFO(
                    this->get_logger(),
                    "Axis[%zu]: %.3f",
                    i,
                    output_data.axes[i]
                );
            }
        }
        if(flg == 1 || flg == 2){
            // Button
            RCLCPP_INFO(this->get_logger(), "===== Button =====");

            for (std::size_t i = 0; i < input_data.buttons.size(); i++)
            {
                RCLCPP_INFO(
                    this->get_logger(),
                    "Button[%zu]: %d",
                    i,
                    input_data.buttons[i]
                );
            }
        }
    }

private:
    void timer_callback()
    {
        get_joy();
        logger_joy();
    }

    std::shared_ptr<JoyProcessorNode> joy_processor;
    int flg;

    rclcpp::TimerBase::SharedPtr timer;

    sensor_msgs::msg::Joy input_data;
    sensor_msgs::msg::Joy output_data;
};

#endif