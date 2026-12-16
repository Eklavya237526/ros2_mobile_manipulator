/*
This node listens for and processes the broadcast messages.
Initialization: Logs "Smartphone has been started." and subscribes to the "robot_news" topic.  
Callback Action: Whenever a new string message arrives on "robot_news", it prints the received message text directly to the console log.  
*/
#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/string.hpp"

using namespace std::placeholders;

class SmartphoneNode : public rclcpp::Node   
{
public :
    SmartphoneNode() : Node("smartphone")     
    {
        subscriber_ = this->create_subscription<example_interfaces::msg::String>(
                    "robot_news", 10, std::bind(&SmartphoneNode::callbackRobotNews, this, _1));
        // Type, Topic, QSize, CallBack, placeholder(msg)
        RCLCPP_INFO(this->get_logger(), "Smartphone has been started.");
    } 

private:
    void callbackRobotNews(const example_interfaces::msg::String::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "%s", msg->data.c_str());
    }

    rclcpp::Subscription<example_interfaces::msg::String>::SharedPtr subscriber_;
};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<SmartphoneNode>();    
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}