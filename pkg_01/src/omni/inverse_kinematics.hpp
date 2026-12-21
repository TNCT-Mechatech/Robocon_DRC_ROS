#ifndef INVERSE_KINEMATICS_HPP_
#define INVERSE_KINEMATICS_HPP_

#include <rclcpp/rclcpp.hpp>

#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

#include "types.hpp"


class InverseKinematics
{
public:
    explicit InverseKinematics(rclcpp::Node& node)
    {
        // ホイール情報
        node.declare_parameter("omni_4wheel.wheel_radius", 0.050);
        node.declare_parameter("omni_4wheel.distance_from_center", 0.250);
        node.declare_parameter(
            "omni_4wheel.wheel_angles_theta_deg",
            std::vector<double>{135.0, 225.0, 315.0, 45.0}
        );
        node.declare_parameter(
            "omni_4wheel.wheel_angles_beta_deg",
            std::vector<double>{45.0, 135.0, 225.0, 315.0}
        );
        node.declare_parameter(
            "omni_4wheel.wheel_directions",
            std::vector<int64_t>{1, 1, 1, 1}
        );

        wheel_radius_ =
            node.get_parameter("omni_4wheel.wheel_radius").as_double();
        distance_from_center_ =
            node.get_parameter("omni_4wheel.distance_from_center").as_double();
        const auto wheel_theta_angles = 
            node.get_parameter("omni_4wheel.wheel_angles_theta_deg").as_double_array();
        const auto wheel_beta_angles =
            node.get_parameter("omni_4wheel.wheel_angles_beta_deg").as_double_array();
        const auto wheel_directions =
            node.get_parameter("omni_4wheel.wheel_directions").as_integer_array();

        // 度数法から弧度法へ変換
        constexpr double DEG_TO_RAD = M_PI / 180.0;

        for (std::size_t i = 0; i < 4; ++i)
        {
            wheel_theta_angles_[i] = wheel_theta_angles[i] * DEG_TO_RAD;
            wheel_beta_angles_[i] = wheel_beta_angles[i] * DEG_TO_RAD;
            wheel_directions_[i] = static_cast<int>(wheel_directions[i]);
        }
    }

    omni_wheel_velocity calculate(const target_velocity& target) const
    {
        return {
            calculate_wheel_speed(0, target),
            calculate_wheel_speed(1, target),
            calculate_wheel_speed(2, target),
            calculate_wheel_speed(3, target)
        };
    }

private:
    double calculate_wheel_speed(
        std::size_t index,
        const target_velocity& target
    ) const
    {
        const double theta_angle = wheel_theta_angles_[index];
        const double beta_angle = wheel_beta_angles_[index];
        const double tangential_velocity =
            std::cos(theta_angle) * target.x
            + std::sin(theta_angle) * target.y
            + distance_from_center_ * std::sin(theta_angle - beta_angle) * target.w;

        return -1 * wheel_directions_[index] * tangential_velocity / wheel_radius_;
    }

    double wheel_radius_;
    double distance_from_center_;
    std::array<double, 4> wheel_theta_angles_{};
    std::array<double, 4> wheel_beta_angles_{};
    std::array<int, 4> wheel_directions_{};
};

#endif
