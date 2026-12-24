#ifndef SERIAL_BRIDGE_USER_HPP_
#define SERIAL_BRIDGE_USER_HPP_

#include <LinuxHardwareSerial.hpp>
#include <SerialBridge.hpp>

#include "messages/serial_bridge_send_data.hpp"

class SerialBridgeUser
{
private:
    LinuxHardwareSerial dev_;
    SerialBridge serial_;

    // 送信メッセージを追加する
    SendData01Message message_01_;
    SendData02Message message_02_;
    SendData03Message message_03_;

public:
    explicit SerialBridgeUser(const char* port)
        : dev_(port, B230400),
          serial_(&dev_)
    {
        // メッセージをフレーム登録する
        serial_.add_frame(0, &message_01_);
        serial_.add_frame(1, &message_02_);
        serial_.add_frame(2, &message_03_);
    }

    // データ送信
    void send_01(const SendData01& data)
    {
        message_01_.data = data;
        serial_.write(0);
    }
    void send_02(const SendData01& data) 
    {
        message_02_.data = data;
        serial_.write(1);
    }
    void send_03(const SendData01& data) 
    {
        message_03_.data = data;
        serial_.write(1);
    }
};

#endif