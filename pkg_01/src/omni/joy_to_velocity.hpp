
#ifndef JOY_TO_VELOCITY_HPP_
#define JOY_TO_VELOCITY_HPP_

// JoyProcessed後のコントローラの値とyamlから機体全体の目標速度の決定
// 最大加速度[m/s] * processedコントローラの値[-] = 機体全体の目標速度[m/s]

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>
#include "types.hpp"



class JoyToVelocity
{
public:
    explicit JoyToVelocity(
        rclcpp::Node& node
    )
        : node_(node)
    {
        node_.declare_parameter("max_velocity.x", 1.0);
        node_.declare_parameter("max_velocity.y", 1.0);
        node_.declare_parameter("max_velocity.w", 1.0);

        max_velocity_x_ =
            node_.get_parameter("max_velocity.x").as_double();

        max_velocity_y_ =
            node_.get_parameter("max_velocity.y").as_double();

        max_velocity_w_ =
            node_.get_parameter("max_velocity.w").as_double();
    }

    target_velocity convert(
        const sensor_msgs::msg::Joy& joy
    ) const
    {
        target_velocity target{};

        target.x = joy.axes[0] * max_velocity_x_;
        target.y = joy.axes[1] * max_velocity_y_;
        target.w = joy.axes[2] * max_velocity_w_;

        return target;
    }

private:
    rclcpp::Node& node_;

    double max_velocity_x_;
    double max_velocity_y_;
    double max_velocity_w_;
};

#endif
