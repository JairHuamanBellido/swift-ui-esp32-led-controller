idf_component_register(SRCS "wifi_setup_ap.c" "mqtt.c" "hello_world_main.c" "led_control.c"
                       PRIV_REQUIRES spi_flash esp_driver_gpio esp_wifi nvs_flash mqtt
                       INCLUDE_DIRS "")
