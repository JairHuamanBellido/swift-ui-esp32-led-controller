#include "wifi_setup_ap.h"
#include "esp_mac.h"
#include "lwip/ip4_addr.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "esp_log.h"
#include "mqtt.h"

static void wifi_event_handler(void *arg, esp_event_base_t event_base,
                               int32_t event_id, void *event_data)
{

    if (event_base == WIFI_EVENT)
    {

        if (event_id == WIFI_EVENT_AP_STACONNECTED)
        {
            wifi_event_ap_staconnected_t *event = (wifi_event_ap_staconnected_t *)event_data;
            ESP_LOGI(WIFI_TAG, "station " MACSTR " join, AID=%d",
                     MAC2STR(event->mac), event->aid);
        }
        else if (event_id == WIFI_EVENT_AP_STADISCONNECTED)
        {
            wifi_event_ap_stadisconnected_t *event = (wifi_event_ap_stadisconnected_t *)event_data;
            ESP_LOGI(WIFI_TAG, "station " MACSTR " leave, AID=%d, reason=%d",
                     MAC2STR(event->mac), event->aid, event->reason);
        }
    }

    else if (event_base == IP_EVENT)
    {
        if (event_id == IP_EVENT_AP_STAIPASSIGNED)
        {
            ip_event_ap_staipassigned_t *ip_event = (ip_event_ap_staipassigned_t *)event_data;
            ESP_LOGI(WIFI_TAG, "IP Assigned by wifiControl: " IPSTR " )",
                     IP2STR(&ip_event->ip));
        }
    }
}

void wifi_init_ap(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    esp_netif_create_default_wifi_ap();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();

    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    // ✅ Registrar el handler ANTES de esp_wifi_start
    ESP_ERROR_CHECK(esp_event_handler_instance_register(
        WIFI_EVENT,
        ESP_EVENT_ANY_ID,
        &wifi_event_handler,
        NULL,
        NULL));

    ESP_ERROR_CHECK(esp_event_handler_instance_register(
        IP_EVENT,
        IP_EVENT_AP_STAIPASSIGNED,
        &wifi_event_handler,
        NULL,
        NULL));

    wifi_config_t wifi_config = {
        .ap = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASS,
            .channel = WIFI_CHANNEL,
            .ssid_len = strlen(WIFI_SSID),
            .max_connection = MAX_CLIENTS,
            .authmode = WIFI_AUTH_WPA2_PSK}};

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(WIFI_TAG, "AP INITIATED - SSDID: %s | Channel: %d | Max clientes: %d", WIFI_SSID, WIFI_CHANNEL, MAX_CLIENTS);
}