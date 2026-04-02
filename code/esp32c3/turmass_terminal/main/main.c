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
#include "freertos/semphr.h"
#include "esp_random.h"

#include "app_rs485.h"
#include "app_ble.h"
#include "app_turmass.h"
#include "app_localdata.h"

#if 0
#include <stdio.h>
#define BALANCE_LOG(...) printf(__VA_ARGS__)
#else
#define BALANCE_LOG(...)
#endif

static struct app_turmass_data_t data;

void update_time_solt(void)
{
    uint32_t time_solt;
    uint32_t mac;
    struct bwps_beacon_data *general_data;

    time_solt = app_localdata_get_time_slot();
    if (time_solt)
    {
        BALANCE_LOG("time_solt:%ld\r\n", time_solt);
        return;
    }
    mac = app_localdata_get_mac();
    while (1)
    {
        app_get_turmass_data(&data);
        general_data = (struct bwps_beacon_data *)data.buf;
        if (general_data->type == 1)
        {
            for (int i = 0; i < sizeof(general_data->union_data.mac_data.mac_buf) / sizeof(uint32_t); i++)
            {
                if (general_data->union_data.mac_data.mac_buf[i] == mac)
                {
                    time_solt = 1 + i;
                }
            }
        }
        else if (general_data->type == 2)
        {
            for (int i = 0; i < sizeof(general_data->union_data.mac_data.mac_buf) / sizeof(uint32_t); i++)
            {
                if (general_data->union_data.mac_data.mac_buf[i] == mac)
                {
                    time_solt = 101 + i;
                }
            }
        }
        if (time_solt)
        {
            app_localdata_write("s_time_slot", time_solt);
            BALANCE_LOG("get time_solt:%ld\r\n", time_solt);
            break;
        }
        if (esp_random() % 3 == 0) /* 随机时间发送数据 */
        {
            app_release_turmass_round_number();
            tkm_101_write_queue((const char *)&mac, sizeof(mac));
            BALANCE_LOG("mac:0x%08lX send a request for a time slot.\r\n", mac);
        }
    }
}

void app_main(void)
{
    uint32_t time_solt;
    uint16_t sequence;
    uint32_t terminal_mode;
    uint16_t last_sequence = 10;
    struct bwps_beacon_data *general_data;

    app_localdata_init();
    app_rs485_init();
    app_turmass_init();
    app_ble_init();

    vTaskDelay(pdMS_TO_TICKS(1000));

    app_localdata_write("s_time_slot", 0);
    app_localdata_write("terminal_mode", 1);
    update_time_solt();

    time_solt = app_localdata_get_time_slot();
    terminal_mode = app_localdata_get_terminal_mode();
    while (1)
    {
        app_get_turmass_data(&data);
        general_data = (struct bwps_beacon_data *)data.buf;

        BALANCE_LOG("gateway mac:%08lX sequence:%d len:%d crc:0x%08lX type:%ld\r\n", data.mac, data.sequence, data.len, data.crc, general_data->type);
        if (terminal_mode)
        {
            if (general_data->type == 0)
            {
                sequence = general_data->union_data.sequence_data.sequence_buf[time_solt - 1];
                if (last_sequence != sequence)
                {
                    app_release_sequence_semaphore();
                    last_sequence = sequence;
                }
            }
        }
        if (general_data->type == 3)
        {
            rs485_write_queue((char *)general_data->union_data.raw_data.buf, sizeof(general_data->union_data.raw_data.buf));
        }
        if (time_solt / TIMESLOT_ROUNDS == data.sequence)
        {

            app_release_turmass_round_number();
        }
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}
// 2B 52 53 54 3A 20 6F 6B 0D 0A 41 54 5F 4F 4B FF 54 75 72 4D 61 73 73 2E 54 75 72 4D 61 73 73 2E 54 75 72 4D 61 73 73 2E 50 32 50 20 41 54 20 43 4D 44 21 0D 0A