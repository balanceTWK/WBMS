#include "app_localdata.h"

#define TAG "NVS"

static uint32_t mac;
static uint32_t terminal_mode;
static uint32_t reboot_times;
static uint32_t s_time_slot;

/*
 * @description	: 获取设备的出厂MAC地址
 * @param - 	: 无
 * @return 		: 无
 */
uint32_t get_device_mac(void)
{
    uint8_t addr_val[6] = {0};
    uint32_t mac_addr;

    esp_efuse_mac_get_default(addr_val);

    memcpy(&mac_addr, &addr_val[2], 4);
    ESP_LOGI(TAG, "mac_addr: %08X", (unsigned int)mac_addr);
    ESP_LOGI(TAG, "\n");

    return mac_addr;
}

/*
 * @description	: 读取键值所存储的数据，并返回读取的值
 * @param const char *key_name	: 键值名
 * @return 		: 读取到的数据
 */
int app_localdata_read(const char *key_name, uint32_t *out_buf)
{
    nvs_handle Terminal_handle;
    esp_err_t err;
    err = nvs_open("Terminal_Space", NVS_READWRITE, &Terminal_handle);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Error (%s) opening is Terminal_Space!\n", esp_err_to_name(err));
    }
    err = nvs_get_u32(Terminal_handle, key_name, out_buf);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Error (%s) reading (%s) is faild!\n", esp_err_to_name(err), key_name);
        nvs_close(Terminal_handle);

        return 0;
    }
    nvs_close(Terminal_handle);
    return 1;
}

/*
 * @description	: 获取设备的出厂MAC地址
 * @param const char *key_name	: 键值名
 * @param uint32_t value  :  写入的值
 * @return 		: 无
 */
void app_localdata_write(const char *key_name, uint32_t value)
{
    nvs_handle Terminal_handle;
    esp_err_t err;
    err = nvs_open("Terminal_Space", NVS_READWRITE, &Terminal_handle);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Error (%s) opening is Terminal_Space!\n", esp_err_to_name(err));
    }
    err = nvs_set_u32(Terminal_handle, key_name, value);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Error (%s) writing (%s) is faild!\n", esp_err_to_name(err), key_name);
    }
    nvs_commit(Terminal_handle);
    nvs_close(Terminal_handle);
}

uint32_t app_localdata_get_mac(void)
{
    app_localdata_read("terminal_mac", &mac);
    return mac;
}
uint32_t app_localdata_get_reboot_times(void)
{
    app_localdata_read("reboot_times", &reboot_times);
    return reboot_times;
}
uint32_t app_localdata_get_time_slot(void)
{
    app_localdata_read("s_time_slot", &s_time_slot);
    return s_time_slot;
}
uint32_t app_localdata_get_terminal_mode(void)
{
    app_localdata_read("terminal_mode", &terminal_mode);
    return terminal_mode;
}

void app_localdata_init(void)
{
    uint32_t flag;

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    flag = app_localdata_read("terminal_mode", &terminal_mode);
    if (flag == 0)
    {
        app_localdata_write("terminal_mode", 0);
    }

    flag = app_localdata_read("terminal_mac", &mac);
    if (flag == 0)
    {
        app_localdata_write("terminal_mac", get_device_mac());
    }
    flag = app_localdata_read("reboot_times", &reboot_times);
    if (flag == 0)
    {
        app_localdata_write("reboot_times", 1);
    }
    else
    {
        app_localdata_write("reboot_times", reboot_times + 1);
    }
    flag = app_localdata_read("s_time_slot", &s_time_slot);
    if (flag == 0)
    {
        app_localdata_write("s_time_slot", 0);
        s_time_slot = 0;
    }
}
