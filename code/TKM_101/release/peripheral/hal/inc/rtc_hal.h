/**
 * @file         rtc_hal.h
 * @brief        RTC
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

#ifndef __TK8610_RTC_H__
#define __TK8610_RTC_H__

#include "tk8610_msu1.h"

typedef void (*rtc_callback_t)(void);

/**
 * @brief        RTC使能
 * @retval       none
 */
void rtc_enable(void);

/**
 * @brief        RTC禁能
 * @retval       none
 */
void rtc_disable(void);

/**
 * @brief        获取RTC计数器当前值
 * @return       uint32_t: 当前RTC计数器值
 */
uint32_t rtc_current_value_get(void);

/**
 * @brief        使能RTC
 * @retval       none
 */
void rtc_interrupt_enable(void);

/**
 * @brief        禁能RTC
 * @retval       none
 */
void rtc_interrupt_disable(void);

/**
 * @brief        设置闹钟值及相应的回调函数
 * @param[in]    alarm: 闹钟值， 单位: 1/32.768K s
 * @param[in]    callback: 回调函数, 当达到设置的闹钟值后，执行回调函数。
 * @retval       none
 */
void rtc_alarm_set(uint32_t alarm, rtc_callback_t callback);

/**
 * @brief        清空RTC中断状态
 * @retval       none
 */
void rtc_interrupt_flag_clear(void);

#endif /* __TK8610_RTC_H__ */
