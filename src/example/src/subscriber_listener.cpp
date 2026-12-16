#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/string.hpp"

using namespace std::placeholders;


class Listener : public rclcpp::Node   //Modify Name
{
public :
    Listener() : Node("listener")     //Modify Name
    {
        subscriber_ = this->create_subscription<example_interfaces::msg::String>(
            "chatter", 10, std::bind(&Listener::callbackcChatter, this, _1));
        RCLCPP_INFO(this->get_logger(), "Listener has been started, listening from topic chatter");
    }

private:
    void callbackcChatter(const example_interfaces::msg::String::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "%s", msg->data.c_str());
    }

    rclcpp::Subscription<example_interfaces::msg::String>::SharedPtr subscriber_;
};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<Listener>();    //Modify Name
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}