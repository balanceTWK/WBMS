/**
 * @file         main.c
 * @brief        pwm example.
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
#include "pwm_hal.h"
#include "eclic_hal.h"
#include "tk_delay.h"
#include "tk_printf.h"

#define MS_UART      UART1
#define LED1_PWM_NUM GPIO_A0
#define LED2_PWM_NUM GPIO_A1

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
    tk_printf("-- Pwm Example --\r\n");
    /*pwm init*/
    sysctrl_gpiomux_set(LED1_PWM_NUM, IO_PWM0);
    sysctrl_gpiomux_set(LED2_PWM_NUM, IO_PWM1);

    pwm_init(PWM0, 1000, 0);
    pwm_enable(PWM0);
    pwm_init(PWM1, 1000, 0);
    pwm_enable(PWM1);

    int i = 0;
    while (1)
    {
        pwm_update(PWM0, 1000, i);
        pwm_update(PWM1, 1000, i);

        i++;
        if (i == 100)
        {
            i = 0;
        }
        tk_delay_ms(10);
    }
}
