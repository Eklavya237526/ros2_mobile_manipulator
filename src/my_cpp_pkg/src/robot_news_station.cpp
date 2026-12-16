/* 
This node generates and broadcasts messages.
Initialization: Logs "Robot News Station has been Started" and sets the parameter robot_name (default: "R2D2").   
Timer Setup: Triggers a callback every 0.5 seconds.   
Loop Action: Periodically creates a string message ("Hi, this is [robot_name] from the robot news station.") and publishes it to the "robot_news" topic. 
*/
#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/string.hpp"

using namespace std::chrono_literals;

class RobotNewsStationNode : public rclcpp::Node   
{
public :
    RobotNewsStationNode() : Node("robot_news_station"), robot_name_("R2D2")
    {
        this->declare_parameter("robot_name", "R2D2");  //declares a ROS 2 node parameter named "robot_name" with a default string value of "R2D2"
        robot_name_ = this->get_parameter("robot_name").as_string();

        publisher_ = this->create_publisher<example_interfaces::msg::String>("robot_news", 10);        //type, topic, QSize
        timer_ = this->create_wall_timer(0.5s, std::bind(&RobotNewsStationNode::publishNews, this));   // call after every 0.5s
        RCLCPP_INFO(this->get_logger(), "Robot News Station has been Started");                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              
    }

private:
    void publishNews()
    {
        auto msg = example_interfaces::msg::String();   //creates an empty string message structure
        msg.data = std::string("Hi, this is ") + robot_name_ + std::string(" from the robot news station.");
        publisher_->publish(msg); 
    }

    std::string robot_name_;
    rclcpp::Publisher<example_interfaces::msg::String>::SharedPtr publisher_; 
//  rclcpp  Publisher(TYPE)                       Shared Pointer  Name
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<RobotNewsStationNode>();    
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}