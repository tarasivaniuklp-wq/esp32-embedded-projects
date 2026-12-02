# Smart Sensor Lamp (ESP32)

Touchless smart lighting controller built with **C++17**, **ESP-IDF**, and **FreeRTOS** on ESP32.

## Architecture & Features
* **Hardware Interrupts:** Gesture detection via an IR obstacle sensor using falling-edge GPIO interrupts (`IRAM_ATTR`) with software debouncing.
* **Ambient Light Sensing:** 12-bit ADC photoresistor readings to trigger automatic activation only below a configurable darkness threshold.
* **Embedded Web Server:** Built-in HTTP server and REST API with frontend assets (`HTML/CSS/JS`) embedded directly into the firmware binary.
* **OOP Design:** Modular `IRSensor` and peripheral classes separated from main control tasks.