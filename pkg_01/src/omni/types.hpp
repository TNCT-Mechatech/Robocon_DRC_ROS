#ifndef TYPES_HPP_
#define TYPES_HPP_

struct target_velocity
{
    double x;  // X方向速度 [m/s]
    double y;  // Y方向速度 [m/s]
    double w;  // 旋回角速度 [rad/s]
};

// 各ホイールの目標角速度(+/-)[rad/s]
struct omni_wheel_velocity
{
    double wheel_1;  // [rad/s]
    double wheel_2;  // [rad/s]
    double wheel_3;  // [rad/s]
    double wheel_4;  // [rad/s]
};

#endif