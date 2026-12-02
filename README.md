# ESP32 Embedded C++ Projects

A collection of firmware prototypes for **ESP32** built with **C++17**, **ESP-IDF**, **FreeRTOS**, and **PlatformIO**, focusing on object-oriented hardware abstraction and low-level peripheral control.

## Projects

* **[`4dof-robotic-arm`](./4dof-robotic-arm)** — Object-oriented controller (`Stick`, `Servo`, `Controller`) for a 4-axis robotic arm using 50 Hz hardware PWM (`LEDC`) and 12-bit dual-axis analog joysticks (`adc_oneshot`). Configured for Wokwi simulation.
* **[`smart-sensor-lamp`](./smart-sensor-lamp)** — Touchless smart lighting controller featuring IR gesture detection via hardware interrupts (`IRAM_ATTR`), ambient light sensing (12-bit ADC), and an embedded HTTP/REST server with frontend assets compiled directly into the firmware binary.
* **[`oled-turtle-game`](./oled-turtle-game)** — Side-scrolling obstacle runner game on an OLED display (`I2C`) utilizing hardware timers and ESP32 Deep Sleep power management.
* **[`pir-security-alarm`](./pir-security-alarm)** — Wi-Fi-enabled motion detection alarm prototype with a PIR sensor, buzzer alerts, and an embedded web control interface.

## Tech Stack
* **Languages:** C++17, HTML/CSS/JS (embedded web assets)
* **Frameworks & RTOS:** ESP-IDF, FreeRTOS (tasks, queues, hardware interrupts), PlatformIO
* **Peripherals & Protocols:** LEDC (PWM), ADC, GPIO Interrupts, I2C, Wi-Fi / HTTP

## Build & Simulation
Each project can be compiled via PlatformIO CLI (`pio run`) and tested either on physical ESP32 hardware or in the **Wokwi Simulator** (for projects containing `wokwi.toml` and `diagram.json`).
