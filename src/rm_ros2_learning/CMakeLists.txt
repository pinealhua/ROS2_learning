cmake_minimum_required(VERSION 3.8)
project(rm_ros2_learning)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(example_interfaces REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(turtlesim REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)

add_executable(status_publisher src/status_publisher.cpp)

ament_target_dependencies(
  status_publisher
  rclcpp
  std_msgs
)

add_executable(trigger_server src/trigger_server.cpp)
ament_target_dependencies(trigger_server rclcpp std_srvs)

add_executable(trigger_client src/trigger_client.cpp)
ament_target_dependencies(trigger_client rclcpp std_srvs)

add_executable(add_server src/add_server.cpp)
ament_target_dependencies(add_server rclcpp example_interfaces)

add_executable(add_client src/add_client.cpp)
ament_target_dependencies(add_client rclcpp example_interfaces)

add_executable(status_subscriber src/status_subscriber.cpp)

ament_target_dependencies(
  status_subscriber
  rclcpp
  std_msgs
)

add_executable(rotate_client src/rotate_client.cpp)
ament_target_dependencies(
  rotate_client
  rclcpp
  rclcpp_action
  turtlesim
)

add_executable(rotate_server src/rotate_server.cpp)
ament_target_dependencies(
  rotate_server
  rclcpp
  rclcpp_action
  turtlesim
)

add_executable(parameter_demo src/parameter_demo.cpp)
ament_target_dependencies(
  parameter_demo
  rclcpp
)

add_executable(tf_broadcaster src/tf_broadcaster.cpp)

ament_target_dependencies(
  tf_broadcaster
  rclcpp
  geometry_msgs
  tf2_ros
)

add_executable(tf_listener src/tf_listener.cpp)

ament_target_dependencies(
  tf_listener
  rclcpp
  geometry_msgs
  tf2
  tf2_ros
)

install(
  TARGETS 
    status_publisher
    status_subscriber
    trigger_client
    trigger_server
    add_server
    add_client
    rotate_client
    rotate_server
    parameter_demo
    tf_broadcaster
    tf_listener
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

install(
  DIRECTORY
    launch
    config
  DESTINATION share/${PROJECT_NAME}
)  

ament_package()
