#pragma once

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "std_msgs/msg/float64_multi_array.hpp"
#include "std_msgs/msg/string.hpp"

class StatusPublisher
{
public:
    StatusPublisher(rclcpp::Node::SharedPtr node);
    ~StatusPublisher() = default;

    void publish_robot_state();

private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr robot_pub_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr alarm_pub_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr heart_pub_;

    rclcpp::Node::SharedPtr node_;
    rclcpp::TimerBase::SharedPtr timer_;
};
