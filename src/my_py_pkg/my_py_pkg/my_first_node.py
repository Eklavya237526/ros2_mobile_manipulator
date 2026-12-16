#!/usr/bin/env python3
import rclpy
from rclpy.node import Node


class MyNode(Node):                                 #Modify Name
    def __init__(self):
        super().__init__("py_test")                 #Modify Name
        self.counter_ = 0;                          #Counter
        self.get_logger().info("Hello world")       #Output
        self.create_timer(1.0, self.timer_callback) #timer

    def timer_callback(self):                       #timer func
        self.get_logger().info("Hello sdse" + str(self.counter_)) #timer output
        self.counter_ += 1                          #counter incriment

def main(args=None):
    rclpy.init(args=args)                           #start ros2
    node = MyNode()                                 #call node
    rclpy.spin(node)                                #spin to repeat
    rclpy.shutdown()                                #end ros2

if __name__ == "__main__":
    main()                                          #run main
