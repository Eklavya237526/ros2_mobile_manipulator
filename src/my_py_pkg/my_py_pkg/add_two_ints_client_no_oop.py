#!/usr/bin/env python3
import rclpy
from rclpy.node import Node                
from example_interfaces.srv import AddTwoInts

def main(args=None):
    rclpy.init(args=args)                       
    node = Node("add_two_ints_client_no_oop")                       # create a node                   

    client = node.create_client(AddTwoInts, "add_two_ints")         # create client
    while not client.wait_for_service(1.0):                         # wait for service
        node.get_logger().warn("Waiting for Add two Ints server... ")

    request = AddTwoInts.Request()                                  # create request
    request.a = 23
    request.b = 44

    future = client.call_async(request)                             # send request 
    rclpy.spin_until_future_complete(node, future)                  # spin(call again) until recieve response

    response = future.result()                                      # get response
    node.get_logger().info(str(request.a) + " + " +
                            str(request.b) + " = " + str(response.sum))
                                    
    rclpy.shutdown()                             

if __name__ == "__main__":
    main()                                         
