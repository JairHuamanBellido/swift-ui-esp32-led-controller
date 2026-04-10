#include "mqtt_client.h"
#include "mqtt.h"
#include "led_control.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_log.h"
#include "esp_mac.h"
#include <stdio.h>
#include <string.h>

static esp_mqtt_client_handle_t mqtt_client = NULL;

static bool mqtt_topic_equals(esp_mqtt_event_handle_t event, const char *topic)
{
    size_t topic_len = strlen(topic);

    return event->topic_len == (int)topic_len &&
           strncmp(event->topic, topic, topic_len) == 0;
} 

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{

    esp_mqtt_event_handle_t event = (esp_mqtt_event_handle_t)event_data;

    switch ((esp_mqtt_event_id_t)event_id)
    {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(MQTT_TAG, "MQTT CONNECTED");
        esp_mqtt_client_subscribe(mqtt_client, MQTT_TOPIC_LED_ON, 0);
        esp_mqtt_client_subscribe(mqtt_client, MQTT_TOPIC_LED_OFF, 0);
        esp_mqtt_client_subscribe(mqtt_client, MQTT_TOPIC_LED_LEGACY_ON, 0);
        break;

    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGI(MQTT_TAG, "MQTT Disconnected");
        break;

    case MQTT_EVENT_SUBSCRIBED:
        ESP_LOGI(MQTT_TAG, "📬 Subscribed to topic, msg_id=%d", event->msg_id);
        break;

    case MQTT_EVENT_UNSUBSCRIBED:
        ESP_LOGI(MQTT_TAG, "Unsubscribed from topic, msg_id=%d", event->msg_id);
        break;

    case MQTT_EVENT_PUBLISHED:
        ESP_LOGI(MQTT_TAG, "Message published, msg_id=%d", event->msg_id);
        break;

    case MQTT_EVENT_DATA:
        ESP_LOGI(MQTT_TAG, "Message received on topic %.*s", event->topic_len, event->topic);

        if (mqtt_topic_equals(event, MQTT_TOPIC_LED_ON) ||
            mqtt_topic_equals(event, MQTT_TOPIC_LED_LEGACY_ON))
        {
            led_set_state(true);
        }
        else if (mqtt_topic_equals(event, MQTT_TOPIC_LED_OFF))
        {
            led_set_state(false);
        }
        else
        {
            ESP_LOGW(MQTT_TAG, "Unhandled topic: %.*s", event->topic_len, event->topic);
        }
        break;

    default:
        ESP_LOGI(MQTT_TAG, "MQTT event: %d", event->event_id);
        break;
    }
}

void mqtt_init(void)
{
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = MQTT_BROKER_URI,
        .credentials.client_id = MQTT_CLIENT_ID
    };

    ESP_LOGI(MQTT_TAG, "Connecting to MQTT Broker: %s", MQTT_BROKER_URI);
    mqtt_client = esp_mqtt_client_init(&mqtt_cfg);

    esp_mqtt_client_register_event(mqtt_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(mqtt_client);
}
