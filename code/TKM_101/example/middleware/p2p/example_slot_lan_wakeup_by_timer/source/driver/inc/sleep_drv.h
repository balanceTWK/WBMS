/**
 * @file sleep_drv.h
 * @brief 
 * @author jeff (jeff.liu@taolink-tech.com)
 * @version 1.0
 * @date 2023-03-07
 * 
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2023-03-07 <td>1.0     <td>jeff     <td>内容
 * </table>
 */

#ifndef _SLEEP_DRV_H_
#define _SLEEP_DRV_H_

#include "gpio_hal.h"
#include "sysctrl_hal.h"
#include "tk86xx_mid.h"
#include "stddef.h"

void sleep_io_init(void);
void sleep_config(void);


#endif /* _SLEEP_DRV_H_ */
