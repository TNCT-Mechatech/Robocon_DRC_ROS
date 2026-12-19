#ifndef OMNI_CONTROLLER_HPP_
#define OMNI_CONTROLLER_HPP_

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>

#include <functional>
#include <chrono>
#include <memory>

#include "omni/joy_to_velocity.hpp"
#include "omni/inverse_kinematics.hpp"
#include "omni/trapezoidal_acc.hpp"
#include "omni/types.hpp"

class OmniControllerNode : public rclcpp::Node
{
public:
    OmniControllerNode()
        : Node("omni_controller"),  // YAMLのトップ階層と一致させる
          joy_to_vel_(*this),
          acc_x_(*this, "x"),
          acc_y_(*this, "y"),
          acc_w_(*this, "w"),
          ik_(*this)
    {
        // パブリッシャー（4輪の目標角速度 [rad/s]）
        wheel_vel_pub_ = 
            this->create_publisher<std_msgs::msg::Float64MultiArray>(
                "target_wheel_velocities", 10);

        // サブスクライバー（Joy入力を受信）
        joy_sub_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "/inject/joy_processed", 10,
            std::bind(
                &OmniControllerNode::joy_callback, 
                this, 
                std::placeholders::_1));

        last_update_ = std::chrono::steady_clock::now();
        update_timer_ = this->create_wall_timer(
            std::chrono::milliseconds(20),
            std::bind(&OmniControllerNode::update, this));
    }

private:
    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
    {
        // Joy入力から機体の目標速度を更新
        target_velocity_ = joy_to_vel_.convert(*msg);
    }

    void update()
    {
        const auto now = std::chrono::steady_clock::now();
        const double dt = std::chrono::duration<double>(now - last_update_).count();
        last_update_ = now;

        // 機体速度に台形加速を適用
        const target_velocity limited_target{
            acc_x_.updateVel(target_velocity_.x, dt),
            acc_y_.updateVel(target_velocity_.y, dt),
            acc_w_.updateVel(target_velocity_.w, dt)
        };

        // 加速制限後の機体速度を逆運動学でホイール角速度へ変換
        const omni_wheel_velocity wheel_vel = ik_.calculate(limited_target);

        std_msgs::msg::Float64MultiArray out_msg;
        out_msg.data = {
            wheel_vel.wheel_1,
            wheel_vel.wheel_2,
            wheel_vel.wheel_3,
            wheel_vel.wheel_4
        };

        wheel_vel_pub_->publish(out_msg);
    }

    JoyToVelocity joy_to_vel_;
    TrapezoidalAcc acc_x_;
    TrapezoidalAcc acc_y_;
    TrapezoidalAcc acc_w_;
    InverseKinematics ik_;
    target_velocity target_velocity_{};
    std::chrono::steady_clock::time_point last_update_;

    rclcpp::Publisher<std_msgs::msg::Float64MultiArray>::SharedPtr wheel_vel_pub_;
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;
    rclcpp::TimerBase::SharedPtr update_timer_;
};

#endif
