/**
 * @file         uart2_hal_loc.h
 * @brief        UART2
 * @version      v1.0
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2022-10-24
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author <th>Description
 * <tr><td>2022-10-24 <td>1.0     <td>liping <td>第一版
 * </table>
 */

#ifndef __TK8610_UART2_LOC_H__
#define __TK8610_UART2_LOC_H__
#include "tk8610_msu1.h"
#include "uart_hal.h"

/* UART初始化 */
void uart2_init(uart_config_t config);
/* UART发送数据 */
void uart2_write(uint8_t *buf, uint32_t size);
/* UART接收数据 */
void uart2_read(uint8_t *buf, uint32_t size);
/* UART中断方式发送数据 */
void uart2_write_int(uint8_t *buf,
					uint32_t len,
					uart_isr_callback callback);
/* UART中断方式接收数据 */
void uart2_read_int(uint8_t *buf,
				   uint32_t len,
				   uart_isr_callback callback);

#endif
