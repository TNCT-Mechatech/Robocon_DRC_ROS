#ifndef TRAPEZOIDAL_ACC_HPP
#define TRAPEZOIDAL_ACC_HPP

#include <algorithm>
#include <string>

#include <rclcpp/rclcpp.hpp>

// 1軸分の速度に台形加速を適用するクラス
class TrapezoidalAcc {
public:
    // axis は YAML の設定に合わせて "x", "y", "w" を指定
    TrapezoidalAcc(rclcpp::Node& node, const std::string& axis)
        : max_acc_(read_parameter(node, "max_acceleration." + axis)),
          max_dec_(read_parameter(node, "max_deceleration." + axis)),
          current_vel_(0.0) {}

    // dt: ステップ時間 [s]、target_vel: 目標速度
    double updateVel(double target_vel, double dt) {
        if (dt <= 0.0) {
            return current_vel_;
        }

        const double difference = target_vel - current_vel_;
        if (difference > 0.0) {
            current_vel_ += std::min(difference, max_acc_ * dt);
        } else if (difference < 0.0) {
            current_vel_ -= std::min(-difference, max_dec_ * dt);
        }

        return current_vel_;
    }

private:
    static double read_parameter(rclcpp::Node& node, const std::string& name) {
        node.declare_parameter(name, 1.0);
        return node.get_parameter(name).as_double();
    }

    double max_acc_;
    double max_dec_;
    double current_vel_;
};

#endif // TRAPEZOIDAL_ACC_HPP
