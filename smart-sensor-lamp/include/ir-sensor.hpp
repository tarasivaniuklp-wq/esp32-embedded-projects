#pragma once
#include "driver/gpio.h"
#include "esp_attr.h"

extern volatile bool is_trigered;

class IRSensor {
private:
    gpio_num_t pin;

public:
    IRSensor(gpio_num_t pin_) : pin(pin_) {};
    void init();
};