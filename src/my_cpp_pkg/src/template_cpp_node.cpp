#include "rclcpp/rclcpp.hpp"

class CustomName : public rclcpp::Node   
{
public :
    CustomName() : Node("node_name")     
    {
    }

private:
};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<CustomName>();    
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}