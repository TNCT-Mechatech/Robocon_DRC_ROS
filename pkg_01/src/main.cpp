#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>
#include <sensor_msgs/msg/joy.hpp>
#include <functional>
#include <chrono>
#include "joy_receiver.hpp"

using namespace std::chrono_literals;

class MyNode : public rclcpp::Node
{
public:
    MyNode(std::shared_ptr<JoyReceiver> node_joy_receive)
        : Node("node_test_01"),
        joy_receive(node_joy_receive)
    {
        timer = this->create_wall_timer(
            100ms,
            std::bind(&MyNode::timer_callback, this)
        );
    }
    void get_joy()
    {
        joy_data = joy_receive->get_joy();
    }
    void logger_joy()
    {
        // Axisの出力
        for (size_t i = 0; i < joy_data.axes.size(); i++)
        {
            RCLCPP_INFO(
                this->get_logger(),
                "Axis[%zu]: %.3f",
                i,
                joy_data.axes[i]
            );
        }

        // Buttonの出力
        for (size_t i = 0; i < joy_data.buttons.size(); i++)
        {
            RCLCPP_INFO(
                this->get_logger(),
                "Button[%zu]: %d",
                i,
                joy_data.buttons[i]
            );
        }
    }
    
private:
    void timer_callback()
    {
        get_joy();
        logger_joy();
    }
    std::shared_ptr<JoyReceiver> joy_receive;
    rclcpp::TimerBase::SharedPtr timer;
    sensor_msgs::msg::Joy joy_data;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);

    auto node_joy_receive = std::make_shared<JoyReceiver>();
    auto node = std::make_shared<MyNode>(node_joy_receive);

    rclcpp::executors::SingleThreadedExecutor executor;

    executor.add_node(node);
    executor.add_node(node_joy_receive);
    executor.spin();

    rclcpp::shutdown();
    return 0;
}