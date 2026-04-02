/**
 * @file uart_drv.h
 * @brief 
 * @author jeff (jeff.liu@taolink-tech.com)
 * @version 1.0
 * @date 2023-02-27
 * 
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2023-02-27 <td>1.0     <td>jeff     <td>内容
 * </table>
 */

#ifndef _UART_DRV_H_
#define _UART_DRV_H_

#include "uart_hal.h"
#include "tk_printf.h"

#define UART_RX_LENGTH  255

#define APP_DEBUG

#ifdef APP_DEBUG
#define APP_DBG(...)    do{tk_printf(__VA_ARGS__);} while (0)
#else
#define APP_DBG(...)
#endif

typedef struct
{
    char buff[UART_RX_LENGTH];
    volatile uint16_t packetlen;
    volatile uint8_t rxdoneflag;
    volatile uint8_t over_time;
} receive_data_t;

extern receive_data_t uart0_receivedata;
extern receive_data_t uart1_receivedata;

void uart0_drv_init(uint32_t baud);
void uart1_drv_init(uint32_t baud);
void uart0_overtime_refresh_isr(void);
void uart1_overtime_refresh_isr(void);

#endif
