#pragma once

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/string.hpp>
#include <turtlesim/msg/pose.hpp>

#include <utils.h>

#include <cmath>
#include <memory>
#include <optional>

namespace demo {

class GoToGoalNode : public rclcpp::Node
{
public:
    GoToGoalNode()
        : Node("go_to_goal_node")
    {
        move_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        pos_subscriber_ = this->create_subscription<turtlesim::msg::Pose>(
            "/turtle1/pose", 10, std::bind(&GoToGoalNode::pose_callback, this, std::placeholders::_1));

        status_publisher_ = this->create_publisher<turtlesim::msg::Pose>("/demo_status", 10);
        movepos_subscriber_ = this->create_subscription<turtlesim::msg::Pose>(
            "/demo_move", 10, std::bind(&GoToGoalNode::movepose_callback, this, std::placeholders::_1));

        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100), std::bind(&GoToGoalNode::control_loop, this));
    }

private:
    void pose_callback(const turtlesim::msg::Pose::SharedPtr msg)
    {
        current_pose_ = *msg;

        // RCLCPP_INFO(this->get_logger(),
        //     "Cur pos (x, y): %s, %s",
        //     std::to_string(current_pose_.x).c_str(),
        //     std::to_string(current_pose_.y).c_str());
    }

    void movepose_callback(const turtlesim::msg::Pose::SharedPtr msg)
    {
        assert(!goal_.has_value());

        goal_ = Coordinate{};
        goal_.value().x = msg->x;
        goal_.value().y = msg->y;
    }
    void post_ready()
    {
        turtlesim::msg::Pose status_msg;
        status_msg = current_pose_;

        status_publisher_->publish(status_msg);
    }

    void control_loop()
    {
        // nowhere to move
        if (!goal_.has_value())
            return;

        geometry_msgs::msg::Twist cmd_vel_msg;

        const auto goal_coordinate_ = goal_.value();

        // Calculate errors
        double dist_error = std::sqrt(std::pow(goal_coordinate_.x - current_pose_.x, 2) + std::pow(goal_coordinate_.y - current_pose_.y, 2));
        double angle_to_goal = std::atan2(goal_coordinate_.y - current_pose_.y, goal_coordinate_.x - current_pose_.x);
        double angle_error = angle_to_goal - current_pose_.theta;

        // Normalize angle error to be within -pi to pi
        if (angle_error > M_PI) angle_error -= 2 * M_PI;
        if (angle_error < -M_PI) angle_error += 2 * M_PI;

        // Simple Proportional Control (adjust gains as needed)
        double Kp_linear = 0.5;
        double Kp_angular = 2.0;
        double tolerance = 0.1; // Distance tolerance

        if (dist_error > tolerance)
        {
            cmd_vel_msg.linear.x = Kp_linear * dist_error;
            cmd_vel_msg.angular.z = Kp_angular * angle_error;

            RCLCPP_INFO(this->get_logger(),
                "Moving: spd: %s"
                ", rot: %s"
                ", dist: %s",
                std::to_string(cmd_vel_msg.linear.x).c_str(),
                std::to_string(cmd_vel_msg.angular.z).c_str(),
                std::to_string(dist_error).c_str());
        }
        else
        {
            cmd_vel_msg.linear.x = 0.0;
            cmd_vel_msg.angular.z = 0.0;
            RCLCPP_INFO(this->get_logger(), "Goal reached!");
            // Optionally, stop the timer or exit the node

            goal_ = {};
            post_ready();
        }

        move_publisher_->publish(cmd_vel_msg);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr move_publisher_;
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr pos_subscriber_;

    rclcpp::Publisher<turtlesim::msg::Pose>::SharedPtr    status_publisher_;
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr movepos_subscriber_;

    rclcpp::TimerBase::SharedPtr timer_;

    turtlesim::msg::Pose current_pose_;

    std::optional<Coordinate> goal_;
};

std::shared_ptr<GoToGoalNode> MakePidControllerNode()
{
    return std::make_shared<GoToGoalNode>();
}

}  // namespace demo
