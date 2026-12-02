
#pragma once
#include "creditents.h"
#include "esp_http_server.h"
#include "esp_wifi.h"
#include "lamp.hpp"
#include "light-sensor.hpp"

extern int dark_threshold;

class WebServer {
private:
    httpd_handle_t server = NULL;
    Lamp* lamp_ref = nullptr;
    LightSensor* light_ref = nullptr;
    bool* lamp_state_ref = nullptr;

public:
    void init(Lamp* lamp, LightSensor* light, bool* state);
    httpd_handle_t server_start();
    WebServer(Lamp* lamp_ref_, LightSensor* light_ref_, bool* lamp_state_ref_);
};