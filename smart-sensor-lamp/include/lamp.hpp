#pragma once
#include "driver/gpio.h"
#include "esp_log.h"

#define BTN_PIN GPIO_NUM_25
#define LED_PIN GPIO_NUM_27

class Lamp {
private:
    bool btn_state = true;
    gpio_num_t LAMP_PIN;

public:
    void init();
    void on();
    void off();
    Lamp(gpio_num_t LAMP_PIN_) : LAMP_PIN(LAMP_PIN_) {}
};