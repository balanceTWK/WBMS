/**
 * @file         main.c
 * @brief        rtc example.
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
#include "rtc_hal.h"
#include "eclic_hal.h"
#include "tk_delay.h"
#include "tk_printf.h"

#define MS_UART UART1

void rtc_callback(void);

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

    uart_config_t config;
    config.baud_rate   = BAUD_RATE_115200;
    config.word_length = DATA_BITS_8;
    config.stop_bits   = STOP_BITS_1;
    config.parity      = PARITY_NONE;

    uart_init(MS_UART, config);
    tk_printf("hello TK8610\r\n");
    /* Output example information */
    tk_printf("-- RTC Example --\r\n");
    rtc_enable();
    tk_printf("current value: 0x%08x\r\n", rtc_current_value_get());
    tk_delay_ms(1000);
    tk_printf("current value: 0x%08x\r\n", rtc_current_value_get());

    rtc_alarm_set(sysctrl_clk_calculate(RTC), rtc_callback);
    rtc_interrupt_enable();
    eclic_priority_group_set(ECLIC_PRIGROUP_LEVEL0_PRIO3);
    eclic_irq_enable(RTC_IRQn, 0, 3);
    eclic_global_interrupt_enable();

    while (1)
    {
        tk_printf("current value: 0x%08x\r\n", rtc_current_value_get());
        tk_delay_ms(1000);
    }
}

void rtc_callback(void)
{
    tk_printf("rtc irq!\r\n");
    rtc_alarm_set(sysctrl_clk_calculate(RTC), rtc_callback);
}
