# This file was automatically generated for projects
# without default 'CMakeLists.txt' file.

FILE(GLOB_RECURSE app_sources ${CMAKE_SOURCE_DIR}/src/*.*)

idf_component_register(
    SRCS 
        "main.cpp"
        "lamp.cpp"
        "ir-sensor.cpp"
        "light-sensor.cpp"
        "web_server.cpp"
        "html_resources.S"  
    INCLUDE_DIRS "."
    REQUIRES 
        esp_adc
        driver
        esp_http_server
        esp_wifi
        esp_netif
        esp_event
        nvs_flash    
)
