/*
An object-oriented implementation of a client node that sends multiple asynchronous requests.   
Service Waiting: Before sending a request, callAddTwoInts checks if the server is available; if not, it prints a warning every second until the server comes online.   
Sending Requests: Constructs a request with integers a and b and sends it asynchronously with async_send_request.   
Response Callback: When the server responds, callbackCallAddTwoInts retrieves the result (future.get()) and logs the calculated sum.   
Execution: In main(), it triggers three separate calls: (10, 5), (654, 67), and (876, 43)
*/
#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"

using namespace std::chrono_literals;
using namespace std::placeholders;


class AddTwoIntsClientNode : public rclcpp::Node                                        
{
public :
    AddTwoIntsClientNode() : Node("add_two_ints_client")     
    {
        client_ = this->create_client<example_interfaces::srv::AddTwoInts>("add_two_ints");             // name client (same as server)
    }

    void callAddTwoInts(int a, int b)
    {
        while (!client_->wait_for_service(1s))                                                          // wait for service to be up
        {
            RCLCPP_WARN(this->get_logger(), "Waiting for the Server....");                              
        }

        auto request = std::make_shared<example_interfaces::srv::AddTwoInts::Request>();                // create request
        request->a = a;
        request->b = b;

        client_->async_send_request(                                                                    // send a request and register callback(from server)
            request, std::bind(&AddTwoIntsClientNode::callbackCallAddTwoInts, this, _1));
    }

private:
    void callbackCallAddTwoInts(rclcpp::Client<example_interfaces::srv::AddTwoInts>::SharedFuture future)   // callback for response
    {
        auto response = future.get();
        RCLCPP_INFO(this->get_logger(), "Sum: %d", (int)response->sum);
    }

    rclcpp::Client<example_interfaces::srv::AddTwoInts>::SharedPtr client_;                              // create client

};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);                                       //Initialize Node
    auto node = std::make_shared<AddTwoIntsClientNode>();           // create shred ptr to this node

    node->callAddTwoInts(10,5);                                     // call the function
    node->callAddTwoInts(654,67);  
    node->callAddTwoInts(876,43); 

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}