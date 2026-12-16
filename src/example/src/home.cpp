#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim/msg/pose.hpp"

class HomeNode : public rclcpp::Node   
{
public :
    HomeNode() : Node("home")     
    {   // 1. Initialize publisher to send velocity commands to turtlesim
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

        // 2. Initialize subscriber to continuously monitor real-time pose (x, y, theta)
        // std::bind hooks incoming messages to the member function poseCallback
        subscription_ = this->create_subscription<turtlesim::msg::Pose>(
            "/turtle1/pose", 10, std::bind(&HomeNode::poseCallback, this, std::placeholders::_1));

        RCLCPP_INFO(this->get_logger(), "Home node initialized. Driving towards origin (0,0,0)...");
    }

private:
    void poseCallback(const turtlesim::msg::Pose::SharedPtr pose) {
        auto cmd = geometry_msgs::msg::Twist();

        // Step A: Calculate Euclidean distance from current pose to origin (0.0, 0.0)
        double distance = std::sqrt(std::pow(0.0 - pose->x, 2) + std::pow(0.0 - pose->y, 2));

        // Step B: Calculate target orientation vector towards origin using atan2(dy, dx)
        double angle_to_goal = std::atan2(0.0 - pose->y, 0.0 - pose->x);

        // Step C: Compute angular error between target heading and turtle's current yaw angle
        double angle_diff = angle_to_goal - pose->theta;

        // Step D: Normalize angle error to [-PI, PI] to prevent full 360-degree over-rotations
        while (angle_diff > M_PI) angle_diff -= 2.0 * M_PI;
        while (angle_diff < -M_PI) angle_diff += 2.0 * M_PI;

        // Step E: Proportional Control Logic
        if (distance > 0.05) { // Arrival threshold tolerance (0.05 units)
            // Linear velocity decreases proportionally with remaining distance to goal
            cmd.linear.x = 0.5 * distance;    // Proportional Gain K_p_linear = 0.5
            // Angular velocity steers turtle towards target vector
            cmd.angular.z = 2.0 * angle_diff; // Proportional Gain K_p_angular = 2.0
        } else {
            // Stop motion once within origin tolerance
            cmd.linear.x = 0.0;
            cmd.angular.z = 0.0;
            RCLCPP_INFO_ONCE(this->get_logger(), "Target reached! Turtle is home.");
        }

        // Publish control velocity message
        publisher_->publish(cmd);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscription_;
};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<HomeNode>();    
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}