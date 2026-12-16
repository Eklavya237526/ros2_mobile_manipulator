cmake_minimum_required(VERSION 3.8)
project(example)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(example_interfaces REQUIRED) 
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(turtlesim REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(geometry_msgs REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "srv/AdjustCircle.srv"
)

add_executable(talker src/publisher_talker.cpp)
ament_target_dependencies(talker rclcpp std_msgs example_interfaces)

add_executable(listener src/subscriber_listener.cpp)
ament_target_dependencies(listener rclcpp std_msgs example_interfaces)

add_executable(circle src/circle.cpp)
ament_target_dependencies(circle rclcpp geometry_msgs std_msgs example_interfaces)

add_executable(circleParameter src/circleParameter.cpp)
ament_target_dependencies(circleParameter rclcpp geometry_msgs std_msgs example_interfaces)

add_executable(circle_server src/circleServer.cpp)
ament_target_dependencies(circle_server rclcpp geometry_msgs)
rosidl_target_interfaces(circle_server ${PROJECT_NAME} "rosidl_typesupport_cpp")

add_executable(home src/home.cpp)
ament_target_dependencies(home rclcpp geometry_msgs turtlesim)

install(TARGETS
  talker
  listener
  circle
  circleParameter
  circle_server
  home
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}/
)

ament_package()
