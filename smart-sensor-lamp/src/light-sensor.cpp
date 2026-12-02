#include "light-sensor.hpp"

void LightSensor::init() {
    adc_oneshot_unit_init_cfg_t init_cfg = {};
    init_cfg.clk_src = ADC_RTC_CLK_SRC_DEFAULT;
    init_cfg.unit_id = ADC_UNIT_1;

    adc_oneshot_new_unit(&init_cfg, &handle);

    adc_oneshot_chan_cfg_t chanle_cfg = {};
    chanle_cfg.bitwidth = ADC_BITWIDTH_12;
    chanle_cfg.atten = ADC_ATTEN_DB_12;

    adc_oneshot_config_channel(handle, chanle, &chanle_cfg);
}
int LightSensor::read_raw() {
    int val = 0;
    if (handle != NULL) {
        adc_oneshot_read(handle, chanle, &val);
    }
    return val;
}
