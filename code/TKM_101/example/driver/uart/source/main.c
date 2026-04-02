/**
 * @file         main.c
 * @brief        uart example.
 * @version      v0.1
 * @author       jack.lee (jack.lee@taolink-tech.com)
 * @date         2023-06-20
 *
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd, All Rights Reserved.
 *
 * Change Logs:
 * Date               Author          Notes
 * 2023-06-20         jack.lee        first implementation
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "uart_hal.h"
#include "eclic_hal.h"
#include "tk_delay.h"
#include "tk_printf.h"

#define MS_UART UART1

uint8_t buf[1024] = {0};

static void uart1_isr_rx_callback(uint8_t status);
static void uart1_isr_tx_callback(uint8_t status);
/**
 * @brief        main function
 * @param[in]    none
 * @return       int
 */
int main(void)
{
    sysctrl_sysclk_select(SYSCLK_OSC32M);

    // set GPIO Multiplex Function
    if ((uint32_t)MS_UART == (uint32_t)UART0)
    {
        sysctrl_gpiomux_set(GPIO_A6, IO_UART0_RXD);
        sysctrl_gpiomux_set(GPIO_A7, IO_UART0_TXD);
    }
    else if ((uint32_t)MS_UART == (uint32_t)UART1)
    {
        sysctrl_gpiomux_set(GPIO_A6, IO_UART1_RXD);
        sysctrl_gpiomux_set(GPIO_A7, IO_UART1_TXD);
    }

    uart_config_t config;
    config.baud_rate   = BAUD_RATE_115200;
    config.word_length = DATA_BITS_8;
    config.stop_bits   = STOP_BITS_1;
    config.parity      = PARITY_NONE;

    uart_init(MS_UART, config);
    char *cp1 = "hello TK8610\r\n";
    uart_write(MS_UART, (uint8_t *)cp1, sizeof("hello TK8610\r\n") - 1);
    /* Output example information */
    tk_printf("-- Uart Example --\r\n");
    uart_read_int(MS_UART, buf, 30, uart1_isr_rx_callback);

    /* ECLIC init */
    eclic_priority_group_set(ECLIC_PRIGROUP_LEVEL0_PRIO3);
    eclic_irq_enable(UART1_IRQn, 0, 2);
    eclic_global_interrupt_enable();
    char *cp2 = "tx int send!\r\n";
    uart_write_int(MS_UART, (uint8_t *)cp2, sizeof("tx int send!\r\n") - 1,
                   uart1_isr_tx_callback);
    tk_delay_ms(2000);
    while (1)
    {
        tk_printf("buf = %s\r\n", buf);
        tk_delay_ms(5000);
    }
}

static void uart1_isr_rx_callback(uint8_t status)
{
    tk_printf("callback buf = %s\r\n", buf);
    memset(buf, 0, sizeof(buf));
    uart_read_int(MS_UART, buf, 30, uart1_isr_rx_callback);
}

static void uart1_isr_tx_callback(uint8_t status)
{
    tk_printf("tx done!\r\n");
}
