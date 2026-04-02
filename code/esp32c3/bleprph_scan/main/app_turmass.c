#include "driver/uart.h"
#include "esp_log.h"
#include "app_turmass.h"

#define DEBUG_FLAG 1

#if 0
#include <stdio.h>
#define BALANCE_LOG(...) printf(__VA_ARGS__)
#else
#define BALANCE_LOG(...)
#endif

static QueueHandle_t uart1_queue;

static void turmass_task(void *arg)
{
    uart_event_t event;


    uint8_t data[256] = "AT+RST\r\n";
    uart_write_bytes(UART_NUM_1, (const char*) data, 8);
    while (1)
    {
        while (1)
        {
            static int count = 0;
            count += 1000;
            uart_write_bytes(UART_NUM_1, (const char*) data, 8);
            uart_write_bytes(UART_NUM_0, (const char*) data, 8);
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
        
        if (xQueueReceive(uart1_queue, (void *)&event, (TickType_t)portMAX_DELAY))
        {
            switch (event.type)
            {
            case UART_DATA:
                uart_read_bytes(UART_NUM_1, data, event.size, portMAX_DELAY);
                // uart_write_bytes(UART_NUM_0, (const char*) data, event.size);
                break;
            case UART_FIFO_OVF:
                uart_flush_input(UART_NUM_1);
                xQueueReset(uart1_queue);
                break;
            case UART_BUFFER_FULL:
                uart_flush_input(UART_NUM_1);
                xQueueReset(uart1_queue);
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

int app_turmass_init(void)
{
    uart_config_t uart_config;

    uart_config.baud_rate = 115200;
    uart_config.data_bits = UART_DATA_8_BITS,
    uart_config.parity = UART_PARITY_DISABLE,
    uart_config.stop_bits = UART_STOP_BITS_1,
    uart_config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    uart_config.source_clk = SOC_MOD_CLK_APB,

    uart_driver_install(UART_NUM_1, 1024, 1024, 15, &uart1_queue, 0);
    uart_param_config(UART_NUM_1, &uart_config);
    uart_set_pin(UART_NUM_1, 6, 7, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    xTaskCreate(turmass_task, "turmass_task", 1024, NULL, 10, NULL);
    return 0;
}
