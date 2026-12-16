/*
This is a ROS 2 C++ node named cpp_test that prints messages to the console.
Initialization: When started, it logs "Hello World" to the terminal.   
Timer Setup: It sets up a 1-second timer.  
 Loop Action: Every second, the node logs the current counter value (Hello 0, Hello 1, Hello 2, ...) and increments it by 1. 
*/

#include "rclcpp/rclcpp.hpp"

class MyNode : public rclcpp::Node      // class Node
{
public :
    MyNode() : Node("cpp_test"), counter_(0)    //Constructor
    {
        RCLCPP_INFO(this->get_logger(), "Hello World");     //Output
        timer_ = this->create_wall_timer(std::chrono::seconds(1),       //Timer
                                         std::bind(&MyNode::timerCallback, this));
    }
private:
    void timerCallback()    //Function: execute everytime timmer triggers
    {
        RCLCPP_INFO(this->get_logger(), "Hello %d", counter_);
        counter_++;
    }
    rclcpp::TimerBase::SharedPtr timer_;
    int counter_;
};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<MyNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
