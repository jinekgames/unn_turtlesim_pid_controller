# Turtle Simulator robo lab

## Description

Includes 3 labs (sources are located in the correspondent subdirectories of `src` directory):

- lab 1:
  - Turtle is moved to a hardcoded position by a single controller.

- lab 2:
  - Consists of 2 controllers. First one reads input as a list of positions and stores the positions queue, it requests movement to a position from the second controller (implemented as a state machine). Second one gets single input position and moves turtle to the position (resuses logic of lab 1).

- lab 3:
  - A single controller reads current keyboard input and calculates axial speeds. Immediate speeds are posted to robot. So, the robot is actually controlled by WASD keys.

The original tasks are located in the `./tasks/` directory.

## Building

To build all the labs at once run `./build_demos.sh` script.

Specific lab can be removed in root CMake file, but it'll require clearing of the build folder.

Ensure all ros2 deps are installed in the system.

## Running

- lab 1:
  1. Run `./run_turtle.sh` to run robot simulator.
  1. Run `./run_demo_1.sh` to run controller.
  1. See the turtle is moving to some position.

- lab 2:
  1. Run `./run_turtle.sh` to run robot simulator.
  1. Run `./run_demo_2.sh` to run controller.
  1. Run `./run_demo_input_2.sh` to run input controller.
  1. Input a count of positions in the input controller terminal.
  1. See the turtle is moving to the specified positions one-by-one in the input order.

- lab 3:
  1. Run robot simulator (`vehicle_blue` model, SDF world is located in `./demo_world/` directory).
  1. Run `./run_demo_3.sh` to run input controller.
  1. See the robot can be controlled by WASD keys. Be accurate! It can reach a really big speed, so, you'll miss the control. Forward speed has logic just like a real car. That means once you reach some speed, it will deccelerate very slowly. For fast slow down you should hold the backward control key (`S`).
