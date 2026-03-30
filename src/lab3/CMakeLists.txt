set(includes_common
    ${CMAKE_CURRENT_SOURCE_DIR})

# input

set(sources_input
    input_controller/main.cpp
    input_controller/input_controller.h
    utils.h
    utils.cpp)

add_executable(rc_controller ${sources_input})
target_include_directories(rc_controller PUBLIC ${includes_common})
ament_target_dependencies(rc_controller rclcpp turtlesim geometry_msgs)


install(TARGETS
  rc_controller
  DESTINATION lib/${PROJECT_NAME}
)
