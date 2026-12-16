#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/string.hpp"
using namespace std::chrono_literals;

class Talker : public rclcpp::Node   //Modify Name
{
public :
    Talker() : Node("talker"), count_(0)    //Modify Name
    {
        publisher_ = this->create_publisher<example_interfaces::msg::String>("chatter", 100);
        timer_ = this->create_wall_timer(0.5s, std::bind(&Talker::publish_chatter, this));
        RCLCPP_INFO(this->get_logger(), "Talker has been started, publishing on topic chatter");
    }

private:
    void publish_chatter()
    {
        auto msg = example_interfaces::msg::String();
        msg.data = std::string("this is the ") + std::to_string(count_++) + std::string("st line from the publisher");
        publisher_->publish(msg);
    }

    rclcpp::Publisher<example_interfaces::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    size_t count_;
};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<Talker>();    //Modify Name
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}