#pragma once
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"

class Stick {
private:
    adc_channel_t x_channel;
    adc_channel_t y_channel;
    adc_oneshot_unit_handle_t* adc_handle;
    gpio_num_t x_pin;
    gpio_num_t y_pin;

public:
    Stick(adc_channel_t x_channel_, adc_channel_t y_channel_, adc_oneshot_unit_handle_t* adc_handle_, gpio_num_t x_pin_,
          gpio_num_t y_pin_)
        : x_channel(x_channel_), y_channel(y_channel_), adc_handle(adc_handle_), x_pin(x_pin_), y_pin(y_pin_) {}
    int get_x();
    int get_y();
    void init();
};
