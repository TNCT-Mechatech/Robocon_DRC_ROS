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

    
    // 台形加速に基づいて速度を計算する関数
    float updateVel(float target_vel, float dt) {
        float vel_diff = target_vel - current_vel_;  // 目標速度との差

        // 加速または減速を計算
        if (vel_diff > 0) {
            // 加速フェーズ
            current_vel_ += max_acc_ * dt;
            if (current_vel_ > target_vel) {
                current_vel_ = target_vel;  // 目標速度を超えないように補正
            }
        } else if (vel_diff < 0) {
        // 減速フェーズ
            current_vel_ -= max_dec_ * dt;
            if (current_vel_ < target_vel) {
                current_vel_ = target_vel;  // 目標速度を下回らないように補正
            }
        }
        // 現在の速度を返す
        return current_vel_;
    }
private:
    
    double max_acc_;
    double max_dec_;
    double current_vel_;
};

#endif // TRAPEZOIDAL_ACC_HPP
