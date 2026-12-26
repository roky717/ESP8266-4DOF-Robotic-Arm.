# ESP8266-4DOF-Robotic-Arm.
A 4-DOF robotic arm controlled by ESP8266 with a web-based interface.
ESP8266 4-DOF Robotic Arm

A DIY 4 Degrees of Freedom (4-DOF) robotic arm controlled by an ESP8266 microcontroller through a web-based interface.

Project Overview

This project is a robotic arm prototype built using an ESP8266 and four SG90 servo motors. It provides browser-based control through a Wi-Fi access point hosted directly by the ESP8266.

The system supports manual control and an automatic movement sequence.

Hardware

- ESP8266 NodeMCU
- 4 × SG90 Servo Motors
- Robotic Arm Acrylic Kit
- Servo expansion board
- Jumper wires
- External power supply

Features

- Web-based robotic arm control
- Wi-Fi Access Point connectivity
- Manual servo positioning
- Automatic movement sequence
- Smooth arm movement
- Servo angle calibration
- Center position control

Control Interface

The web interface provides controls for:

- Base rotation
- Arm movement (two synchronized servos)
- Gripper movement
- Automatic mode
- Manual mode
- Center position

Pin Configuration

Component| ESP8266 Pin
Base Servo| D1
Arm Servo A| D2
Arm Servo B| D5
Gripper Servo| D6

Software

- Arduino IDE
- ESP8266WiFi
- ESP8266WebServer
- Servo Library

How It Works

The ESP8266 creates its own Wi-Fi access point. A user can connect to this network and access the robotic arm control interface through a web browser.

The ESP8266 processes incoming HTTP requests and adjusts the servo motor positions accordingly.

Project Status

Prototype completed.

Future Improvements

- More advanced movement sequences
- Improved servo calibration
- Additional control features
- Better mechanical stability

Author

Developed as an educational robotics project.
