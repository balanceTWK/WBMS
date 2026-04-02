/**
 * @file         main.c
 * @brief        timer example.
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
#include <string.h>

#include "tk_delay.h"
#include "tk_printf.h"
#include "uart_hal.h"
#include "timer_hal.h"
#include "eclic_hal.h"

#define MS_UART      UART1
#define LED1_PWM_NUM GPIO_B0
#define LED2_PWM_NUM GPIO_B1

static void tim_callback(void);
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
    tk_printf("-- Timer Example --\r\n");
    /*timer init*/
    timer_init(TIMER1, 10000000, CNTMODE_WRAPPING);
    timer_register_callback(TIMER1, tim_callback);
    timer_enable(TIMER1);

    eclic_priority_group_set(ECLIC_PRIGROUP_LEVEL0_PRIO3);
    eclic_irq_enable(TIMER1_IRQn, 0, 0);
    eclic_global_interrupt_enable();

    while (1)
    {

    }
}

static void tim_callback(void)
{
    tk_printf("tim1 timeout!\r\n");
}
