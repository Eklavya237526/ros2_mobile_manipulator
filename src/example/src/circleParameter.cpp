#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class CircleParameter : public rclcpp::Node {
public:
    CircleParameter() : Node("circleParameter") {
        this->declare_parameter("radius", 2.0);
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        timer_ = this->create_wall_timer(100ms, std::bind(&CircleParameter::callbackCircle, this));
    }

private:
    void callbackCircle() {
        double radius = this->get_parameter("radius").as_double();
        auto msg = geometry_msgs::msg::Twist();
        msg.linear.x = radius;
        msg.angular.z = 1.0;
        publisher_->publish(msg);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<CircleParameter>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}