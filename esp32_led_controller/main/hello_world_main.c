#include <stdio.h>
#include "nvs_flash.h"
#include "esp_log.h"
#include "wifi_setup_ap.h"
#include "mqtt.h"
#include "led_control.h"

void app_main(void)
{
    ESP_LOGI("SYSTEM ESP32", "Initiating System");

    // Initialize NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    led_init();
    wifi_init_ap();
    mqtt_init();

    ESP_LOGI("APP", "ESP32 ready. MQTT topics: %s -> ON, %s -> OFF",
             MQTT_TOPIC_LED_ON, MQTT_TOPIC_LED_OFF);
}
