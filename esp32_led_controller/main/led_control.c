#include "led_control.h"

#include "driver/gpio.h"
#include "esp_log.h"

#define LED_GPIO GPIO_NUM_2

static const char *LED_TAG = "LED";

void led_init(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    gpio_config(&io_conf);
    gpio_set_level(LED_GPIO, 0);

    ESP_LOGI(LED_TAG, "LED initialized on GPIO %d", LED_GPIO);
}

void led_set_state(bool is_on)
{
    gpio_set_level(LED_GPIO, is_on ? 1 : 0);
    ESP_LOGI(LED_TAG, "LED %s", is_on ? "ON" : "OFF");
}
