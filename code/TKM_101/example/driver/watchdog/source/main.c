/**
 * @file         main.c
 * @brief        watchdong example.
 * @version      v0.1
 * @author       jack.lee (jack.lee@taolink-tech.com)
 * @date         2023-06-19
 * 
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd, All Rights Reserved.
 * 
 * Change Logs:
 * Date               Author          Notes
 * 2023-06-19         jack.lee        first implementation
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "uart_hal.h"
#include "watchdog_hal.h"
#include "eclic_hal.h"
#include "tk_delay.h"
#include "tk_printf.h"

#define MS_UART UART1

static void watchdog_callback(void);

/**
 * @brief        main function
 * @param[in]    none
 * @return       int
 */
int main(void)
{
    sysctrl_sysclk_select(SYSCLK_OSC32M);

    // set GPIO Multiplex Function
    if ((uint32_t)MS_UART == (uint32_t)UART1)
    {
        sysctrl_gpiomux_set(GPIO_A6, IO_UART1_RXD);
        sysctrl_gpiomux_set(GPIO_A7, IO_UART1_TXD);
    }
    else if ((uint32_t)MS_UART == (uint32_t)UART0)
    {
        sysctrl_gpiomux_set(GPIO_A6, IO_UART0_RXD);
        sysctrl_gpiomux_set(GPIO_A7, IO_UART0_TXD);
    }

    uart_config_t config;
    config.baud_rate   = BAUD_RATE_115200;
    config.word_length = DATA_BITS_8;
    config.stop_bits   = STOP_BITS_1;
    config.parity      = PARITY_NONE;

    uart_init(MS_UART, config);
    tk_printf("hello TK8610\r\n");
    /* Output example information */
    tk_printf("-- WatchDog Example --\r\n");
    /* watchdog init */
#if 1
    /* watchdog interrupt example */
    sysctrl_reset_peripheral(WDT);
    tk_delay_ms(1);
    watchdog_register_callback(watchdog_callback);
    watchdog_config(10000, WDT_DISABLE_RESET_MODE);
    watchdog_enable();

    /* ECLIC init */
    eclic_priority_group_set(ECLIC_PRIGROUP_LEVEL1_PRIO2);
    eclic_irq_enable(WDT_IRQn, 0, 0);
    eclic_global_interrupt_enable();
#else
    watchdog_config(10000, WTD_ENABLE_RESET_MODE);
    watchdog_enable();
#endif

    while (1)
    {
        tk_delay_ms(5000);
        watchdog_feed();
    }
}

static void watchdog_callback(void)
{
    tk_printf("enter watchdog callback!\r\n");
    tk_printf("exit watchdog callback!\r\n");
}
