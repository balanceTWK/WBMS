/**
 * @file         tk_delay.h
 * @brief        延时函数头文件
 * @version      v1.0
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2022-10-25
 * 
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author <th>Description
 * <tr><td>2022-10-25 <td>1.0     <td>liping <td>第一版
 * </table>
 */

#ifndef __TK_DELAY_H__
#define __TK_DELAY_H__

#include "tk8610_msu1.h"
#include "sysctrl_hal.h"

void tk_delay_ms(uint32_t ms);
void tk_delay_us(uint32_t us);

#endif /* SYS_TICK_H */
