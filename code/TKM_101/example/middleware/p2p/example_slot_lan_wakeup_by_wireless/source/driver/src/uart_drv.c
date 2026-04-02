/**
 * @file uart_drv.c
 * @brief
 * @author jeff (jeff.liu@taolink-tech.com)
 * @version 1.0
 * @date 2023-06-12
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2023-06-12 <td>1.0     <td>jeff     <td>内容
 * </table>
 */
#include "uart_drv.h"
#include "tk_printf.h"
#include "gpio_hal.h"
#include "sysctrl_hal.h"
#include "eclic_hal.h"

static uint8_t g_uart0_rx_byte = 0;
static uint8_t g_uart1_rx_byte = 0;

receive_data_t uart0_receivedata = {0};
receive_data_t uart1_receivedata = {0};

void uart0_overtime_refresh_isr(void)
{
	if (uart0_receivedata.over_time > 0)
	{
		uart0_receivedata.over_time--;
		if (uart0_receivedata.over_time == 0)
		{
			uart0_receivedata.rxdoneflag = 1;
		}
	}
}

void uart1_overtime_refresh_isr(void)
{
	if (uart1_receivedata.over_time > 0)
	{
		uart1_receivedata.over_time--;
		if (uart1_receivedata.over_time == 0)
		{
			uart1_receivedata.rxdoneflag = 1;
		}
	}
}

static void uart0_overtime_set_isr(void)
{
	uart0_receivedata.over_time = 3;
}

static void uart1_overtime_set_isr(void)
{
	uart1_receivedata.over_time = 3;
}

/**
 * @brief UART0中断回调函数
 * @param  status           
 */
static void uart0_isr_rx_callback(uint8_t status)
{
	if (uart0_receivedata.packetlen >= (UART_RX_LENGTH - 1))
	{
		uart0_receivedata.packetlen = UART_RX_LENGTH - 1;
	}
	uart0_receivedata.buff[uart0_receivedata.packetlen++] = g_uart0_rx_byte;
	uart0_overtime_set_isr();
	uart_read_int(UART0, &g_uart0_rx_byte, 1, uart0_isr_rx_callback);
}

/**
 * @brief UART1中断回调函数
 * @param  status           
 */
static void uart1_isr_rx_callback(uint8_t status)
{
	if (uart1_receivedata.packetlen >= (UART_RX_LENGTH - 1))
	{
		uart1_receivedata.packetlen = UART_RX_LENGTH - 1;
	}
	uart1_receivedata.buff[uart1_receivedata.packetlen++] = g_uart1_rx_byte;
	uart1_overtime_set_isr();
	uart_read_int(UART1, &g_uart1_rx_byte, 1, uart1_isr_rx_callback);
}

/**
 * @brief UART0初始化
 * @param  baud             
 */
void uart0_drv_init(uint32_t baud)
{
	uart_config_t config;

	/* 选择B0/B1作为串口0 */
	sysctrl_gpiomux_set(GPIO_B0, IO_UART0_RXD);
	sysctrl_gpiomux_set(GPIO_B1, IO_UART0_TXD);

	config.baud_rate   = baud;
	config.word_length = DATA_BITS_8;
	config.stop_bits   = STOP_BITS_1;
	config.parity	   = PARITY_NONE;
	/* 配置参数 */
	uart_init(UART0, config);
	/* 注册接收回调函数 */
	uart_read_int(UART0, &g_uart0_rx_byte, 1, uart0_isr_rx_callback);

	/* 设置中断优先级，并开启中断 */
	eclic_priority_group_set(ECLIC_PRIGROUP_LEVEL0_PRIO3);
	eclic_irq_enable(UART0_IRQn, 0, 2);
	eclic_global_interrupt_enable();
}

/**
 * @brief UART1初始化
 * @param  baud             
 */
void uart1_drv_init(uint32_t baud)
{
	uart_config_t config;

	/* 选择A6/A7作为串口 */
	sysctrl_gpiomux_set(GPIO_A6, IO_UART1_RXD);
	sysctrl_gpiomux_set(GPIO_A7, IO_UART1_TXD);

	config.baud_rate   = baud;
	config.word_length = DATA_BITS_8;
	config.stop_bits   = STOP_BITS_1;
	config.parity	   = PARITY_NONE;
	/* 配置参数 */
	uart_init(UART1, config);
	/* 注册接收回调函数 */
	uart_read_int(UART1, &g_uart1_rx_byte, 1, uart1_isr_rx_callback);

	/* 设置中断优先级，并开启中断 */
	eclic_priority_group_set(ECLIC_PRIGROUP_LEVEL0_PRIO3);
	eclic_irq_enable(UART1_IRQn, 0, 2);
	eclic_global_interrupt_enable();
}

