# 4-DOF Robotic Arm for Pick-and-Place Operations

## Project Overview
This project focuses on the design and development of a 4-DOF robotic arm for automated pick-and-place operations. The system uses an ESP32 controller and four servo motors to perform controlled arm movements and object handling.

## Objectives
- Develop a low-cost 4-DOF robotic arm.
- Control the base, shoulder, elbow, and gripper movements.
- Implement basic forward kinematics.
- Demonstrate smooth joint-angle trajectories.
- Perform pick-and-place operations.

## Components Used
- ESP32 Controller
- Four Servo Motors
- Robotic Arm Links and Gripper
- 4 × AA Battery Pack
- Connecting Wires

## Software and Technologies
- Arduino IDE
- ESP32
- Servo Control (PWM)
- Forward Kinematics
- Inverse Kinematics (optional coordinate control)
- Trajectory Planning

## System Workflow
1. Program joint angles in Arduino IDE.
2. Upload the code to the ESP32.
3. Generate servo control signals.
4. Move the arm towards the object.
5. Grip and lift the object.
6. Transfer it to the target.
7. Release the object and return home.

## Mathematical Model
The project uses forward kinematics to estimate gripper position from joint angles and smooth joint-angle trajectories for controlled movement.

## Team Members
- Aswanthika A V
- Kabila P

## Institution
Vellore Institute of Technology, Chennai

## Applications
- Educational robotics
- Pick-and-place automation
- Robotics prototyping
- Basic industrial automation concepts
