#pragma once

#include <rclcpp/rclcpp.hpp>
#include <turtlesim/msg/pose.hpp>
#include <std_msgs/msg/string.hpp>

#include <utils.h>

#include <chrono>
#include <cstdint>
#include <iostream>
#include <memory>
#include <mutex>
#include <stack>
#include <thread>
#include <vector>

namespace demo {

std::vector<Coordinate> read_goals()
{
    size_t count = 0;
    std::vector<Coordinate> ret;

    std::cout << "Input position count: ";
    std::cin >> count;

    ret.reserve(count);

    std::cout << "Input " << count << " positions in format:" << std::endl
              << "x0 y0" << std::endl
              << "x1 y1" << std::endl
              << "..."   << std::endl
              << "xn yn" << std::endl;
    for (size_t i = 0; i < count; ++i) {
        Coordinate coord;
        std::cin >> coord.x;
        std::cin >> coord.y;
        ret.emplace_back(std::move(coord));
    }

    return ret;
}

class PosInputNode : public rclcpp::Node
{
private:
    static constexpr uint32_t kFetchRateMs = 200;

public:
    PosInputNode()
        : Node("pos_input_node")
    {
        movepos_publisher_ = this->create_publisher<turtlesim::msg::Pose>(
            "/demo_move", 10);
        status_subscriber_ = this->create_subscription<turtlesim::msg::Pose>(
            "/demo_status", 10, std::bind(&PosInputNode::status_callback, this, std::placeholders::_1));

        set_status(Status::Ready);

        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100), std::bind(&PosInputNode::control_loop, this));
    }

private:
    void control_loop()
    {
        const Status status = get_status();

        if (status == Status::Moving) {
            // keep moving
            return;
        }

        if (status == Status::Ready) {

            if (coords_stack_.empty()) {
                // fill new input coords
                std::vector<Coordinate> coords = read_goals();
                for (auto it = coords.rbegin(); it != coords.rend(); ++it)
                    coords_stack_.push(*it);
            }

            // pos move to first coord
            Coordinate coord = coords_stack_.top();
            move_to(coord);
        }
    }

    void move_to(const Coordinate &coord)
    {
        assert(get_status() == Status::Ready);

        set_status(Status::Moving);

        turtlesim::msg::Pose cmd_coord;
        cmd_coord.x = coord.x;
        cmd_coord.y = coord.y;
        movepos_publisher_->publish(cmd_coord);
        RCLCPP_INFO(this->get_logger(), "Posted moving");
    }

    void begin_moving()
    {
        std::vector<Coordinate> coords = read_goals();

        for (auto it = coords.begin(); it != coords.end(); ++it) {
            move_to(*it);
        }
    }

    void status_callback(const turtlesim::msg::Pose::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "Got status: %s",
                    (std::to_string(msg->x) + " " + std::to_string(msg->y)).c_str());

        RCLCPP_INFO(this->get_logger(), "Got Ready status");
        set_status(Status::Ready);

        coords_stack_.pop();
    }

    enum class Status {
        Init,
        Moving,
        Ready,
    };

    Status status_;
    mutable std::mutex status_mutex_;

    Status get_status() const
    {
        std::lock_guard lock(status_mutex_);
        return status_;
    }
    void set_status(Status status)
    {
        std::lock_guard lock(status_mutex_);
        status_ = status;
    }

    std::stack<Coordinate> coords_stack_;

    rclcpp::Publisher<turtlesim::msg::Pose>::SharedPtr       movepos_publisher_;
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr   status_subscriber_;

    rclcpp::TimerBase::SharedPtr timer_;
};  // class PosInputNode

std::shared_ptr<PosInputNode> MakeInputControllerNode()
{
    return std::make_shared<PosInputNode>();
}

}  // namespace demo
