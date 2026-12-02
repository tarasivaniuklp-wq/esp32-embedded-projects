#include "ir-sensor.hpp"

volatile bool is_trigered = false;

static void IRAM_ATTR ir_isr_handler(void* param) { is_trigered = true; }

void IRSensor::init() {
    gpio_reset_pin(pin);
    gpio_set_direction(pin, GPIO_MODE_INPUT);
    gpio_set_pull_mode(pin, GPIO_PULLUP_ONLY);

    gpio_set_intr_type(pin, GPIO_INTR_NEGEDGE);

    gpio_install_isr_service(0);

    gpio_isr_handler_add(pin, ir_isr_handler, NULL);
}
