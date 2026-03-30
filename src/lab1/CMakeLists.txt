set(sources
    pid_controller.cpp)

add_executable(pid_controller_1 ${sources})
ament_target_dependencies(pid_controller_1 rclcpp turtlesim geometry_msgs)

install(TARGETS
  pid_controller_1
  DESTINATION lib/${PROJECT_NAME}
)
