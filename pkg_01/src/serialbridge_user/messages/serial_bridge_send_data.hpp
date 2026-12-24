#ifndef SERIAL_BRIDGE_SEND_DATA_HPP_
#define SERIAL_BRIDGE_SEND_DATA_HPP_

#include <Message.hpp>

struct SendData01
{
    double wheel_0;
    double wheel_1;
    double wheel_3;
    double wheel_4;
};

struct SendData02
{
    double Data01;
    double Data02;
    double Data03;
};

struct SendData03
{
    double Data01;
    double Data02;
    double Data03;
};

using SendData01Message = sb::Message<SendData01>;
using SendData02Message = sb::Message<SendData02>;
using SendData03Message = sb::Message<SendData03>;

#endif
