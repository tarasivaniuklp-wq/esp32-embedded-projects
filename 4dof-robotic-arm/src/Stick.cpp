#include "Stick.hpp"

void Stick::init() {
    adc_oneshot_chan_cfg_t channel_cfg = {};
    channel_cfg.atten = ADC_ATTEN_DB_12;
    channel_cfg.bitwidth = ADC_BITWIDTH_12;

    adc_oneshot_config_channel(*adc_handle, x_channel, &channel_cfg);
    adc_oneshot_config_channel(*adc_handle, y_channel, &channel_cfg);
}
int Stick::get_x() {
    int raw = 0;
    esp_err_t err = adc_oneshot_read(*adc_handle, x_channel, &raw);
    if (err == ESP_OK) {
        return raw;
    }
    return 0;
}
int Stick::get_y() {
    int raw = 0;
    esp_err_t err = adc_oneshot_read(*adc_handle, y_channel, &raw);
    if (err == ESP_OK) {
        return raw;
    }
    return 0;
}