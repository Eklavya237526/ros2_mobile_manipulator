#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/string.hpp"
#include "example_interfaces/msg/int64.hpp"
#include "example_interfaces/srv/set_bool.hpp"

using namespace std::chrono_literals;
using std::placeholders::_1;
using std::placeholders::_2;

class NumberCounterNode : public rclcpp::Node   
{
public :
    NumberCounterNode() : Node("number_counter"), counter_(0)     
    {   
        // Whenever a new message arrives on /number of Q-Size 10, ROS2 calls callbackNumber, forwarding the message into placeholder _1 
        subscriber_ = this->create_subscription<example_interfaces::msg::Int64>
                      ("number", 10, std::bind(&NumberCounterNode::callbackNumber, this, _1));

        // sends messages of type Int64 to the topic /number_count with a history queue size of 10
        publisher_ = this->create_publisher<example_interfaces::msg::Int64>("number_count", 10);

        // Whenever a client sends a request, callbackResetCounter is triggered, binding _1 to the request object and _2 to the response object.
        server_ = this->create_service<example_interfaces::srv::SetBool>
                    ("reset_counter", std::bind(&NumberCounterNode::callbackRestCounter, this, _1, _2));

        RCLCPP_INFO(this->get_logger(), "Number Counter Node has started.");
    }

private:
    void callbackNumber(const example_interfaces::msg::Int64::SharedPtr msg)
    {
        counter_ += msg->data;

        auto count_msg = example_interfaces::msg::Int64();
        count_msg.data = counter_;
        publisher_->publish(count_msg);
    }

    void callbackRestCounter(const example_interfaces::srv::SetBool::Request::SharedPtr request,
                             const example_interfaces::srv::SetBool::Response::SharedPtr response)
    {
        if (request->data == true) {
            counter_ = 0;
            response->success = true;
            response->message = "Counter has been Reset to 0.";
            RCLCPP_INFO(this->get_logger(), "Resetting counter to 0.");
        }
        else {
            response->success = false;
            response->message = "Counter was not Reset";
            RCLCPP_INFO(this->get_logger(), "counter unchanged.");
        }
    }

    std::int64_t counter_;
    rclcpp::Subscription<example_interfaces::msg::Int64>::SharedPtr subscriber_;
    rclcpp::Publisher<example_interfaces::msg::Int64>::SharedPtr publisher_;
    rclcpp::Service<example_interfaces::srv::SetBool>::SharedPtr server_;
};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<NumberCounterNode>();    
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}