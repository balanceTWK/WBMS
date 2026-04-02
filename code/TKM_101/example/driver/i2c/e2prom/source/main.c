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
#include "i2c_e2prom.h"


#define MS_UART          UART1
#define TEST_E2PROM_ADDR (0x140)

/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
int main(void)
{
    uint8_t buf[16] = {0};
    int     ret     = 0;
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
    tk_printf("-- E2PROM Example --\r\n");
    /*e2prom init*/
    sysctrl_gpiomux_set(GPIO_A1, IO_I2C0_SCL);
    sysctrl_gpiomux_exclusive_set(GPIO_A0, IO_I2C0_SDA);
    i2c_e2prom_select(I2C0, 0xA0, I2C_E2PROM_24C08);

    /* 读取该分区数据并打印 */
    i2c_e2prom_read(TEST_E2PROM_ADDR, buf, sizeof(buf));

    for (int j = 0; j < 16; j++)
    {
        tk_printf("%02x ", buf[j]);
    }
    tk_printf("\r\n");

    /* 对buf数组赋值 */
    for (int i = 0; i < sizeof(buf); i++)
    {
        buf[i] = i + 1;
    }

    /* 将赋值的数组写入到E2PROM中 */
    ret = i2c_e2prom_write(TEST_E2PROM_ADDR, buf, sizeof(buf));
    if (SUCCESS != ret)
    {
        tk_printf("write error! %08x\r\n", TEST_E2PROM_ADDR);
    }
    tk_delay_ms(100);

    /* 数组全部赋值为0 */
    for (int i = 0; i < sizeof(buf); i++)
    {
        buf[i] = 0;
    }

    /* 读取数据 */
    i2c_e2prom_read(TEST_E2PROM_ADDR, buf, sizeof(buf));

    /* 显示数组数据 */
    tk_printf("\r\n");

    for (int j = 0; j < 16; j++)
    {
        tk_printf("%02x ", buf[j]);
    }
    tk_printf("\r\n");

    while (1)
    {
        tk_delay_ms(100);
    }
}
