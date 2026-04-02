/**
 * @file         exti_hal.h
 * @brief        EXTI（外部中断接口）
 * @version      v1.0
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2022-10-20
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author <th>Description
 * <tr><td>2022-10-20 <td>1.0     <td>liping <td>第一版
 * </table>
 */

#ifndef __TK8610_EXTI_H__
#define __TK8610_EXTI_H__

#include "tk8610_msu1.h"

enum exti_type {
	EXTI_TYPE_LOW,	   /*!< EXTI低电平触发 */
	EXTI_TYPE_HIGH,	   /*!< EXTI高电平触发 */
	EXTI_TYPE_FALLING, /*!< EXTI下降沿触发 */
	EXTI_TYPE_RISING,  /*!< EXTI上升沿触发 */
};

enum exti_channel {
	EXTI_0 = 0, /*!< EXTI中断线0 */
	EXTI_1,		/*!< EXTI中断线1 */
	EXTI_2,		/*!< EXTI中断线2 */
	EXTI_3,		/*!< EXTI中断线3 */
	EXTI_4,		/*!< EXTI中断线4 */
	EXTI_5,		/*!< EXTI中断线5 */
	EXTI_6,		/*!< EXTI中断线6 */
	EXTI_7,		/*!< EXTI中断线7 */
};

typedef void (*exti_callback_t)(void);

/* function declarations */

/**
 * @brief        EXIT边沿触发初始化
 * @param[in]    channel: EXTI中断线号, 类型 exti_channel
 *               只能选择以下一个参数：
 *    @arg        EXTI_x (x=0..7): EXTI中断线号
 * @param[in]    type: 边沿触发类型， 类型 exti_type
 *               只能选择以下一个参数：
 *    @arg        EXTI_TYPE_FALLING: 下降沿触发
 *    @arg        EXTI_TYPE_RISING:  上升沿触发
 * @retval       none
 */
void exti_edge_trigger_init(enum exti_channel channel, enum exti_type type);

/**
 * @brief        EXIT电平触发初始化
 * @param[in]    channel: EXTI中断线号, 类型 exti_channel
 *               只能选择以下一个参数：
 *    @arg        EXTI_x (x=0..7): EXTI line x
 * @param[in]    type: 电平触发类型， 类型 exti_type
 *               只能选择以下一个参数：
 *    @arg        EXTI_TYPE_LOW:  低电平触发
 *    @arg        EXTI_TYPE_HIGH: 高电平触发
 * @param[in]    hold_time:  电平触发保持时间, 单位 : ms
 *               参数范围为：
 *    @arg       范围 : 0~15ms
 * @retval       none
 */
void exti_level_trigger_init(enum exti_channel channel, enum exti_type type, uint8_t hold_time);

/**
 * @brief        复位EXTI
 * @retval       none
 */
void exti_deinit(void);

/**
 * @brief        EXTI线x中断使能
 * @param[in]    channel: EXTI中断线号, 类型 exti_channel
 *               只能选择以下一个参数：
 *    @arg        EXTI_x (x=0..7): EXTI channel x
 * @retval       none
 */
void exti_interrupt_enable(enum exti_channel channel);

/**
 * @brief        EXTI线x中断禁能
 * @param[in]    channel: EXTI中断线号, 类型 exti_channel
 *               只能选择以下一个参数：
 *    @arg        EXTI_x (x=0..7): EXTI channel x
 * @retval       none
 */
void exti_interrupt_disable(enum exti_channel channel);

/**
 * @brief        注册EXTI中断回调函数
 * @param[in]    channel: EXTI中断线号, 类型 exti_channel
 *               只能选择以下一个参数：
 *    @arg       EXTI_x (x=0..7): EXTI channel x
 * @param[in]    callback: 回调函数
 * @retval       none
 */
void exti_register_callback(enum exti_channel channel, exti_callback_t callback);

#endif /* __TK8610_EXTI_H__ */
