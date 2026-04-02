/**
 * @file         watchdog_hal.h
 * @brief        看门狗
 * @version      v1.0
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2022-10-23
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author <th>Description
 * <tr><td>2022-10-23 <td>1.0     <td>liping <td>第一版
 * </table>
 */

#ifndef __TK8610_WATCHDOG_H__
#define __TK8610_WATCHDOG_H__
#include "tk8610_msu1.h"

#define WDT_WRITE_EN  0x1ACCE551
#define WDT_WRITE_DIS 0x00000000

enum wdt_mode {
	WDT_DISABLE_RESET_MODE = 0, /*!< 看门狗中断触发后，不重启模式 */
	WDT_ENABLE_RESET_MODE = 1,  /*!< 看门狗中断触发后，重启模式 */
};

typedef void (*wdt_callback_t)(void);


/**
 * @brief        配置看门狗参数
 * @param[in]    count_ms: 看门狗计数值, 单位 : ms
 * @param[in]    reset_en: 0 : 关闭重启功能; else : 打开重启功能
 * @retval       none
 */
void watchdog_config(uint32_t count_ms, enum wdt_mode reset_en);

/**
 * @brief        看门狗使能
 * @retval       none
 */
void watchdog_enable(void);

/**
 * @brief        看门狗禁能
 * @retval       none
 */
void watchdog_disable(void);

/**
 * @brief        喂狗
 * @retval       none
 */
void watchdog_feed(void);

/**
 * @brief        注册看门狗中断回调函数
 * @param[in]    callback: 回调函数
 * @retval       none
 */
void watchdog_register_callback(wdt_callback_t callback);
#endif
