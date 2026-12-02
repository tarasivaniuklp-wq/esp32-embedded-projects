#pragma once
#include "driver/gpio.h"
#include "driver/ledc.h"

class Servo {
private:
    gpio_num_t pin;
    ledc_channel_t channel;
    ledc_timer_t timer;
    float cur_angle = 90.0f;

public:
    Servo(gpio_num_t p, ledc_channel_t ch, ledc_timer_t tmr) : pin(p), channel(ch), timer(tmr) {}
    void init();
    void set_angle(float angle);
    float get_angle() { return cur_angle; }
};