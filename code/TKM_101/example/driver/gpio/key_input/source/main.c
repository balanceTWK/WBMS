/*
 * @File: Default
 * @Author: jack.lee jack.lee@taolink-tech.com
 * @Date: 2023-06-19 16:32:13
 * @LastEditors: jack.lee jack.lee@taolink-tech.com
 * @Description: 
 * 
 * Copyright (c) 2023 by Shanghai Taolink Technologies Co., Ltd, All Rights Reserved. 
 */
/**
 * @file         main.c
 * @brief        key input example.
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

#include "tk86xx_mid.h"
#include "tk_delay.h"
#include "tk_printf.h"
#include "uart_hal.h"
#include "eclic_hal.h"
#include "watchdog_hal.h"
#include "gpio_hal.h"
#include "exti_hal.h"

#define MS_UART      UART1
#define KEY1_PIN_NUM GPIO_B0
#define LED1_PIN_NUM GPIO_A0

static void exit0_callback(void);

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
    tk_printf("-- GPIO Key Example --\r\n");
    /* gpio init */
    sysctrl_gpiomux_set(LED1_PIN_NUM, IO_GPIO);
    gpio_dir_set(LED1_PIN_NUM, GPIO_PIN_OUT);
    gpio_init(LED1_PIN_NUM);

    /* key init */
    sysctrl_gpiomux_set(KEY1_PIN_NUM, IO_B_EXTINT);

    /* eclic */
    exti_register_callback(EXTI_0, exit0_callback);
    exti_level_trigger_init(EXTI_0, EXTI_TYPE_LOW, 10);
    // exti_edge_trigger_init(EXTI_0, EXTI_TYPE_FALLING);
    exti_interrupt_enable(EXTI_0);

    eclic_priority_group_set(ECLIC_PRIGROUP_LEVEL0_PRIO3);
    eclic_irq_enable(EXTI0_IRQn, 0, 0);
    eclic_global_interrupt_enable();

    while (1)
    {
        gpio_pin_write(LED1_PIN_NUM, GPIO_PIN_RESET);
        tk_delay_ms(200);

        gpio_pin_write(LED1_PIN_NUM, GPIO_PIN_SET);
        tk_delay_ms(300);
    }
}

static void exit0_callback(void)
{
    tk_printf("exit0!\r\n");
}
