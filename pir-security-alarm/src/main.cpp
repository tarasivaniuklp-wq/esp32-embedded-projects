#include <stdio.h>
#include <string.h>

#include "driver/gpio.h"
#include "esp_event.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"

#define GREEN_LED GPIO_NUM_4
#define YELLOW_LED GPIO_NUM_18
#define RED_LED GPIO_NUM_19
#define BTN_1 GPIO_NUM_13
#define BUZZER GPIO_NUM_5
#define PIR GPIO_NUM_21

#define WIFI_SSID "Your ssid"
#define WIFI_PASS "Your password"

const char* TAG = "MAIN";
httpd_handle_t server = NULL;
volatile int mod = 0;  // 0. Вимкнено  1. На охороні  2. Тривога

void init_buzzer() {
    gpio_reset_pin(BUZZER);
    gpio_set_direction(BUZZER, GPIO_MODE_OUTPUT);
    gpio_set_level(BUZZER, 0);
}

void buzzer_on() { gpio_set_level(BUZZER, 1); }

void buzzer_off() { gpio_set_level(BUZZER, 0); }

void nvs_init() {
    esp_err_t ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
}

void gpio_pins_init() {
    gpio_reset_pin(GREEN_LED);
    gpio_reset_pin(YELLOW_LED);
    gpio_reset_pin(RED_LED);
    gpio_reset_pin(PIR);
    gpio_reset_pin(BTN_1);

    gpio_set_direction(GREEN_LED, GPIO_MODE_OUTPUT);
    gpio_set_direction(YELLOW_LED, GPIO_MODE_OUTPUT);
    gpio_set_direction(RED_LED, GPIO_MODE_OUTPUT);
    gpio_set_direction(BTN_1, GPIO_MODE_INPUT);
    gpio_set_direction(PIR, GPIO_MODE_INPUT);

    gpio_set_pull_mode(BTN_1, GPIO_PULLUP_ONLY);
}

void wifi_init_sta() {
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_config_t wifi_cfg = {};
    memset(&wifi_cfg, 0, sizeof(wifi_cfg));

    snprintf((char*)wifi_cfg.sta.ssid, sizeof(wifi_cfg.sta.ssid), "%s", WIFI_SSID);
    snprintf((char*)wifi_cfg.sta.password, sizeof(wifi_cfg.sta.password), "%s", WIFI_PASS);

    wifi_mode_t wifi_mod = WIFI_MODE_STA;
    esp_wifi_set_mode(wifi_mod);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_cfg);

    esp_wifi_start();
    esp_wifi_connect();
}

esp_err_t arm_handler(httpd_req_t* req) {
    mod = 1;
    const char* resp = "<h1>Сигналізацію поставлено на охорону!</h1><p><a href='/'><button>Назад</button></a></p>";
    httpd_resp_set_type(req, "text/html; charset=utf-8");
    httpd_resp_send(req, resp, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

esp_err_t disarm_handler(httpd_req_t* req) {
    mod = 0;
    const char* resp = "<h1>Сигналізацію знято з охорони!</h1><p><a href='/'><button>Назад</button></a></p>";
    httpd_resp_set_type(req, "text/html; charset=utf-8");
    httpd_resp_send(req, resp, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

esp_err_t index_html_handler(httpd_req_t* req) {
    const char* status_str = "ЗНЯТО З ОХОРОНИ";
    if (mod == 1) {
        status_str = "НА ОХОРОНІ";
    } else if (mod == 2) {
        status_str = "УВАГА: ТРИВОГА!";
    }

    char html_page[512];
    snprintf(html_page, sizeof(html_page),
             "<!DOCTYPE html><html><head><meta charset='utf-8'></head><body>"
             "<h1>Система Охорони ESP32</h1>"
             "<p>Стан: <b>%s</b></p>"
             "<a href='/alarm/arm'><button>Поставити на охорону</button></a> "
             "<a href='/alarm/disarm'><button>Зняти з охорони</button></a>"
             "</body></html>",
             status_str);
    httpd_resp_send(req, html_page, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

void conect_to_server() {
    httpd_uri_t uri_arm = {.uri = "/alarm/arm", .method = HTTP_GET, .handler = arm_handler, .user_ctx = NULL};
    httpd_uri_t uri_disarm = {.uri = "/alarm/disarm", .method = HTTP_GET, .handler = disarm_handler, .user_ctx = NULL};
    httpd_uri_t uri_index = {.uri = "/", .method = HTTP_GET, .handler = index_html_handler, .user_ctx = NULL};
    httpd_register_uri_handler(server, &uri_arm);
    httpd_register_uri_handler(server, &uri_disarm);
    httpd_register_uri_handler(server, &uri_index);
}

httpd_handle_t httpd_server_start() {
    httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
    if (httpd_start(&server, &cfg) == ESP_OK) {
        conect_to_server();
        return server;
    }
    return NULL;
}

void change_mod(int green, int yellow, int red) {
    gpio_set_level(GREEN_LED, green);
    gpio_set_level(YELLOW_LED, yellow);
    gpio_set_level(RED_LED, red);
}

extern "C" void app_main() {
    gpio_pins_init();
    nvs_init();
    wifi_init_sta();
    httpd_server_start();
    init_buzzer();

    int last_btn_state = 1;
    int tiks = 0;

    bool yellow_led_state = false;
    bool red_led_state = false;

    change_mod(1, 0, 0);

    uint16_t arming_tiks = 0;

    while (true) {
        int btn1_state = gpio_get_level(BTN_1);

        if (last_btn_state == 1 && btn1_state == 0) {
            if (mod == 0) {
                mod = 1;
                yellow_led_state = true;
                change_mod(0, 1, 0);
            } else {
                mod = 0;
                change_mod(1, 0, 0);
            }
            tiks = 0;
            arming_tiks = 0;
            vTaskDelay(pdMS_TO_TICKS(150));
        }

        if (mod == 0) {
            change_mod(1, 0, 0);
            buzzer_off();
            arming_tiks = 0;
        } else if (mod == 1) {
            if (arming_tiks <= 400) {
                arming_tiks++;
            }

            if (arming_tiks > 400 && gpio_get_level(PIR) == 1) {
                arming_tiks = 0;
                mod = 2;
                red_led_state = true;
                tiks = 0;
            }

            gpio_set_level(GREEN_LED, 0);
            gpio_set_level(RED_LED, 0);
            buzzer_off();

            if (tiks % 25 == 0) {
                yellow_led_state = !yellow_led_state;
                gpio_set_level(YELLOW_LED, yellow_led_state);
            }
        } else if (mod == 2) {
            gpio_set_level(GREEN_LED, 0);
            gpio_set_level(YELLOW_LED, 0);

            if (tiks % 5 == 0) {
                red_led_state = !red_led_state;
                gpio_set_level(RED_LED, red_led_state);

                if (red_led_state) {
                    buzzer_on();
                } else {
                    buzzer_off();
                }
            }
        }

        last_btn_state = btn1_state;
        tiks++;
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}