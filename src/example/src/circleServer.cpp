#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "example/srv/adjust_circle.hpp"

using namespace std::chrono_literals;
using namespace std::placeholders;

class CircleServer : public rclcpp::Node
{
public:
    CircleServer() : Node("circle_server"), current_radius_(2.0)
    {
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

        service_ = this->create_service<example::srv::AdjustCircle>(
            "adjust_circle_size",
            std::bind(&CircleServer::adjustCircleCallback, this, _1, _2));

        timer_ = this->create_wall_timer(
            100ms, std::bind(&CircleServer::timerCallback, this));

        RCLCPP_INFO(this->get_logger(), "Circle Service Server initialized on /adjust_circle_size");
    }

private:
    void adjustCircleCallback(
        const std::shared_ptr<example::srv::AdjustCircle::Request> request,
        std::shared_ptr<example::srv::AdjustCircle::Response> response)
    {
        if (request->radius > 0.0) {
            current_radius_ = request->radius;
            response->success = true;
            RCLCPP_INFO(this->get_logger(), "Radius updated to: %.2f", current_radius_);
        } else {
            response->success = false;
            RCLCPP_WARN(this->get_logger(), "Invalid radius: %.2f", request->radius);
        }
    }

    void timerCallback()
    {
        auto msg = geometry_msgs::msg::Twist();
        msg.linear.x = current_radius_;
        msg.angular.z = 1.0;
        publisher_->publish(msg);
    }

    double current_radius_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::Service<example::srv::AdjustCircle>::SharedPtr service_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<CircleServer>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}