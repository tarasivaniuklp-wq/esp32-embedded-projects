#pragma once
#include "esp_adc/adc_oneshot.h"
class LightSensor {
private:
    adc_channel_t chanle;
    adc_oneshot_unit_handle_t handle;

public:
    LightSensor(adc_channel_t chanle_) : chanle(chanle_) {};
    void init();
    int read_raw();
};