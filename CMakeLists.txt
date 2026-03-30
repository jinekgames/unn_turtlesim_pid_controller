cmake_minimum_required(VERSION 3.8)
project(turtlesim_pid_controller)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(turtlesim REQUIRED)
find_package(geometry_msgs REQUIRED)


set (LAB1 TRUE)
set (LAB2 TRUE)
set (LAB3 TRUE)


if(LAB1)
  add_subdirectory(src/lab1)
endif(LAB1)

if(LAB2)
  add_subdirectory(src/lab2)
endif(LAB2)

if(LAB3)
  add_subdirectory(src/lab3)
endif(LAB3)


ament_export_dependencies(rclcpp turtlesim geometry_msgs)
ament_package()
