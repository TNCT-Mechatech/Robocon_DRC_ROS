#ifndef FORWARD_KINEMATICS_HPP_
#define FORWARD_KINEMATICS_HPP_

#include <rclcpp/rclcpp.hpp>

#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

#include "types.hpp"

class ForwardKinematics
{
public:
    explicit ForwardKinematics(rclcpp::Node& node)
    {
        if (!node.has_parameter("omni_4wheel.wheel_radius")) {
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
        }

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

        constexpr double DEG_TO_RAD = M_PI / 180.0;

        for (std::size_t i = 0; i < 4; ++i)
        {
            wheel_theta_angles_[i] = wheel_theta_angles[i] * DEG_TO_RAD;
            wheel_beta_angles_[i] = wheel_beta_angles[i] * DEG_TO_RAD;
            wheel_directions_[i] = static_cast<int>(wheel_directions[i]);
        }
    }

    target_velocity calculate(const omni_wheel_velocity& wheel_vel) const
    {
        const std::array<double, 4> wheel_speeds = {
            wheel_vel.wheel_1,
            wheel_vel.wheel_2,
            wheel_vel.wheel_3,
            wheel_vel.wheel_4
        };

        double vx_sum = 0.0;
        double vy_sum = 0.0;
        double w_sum  = 0.0;

        for (std::size_t i = 0; i < 4; ++i)
        {
            const double theta_angle = wheel_theta_angles_[i];
            const double beta_angle  = wheel_beta_angles_[i];

            const double tangential_velocity =
                -1.0 * wheel_directions_[i] * wheel_speeds[i] * wheel_radius_;

            vx_sum += std::cos(theta_angle) * tangential_velocity;
            vy_sum += std::sin(theta_angle) * tangential_velocity;

            const double sin_diff = std::sin(theta_angle - beta_angle);
            if (std::abs(sin_diff) > 1e-6) {
                w_sum += tangential_velocity / (distance_from_center_ * sin_diff);
            }
        }

        return {
            vx_sum / 2.0,
            vy_sum / 2.0,
            w_sum / 4.0
        };
    }

private:
    double wheel_radius_;
    double distance_from_center_;
    std::array<double, 4> wheel_theta_angles_{};
    std::array<double, 4> wheel_beta_angles_{};
    std::array<int, 4> wheel_directions_{};
};

#endif
