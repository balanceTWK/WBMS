/**
 * @file         main.c
 * @brief        qspi flash example.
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
#include "flash_hal.h"
#include "eclic_hal.h"
#include "tk_delay.h"
#include "tk_printf.h"

#define MS_UART         UART1
#define TEST_FLASH_ADDR (0)

/**
 * @brief        main function
 * @param[in]    none
 * @return       int
 */
int main(void)
{
    uint8_t buf[1024] = {0};
    int     ret       = 0;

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
    tk_printf("-- QSPI Example --\r\n");
    char uid[16] = {0};
    flash_read_UID(uid, 16);
    tk_printf("UID:");
    for (int i=0; i<16; i++)
    {
        tk_printf("%02x ", uid[i]);
    }
    tk_printf("\r\n");

    /* 读取flash ID */
    uint16_t id = flash_read_id();
    tk_printf("id = %04x\r\n", id);

    /* 清空一个4K Sector */
    ret = flash_user_sector_erase(TEST_FLASH_ADDR);
    if (-1 == ret)
    {
        tk_printf("erase sector error! %08x\r\n", TEST_FLASH_ADDR);
    }

    /* 读取该分区数据并打印 */
    flash_user_read(TEST_FLASH_ADDR, buf, sizeof(buf));
    for (int i = 0; i < 64; i++)
    {
        for (int j = 0; j < 16; j++)
        {
            tk_printf("%02x ", buf[i * 16 + j]);
        }
        tk_printf("\r\n");
    }

    /* 对buf数组赋值 */
    for (int i = 0; i < sizeof(buf); i++)
    {
        buf[i] = i;
    }

    /* 将赋值的数组写入到flash中 */
    ret = flash_user_write(TEST_FLASH_ADDR, buf, sizeof(buf) - 16);
    if (-1 == ret)
    {
        tk_printf("write error! %08x\r\n", TEST_FLASH_ADDR);
    }

    /* 数组全部赋值为0 */
    for (int i = 0; i < sizeof(buf); i++)
    {
        buf[i] = 0;
    }

    /* 读取数据 */
    flash_user_read(TEST_FLASH_ADDR, buf, sizeof(buf));

    /* 显示数组数据 */
    tk_printf("\r\n");
    for (int i = 0; i < 64; i++)
    {
        for (int j = 0; j < 16; j++)
        {
            tk_printf("%02x ", buf[i * 16 + j]);
        }
        tk_printf("\r\n");
    }

    while (1)
    {
        tk_delay_ms(1000);
    }
}
