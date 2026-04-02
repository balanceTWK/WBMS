/**
 * @file usr_proc.h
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

#ifndef _USR_PROC_H_
#define _USR_PROC_H_
#include "stdint.h"
#include "tk86xx_mid.h"
#include "sleep_drv.h"

#define MASTER				   1



void usr_proc_poll(void);
void usr_proc_report(void *p);
void usr_proc_get_id(void);
mid_callback_u *usr_mid_callback_get(void);

#endif
