/**
 * @file timer_drv.h
 * @brief
 * @author jeff (jeff.liu@taolink-tech.com)
 * @version 1.0
 * @date 2022-11-03
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2022-11-03 <td>1.0     <td>jeff     <td>内容
 * </table>
 */
#ifndef _TIMER_DRV_H_
#define _TIMER_DRV_H_
#include "eclic_hal.h"
#include "timer_hal.h"
#include "tk_printf.h"

uint32_t current_time_get(void);
void timer3_drv_init();

#endif
