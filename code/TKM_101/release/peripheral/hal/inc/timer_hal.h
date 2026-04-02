/**
 * @file         timer_hal.h
 * @brief        TIMER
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

#ifndef __TK8610_TIMER_H__
#define __TK8610_TIMER_H__
#include "tk8610_msu1.h"

enum
{
	TIMER_NUM_0,
	TIMER_NUM_1,
	TIMER_NUM_2,
	TIMER_NUM_3,
	TIMER_NUM_MAX,
};

enum
{
	CNTMODE_WRAPPING,
	CNTMODE_ONESHOT,
};

typedef void (*timer_callback_t)(void);

/**
 * @brief        定时器初始化
 * @param[in]    TIMERx: 定时器设备
 *               只能选择以下一个参数：
 *      @arg      TIMER0
 *      @arg      TIMER1
 *      @arg      TIMER2
 *      @arg      TIMER3
 * @param[in]    count_us: 定时器周期, 单位:us
 * @param[in]    counter_mode: 定时器模式
 *               只能选择以下一个参数：
 *      @arg      CNTMODE_WRAPPING
 *      @arg      CNTMODE_ONESHOT
 * @retval       none
 */
void timer_init(TIMER_TypeDef *TIMERx, uint32_t count_us, uint8_t counter_mode);

/**
 * @brief        重启定时器
 * @param[in]    TIMERx: 定时器
 *               只能选择以下一个参数：
 *      @arg      TIMER0
 *      @arg      TIMER1
 *      @arg      TIMER2
 *      @arg      TIMER3
 * @retval       none
 */
void timer_deinit(TIMER_TypeDef *TIMERx);

/**
 * @brief        定时器使能
 * @param[in]    TIMERx: 定时器
 *               只能选择以下一个参数：
 *      @arg      TIMER0
 *      @arg      TIMER1
 *      @arg      TIMER2
 *      @arg      TIMER3
 * @retval       none
 */
void timer_enable(TIMER_TypeDef *TIMERx);

/**
 * @brief        定时器禁能
 * @param[in]    TIMERx: 定时器
 *               只能选择以下一个参数：
 *      @arg      TIMER0
 *      @arg      TIMER1
 *      @arg      TIMER2
 *      @arg      TIMER3
 * @retval       none
 */
void timer_disable(TIMER_TypeDef *TIMERx);

/**
 * @brief        定时器周期重新加载
 * @param[in]    TIMERx: 定时器
 *               只能选择以下一个参数：
 *      @arg      TIMER0
 *      @arg      TIMER1
 *      @arg      TIMER2
 *      @arg      TIMER3
 * @param[in]    count_us: 定时器周期, 单位:us
 * @retval       none
 */
void timer_reload(TIMER_TypeDef *TIMERx, uint32_t count_us);

/**
 * @brief        获取定时器当前值
 * @param[in]    TIMERx: 定时器
 * @retval       uint32_t : 定时器当前值,单位us
 */
uint32_t timer_get_current_counter(TIMER_TypeDef *TIMERx);

/**
 * @brief        注册定时器中断回调函数
 * @param[in]    TIMERx: 定时器
 *               只能选择以下一个参数：
 *      @arg      TIMER0
 *      @arg      TIMER1
 *      @arg      TIMER2
 *      @arg      TIMER3
 * @param[in]    callback: 回调函数
 * @retval       none
 */
void timer_register_callback(TIMER_TypeDef *TIMERx, timer_callback_t callback);

#endif
