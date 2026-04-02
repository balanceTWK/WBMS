/**
 * @file         main.c
 * @brief        i2c example.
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
#include "bh1750.h"


#define MS_UART          UART1

/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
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
    tk_printf("-- BH1750 Example --\r\n");
    /*bh1750 init*/
    bh1750_init();
    float lx = 0.0f;

    while (1)
    {
        lx = bh1750_read_light();
        tk_printf("lux = %d.%02d\r\n", (int)lx, ((int)(lx*100))%100);
        tk_delay_ms(3000);
    }
}
