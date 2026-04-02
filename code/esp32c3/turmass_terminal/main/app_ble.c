/*
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing,
 * software distributed under the License is distributed on an
 * "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
 * KIND, either express or implied.  See the License for the
 * specific language governing permissions and limitations
 * under the License.
 */

#include "esp_log.h"
#include "nvs_flash.h"
/* BLE */
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "console/console.h"
#include "services/gap/ble_svc_gap.h"

#include "app_ble.h"

#if 0
#include <stdio.h>
#define BALANCE_LOG(...) printf(__VA_ARGS__)
#else
#define BALANCE_LOG(...)
#endif

#define GATT_SVR_SVC_ALERT_UUID 0x1811

// extern void blink_led_ble_ctrl(uint32_t red, uint32_t green, uint32_t blue);

// void
// print_uuid(const ble_uuid_t *uuid)
// {

// }
// void
// print_bytes(const uint8_t *bytes, int len)
// {
//     int i;

//     for (i = 0; i < len; i++) {
//         BALANCE_LOG("%s0x%02x", i != 0 ? ":" : "", bytes[i]);
//     }
// }
void print_adv_fields(const struct ble_hs_adv_fields *fields)
{
    char s[BLE_HS_ADV_MAX_SZ];
    // int i;

    if (fields->name != NULL)
    {
        memcpy(s, fields->name, fields->name_len);
        s[fields->name_len] = '\0';
        // BALANCE_LOG("%s:%d\r\n", __FUNCTION__,__LINE__);
        if( 0 == strcmp(s,"Balance"))
        {
                BALANCE_LOG("%X",fields->uuids16[0].value);
            // BALANCE_LOG("    name(%scomplete)=%s\n",
            //             fields->name_is_complete ? "" : "in", s);

            // if (fields->uuids16 != NULL) {
            //     BALANCE_LOG("    uuids16(%scomplete)=",
            //                 fields->uuids16_is_complete ? "" : "in");
            //     for (i = 0; i < fields->num_uuids16; i++) {
            //         print_uuid(&fields->uuids16[i].u);
            //         BALANCE_LOG(" ");
            //     }
            //     BALANCE_LOG("\n");

            //     BALANCE_LOG("%X",fields->uuids16[0].value);

                
            //     if(fields->uuids16[0].value == 0xcc01)
            //     {
            //         blink_led_ble_ctrl(255,0,0);
            //     }
            //     else if(fields->uuids16[0].value == 0xcc02)
            //     {
            //         blink_led_ble_ctrl(0,255,0);
            //     }
            //     else if(fields->uuids16[0].value == 0xcc03)
            //     {
            //         blink_led_ble_ctrl(0,0,255);
            //     }
            //     else if(fields->uuids16[0].value == 0xcc04)
            //     {
            //         blink_led_ble_ctrl(60,18,6);
            //     }
            //     else if(fields->uuids16[0].value == 0xcc05)
            //     {
            //         blink_led_ble_ctrl(115,30,143);
            //     }
            //     else if(fields->uuids16[0].value == 0xcc06)
            //     {
            //         blink_led_ble_ctrl(255,255,255);
            //     }
            //     else if(fields->uuids16[0].value == 0xccFF)
            //     {
            //         blink_led_ble_ctrl(0,0,0);
            //     }

            //     BALANCE_LOG("\n");
            // }
        }

    }
}

static int bleprph_gap_event(struct ble_gap_event *event, void *arg)
{
    struct ble_hs_adv_fields fields;
    // BALANCE_LOG("%s:%d event->type=%d\n",__FUNCTION__,__LINE__,event->type);
    switch (event->type)
    {
    /* 接收到广播事件 */
    case BLE_GAP_EVENT_DISC:
        ble_hs_adv_parse_fields(&fields, event->disc.data,
                                event->disc.length_data);
        print_adv_fields(&fields);
        return 0;
    /* 终止扫描事件 */
    case BLE_GAP_EVENT_DISC_COMPLETE:
        /* 处理相关业务。。。 */
        return 0;
    default:

        return 0;
    }
}

static void bleprph_scan(void)
{
    uint8_t own_addr_type;
    /* set scan parameters */
    struct ble_gap_disc_params scan_params;

    ble_hs_id_infer_auto(0, &own_addr_type);

    /* 配置扫描间隔与扫描窗口 */
    scan_params.itvl = 500;
    scan_params.window = 250;
    /* 配置扫描过滤策略 */
    scan_params.filter_policy = 0;
    scan_params.filter_duplicates = 0;
    /* 配置扫描“有限发现设备” */
    scan_params.limited = 0;
    /* 配置扫描类型 */
    scan_params.passive = 1;
    /* 启动扫描，并注册 scan_event 回调函数 */
    ble_gap_disc(own_addr_type, BLE_HS_FOREVER, &scan_params, bleprph_gap_event, NULL);
}

static void bleprph_on_reset(int reason)
{
    BALANCE_LOG("Resetting state; reason=%d\n", reason);
}

static void bleprph_on_sync(void)
{
    bleprph_scan();
}

void bleprph_host_task(void *param)
{
    BALANCE_LOG("%s:%d\r\n", __FUNCTION__,__LINE__);
    nimble_port_run();

    nimble_port_freertos_deinit();
}

int app_ble_init(void)
{
    /* Initialize NVS — it is used to store PHY calibration data */
    esp_err_t ret = nvs_flash_init();
    BALANCE_LOG("%s:%d   ret:%d\r\n", __FUNCTION__,__LINE__,ret);
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        BALANCE_LOG("%s:%d   ret:%d\r\n", __FUNCTION__,__LINE__,ret);
        ret = nvs_flash_init();
    }

    ret = nimble_port_init();
    BALANCE_LOG("%s:%d   ret:%d\r\n", __FUNCTION__,__LINE__,ret);
    if (ret != ESP_OK)
    {
        BALANCE_LOG("%s:%d   ret:%d\r\n", __FUNCTION__,__LINE__,ret);
        return 0;
    }
    /* Initialize the NimBLE host configuration. */
    ble_hs_cfg.reset_cb = bleprph_on_reset;
    ble_hs_cfg.sync_cb = bleprph_on_sync;

    BALANCE_LOG("%s:%d   ret:%d\r\n", __FUNCTION__,__LINE__,ret);
    ble_svc_gap_device_name_set("wBMS_000000001");
    BALANCE_LOG("%s:%d   ret:%d\r\n", __FUNCTION__,__LINE__,ret);
    nimble_port_freertos_init(bleprph_host_task);

    return 0;
}
