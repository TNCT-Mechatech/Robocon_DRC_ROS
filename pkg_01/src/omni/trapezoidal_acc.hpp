#ifndef TRAPEZOIDAL_ACC_HPP
#define TRAPEZOIDAL_ACC_HPP

#include <algorithm>
#include <cmath>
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
        if (!valid_update_inputs(target_vel, dt)) {
            return current_vel_;
        }

        if (target_vel == current_vel_) {
            return current_vel_;
        }

        if (reverses_direction(target_vel)) {
            return update_reversing_target(target_vel, dt);
        }

        const bool speeding_up = std::abs(target_vel) > std::abs(current_vel_);
        const double rate_limit = speeding_up ? max_acc_ : max_dec_;
        return move_towards(target_vel, rate_limit * dt);
    }

private:
    bool valid_update_inputs(double target_vel, double dt) const {
        return std::isfinite(dt) && dt > 0.0 &&
               std::isfinite(target_vel) && std::isfinite(current_vel_) &&
               std::isfinite(max_acc_) && max_acc_ >= 0.0 &&
               std::isfinite(max_dec_) && max_dec_ >= 0.0;
    }

    bool reverses_direction(double target_vel) const {
        return (current_vel_ > 0.0 && target_vel < 0.0) ||
               (current_vel_ < 0.0 && target_vel > 0.0);
    }

    double update_reversing_target(double target_vel, double dt) {
        // まず減速してゼロへ進む。減速度が0なら反転できない。
        if (max_dec_ == 0.0) {
            return current_vel_;
        }

        const double time_to_zero = std::abs(current_vel_) / max_dec_;
        if (dt <= time_to_zero) {
            return move_towards(0.0, max_dec_ * dt);
        }

        // ゼロ到達後の残り時間で、反対方向へ加速する。
        const double acceleration_time = dt - time_to_zero;
        current_vel_ = 0.0;
        return move_towards(target_vel, max_acc_ * acceleration_time);
    }

    double move_towards(double target_vel, double max_change) {
        const double difference = target_vel - current_vel_;
        const double change = std::min(std::abs(difference), max_change);
        current_vel_ += std::copysign(change, difference);
        return current_vel_;
    }

    static double read_parameter(rclcpp::Node& node, const std::string& name) {
        node.declare_parameter(name, 1.0);
        return node.get_parameter(name).as_double();
    }

    double max_acc_;
    double max_dec_;
    double current_vel_;
};

#endif // TRAPEZOIDAL_ACC_HPP
