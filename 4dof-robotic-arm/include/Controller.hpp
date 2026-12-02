#pragma once
#include "Servo.hpp"
#include "Stick.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
class Controller {
private:
    const char* TAG = "[Contriller]";
    Servo* base_servo;      // servo4 (платформа)
    Servo* shoulder_servo;  // servo3 (плече))
    Servo* elbow_servo;     // servo2 (лікоть)
    Servo* claw_servo;      // servo1 (клешня)
    Stick* left_stick;
    Stick* right_stick;

    float map_adc_to_delta(int adc_val);
    void run();

public:
    Controller(Servo* s_base, Servo* s_shoulder, Servo* s_elbow, Servo* s_claw, Stick* l_stick, Stick* r_stick)
        : base_servo(s_base),
          shoulder_servo(s_shoulder),
          elbow_servo(s_elbow),
          claw_servo(s_claw),
          left_stick(l_stick),
          right_stick(r_stick) {}
    void init();
    void process_cmd(Servo* s, float delta);
};