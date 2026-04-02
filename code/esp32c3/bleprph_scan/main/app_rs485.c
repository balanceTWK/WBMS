#include "driver/uart.h"
#include "app_rs485.h"

int app_rs485_init(void)
{
    uart_config_t uart_config;

    uart_config.baud_rate = 115200;
    uart_config.data_bits = UART_DATA_8_BITS,
    uart_config.parity = UART_PARITY_DISABLE,
    uart_config.stop_bits = UART_STOP_BITS_1,
    uart_config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    uart_config.source_clk = SOC_MOD_CLK_APB,

    // uart_driver_delete(UART_NUM_0);
    uart_driver_install(UART_NUM_0, 1024, 1024, 0, 0, 0);
    uart_param_config(UART_NUM_0, &uart_config);
    uart_set_pin(UART_NUM_0, 21, 20, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    return 0;
}
