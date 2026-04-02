/**
 * @file         main.c
 * @brief        spi_flash example.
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
#include "spi_hal.h"
#include "eclic_hal.h"
#include "tk_delay.h"
#include "tk_printf.h"
#include "spi_flash.h"

#define MS_UART         UART1
#define TEST_FLASH_ADDR (1000)

static void spi_flash_init(SPI_TypeDef *spi);

/**
 * @brief        main function
 * @param[in]    none
 * @return       int
 */
int main(void)
{
    uint8_t buf[128] = {0};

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
    tk_printf("-- Spi Flash Example --\r\n");
    spi_flash_init(SPI0);
    spi_flash_probe();

    spi_flash_read_buffer(buf, TEST_FLASH_ADDR, sizeof(buf));
    for (int i = 0; i < 8; i++)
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

    spi_flash_erase_sector(0);
    /* 将赋值的数组写入到flash中 */
    spi_flash_write_buffer(buf, TEST_FLASH_ADDR, sizeof(buf));

    /* 数组全部赋值为0 */
    for (int i = 0; i < sizeof(buf); i++)
    {
        buf[i] = 0;
    }
    spi_flash_read_buffer(buf, TEST_FLASH_ADDR, sizeof(buf));
    /* 显示数组数据 */
    tk_printf("\r\n");
    for (int i = 0; i < 8; i++)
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
        // spi_write(SPI0, "hello TK8610\r\n", sizeof("hello TK8610\r\n") - 1);
    }
}

static void spi_flash_init(SPI_TypeDef *spi)
{
    spi_param_t spi_config;
    spi_config.device_mode    = SPI_MODE_MASTER;
    spi_config.frame_size     = SPI_DATASIZE_8BIT;
    spi_config.clock_polarity = SPI_POLARITY_HIGH;
    spi_config.clock_phase    = SPI_PHASE_2EDGE;
    spi_config.prescale       = 2;

    if (spi == SPI0)
    {
        sysctrl_gpiomux_set(GPIO_A2, IO_SPI0_CLK);
        sysctrl_gpiomux_set(GPIO_A3, IO_SPI0_TXD);
        sysctrl_gpiomux_set(GPIO_A4, IO_SPI0_RXD);
        sysctrl_gpiomux_set(GPIO_A5, IO_GPIO);
        gpio_dir_set(GPIO_A5, GPIO_PIN_OUT);
        gpio_pin_write(GPIO_A5, GPIO_PIN_SET);

        spi_flash_select(SPI0, GPIO_A5);
        spi_init(SPI0, spi_config);
    }
    else if (spi == SPI1)
    {
        sysctrl_gpiomux_set(GPIO_A2, IO_SPI1_CLK);
        sysctrl_gpiomux_set(GPIO_A3, IO_SPI1_TXD);
        sysctrl_gpiomux_set(GPIO_A4, IO_SPI1_RXD);
        sysctrl_gpiomux_set(GPIO_A5, IO_GPIO);
        gpio_dir_set(GPIO_A5, GPIO_PIN_OUT);
        gpio_pin_write(GPIO_A5, GPIO_PIN_SET);

        spi_flash_select(SPI1, GPIO_A5);
        spi_init(SPI1, spi_config);
    }
}
