#include "rclcpp/rclcpp.hpp"
#include "my_robot_interfaces/msg/led_state_array.hpp"
#include "my_robot_interfaces/srv/set_led.hpp"

using namespace std::chrono_literals;
using namespace std::placeholders;


class BatteryNode : public rclcpp::Node  
{
public :
    BatteryNode() : Node("battery"), battery_state_("full")    
    {
        last_time_battery_state_changed_ = this->get_clock()->now().seconds();      // feeds 0.0s at start and is changed by checkBatteryState func

        batter_timer_ = this->create_wall_timer(                                    // calls battery_timer_ every 0.1s w/o changing last_time func
            0.1s, std::bind(&BatteryNode::checkBatteryState, this));
        
        set_led_client_ = this->create_client<my_robot_interfaces::srv::SetLed>("set_led"); //Creates a service client targeting the service 
                                                                                            //named "set_led" using the SetLed service type

        while(!set_led_client_->wait_for_service(1s))                                          
        {
            RCLCPP_WARN(this->get_logger(), "Waiting for Service Server to be up...");          
        }

        RCLCPP_INFO(this->get_logger(), "Battery node has been started.");
    }

private:

    void checkBatteryState()
    {
        double time_now = this->get_clock()->now().seconds();
        
        if (battery_state_ == "full")
        {
            if(time_now-last_time_battery_state_changed_ > 4.0)
            {
                RCLCPP_INFO(this->get_logger(), "Battery is empty! Charging battery...");       //If 4.0 seconds have elapsed since the last transition, 
                battery_state_ = "empty";                                                       //it updates battery_state_ to "empty", resets the timestamp to time_now, 
                last_time_battery_state_changed_ = time_now;                                    //logs a message, and calls callSetLed(2, 1) to turn on the 3rd LED (index 2).
                callSetLed(2, 1);
            }
        }
        else
        {
            if(time_now - last_time_battery_state_changed_ > 6.0)
            {
                RCLCPP_INFO(this->get_logger(), "Battery is now full again.");                  //If the battery is "empty" and 6.0 seconds have passed, it switches battery_state_ back to "full",
                battery_state_ = "full";                                                        //resets the transition timestamp, logs a message, and invokes callSetLed(2, 0) to turn off the LED.  
                last_time_battery_state_changed_ = time_now;
                callSetLed(2, 0);
            }
        }
    }

    void callSetLed(int led_number, int state)
    {
        auto request = std::make_shared<my_robot_interfaces::srv::SetLed::Request>();
        request->led_number = led_number;
        request->state = state;

        auto future = set_led_client_->async_send_request(                          // send request to set_led_client_
            request,  std::bind(&BatteryNode::callbackCallSetLed, this, _1));
    }

    void callbackCallSetLed(rclcpp::Client<my_robot_interfaces::srv::SetLed>::SharedFuture future)      //Checks the boolean success field in the response 
    {                                                                                                   //and logs whether the LED state change succeeded.  
        auto response = future.get();                                                                   
        if (response->success) {
            RCLCPP_INFO(this->get_logger(), "LED state was changed");
        }
        else {
            RCLCPP_INFO(this->get_logger(), "LED not changed");
        }
    }

    std::string battery_state_;
    double last_time_battery_state_changed_;
    rclcpp::TimerBase::SharedPtr batter_timer_;
    rclcpp::Client<my_robot_interfaces::srv::SetLed>::SharedPtr set_led_client_;

};

int main(int argc, char **argv) 
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<BatteryNode>();    
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

/* When the node starts:battery_state_ starts as "full".  
last_time_battery_state_changed_ is stamped with the start time: 0.0.  
The timer starts running checkBatteryState() every 0.1 seconds.  

At t = 0.1s up to t = 3.9s :battery_state_ == "full" is true.  
time_now - last_time_battery_state_changed_ (e.g., $3.9 - 0.0 = 3.9$) is not $> 4.0$.  
Nothing happens; the function exits quietly until the next 0.1s tick. 

At t = 4.1s(Battery Drains):
time_now - last_time_battery_state_changed_ (4.1 - 0.0 = 4.1$) is now $> 4.0$.  
The node logs: "Battery is empty! Charging battery...".  battery_state_ is updated to "empty".  
last_time_battery_state_changed_ is reset to 4.1.  It triggers callSetLed(2, 1), 
sending an asynchronous request to turn ON the LED at index 2 (the 3rd LED).

At t = 4.2s up to t = 10.0s(Battery Charging):
battery_state_ == "full" is now false, so it enters the else block.  
It checks if elapsed time since the transition is > 6.0 (time_now - 4.1).  
At t = 8.0s, elapsed time is 8.0 - 4.1 = 3.9s (not > 6.0), so nothing happens. 

At t = 10.2s (Battery Recharged):
At t = 10.2s, elapsed time is 10.2 - 4.1 = 6.1S, which is > 6.0.  The node logs: "Battery is now full again.".  
battery_state_ switches back to "full".  last_time_battery_state_changed_ updates to 10.2.  
It triggers callSetLed(2, 0) to turn OFF the LED at index 2.  

At t = 14.3s: 4.1 seconds have passed since 10.2s 
14.3 - 10.2 > 4.0, so the entire cycle starts over. */

/* 
Code Duplication callSetLed(1,2): Both state transitions need to send a request: 
once when the battery is empty (callSetLed(2, 1)), and once when it is full (callSetLed(2, 0)).
Without a dedicated function, you would have to duplicate the request instantiation, 
field assignment, and async_send_request logic in both branches of the if-else statement.
*/