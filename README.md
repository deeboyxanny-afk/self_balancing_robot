# self_balancing_robot
an open source two-wheeled self-balancing robot simulation developed using webots  and c++. implements PID-based balance control,with the goal of providing an accessible platform for learning,experimentation and robotics development.
# Self-Balancing Robot Simulation


## Project Overview

This project explores the design and simulation of a two-wheeled self-balancing robot. The robot uses feedback control to maintain an upright position while balancing on two wheels.

## Technologies Used

- Webots Robotics Simulator
- C++
- PID Control
- Gyroscope and Accelerometer (simulated IMU)

## Project Structure

```text
self_balancing_robot/
├── controllers/
│   └── my_controller2/
│       ├── Makefile
│       └── my_controller2.cpp
├── worlds/
│   └── room.wbt
└── README.md
```

## Installation

1. Install Webots.
2. Download or clone this repository.
3. Extract the downloaded project.
4. Open `worlds/room.wbt` in Webots.
5. Run the simulation.

## Control System

The robot uses PID-based feedback control to regulate its tilt angle and maintain balance.

## Future Improvements

- Cascaded PID control.
- Speed regulation.
- Wireless movement control.
- Physical implementation using ESP32 and MPU6050.

## Contributions

Contributions, suggestions and improvements are welcome.
