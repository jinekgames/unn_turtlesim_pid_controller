set(includes_common
    ${CMAKE_CURRENT_SOURCE_DIR})

# controller

set(sources_control
    pid_controller/main.cpp
    pid_controller/pid_controller.h
    utils.h)

add_executable(pid_controller_2 ${sources_control})
target_include_directories(pid_controller_2 PUBLIC ${includes_common})
ament_target_dependencies(pid_controller_2 rclcpp turtlesim geometry_msgs)

# input

set(sources_input
    input_controller/main.cpp
    input_controller/input_controller.h
    utils.h)

add_executable(input_controller_2 ${sources_input})
target_include_directories(input_controller_2 PUBLIC ${includes_common})
ament_target_dependencies(input_controller_2 rclcpp turtlesim geometry_msgs)


install(TARGETS
  pid_controller_2
  input_controller_2
  DESTINATION lib/${PROJECT_NAME}
)
