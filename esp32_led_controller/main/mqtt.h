#pragma once

#define MQTT_BROKER_URI     "mqtt://192.168.4.2:1883"
#define MQTT_TOPIC_LED_ON   "led/on"
#define MQTT_TOPIC_LED_OFF  "led/off"
#define MQTT_TOPIC_LED_LEGACY_ON "led/data"
#define MQTT_CLIENT_ID      "esp32_led_controller"

static const char *MQTT_TAG = "MQTT";

void mqtt_init(void);
