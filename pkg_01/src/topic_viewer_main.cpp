#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>

#include <chrono>
#include <functional>
#include <sstream>
#include <vector>

class TopicViewer : public rclcpp::Node
{
public:
    TopicViewer()
        : Node("topic_viewer")
    {
        joy_subscription_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "/inject/joy_processed", 10,
            std::bind(&TopicViewer::joy_callback, this, std::placeholders::_1));

        subscription_ = this->create_subscription<std_msgs::msg::Float64MultiArray>(
            "/target_wheel_velocities", 10,
            std::bind(&TopicViewer::topic_callback, this, std::placeholders::_1));

        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(500),
            std::bind(&TopicViewer::timer_callback, this));

        RCLCPP_INFO(
            get_logger(),
            "Viewing /inject/joy_processed and /target_wheel_velocities");
    }

private:
    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
    {
        axes_ = msg->axes;
        buttons_ = msg->buttons;
        received_joy_ = true;
    }

    void topic_callback(const std_msgs::msg::Float64MultiArray::SharedPtr msg)
    {
        wheel_velocities_ = msg->data;
        received_wheel_velocities_ = true;
    }

    void timer_callback()
    {
        if (received_joy_)
        {
            std::ostringstream axes_values;
            for (std::size_t i = 0; i < axes_.size(); ++i)
            {
                if (i != 0) axes_values << ", ";
                axes_values << axes_[i];
            }

            std::ostringstream button_values;
            for (std::size_t i = 0; i < buttons_.size(); ++i)
            {
                if (i != 0) button_values << ", ";
                button_values << static_cast<int>(buttons_[i]);
            }

            RCLCPP_INFO(
                get_logger(),
                "/inject/joy_processed axes: [%s], buttons: [%s]",
                axes_values.str().c_str(),
                button_values.str().c_str());
        }
        else
        {
            RCLCPP_INFO(get_logger(), "Waiting for /inject/joy_processed");
        }

        if (received_wheel_velocities_)
        {
            std::ostringstream wheel_values;
            for (std::size_t i = 0; i < wheel_velocities_.size(); ++i)
            {
                if (i != 0) wheel_values << ", ";
                wheel_values << "wheel_" << i + 1 << ": " << wheel_velocities_[i];
            }

            RCLCPP_INFO(
                get_logger(),
                "/target_wheel_velocities [rad/s]: [%s]",
                wheel_values.str().c_str());
        }
        else
        {
            RCLCPP_INFO(get_logger(), "Waiting for /target_wheel_velocities");
        }
    }

    std::vector<float> axes_;
    std::vector<int32_t> buttons_;
    std::vector<double> wheel_velocities_;
    bool received_joy_ = false;
    bool received_wheel_velocities_ = false;
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_subscription_;
    rclcpp::Subscription<std_msgs::msg::Float64MultiArray>::SharedPtr subscription_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TopicViewer>());
    rclcpp::shutdown();
    return 0;
}
