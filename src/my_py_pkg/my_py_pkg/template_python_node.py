#!/usr/bin/env python3
import rclpy
from rclpy.node import Node


class ModifyName(Node):                                 #Modify Name
    def __init__(self):
        super().__init__("ModifyName")                  #Modify Name


def main(args=None):
    rclpy.init(args=args)                       
    node = ModifyName()                                 #Modify Name
    rclpy.spin(node)                                
    rclpy.shutdown()                             

if __name__ == "__main__":
    main()                                         
