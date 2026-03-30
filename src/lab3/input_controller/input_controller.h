#pragma once

#include <geometry_msgs/msg/twist.hpp>
#include <rclcpp/rclcpp.hpp>
#include <turtlesim/msg/pose.hpp>
#include <std_msgs/msg/string.hpp>

#include <utils.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <memory>
#include <mutex>
#include <stack>
#include <thread>
#include <vector>

namespace demo {

struct Input {
    double forwardVelocity = 0.0;
    double zRotation       = 0.0;
};

class InputReader {
public:
    InputReader()
    {
        std::cout << "Use WASD to control robot..." << std::endl;
    }

    static constexpr double kFwdSpd           = 0.15;
    static constexpr double kFwdSpdLim        = 30.0;
    static constexpr double kFwsSpdSlow       = 0.01;
    static constexpr double kRotSpd           = 0.5;
    static constexpr double kRotSpdLim        = 15.0;
    static constexpr double kRotSlow          = 4.0;

    Input input_{};

    Input Read()
    {
        const KeyState keys = ReadKeyInput();

        if (keys.w)
            input_.forwardVelocity += kFwdSpd;
        else if (keys.s)
            input_.forwardVelocity -= kFwdSpd;
        else if (std::abs(input_.forwardVelocity) >= kFwsSpdSlow)
            input_.forwardVelocity += (input_.forwardVelocity > 0) ? -kFwsSpdSlow : kFwsSpdSlow;
        else
            input_.forwardVelocity = 0.0;
        input_.forwardVelocity = std::clamp(input_.forwardVelocity, -kFwdSpdLim, kFwdSpdLim);

        if (keys.a)
            input_.zRotation += kRotSpd;
        else if (keys.d)
            input_.zRotation -= kRotSpd;
        // else if (std::abs(input_.zRotation) >= kRotSlow)
        //     input_.zRotation += (input_.zRotation > 0) ? -kRotSlow : kRotSlow;
        else
            input_.zRotation = 0.0;
        input_.zRotation = std::clamp(input_.zRotation, -kRotSpdLim, kRotSpdLim);

        return input_;
    }
};

class InputNode : public rclcpp::Node
{
public:
    InputNode()
        : Node("rc_input_node")
    {
        move_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>(
            kBridgeChannel, 5);

        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(33), std::bind(&InputNode::control_loop, this));
    }

private:
    InputReader input_reader_;

    void control_loop()
    {
        const Input input = input_reader_.Read();

        geometry_msgs::msg::Twist cmd_vel_msg;
        cmd_vel_msg.linear.x  = input.forwardVelocity;
        cmd_vel_msg.angular.z = input.zRotation;

        move_publisher_->publish(cmd_vel_msg);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr move_publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};  // class InputNode

std::shared_ptr<InputNode> MakeInputControllerNode()
{
    return std::make_shared<InputNode>();
}

}  // namespace demo
