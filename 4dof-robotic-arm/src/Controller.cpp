#include "Controller.hpp"

void Controller::init() {
    ESP_LOGI(TAG, "Process started!");
    run();
}
void Controller::process_cmd(Servo* s, float delta) {
    float new_angle = s->get_angle() + delta;

    if (new_angle > 180.0f) new_angle = 180.0f;
    if (new_angle < 0.0f) new_angle = 0.0f;

    s->set_angle(new_angle);
}
void Controller::run() {
    int tick = 0;  // Лічильник для логів
    while (true) {
        // 1. Читаємо сирі дані з ADC
        int lx_raw = left_stick->get_x();
        int ly_raw = left_stick->get_y();
        int rx_raw = right_stick->get_x();
        int ry_raw = right_stick->get_y();

        // 2. Рахуємо зміщення (delta)
        float lx = map_adc_to_delta(lx_raw);
        float ly = map_adc_to_delta(ly_raw);
        float rx = map_adc_to_delta(rx_raw);
        float ry = map_adc_to_delta(ry_raw);

        // 3. Відправляємо команди на сервоприводи
        process_cmd(this->base_servo, lx);
        process_cmd(this->shoulder_servo, ly);
        process_cmd(this->elbow_servo, rx);
        process_cmd(this->claw_servo, ry);

        // 4. Друкуємо лог кожні 10 циклів (раз на 500 мс), щоб не спамити консоль
        if (tick++ % 10 == 0) {
            ESP_LOGI(TAG, "ADC | LX: %d, LY: %d, RX: %d, RY: %d", lx_raw, ly_raw, rx_raw, ry_raw);
            ESP_LOGI(TAG, "ANG | Base: %.1f, Shoulder: %.1f, Elbow: %.1f, Claw: %.1f", base_servo->get_angle(),
                     shoulder_servo->get_angle(), elbow_servo->get_angle(), claw_servo->get_angle());
        }

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
float Controller::map_adc_to_delta(int adc_val) {
    if (adc_val > 1800 && adc_val < 2200) {
        return 0.0f;
    }

    float max_step = 3.0f;

    if (adc_val <= 1800) {
        return -max_step * ((1800.0f - adc_val) / 1800.0f);
    } else {
        return max_step * ((adc_val - 2200.0f) / (4095.0f - 2200.0f));
    }
}