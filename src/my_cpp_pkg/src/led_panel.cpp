#include "rclcpp/rclcpp.hpp"
#include "my_robot_interfaces/msg/led_state_array.hpp"
#include "my_robot_interfaces/srv/set_led.hpp"

using namespace std::chrono_literals;       // timer
using namespace std::placeholders;          // srv and msg

class LedPanelNode : public rclcpp::Node
{
public:
    LedPanelNode() : Node("led_panel")
    {
        this->declare_parameter("led_states", std::vector<int64_t>{0,0,0});
        led_states_ = this->get_parameter("led_states").as_integer_array();

        led_states_publisher_ =
            this->create_publisher<my_robot_interfaces::msg::LedStateArray>("led_panel_state", 10);     // type, topic, qsize
        led_states_timer_ =
            this->create_wall_timer(5s, std::bind(&LedPanelNode::publishLedStates, this));      // call publishLedStates after every 5s
        set_led_service_ = this->create_service<my_robot_interfaces::srv::SetLed>(              //Whenever battery sends a request on set_led service,
            "set_led", std::bind(&LedPanelNode::callbackSetLed, this, _1, _2));                 //callbackSetLed is triggered, binding _1 to the request 
                                                                                                //and _2 to the response object.
        RCLCPP_INFO(this->get_logger(), "Led panel node has been started");                                      
    }

private:
    void publishLedStates()
    {
        auto msg = my_robot_interfaces::msg::LedStateArray();   //Instantiates an empty LedStateArray message object.
        msg.led_states = led_states_;                           //Assigns the current state vector led_states_ into the message payload msg.led_states
        led_states_publisher_->publish(msg);                    //Publishes the message over the "led_panel_state" topic.
    }

    void callbackSetLed(const my_robot_interfaces::srv::SetLed::Request::SharedPtr request,
                        const my_robot_interfaces::srv::SetLed::Response::SharedPtr response)
    {
        int64_t led_number = request->led_number;                               // retrieve led number 
        int64_t state = request->state;                                         // retrieve led state

        if (led_number >= (int64_t)led_states_.size() || led_number < 0)        // Index Range Check. Compares led_number against led_states_.size() "3" 
        {                                                                       // and checks if it is negative.
            response->success = false;
            return;
        }

        if (state != 0 && state != 1)                                           //State Validity Check: Checks whether state is either 0 (off) or 1 (on)
        {
            response->success = false;
            return;
        }

        led_states_.at(led_number) = state;                                     // set the requested "led_number" the give "state"
        response->success = true;                                               // return success to true 
            publishLedStates();                                                 // triggers publishLedStates() w/o waiting for 5s
        }

        
    std::vector<int64_t> led_states_;
    rclcpp::Publisher<my_robot_interfaces::msg::LedStateArray>::SharedPtr led_states_publisher_;
    rclcpp::TimerBase::SharedPtr led_states_timer_;
    rclcpp::Service<my_robot_interfaces::srv::SetLed>::SharedPtr set_led_service_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<LedPanelNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
