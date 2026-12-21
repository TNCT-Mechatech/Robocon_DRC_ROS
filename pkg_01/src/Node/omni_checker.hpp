#ifndef OMNI_CHECKER_HPP_
#define OMNI_CHECKER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>

#include <array>
#include <functional>
#include <sstream>
#include <string>

#include "omni/forward_kinematics.hpp"
#include "omni/types.hpp"

class OmniChecker : public rclcpp::Node
{
public:
    OmniChecker()
    : Node("omni_checker"),
      fk_(*this)
    {
        joy_sub_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "/inject/joy_processed", 10,
            std::bind(&OmniChecker::joy_callback, this, std::placeholders::_1));
        wheel_vel_sub_ = this->create_subscription<std_msgs::msg::Float64MultiArray>(
            "/target_wheel_velocities", 10,
            std::bind(&OmniChecker::omni_callback, this, std::placeholders::_1));
    }

private:
    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
    {
        std::ostringstream axes;
        std::ostringstream buttons;
        axes << '[';
        buttons << '[';
        for (std::size_t i = 0; i < msg->axes.size(); ++i) {
            if (i != 0) axes << ", ";
            axes << msg->axes[i];
        }
        for (std::size_t i = 0; i < msg->buttons.size(); ++i) {
            if (i != 0) buttons << ", ";
            buttons << msg->buttons[i];
        }
        axes << ']';
        buttons << ']';

        RCLCPP_INFO(
            this->get_logger(), "Joy_processed axes: %s, buttons: %s",
            axes.str().c_str(), buttons.str().c_str());
    }

    void omni_callback(const std_msgs::msg::Float64MultiArray::SharedPtr msg)
    {
        if (msg->data.size() < 4) {
            RCLCPP_WARN_THROTTLE(
                this->get_logger(), *this->get_clock(), 1000,
                "Expected 4 wheel velocities, but received %zu", msg->data.size()
            );
            return;
        }

        const omni_wheel_velocity wheel_vel{
            msg->data[0],
            msg->data[1],
            msg->data[2],
            msg->data[3]
        };

        const target_velocity vel = fk_.calculate(wheel_vel);

        RCLCPP_INFO(
            this->get_logger(),
            "Wheel_0: %.3f[rad/s], Wheel_1: %.3f[rad/s], Wheel_2: %.3f[rad/s], Wheel_3: %.3f[rad/s], ",
            wheel_vel.wheel_1, wheel_vel.wheel_2, wheel_vel.wheel_3, wheel_vel.wheel_4
        );
        RCLCPP_INFO(
            this->get_logger(),
            "vx: %.3f [m/s], vy: %.3f [m/s], w: %.3f [rad/s]",
            vel.x, vel.y, vel.w
        );
    }

    ForwardKinematics fk_;
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;
    rclcpp::Subscription<std_msgs::msg::Float64MultiArray>::SharedPtr wheel_vel_sub_;
};

#endif  // OMNI_CHECKER_HPP_
