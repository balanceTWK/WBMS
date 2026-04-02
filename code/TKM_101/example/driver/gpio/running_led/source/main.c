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
 * @brief        running led example.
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
#include "eclic_hal.h"
#include "watchdog_hal.h"
#include "gpio_hal.h"

#define MS_UART      UART1
#define LEDR_PIN_NUM GPIO_A0
#define LEDG_PIN_NUM GPIO_A1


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
    tk_printf("-- LED Example --\r\n");

    /* gpio init */
    sysctrl_gpiomux_set(LEDR_PIN_NUM, IO_GPIO);
    sysctrl_gpiomux_set(LEDG_PIN_NUM, IO_GPIO);
    gpio_init(LEDR_PIN_NUM);
    gpio_init(LEDG_PIN_NUM);
    gpio_dir_set(LEDR_PIN_NUM, GPIO_PIN_OUT);
    gpio_dir_set(LEDG_PIN_NUM, GPIO_PIN_OUT);

    while (1)
    {
        gpio_pin_write(LEDR_PIN_NUM, GPIO_PIN_RESET);
        gpio_pin_write(LEDG_PIN_NUM, GPIO_PIN_RESET);
        tk_delay_ms(200);
        gpio_pin_write(LEDR_PIN_NUM, GPIO_PIN_SET);
        gpio_pin_write(LEDG_PIN_NUM, GPIO_PIN_SET);
        tk_delay_ms(200);
    }
}
