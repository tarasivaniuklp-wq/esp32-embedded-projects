#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "driver/rtc_io.h"
#include "esp_sleep.h"

#define BTN_PIN GPIO_NUM_4
#define GREEN_LED GPIO_NUM_18

const char* M_TAG = "GAME_MAIN";
const char* TAG = "OLED";

// Повний шрифт 5x7 (ASCII 32 - 126). Кожен рядок — один символ (5 стовпчиків)
const unsigned char font5x7[][5] = {
    {0x00, 0x00, 0x00, 0x00, 0x00},  // space (32)
    {0x00, 0x00, 0x4f, 0x00, 0x00},  // !
    {0x00, 0x07, 0x00, 0x07, 0x00},  // "
    {0x14, 0x7f, 0x14, 0x7f, 0x14},  // #
    {0x24, 0x2a, 0x7f, 0x2a, 0x12},  // $
    {0x23, 0x13, 0x08, 0x64, 0x62},  // %
    {0x36, 0x49, 0x55, 0x22, 0x50},  // &
    {0x00, 0x05, 0x03, 0x00, 0x00},  // '
    {0x00, 0x1c, 0x22, 0x41, 0x00},  // (
    {0x00, 0x41, 0x22, 0x1c, 0x00},  // )
    {0x14, 0x08, 0x3e, 0x08, 0x14},  // *
    {0x08, 0x08, 0x3e, 0x08, 0x08},  // +
    {0x00, 0x50, 0x30, 0x00, 0x00},  // ,
    {0x08, 0x08, 0x08, 0x08, 0x08},  // -
    {0x00, 0x60, 0x60, 0x00, 0x00},  // .
    {0x20, 0x10, 0x08, 0x04, 0x02},  // /
    {0x3e, 0x51, 0x49, 0x45, 0x3e},  // 0 (48)
    {0x00, 0x42, 0x7f, 0x40, 0x00},  // 1
    {0x42, 0x61, 0x51, 0x49, 0x46},  // 2
    {0x21, 0x41, 0x45, 0x4b, 0x31},  // 3
    {0x18, 0x14, 0x12, 0x7f, 0x10},  // 4
    {0x27, 0x45, 0x45, 0x45, 0x39},  // 5
    {0x3c, 0x4a, 0x49, 0x49, 0x30},  // 6
    {0x01, 0x71, 0x09, 0x05, 0x03},  // 7
    {0x36, 0x49, 0x49, 0x49, 0x36},  // 8
    {0x06, 0x49, 0x49, 0x29, 0x1e},  // 9
    {0x00, 0x36, 0x36, 0x00, 0x00},  // :
    {0x00, 0x56, 0x36, 0x00, 0x00},  // ;
    {0x08, 0x14, 0x22, 0x41, 0x00},  // <
    {0x24, 0x24, 0x24, 0x24, 0x24},  // =
    {0x00, 0x41, 0x22, 0x14, 0x08},  // >
    {0x02, 0x01, 0x51, 0x09, 0x06},  // ?
    {0x32, 0x49, 0x79, 0x41, 0x3e},  // @
    {0x7e, 0x11, 0x11, 0x11, 0x7e},  // A (65)
    {0x7f, 0x49, 0x49, 0x49, 0x36},  // B
    {0x3e, 0x41, 0x41, 0x41, 0x22},  // C
    {0x7f, 0x41, 0x41, 0x22, 0x1c},  // D
    {0x7f, 0x49, 0x49, 0x49, 0x41},  // E
    {0x7f, 0x09, 0x09, 0x09, 0x01},  // F
    {0x3e, 0x41, 0x49, 0x49, 0x7a},  // G
    {0x7f, 0x08, 0x08, 0x08, 0x7f},  // H
    {0x00, 0x41, 0x7f, 0x41, 0x00},  // I
    {0x20, 0x40, 0x41, 0x3f, 0x01},  // J
    {0x7f, 0x08, 0x14, 0x22, 0x41},  // K
    {0x7f, 0x40, 0x40, 0x40, 0x40},  // L
    {0x7f, 0x02, 0x0c, 0x02, 0x7f},  // M
    {0x7f, 0x04, 0x08, 0x10, 0x7f},  // N
    {0x3e, 0x41, 0x41, 0x41, 0x3e},  // O
    {0x7f, 0x09, 0x09, 0x09, 0x06},  // P
    {0x3e, 0x41, 0x51, 0x21, 0x5e},  // Q
    {0x7f, 0x09, 0x19, 0x29, 0x46},  // R
    {0x46, 0x49, 0x49, 0x49, 0x31},  // S
    {0x01, 0x01, 0x7f, 0x01, 0x01},  // T
    {0x3f, 0x40, 0x40, 0x40, 0x3f},  // U
    {0x1f, 0x20, 0x40, 0x20, 0x1f},  // V
    {0x3f, 0x40, 0x38, 0x40, 0x3f},  // W
    {0x63, 0x14, 0x08, 0x14, 0x63},  // X
    {0x07, 0x08, 0x70, 0x08, 0x07},  // Y
    {0x61, 0x51, 0x49, 0x45, 0x43},  // Z
    {0x00, 0x7f, 0x41, 0x41, 0x00},  // [
    {0x02, 0x04, 0x08, 0x10, 0x20},  /*     \    */
    {0x00, 0x41, 0x41, 0x7f, 0x00},  // ]
    {0x04, 0x02, 0x01, 0x02, 0x04},  // ^
    {0x40, 0x40, 0x40, 0x40, 0x40},  // _
    {0x00, 0x01, 0x02, 0x04, 0x00},  // `
    {0x20, 0x54, 0x54, 0x54, 0x78},  // a (97)
    {0x7f, 0x48, 0x44, 0x44, 0x38},  // b
    {0x38, 0x44, 0x44, 0x44, 0x20},  // c
    {0x38, 0x44, 0x44, 0x48, 0x7f},  // d
    {0x38, 0x54, 0x54, 0x54, 0x18},  // e
    {0x08, 0x7e, 0x09, 0x01, 0x02},  // f
    {0x0c, 0x52, 0x52, 0x52, 0x3e},  // g
    {0x7f, 0x08, 0x04, 0x04, 0x7b},  // h
    {0x00, 0x44, 0x7d, 0x40, 0x00},  // i
    {0x20, 0x40, 0x44, 0x3d, 0x00},  // j
    {0x7f, 0x10, 0x28, 0x44, 0x00},  // k
    {0x00, 0x41, 0x7f, 0x40, 0x00},  // l
    {0x7c, 0x04, 0x18, 0x04, 0x78},  // m
    {0x7c, 0x08, 0x04, 0x04, 0x78},  // n
    {0x38, 0x44, 0x44, 0x44, 0x38},  // o
    {0x7c, 0x14, 0x14, 0x14, 0x08},  // p
    {0x08, 0x14, 0x14, 0x18, 0x7c},  // q
    {0x7c, 0x08, 0x04, 0x04, 0x08},  // r
    {0x48, 0x54, 0x54, 0x54, 0x20},  // s
    {0x04, 0x3f, 0x44, 0x40, 0x20},  // t
    {0x3c, 0x40, 0x40, 0x20, 0x7c},  // u
    {0x1c, 0x20, 0x40, 0x20, 0x1c},  // v
    {0x3c, 0x40, 0x30, 0x40, 0x3c},  // w
    {0x44, 0x28, 0x10, 0x28, 0x44},  // x
    {0x0c, 0x50, 0x50, 0x50, 0x3c},  // y
    {0x44, 0x64, 0x54, 0x4c, 0x44},  // z
    {0x00, 0x08, 0x36, 0x41, 0x00},  // {
    {0x00, 0x00, 0x7f, 0x00, 0x00},  // |
    {0x00, 0x41, 0x36, 0x08, 0x00},  // }
    {0x0E, 0x1F, 0x3E, 0x1F, 0x0E}   // Символ сердечка ❤️ (~)
};

class OLED_display {
private:
    uint8_t framebuffer[1024];
    i2c_master_dev_handle_t dev_handle = nullptr;

    esp_err_t oled_send_command(uint8_t cmd) {
        uint8_t buffer[2] = {0x00, cmd};
        return i2c_master_transmit(dev_handle, buffer, 2, 1000);
    }

public:
    esp_err_t init() {
        i2c_master_bus_config_t bus_config;
        memset(&bus_config, 0, sizeof(bus_config));
        bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
        bus_config.glitch_ignore_cnt = 7;
        bus_config.i2c_port = I2C_NUM_0;
        bus_config.scl_io_num = GPIO_NUM_22;
        bus_config.sda_io_num = GPIO_NUM_21;

        i2c_master_bus_handle_t bus_handle;

        esp_err_t err = i2c_new_master_bus(&bus_config, &bus_handle);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "Помилка в ініціалізації шини!");
            return err;
        }
        ESP_LOGI(TAG, "Ініціалізація шини успішно!");

        i2c_device_config_t dev_config;
        memset(&dev_config, 0, sizeof(dev_config));
        dev_config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
        dev_config.device_address = 0x3C;
        dev_config.scl_speed_hz = 400000;

        err = i2c_master_bus_add_device(bus_handle, &dev_config, &dev_handle);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "Помилка в додаванні екрану до шини!");
            return err;
        }
        ESP_LOGI(TAG, "Екран додано успішно!");

        oled_send_command(0xAE);
        oled_send_command(0xA1);
        oled_send_command(0xC8);
        oled_send_command(0x8D);
        oled_send_command(0x14);
        oled_send_command(0xAF);

        oled_clear_buffer();

        return ESP_OK;
    }

    void oled_clear_buffer() { memset(&framebuffer, 0, sizeof(framebuffer)); }
    void oled_update() {
        for (int page = 0; page < 8; page++) {
            uint8_t temp_buffer[129];
            temp_buffer[0] = 0x40;
            memcpy(temp_buffer + 1, &framebuffer[page * 128], 128);
            oled_send_command(0xB0 + page);
            oled_send_command(0x00);
            oled_send_command(0x10);
            i2c_master_transmit(dev_handle, temp_buffer, 129, 1000);
        }
    }
    void turn_off() { oled_send_command(0xAE); }
    void oled_draw_pixel(int x, int y, bool color) {
        if (x >= 128 || x < 0 || y >= 64 || y < 0) return;
        int index = (y / 8) * 128 + x;
        int bit = y % 8;
        if (color) {
            framebuffer[index] |= (1 << bit);
        } else {
            framebuffer[index] &= ~(1 << bit);
        }
    }
    void draw_char(int x, int y, char c) {
        int f_ind = c - ' ';
        for (int col = 0; col < 5; col++) {
            for (int row = 0; row < 7; row++) {
                bool pixel_on = ((font5x7[f_ind][col] >> row) & 1);
                oled_draw_pixel(x + col, y + row, pixel_on);
            }
        }
    }
    void draw_str(int x, int y, const char* str) {
        while (*str) {
            draw_char(x, y, *str);
            x += 6;
            ++str;
        }
    }
};

class Turtle {
private:
    // const char* model_code = "0001";
    int vertical_speed = 0;
    int x = 38;
    int y = 37;
    const int width = 16;
    const int height = 11;
    bool is_jump = false;
    const uint16_t turtle_model[11] = {0x03C6, 0x0469, 0x0C3B, 0x1819, 0x101E, 0x3008,
                                       0x7FFC, 0xCF14, 0x0A2C, 0x1638, 0x3870};

public:
    int get_x() { return x; }
    int get_y() { return y; }
    int get_width() { return width; }
    int get_height() { return height; }
    bool get_jump_info() { return is_jump; }
    void jump() {
        if (!is_jump) {
            is_jump = true;
            vertical_speed = -7;
        }
    }
    void reset() {
        is_jump = false;
        y = 37;
    }
    void update() {
        if (is_jump) {
            y += vertical_speed;
            vertical_speed += 1;

            if (y >= 37) {
                y = 37;
                is_jump = false;
                vertical_speed = 0;
            }
        }
    }
    void draw(OLED_display& display) {
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                display.oled_draw_pixel(x + (width - 1 - j), y + i, (turtle_model[i] >> j) & 1);
            }
        }
    }
};
class Coral {
private:
    int x = 128;
    int y = 36;
    const int width = 8;
    const int height = 11;
    int speed = 3;
    const char* model_code = "0001";
    const uint8_t coral_model[11] = {0x04, 0x08, 0x98, 0xD8, 0xF9, 0x3E, 0x1C, 0xD3, 0x7C, 0x38, 0x10};

public:
    int get_x() { return x; }
    int get_y() { return y; }
    int get_width() { return width; }
    int get_height() { return height; }

    void increas_speed(int speed) { this->speed += speed; }
    void reset() {
        x = 128;
        speed = 3;
    }
    void update() {
        x -= speed;
        if (x < -8) {
            x = 128;
        }
    }
    void draw(OLED_display& display) {
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                display.oled_draw_pixel(x + i, y + j, (coral_model[j] >> (7 - i)) & 1);
            }
        }
    }
};
class Sea {
private:
    bool darck_mod = false;

public:
    void update() {}
    void draw(OLED_display& display) {
        for (int x = 0; x < 128; x++) {
            display.oled_draw_pixel(x, 48, true);
        }
    }
};
class Game {
private:
    OLED_display display;
    Turtle turtle;
    Coral coral;
    Sea sea;
    int score = 0;
    int prev_score = 0;
    int jump_bonus = 100;
    int speed_increasing_coef = 2;
    char score_buf[24];
    bool prev_btn_state = true;
    bool game_over = false;
    bool btn_jast_pressed = false;
    uint32_t button_press_ticks = 0;
    uint32_t idle_ticks = 0;

public:
    void update_seabed() {}
    bool check_colition() {
        if (turtle.get_x() + turtle.get_width() > coral.get_x() &&
            coral.get_y() < turtle.get_y() + turtle.get_height() &&
            turtle.get_x() < coral.get_x() + coral.get_width()) {
            return true;
        }
        return false;
    }
    void restart() {
        score = 0;
        game_over = false;
        idle_ticks = 0;
        turtle.reset();
        coral.reset();
    }

    void go_to_sleep() {
        display.turn_off();

        gpio_set_level(GREEN_LED, 0);

        while (gpio_get_level(BTN_PIN) == 0) {
            vTaskDelay(pdMS_TO_TICKS(20));
        }
        vTaskDelay(pdMS_TO_TICKS(100));

        rtc_gpio_init(BTN_PIN);
        rtc_gpio_set_direction(BTN_PIN, RTC_GPIO_MODE_INPUT_ONLY);
        rtc_gpio_pullup_en(BTN_PIN);
        rtc_gpio_pulldown_dis(BTN_PIN);

        rtc_gpio_hold_en(BTN_PIN);

        esp_sleep_enable_ext0_wakeup(BTN_PIN, 0);

        ESP_LOGI("GAME", "Засинаємо...");
        esp_deep_sleep_start();
    }
    void init() {
        rtc_gpio_hold_dis(BTN_PIN);
        ESP_ERROR_CHECK(display.init());
        gpio_set_direction(BTN_PIN, GPIO_MODE_INPUT);
        gpio_set_pull_mode(BTN_PIN, GPIO_PULLUP_ONLY);
        gpio_reset_pin(GREEN_LED);
        gpio_set_direction(GREEN_LED, GPIO_MODE_OUTPUT);
    }
    void run() {
        bool was_jump = false;
        display.draw_char(8, 8, '0');
        bool coral_passed = false;

        while (true) {
            bool cur_btn_state = gpio_get_level(BTN_PIN);
            bool btn_just_pressed = (!cur_btn_state && prev_btn_state);

            if (cur_btn_state == false) {
                button_press_ticks++;
                idle_ticks = 0;
                if (button_press_ticks > 60) {
                    go_to_sleep();
                }
            } else {
                button_press_ticks = 0;
                idle_ticks++;
            }

            if (game_over && idle_ticks > 300) {
                go_to_sleep();
            }

            if (game_over) {
                display.oled_clear_buffer();
                display.draw_str(32, 20, "GAME OVER!");

                snprintf(score_buf, sizeof(score_buf), "Score: %d", score);
                display.draw_str(32, 38, score_buf);
                display.oled_update();

                if (btn_just_pressed) {
                    restart();
                    coral_passed = false;
                }

                prev_btn_state = cur_btn_state;
                vTaskDelay(pdMS_TO_TICKS(33));
                continue;
            }

            if (btn_just_pressed) {
                was_jump = true;
                turtle.jump();
            }

            coral.update();
            turtle.update();
            sea.update();

            if (!coral_passed && (coral.get_x() + coral.get_width() < turtle.get_x())) {
                score += jump_bonus;
                coral_passed = true;

                if (score % 500 == 0) {
                    coral.increas_speed(1);
                }
            }

            if (coral.get_x() >= 128) {
                coral_passed = false;
            }

            if (check_colition()) {
                game_over = true;
            }

            display.oled_clear_buffer();

            sea.draw(display);
            turtle.draw(display);
            coral.draw(display);

            snprintf(score_buf, sizeof(score_buf), "%d", score);
            display.draw_str(5, 5, score_buf);

            display.oled_update();

            prev_btn_state = cur_btn_state;
            if (was_jump) {
                gpio_set_level(GREEN_LED, 1);
                vTaskDelay(pdMS_TO_TICKS(33));
                gpio_set_level(GREEN_LED, 0);
                was_jump = false;
            } else {
                vTaskDelay(pdMS_TO_TICKS(33));
            }
        }
    }
};
extern "C" void app_main() {
    Game game;
    game.init();
    game.run();
}