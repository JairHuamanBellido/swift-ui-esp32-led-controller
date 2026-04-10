#pragma once

#define WIFI_TAG "wifi_ap"
#define WIFI_SSID "mi-esp32-jair"
#define WIFI_PASS "password123"
#define WIFI_CHANNEL 1
#define MAX_CLIENTS 4

// Solo el prototipo, sin cuerpo
void wifi_init_ap(void);
