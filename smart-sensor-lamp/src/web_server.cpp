#include "web_server.hpp"

#include <cstdio>
#include <cstring>

#include "esp_log.h"

extern int dark_threshold;
static const char* TAG = "WEB_SERVER";

// Вказівники на асемблерні символи бінарного index.html
extern const uint8_t index_html_start[] asm("_binary_index_html_start");
extern const uint8_t index_html_end[] asm("_binary_index_html_end");

// Контекст для передачі вказавників у HTTP обробники
struct ServerCtx {
    Lamp* lamp;
    LightSensor* light;
    bool* lamp_state;
} g_server_ctx;

WebServer::WebServer(Lamp* lamp_ref_, LightSensor* light_ref_, bool* lamp_state_ref_)
    : lamp_ref(lamp_ref_), light_ref(light_ref_), lamp_state_ref(lamp_state_ref_) {};

// 1. GET / - Вшита сторінка
static esp_err_t index_html_handler(httpd_req_t* req) {
    size_t html_len = index_html_end - index_html_start;
    httpd_resp_set_type(req, "text/html");
    httpd_resp_send(req, (const char*)index_html_start, html_len);
    return ESP_OK;
}

// 2. GET /api/status - Живий стан у форматі JSON
static esp_err_t status_get_handler(httpd_req_t* req) {
    auto* ctx = (struct ServerCtx*)req->user_ctx;

    char json_response[128];
    snprintf(json_response, sizeof(json_response), "{\"lamp_on\":%s,\"raw_light\":%d,\"threshold\":%d}",
             *(ctx->lamp_state) ? "true" : "false", ctx->light->read_raw(), dark_threshold);

    httpd_resp_set_type(req, "application/json");
    httpd_resp_send(req, json_response, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

// 3. POST /api/toggle - Перемикання лампи
static esp_err_t toggle_post_handler(httpd_req_t* req) {
    auto* ctx = (struct ServerCtx*)req->user_ctx;
    *(ctx->lamp_state) = !(*(ctx->lamp_state));

    if (*(ctx->lamp_state)) {
        ctx->lamp->on();
    } else {
        ctx->lamp->off();
    }

    httpd_resp_send(req, "OK", 2);
    return ESP_OK;
}

// 4. POST /api/config - Зміна DARK_THRESHOLD
static esp_err_t config_post_handler(httpd_req_t* req) {
    char buf[100];
    int ret = httpd_req_recv(req, buf, sizeof(buf) - 1);
    if (ret > 0) {
        buf[ret] = '\0';
        int new_thresh = 0;
        if (sscanf(buf, "{\"threshold\":%d}", &new_thresh) == 1) {
            dark_threshold = new_thresh;
            ESP_LOGI(TAG, "Новий DARK_THRESHOLD: %d", dark_threshold);
        }
    }
    httpd_resp_send(req, "OK", 2);
    return ESP_OK;
}

void WebServer::init(Lamp* lamp, LightSensor* light, bool* state) {
    lamp_ref = lamp;
    light_ref = light;
    lamp_state_ref = state;

    g_server_ctx.lamp = lamp;
    g_server_ctx.light = light;
    g_server_ctx.lamp_state = state;

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_config_t wifi_cfg = {};
    snprintf((char*)wifi_cfg.sta.ssid, sizeof(wifi_cfg.sta.ssid), "%s", WIFI_SSID);
    snprintf((char*)wifi_cfg.sta.password, sizeof(wifi_cfg.sta.password), "%s", WIFI_PASS);

    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_cfg);
    esp_wifi_start();
    esp_wifi_connect();
}

httpd_handle_t WebServer::server_start() {
    httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
    cfg.max_uri_handlers = 8;

    if (httpd_start(&server, &cfg) == ESP_OK) {
        httpd_uri_t index_uri = {.uri = "/", .method = HTTP_GET, .handler = index_html_handler, .user_ctx = NULL};
        httpd_uri_t status_uri = {
            .uri = "/api/status", .method = HTTP_GET, .handler = status_get_handler, .user_ctx = &g_server_ctx};
        httpd_uri_t toggle_uri = {
            .uri = "/api/toggle", .method = HTTP_POST, .handler = toggle_post_handler, .user_ctx = &g_server_ctx};
        httpd_uri_t config_uri = {
            .uri = "/api/config", .method = HTTP_POST, .handler = config_post_handler, .user_ctx = &g_server_ctx};

        httpd_register_uri_handler(server, &index_uri);
        httpd_register_uri_handler(server, &status_uri);
        httpd_register_uri_handler(server, &toggle_uri);
        httpd_register_uri_handler(server, &config_uri);

        ESP_LOGI(TAG, "HTTP Сервер запущено!");
        return server;
    }
    return NULL;
}