#include "lamp.hpp"

void Lamp::init() {
    gpio_reset_pin(LAMP_PIN);
    gpio_reset_pin(BTN_PIN);
    gpio_reset_pin(LED_PIN);

    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(BTN_PIN, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BTN_PIN, GPIO_PULLUP_ONLY);
    gpio_set_direction(LAMP_PIN, GPIO_MODE_OUTPUT);

    gpio_set_level(LAMP_PIN, 1);
    gpio_set_level(LED_PIN, 0);
}
void Lamp::on() {
    gpio_set_level(LAMP_PIN, 0);
    gpio_set_level(LED_PIN, 1);
}
void Lamp::off() {
    gpio_set_level(LAMP_PIN, 1);
    gpio_set_level(LED_PIN, 0);
}
