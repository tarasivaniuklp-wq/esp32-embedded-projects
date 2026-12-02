# OLED Obstacle Runner Game

Side-scrolling obstacle avoidance game built for **ESP32** and an **SSD1306 OLED** display using **C++** and **ESP-IDF**.

## Architecture & Features
* **I2C Graphics:** Real-time frame rendering and sprite movement on a monochrome OLED display.
* **Hardware Timers & Input:** Responsive button jump controls and obstacle spawning driven by ESP32 timers.
* **Power Management:** Implements ESP32 Deep Sleep mode with external wakeup after game-over idle timeout.