#include <string.h>
#include <stdlib.h>

#include "driver/uart.h"
#include "esp_log.h"
#include "app_turmass.h"
#include "app_localdata.h"
#include "app_rs485.h"
#include "freertos/queue.h"

#define DEBUG_FLAG 1

#define USE_DIRECT_TRANSFER 0

#if 0
#include <stdio.h>
#define BALANCE_LOG(...) printf(__VA_ARGS__)
#else
#define BALANCE_LOG(...)
#endif

static QueueHandle_t uart1_receive_queue;
static QueueHandle_t turmass_send_cache_queue = NULL;
static QueueHandle_t turmass_receive_cache_queue = NULL;
static SemaphoreHandle_t sequence_ok_semaphore = NULL;
static SemaphoreHandle_t turmass_return_ok_semaphore = NULL;
static SemaphoreHandle_t turmass_return_sendfinish_semaphore = NULL;
static SemaphoreHandle_t turmass_round_number_semaphore = NULL;

int StringToBuff(const char *str, uint32_t str_len, unsigned char *buf, uint32_t buf_len)
{
    // 检查输入参数的有效性
    if (str == NULL || buf == NULL || str_len == 0 || buf_len == 0)
    {
        return 0; // 返回错误代码表示输入参数无效
    }

    const char *p = str;
    uint32_t count = 0;

    // 逐个处理输入字符串中的字符
    while (*p != '\0' && count < (str_len / 2) && count < buf_len)
    {
        char high, low;

        // 处理高位字符
        if (*p >= '0' && *p <= '9')
        {
            high = *p - '0';
        }
        else if (*p >= 'A' && *p <= 'F')
        {
            high = *p - 'A' + 10;
        }
        else if (*p >= 'a' && *p <= 'f')
        {
            high = *p - 'a' + 10;
        }
        else
        {
            return count; // 遇到非法字符，返回已转换的个数
        }

        p++; // 移动到下一个字符

        // 处理低位字符
        if (*p >= '0' && *p <= '9')
        {
            low = *p - '0';
        }
        else if (*p >= 'A' && *p <= 'F')
        {
            low = *p - 'A' + 10;
        }
        else if (*p >= 'a' && *p <= 'f')
        {
            low = *p - 'a' + 10;
        }
        else
        {
            return count; // 遇到非法字符，返回已转换的个数
        }

        p++; // 移动到下一个字符

        // 将高位和低位字符组合成一个字节的十六进制值，并存储到输出缓冲区中
        buf[count] = (high << 4) | low;
        count++; // 更新已转换的个数
    }

    return count; // 返回已转换的个数
}

void tkm_101_write_bytes(const char *data, size_t len)
{
    uart_write_bytes(UART_NUM_1, (const char *)data, len);
}

void tkm_101_write_str(const char *data)
{
    uart_write_bytes(UART_NUM_1, (const char *)data, strlen(data));
}

volatile char response_str[64] = {"AT_OK"};

void tkm_101_write_at_send(const char *data, size_t len, int time_slot)
{
    static char buf[2048];
    static char send_buf[3 * 1024 + 128] = {0};
    static char temp[8];

    memset(buf, 0, sizeof(buf));
    memset(temp, 0, sizeof(temp));
    memset(send_buf, 0, sizeof(send_buf));
    for (int i = 0; i < len; i++)
    {
        sprintf(temp, "%02X", data[i]);
        strcat(buf, temp);
    }
    sprintf(send_buf, "AT+SENDB=%ld,%s\r\n", (long int)time_slot%HARD_TIMESLOT_NUMBERS + 1, buf);
    uart_write_bytes(UART_NUM_1, (const char *)send_buf, strlen(send_buf));
}

void tkm_101_write_at(const char *data, const char *desired_response)
{
    if (desired_response)
    {
        strncpy((char *)&response_str[0], desired_response, sizeof(response_str));
        xSemaphoreTake(turmass_return_ok_semaphore, 0);
        uart_write_bytes(UART_NUM_1, data, strlen(data));
        xSemaphoreTake(turmass_return_ok_semaphore, pdMS_TO_TICKS(15000));
        memset((void *)response_str, 0, sizeof(response_str));
    }
    else
    {
        memset((void *)response_str, 0, sizeof(response_str));
        uart_write_bytes(UART_NUM_1, data, strlen(data));
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

void tkm_101_wait(const char *desired_response)
{
    strncpy((char *)&response_str[0], desired_response, sizeof(response_str));
    xSemaphoreTake(turmass_return_ok_semaphore, pdMS_TO_TICKS(15000));
    memset((void *)response_str, 0, sizeof(response_str));
}

void tkm_101_init(void)
{
    vTaskDelay(pdMS_TO_TICKS(1000));
    tkm_101_write_at("AT+WORKMODE=82\r\n", "AT_PARAM_ERROR");
    tkm_101_write_at("AT+RSTPARA\r\n", "AT_OK");
    tkm_101_write_at("AT+FREQ=451125000\r\n", "AT_OK");
    tkm_101_write_at("AT+WORKMODE=32\r\n", "AT_OK");
    tkm_101_write_at("AT+CH=0,1,451125000\r\n", "AT_OK");
    tkm_101_write_at("AT+FRAMECFG=8,600,8,600,8,600,8,600,8,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600,7,600\r\n", "AT_OK");
    tkm_101_write_at("AT+TXP=13\r\n", "AT_OK");
    tkm_101_write_at("AT+RATE=18\r\n", "AT_OK");
    tkm_101_write_at("AT+NETSCAN=1\r\n", "PRESEND_READY");
    tkm_101_write_at("AT+RST\r\n", "TurMass");
    vTaskDelay(pdMS_TO_TICKS(1000));
    /* 最多支持 59 个时隙 */
    // tkm_101_write_at("AT+WORKMODE=81\r\n", "AT_OK");
}

void tkm_101_write_queue(const char *data, int len)
{
    for (int i = 0; i < len; i++)
    {
        if (pdPASS != xQueueSend(turmass_send_cache_queue, &data[i], portMAX_DELAY))
        {
            break;
        }
    }
}

void tkm_101_put_receive_queue(const char *data, int len)
{
    for (int i = 0; i < len; i++)
    {
        if (pdPASS != xQueueSend(turmass_receive_cache_queue, &data[i], pdMS_TO_TICKS(100)))
        {
            break;
        }
    }
}

int tkm_101_get_receive_queue(char *buf)
{
    if (pdTRUE == xQueueReceive(turmass_receive_cache_queue, buf, portMAX_DELAY))
    {
        return 1;
    }
    else
    {
        return 0;
    }
    return 0;
}

int bwps_ll_crc(struct app_turmass_data_t* data)
{
    uint32_t current_crc = 0;
    for (int i = 0; i < data->len; i++)
    {
        current_crc+=data->buf[i];
    }
    current_crc = ~current_crc;
    if(data->crc == current_crc)
    {
        return 0;
    }
    else
    {
        BALANCE_LOG("CRC ERROR\r\n");
        return 1;
    }
}

int app_get_turmass_data(struct app_turmass_data_t *data)
{
    int head_ok;
    int i;
    char *buf;
    buf = (char *)(data);

    head_ok = 0;
    i = 0;

    while (1)
    {
        tkm_101_get_receive_queue(&buf[i]);
        if (head_ok < 4)
        {
            if (buf[i] == 0xA5)
            {
                i++;
                head_ok++;
            }
            else
            {
                i = 0;
                head_ok = 0;
            }
        }
        else
        {
            i++;
        }
        if (i >= (sizeof(struct app_turmass_data_t)))
        {
            if(bwps_ll_crc(data) == 0)
            {
                break;
            }
            i = 0;
        }
    }

    return 0;
}

void app_release_turmass_round_number(void)
{
    BALANCE_LOG("%s:%d\r\n",__FUNCTION__,__LINE__);
    xSemaphoreGive(turmass_round_number_semaphore);
}

static void turmass_send_task(void *arg)
{
    // static uint8_t buf[600];
    static struct app_turmass_data_t data;
    uint32_t mac;
    uint32_t terminal_mode;
    app_localdata_read("terminal_mac", &mac);
    data.head = 0xA5A5A5A5;
    data.mac = mac;
    data.sequence = 0;

    tkm_101_init();
    while (1)
    {
        data.crc = 0;
        while (1)
        {
            if (pdTRUE == xQueueReceive(turmass_send_cache_queue, &(data.buf[data.len]), pdMS_TO_TICKS(500)))
            {
                data.crc = data.crc + data.buf[data.len];
                data.len++;
                if (data.len >= sizeof(data.buf))
                {
                    break;
                }
            }
            else if (data.len)
            {
                break;
            }
        }
#if USE_DIRECT_TRANSFER
        tkm_101_write_bytes((const char *)data.buf, data.len);
#else
        data.crc = ~(data.crc);
        data.time_slot = app_localdata_get_time_slot();
        terminal_mode = app_localdata_get_terminal_mode();
        if( 0 == terminal_mode)
        {
            xSemaphoreTake(turmass_round_number_semaphore, 0);
            xSemaphoreTake(turmass_round_number_semaphore, portMAX_DELAY);
            tkm_101_write_at_send((const char *)&data, data.len + 20, data.time_slot);
            memset(data.buf, 0, sizeof(data.buf));
            xSemaphoreTake(turmass_return_sendfinish_semaphore, pdMS_TO_TICKS(10000));
            data.sequence++;
            data.len = 0;
        }
        else
        {
            while (1)
            {            /* code */
                xSemaphoreTake(turmass_round_number_semaphore, 0);
                xSemaphoreTake(turmass_round_number_semaphore, portMAX_DELAY);
                xSemaphoreTake(sequence_ok_semaphore, 0);
                tkm_101_write_at_send((const char *)&data, data.len + 20, data.time_slot);
                xSemaphoreTake(turmass_return_sendfinish_semaphore, pdMS_TO_TICKS(10000));
                if(pdPASS == xSemaphoreTake(sequence_ok_semaphore, pdMS_TO_TICKS(20000)))
                {
                    memset(data.buf, 0, sizeof(data.buf));
                    data.sequence++;
                    data.len = 0;
                    break;
                }
            }
        }
#endif
    }
}

static void turmass_receive_task(void *arg)
{
    uart_event_t event;
    static uint8_t data[1024];
    static uint8_t data_temp[3 * 1024];
    static uint32_t data_temp_len = 0;
    static uint8_t str2hex_buff[2 * 1024];
    int len;
    static char *Data_head = NULL;
    int data_start = 0;
    static char *Data_end = NULL;

    while (1)
    {
        if (xQueueReceive(uart1_receive_queue, (void *)&event, (TickType_t)portMAX_DELAY))
        {
            switch (event.type)
            {
            case UART_DATA:
#if USE_DIRECT_TRANSFER
                len = uart_read_bytes(UART_NUM_1, data, event.size, 0);
                uart_write_bytes(UART_NUM_0, (const char *)data, len);
#else
                if (event.size <= sizeof(data))
                {
                    len = uart_read_bytes(UART_NUM_1, data, event.size, 0);
                    data[len] = 0;
                    if (response_str[0] != 0)
                    {
                        if (strstr((char *)(data), (char *)response_str) != NULL)
                        {
                            // BALANCE_LOG("xSemaphoreGive( turmass_return_ok_semaphore );\r\n");
                            xSemaphoreGive(turmass_return_ok_semaphore);
                        }
                    }
                    if (strstr((char *)(data), (char *)"+SEND_FINISH!") != NULL)
                    {
                        xSemaphoreGive(turmass_return_sendfinish_semaphore);
                    }

                    if (data_start == 0)
                    {
                        Data_head = strstr((char *)(data), ", Data");
                        if (Data_head)
                        {
                            data_start = 1;
                        }
                    }
                    else
                    {
                        Data_end = strstr((char *)(data), "\r\n");
                    }
                    if (data_start)
                    {
                        uint32_t temp_len;
                        if (Data_head)
                        {
                            temp_len = len - 7 - ((void *)Data_head - (void *)data);
                            memcpy(&data_temp[data_temp_len], &Data_head[7], temp_len);
                            data_temp_len += temp_len;
                            // uart_write_bytes(UART_NUM_0, (const char*)&Data_head[7],temp_len);
                            Data_head = 0;
                        }
                        else if (Data_end)
                        {
                            temp_len = ((void *)Data_end - (void *)data);
                            memcpy(&data_temp[data_temp_len], data, temp_len);
                            data_temp_len += temp_len;
                            // uart_write_bytes(UART_NUM_0, (const char*)data_temp, data_temp_len);
                            // printf("data_temp_len:%ld",data_temp_len);
                            data_temp_len = StringToBuff((const char *)data_temp, data_temp_len, (unsigned char *)str2hex_buff, sizeof(str2hex_buff));
                            tkm_101_put_receive_queue((const char *)str2hex_buff, data_temp_len);
                            data_temp_len = 0;
                            data_start = 0;
                            Data_end = 0;
                        }
                        else
                        {
                            temp_len = len;
                            memcpy(&data_temp[data_temp_len], data, temp_len);
                            data_temp_len += temp_len;
                            // uart_write_bytes(UART_NUM_0, (const char*)data, temp_len);
                        }
                    }
                }
#endif
                break;
            case UART_FIFO_OVF:
                uart_flush_input(UART_NUM_1);
                xQueueReset(uart1_receive_queue);
                break;
            case UART_BUFFER_FULL:
                uart_flush_input(UART_NUM_1);
                xQueueReset(uart1_receive_queue);
                break;
            case UART_BREAK:
                break;
            case UART_PARITY_ERR:
                break;
            case UART_FRAME_ERR:
                break;
            case UART_PATTERN_DET:
                break;
            default:
                BALANCE_LOG("uart event type: %d", event.type);
                break;
            }
        }
    }
}

void app_release_sequence_semaphore(void)
{
    xSemaphoreGive(sequence_ok_semaphore);
}

int app_turmass_init(void)
{
    uart_config_t uart_config;

    uart_config.baud_rate = 115200;
    uart_config.data_bits = UART_DATA_8_BITS;
    uart_config.parity = UART_PARITY_DISABLE;
    uart_config.stop_bits = UART_STOP_BITS_1;
    uart_config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
    uart_config.source_clk = SOC_MOD_CLK_APB;

    turmass_send_cache_queue = xQueueCreate(1024 * 5, 1);
    turmass_receive_cache_queue = xQueueCreate(1024 * 5, 1);

    turmass_return_ok_semaphore = xSemaphoreCreateBinary();
    turmass_return_sendfinish_semaphore = xSemaphoreCreateBinary();
    turmass_round_number_semaphore = xSemaphoreCreateBinary();
    sequence_ok_semaphore = xSemaphoreCreateBinary();

    uart_driver_install(UART_NUM_1, 1024 * 5, 1024 * 5, 30, &uart1_receive_queue, 0);
    uart_param_config(UART_NUM_1, &uart_config);
    uart_set_pin(UART_NUM_1, 6, 7, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    xTaskCreate(turmass_receive_task, "turmass_receive_task", 2048, NULL, 10, NULL);
    xTaskCreate(turmass_send_task, "turmass_send_task", 2048, NULL, 10, NULL);
    return 0;
}
