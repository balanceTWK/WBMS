#ifndef __APP_LOCALDATA_H_
#define __APP_LOCALDATA_H_

#include <stdio.h>
#include <string.h>
#include "esp_err.h"
#include "esp_efuse.h"
#include "esp_mac.h"
#include "nvs_flash.h"
#include "esp_log.h"

void app_localdata_init(void);
void app_localdata_write( const char *key_name, uint32_t value);
int app_localdata_read(const char *key_name,uint32_t *out_buf);
uint32_t app_localdata_get_mac(void);
uint32_t app_localdata_get_reboot_times(void);
uint32_t app_localdata_get_time_slot(void);
uint32_t app_localdata_get_terminal_mode(void);

#endif 