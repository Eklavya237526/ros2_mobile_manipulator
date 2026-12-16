/*
A procedural, single-file script implementation of the client.   
Service Waiting: Waits for the "add_two_ints" service to be available.   
Synchronous-like Execution: Creates a single request with a = 62 and b = 33, sends it via async_send_request, and blocks/spins using rclcpp::spin_until_future_complete until the result arrives.   
Completion: Prints the result directly (62 + 33 = 95) and immediately shuts down the node. 
*/
#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"

using namespace std::chrono_literals;


int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);       //Initialize Node

    auto node = std::make_shared<rclcpp::Node>("add_two_ints_client_no_oop");    // create shred ptr to this node

    auto client = node->create_client<example_interfaces::srv::AddTwoInts>("add_two_ints");         // create client same as server
    while (!client->wait_for_service(1s))                                                           // wait for service to be up
    {
        RCLCPP_WARN(node->get_logger(), "Waiting for the Server....");                              
    }

    auto request = std::make_shared<example_interfaces::srv::AddTwoInts::Request>();                // creae request
    request->a = 62;
    request->b = 33;

    auto future = client->async_send_request(request);                            // send request 
    rclcpp::spin_until_future_complete(node, future);                             // spin until future is complete
    
    auto response = future.get();                                                 // get response form the future

    RCLCPP_INFO(node->get_logger(), "%d + %d = %d", (int)request->a, (int)request->b, (int)response->sum);
    
    rclcpp::shutdown();
    return 0;
}