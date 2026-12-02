# 4-DOF Robotic Arm Controller

Object-oriented firmware prototype for controlling a 4-axis robotic arm on **ESP32** using **ESP-IDF** and **Wokwi**.

## Architecture & Features
* **OOP Hardware Abstraction:** Decoupled hardware drivers (`Stick`, `Servo`) from business logic (`Controller`).
* **PWM Servo Control:** 50 Hz hardware PWM generation via the ESP32 `LEDC` peripheral to drive 4 servo joints (base, shoulder, elbow, claw).
* **Dual-Axis Analog Input:** 12-bit ADC reading (`adc_oneshot`) for two analog joysticks with deadzone handling.
* **Simulation Ready:** Configured for Wokwi (`wokwi.toml`, `diagram.json`) with PlatformIO CLI workflow.