clear

source /opt/ros/humble/setup.bash
# source ./install/setup.bash
echo ENV IS SETUP

colcon build --packages-select turtlesim_pid_controller
