# Automated Rodent Control System

Graduation project, B.Sc. in Computer Networks and Communication, King Faisal University (2025).

A remote-controlled robot car that helps farmers detect and deter rodents without chemical poison. It patrols automatically using sensors, aims a laser turret at detected targets, and reports its sensor status to the cloud.

## Features
- **Remote control**: drive the car (forward, back, left, right) with a wireless RF remote
- **Auto mode**: PIR motion sensors detect movement, then a stepper-mounted ultrasonic sensor scans for the target and fires the laser
- **Manual turret**: rotate the turret left/right and fire the laser from the remote
- **Cloud monitoring**: PIR sensor status is sent over 433 MHz RF to an ESP32, then to the Arduino Cloud dashboard
- **GPS + GSM**: the car can send its location by SMS when requested

## Hardware
- Arduino Mega (car) and Arduino (remote controller)
- ESP32 (cloud gateway)
- L298N motor driver and DC motors
- 4x PIR motion sensors
- HC-SR04 ultrasonic sensor
- Stepper motor (turret)
- Laser module
- 433 MHz RF transmitter/receiver
- SIM900 GSM module and GPS module

## Project Structure
| File | Description |
|------|-------------|
| `CarCode/CarCode.ino` | Main car code: motors, sensors, turret, laser, GPS/GSM |
| `RemoteController/RemoteControllerCode.ino` | Remote with 8 buttons that sends commands over RF |
| `ArduinoCloud/ArduinoCloudCode.ino` | ESP32 code that receives PIR data and uploads it to Arduino Cloud |
| `docs/MileStone4.docx` | Full project report |

## Libraries
`RadioHead (RH_ASK)`, `Stepper`, `TinyGPSPlus`, `Arduino IoT Cloud`

## How It Works
1. The remote sends a one-letter command (F, B, L, R, S, X, Y, C, D) over 433 MHz RF.
2. The car receives it and moves or controls the turret.
3. In auto mode, the PIR sensors trigger a scan and the laser fires at objects within range.
4. The car sends PIR status over RF, and the ESP32 forwards it to the cloud dashboard.

## Note
Wi-Fi credentials and cloud secrets are not included. Create your own `thingProperties.h` and `arduino_secrets.h` in Arduino Cloud.


