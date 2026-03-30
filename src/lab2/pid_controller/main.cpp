#include "pid_controller.h"

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto control = demo::MakePidControllerNode();
    rclcpp::spin(control);

    rclcpp::shutdown();
    return 0;
}
