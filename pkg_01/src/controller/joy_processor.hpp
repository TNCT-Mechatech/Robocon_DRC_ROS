#ifndef JOY_PROCESSOR_HPP_
#define JOY_PROCESSOR_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>

#include <vector>
#include <cmath>
#include <stdexcept>
#include <functional>
#include <cstddef>
#include <memory>
#include <chrono>

#include "joy_receiver.hpp"

class JoyProcessor
{
public:
    explicit JoyProcessor(rclcpp::Node& node)
    {
        max_limits = node.declare_parameter<std::vector<double>>("axis.max_limits", {});
        min_limits = node.declare_parameter<std::vector<double>>("axis.min_limits", {});

        if (max_limits.size() != min_limits.size())
            throw std::runtime_error("Limit size mismatch");
    }

    sensor_msgs::msg::Joy process(
        const sensor_msgs::msg::Joy& input) const
    {
        if (input.axes.size() != max_limits.size())
            throw std::runtime_error("Axis size mismatch");

        sensor_msgs::msg::Joy output = input;

        for (size_t i = 0; i < input.axes.size(); i++)
        {
            double value = input.axes[i];

            if (std::abs(value) < min_limits[i])
                value = 0.0;
            if (value > max_limits[i])
                value = max_limits[i];
            else if (value < -max_limits[i])
                value = -max_limits[i];

            output.axes[i] = static_cast<float>(value);
        }

        return output;
    }


    // 通信タイムアウト時に送るニュートラル入力を生成
    sensor_msgs::msg::Joy zero() const
    {
        sensor_msgs::msg::Joy output;
        output.axes.assign(max_limits.size(), 0.0f);
        return output;
    }

private:
    std::vector<double> max_limits;
    std::vector<double> min_limits;

    
};

// テスト用ノード（実践にしか使わず、静的モジュールに）
class JoyProcessorNode : public rclcpp::Node
{
public:
    JoyProcessorNode(std::shared_ptr<JoyReceiver> node_joy_receive)
        : Node("joy_processor"),
        joy_receive(node_joy_receive),
        processor(*this)
    {
        timer = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&JoyProcessorNode::timer_callback, this)
        );
    }
    sensor_msgs::msg::Joy GetInput() {return joy_data;}
    sensor_msgs::msg::Joy GetOutput() {return output;}

private:
    void timer_callback()
    {
        if (joy_receive->is_timeout())
        {
            RCLCPP_WARN(
                this->get_logger(),
                "Joy Receiver Timeout!"
            );
            return;
        }
        joy_data = joy_receive->get_joy();

        output = processor.process(joy_data);
    }
    std::shared_ptr<JoyReceiver> joy_receive;
    JoyProcessor processor;

    rclcpp::TimerBase::SharedPtr timer;

    sensor_msgs::msg::Joy joy_data;
    sensor_msgs::msg::Joy output;
};

#endif
