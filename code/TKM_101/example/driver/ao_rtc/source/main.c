/**
 * @file         main.c
 * @brief        ao_rtc example.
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
#include "ao_wake_loc.h"
#include "ao_hal.h"
#include "eclic_hal.h"

#define MS_UART UART1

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
    tk_printf("-- AO Rtc Example --\r\n");
#if 1
    /* test rtc nvram read and write */
    int value = ao_rtc_read_nvram(0x0);
    tk_printf("rtc addr 0x0: 0x%04x\r\n", value);
    ao_rtc_write_nvram(0x0, 0x55);
    value = ao_rtc_read_nvram(0x0);
    tk_printf("rtc addr 0x0: 0x%04x\r\n", value);

    value = ao_rtc_read_nvram(0x4);
    tk_printf("rtc addr 0x4: 0x%04x\r\n", value);
    ao_rtc_write_nvram(0x4, 0x56);
    value = ao_rtc_read_nvram(0x4);
    tk_printf("rtc addr 0x4: 0x%04x\r\n", value);

    /* test rtc nvram read and write */
    for (int i = 0; i <8; i=i+4)
    {
        value = ao_rtc_read_nvram(i);
        tk_printf("rtc addr 0x%02x: 0x%04x\r\n", i, value);
        tk_delay_ms(10);
    }

    for (int i = 0; i <8; i=i+4)
    {
        ao_rtc_write_nvram(i, i);
        tk_delay_ms(10);
    }

    for (int i = 0; i <8; i=i+4)
    {
        value = ao_rtc_read_nvram(i);
        tk_printf("rtc addr 0x%02x: 0x%04x\r\n", i, value);
        tk_delay_ms(10);
    }
#endif

#if 0
    /* test mcu1 timing sleep and wake up  */
    msu1_sleep(WAKEUP_SRC_TMR, wakeup_time_value_cal(10));
    /* wake up MCU1 through PB0 low level */
    // msu1_sleep(WAKEUP_SRC_GPIO_LOW, 1 << 0);
#endif

    while (1)
    {
#if 0
        /* test mcu1 to control the sleep and wake up of mcu0  */
        msu0_sleep(WAKEUP_SRC_MCU, 0);
        tk_printf("msu0 sleep\r\n");
        tk_delay_ms(10000);

        msu0_wakeup();
        tk_printf("msu0 wakeup\r\n");
        tk_delay_ms(10000);
#endif
        tk_printf("vol:%f\r\n", ao_rtc_read_sysctrl_vol());
        tk_delay_ms(1000);
    }
}
