/* Blink Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "sdkconfig.h"

#include "led_strip.h"

#include "app_rs485.h"
#include "app_ble.h"
#include "app_turmass.h"

#define BLINK_GPIO 8

static led_strip_handle_t led_strip;

void blink_led_ble_ctrl(uint32_t red, uint32_t green, uint32_t blue)
{
    if ((red == 0) && (green == 0) && (blue == 0))
    {
        led_strip_clear(led_strip);
        return;
    }
    led_strip_set_pixel(led_strip, 0, red, green, blue);
    led_strip_refresh(led_strip);
}

static void led_init(void)
{
    /* LED strip initialization with the GPIO and pixels number*/
    led_strip_config_t strip_config = {
        .strip_gpio_num = BLINK_GPIO,
        .max_leds = 1, // at least one LED on board
    };
    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000, // 10MHz
        .flags.with_dma = false,
    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));

    /* Set all LED off to clear all pixels */
    led_strip_clear(led_strip);
}

void app_main(void)
{
    app_rs485_init();
    led_init();
    app_ble_init();
    app_turmass_init();
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
// 2B 52 53 54 3A 20 6F 6B 0D 0A 41 54 5F 4F 4B FF 54 75 72 4D 61 73 73 2E 54 75 72 4D 61 73 73 2E 54 75 72 4D 61 73 73 2E 50 32 50 20 41 54 20 43 4D 44 21 0D 0A 