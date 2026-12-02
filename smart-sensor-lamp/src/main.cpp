#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ir-sensor.hpp"
#include "lamp.hpp"
#include "light-sensor.hpp"
#include "nvs_flash.h"
#include "web_server.hpp"

int dark_threshold = 1400;

esp_err_t nvs_init() {
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NEW_VERSION_FOUND || err == ESP_ERR_NVS_NO_FREE_PAGES) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);
    return ESP_OK;
}

extern "C" void app_main() {
    nvs_init();

    bool lamp_is_on = false;

    Lamp lamp(GPIO_NUM_26);
    IRSensor ir_sensor(GPIO_NUM_4);
    LightSensor light_sensor(ADC_CHANNEL_6);
    WebServer web_server(&lamp, &light_sensor, &lamp_is_on);

    lamp.init();
    ir_sensor.init();
    light_sensor.init();

    web_server.init(&lamp, &light_sensor, &lamp_is_on);
    web_server.server_start();

    bool last_btn_state = 1;
    TickType_t last_change = 0;
    int press_time = 0;
    bool auto_mod_able = false;
    bool long_press_handled = false;

    while (true) {
        int light_val = light_sensor.read_raw();
        bool current_btn_state = gpio_get_level(BTN_PIN);

        // --- ОБРОБКА КНОПКИ ---
        if (current_btn_state == 0) {
            press_time += 50;
            if (press_time >= 3000 && !long_press_handled) {
                auto_mod_able = !auto_mod_able;
                long_press_handled = true;
                ESP_LOGI("MAIN", "Авто-режим змінено: %d", auto_mod_able);
            }
        } else {
            press_time = 0;
            long_press_handled = false;
        }

        // --- АВТО-ВВІМКНЕННЯ У ТЕМРЯВІ ---
        if (auto_mod_able && !lamp_is_on && light_val > 3500) {
            if ((xTaskGetTickCount() - last_change) > pdMS_TO_TICKS(500)) {
                lamp.on();
                lamp_is_on = true;
                last_change = xTaskGetTickCount();
            }
        }

        // --- КОРОТКЕ НАТИСКАННЯ КНОПКИ ---
        if (current_btn_state == 0 && last_btn_state == 1 && press_time < 3000 && !long_press_handled) {
            lamp_is_on = !lamp_is_on;
            if (lamp_is_on)
                lamp.on();
            else
                lamp.off();
            last_change = xTaskGetTickCount();
        }

        // --- ПОМАХ РУКОЮ ---
        if (is_trigered) {
            is_trigered = false;
            if ((xTaskGetTickCount() - last_change) > pdMS_TO_TICKS(500)) {
                if (!lamp_is_on && light_val > dark_threshold) {
                    lamp.on();
                    lamp_is_on = true;
                } else if (lamp_is_on) {
                    lamp.off();
                    lamp_is_on = false;
                }
                last_change = xTaskGetTickCount();
            }
        }

        last_btn_state = current_btn_state;
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}