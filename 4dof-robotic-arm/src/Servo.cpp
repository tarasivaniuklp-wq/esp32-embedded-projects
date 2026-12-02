#include "Servo.hpp"

void Servo::init() {
    ledc_timer_config_t timer_cfg = {};
    timer_cfg.speed_mode = LEDC_LOW_SPEED_MODE;
    timer_cfg.clk_cfg = LEDC_AUTO_CLK;
    timer_cfg.freq_hz = 100;
    timer_cfg.timer_num = this->timer;
    timer_cfg.duty_resolution = LEDC_TIMER_14_BIT;
    ledc_timer_config(&timer_cfg);

    ledc_channel_config_t channel_cfg = {};
    channel_cfg.channel = this->channel;
    channel_cfg.duty = 0;
    // channel_cfg.intr_type = LEDC_INTR_DISABLE;
    channel_cfg.gpio_num = this->pin;
    channel_cfg.speed_mode = LEDC_LOW_SPEED_MODE;
    channel_cfg.timer_sel = this->timer;
    ledc_channel_config(&channel_cfg);
}

void Servo::set_angle(float angle) {
    if (angle < 0.0f) angle = 0.0f;
    if (angle > 180.0f) angle = 180.0f;

    this->cur_angle = angle;

    const uint32_t min_duty = 410;
    const uint32_t max_duty = 2048;

    uint32_t duty = min_duty + (uint32_t)(((max_duty - min_duty) / 180.0f) * angle);

    ledc_set_duty(LEDC_LOW_SPEED_MODE, this->channel, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, this->channel);
}