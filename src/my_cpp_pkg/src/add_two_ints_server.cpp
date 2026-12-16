/*
This node provides a service named "add_two_ints" that adds two integers.   
Initialization: Hosts the "add_two_ints" service and logs "Add Two Ints service has been started".   
Request Handling: When a client sends integers a and b, the callbackAddTwoInts callback calculates sum = a + b, populates response->sum, and logs the operation (e.g., 5 + 7 = 12).   
*/
#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"

using namespace std::placeholders;

class AddTwoIntsServerNode : public rclcpp::Node   
{
public :
    AddTwoIntsServerNode() : Node("add_two_ints_server")     
    {
        server_ = this->create_service<example_interfaces::srv::AddTwoInts>("add_two_ints",
                 std::bind(&AddTwoIntsServerNode::callbackAddTwoInts, this, _1, _2));
        //Type, Server name, callback, placeholders(1,2),  

        RCLCPP_INFO(this->get_logger(), "Add Two Ints service has been started");       // Output on screen
    }

private:
    void callbackAddTwoInts(const example_interfaces::srv::AddTwoInts::Request::SharedPtr request,      // Callback
                            const example_interfaces::srv::AddTwoInts::Response::SharedPtr response) 
    {
        response->sum = request->a + request->b;
        RCLCPP_INFO(this->get_logger(), "%d + %d = %d", (int)request->a, (int)request->b, (int)response->sum); // Output on screen
    }

    rclcpp::Service<example_interfaces::srv::AddTwoInts>::SharedPtr server_;    // Server object
};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);                               //Initialize Node
    auto node = std::make_shared<AddTwoIntsServerNode>();   // create shred ptr to this node     
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}