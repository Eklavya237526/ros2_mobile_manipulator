/*
This ROS 2 node repeatedly publishes an integer to a topic using configurable parameters.   
Parameters: Declares two parameters with defaults: number (default: 2) and timer_period (default: 1.0 seconds).   
Publisher & Timer: Sets up a publisher on the "number" topic (type Int64) and starts a timer that fires every timer_period seconds.   
Action: Every time the timer triggers, publishNumber() sends the current value of number_ over the "number" topic. 
*/
#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/string.hpp"
#include "example_interfaces/msg/int64.hpp"

using namespace std::chrono_literals;

class NumberPublisherNode : public rclcpp::Node   
{
public :
    NumberPublisherNode() : Node("number_publisher"),  number_(2)   
    {
        this->declare_parameter("number", 2);           // Declare Parameter 
        this->declare_parameter("timer_period", 1.0);   // Declare Parameter
        number_ = this->get_parameter("number").as_int();   // get parameter into number
        double timer_period = this->get_parameter("timer_period").as_double();  // get parameter into timer_period

        publisher_ = this->create_publisher<example_interfaces::msg::Int64>("number", 10);              //type, topic, QSize
        timer_ = this->create_wall_timer(std::chrono::duration<double>(timer_period), 
                                         std::bind(&NumberPublisherNode::publishNumber, this));         // call after every timer_period
        RCLCPP_INFO(this->get_logger(), "Number Publisher has been Started");
    }

private:
    void publishNumber()                                    // publish number
    {
        auto msg = example_interfaces::msg::Int64();        
        msg.data = number_;
        publisher_->publish(msg);
    }

    std::int64_t number_;
    rclcpp::Publisher<example_interfaces::msg::Int64>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;

};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<NumberPublisherNode>();    
    rclcpp::spin(node); 
    rclcpp::shutdown();
    return 0;
}