#include "Controller.hpp"
#include "Servo.hpp"
#include "Stick.hpp"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"

const char* TAG = "[MAIN]";

extern "C" void app_main() {
    ESP_LOGI(TAG, "System booting up...");

    adc_oneshot_unit_handle_t adc_handle;
    adc_oneshot_unit_init_cfg_t init_config1 = {};
    init_config1.unit_id = ADC_UNIT_1;
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config1, &adc_handle));

    Stick left_stick(ADC_CHANNEL_4, ADC_CHANNEL_5, &adc_handle, GPIO_NUM_32, GPIO_NUM_33);
    Stick right_stick(ADC_CHANNEL_6, ADC_CHANNEL_7, &adc_handle, GPIO_NUM_34, GPIO_NUM_35);

    Servo base(GPIO_NUM_18, LEDC_CHANNEL_0, LEDC_TIMER_1);
    Servo shoulder(GPIO_NUM_19, LEDC_CHANNEL_1, LEDC_TIMER_1);
    Servo elbow(GPIO_NUM_21, LEDC_CHANNEL_2, LEDC_TIMER_1);
    Servo claw(GPIO_NUM_22, LEDC_CHANNEL_3, LEDC_TIMER_1);

    Controller controller(&base, &shoulder, &elbow, &claw, &left_stick, &right_stick);

    left_stick.init();
    right_stick.init();
    base.init();
    shoulder.init();
    elbow.init();
    claw.init();

    ESP_LOGI(TAG, "Starting Controller directly in main task...");

    controller.init();
}