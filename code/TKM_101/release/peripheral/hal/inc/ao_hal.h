/**
 * @file         ao_hal.h
 * @brief        AO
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

#ifndef __TK8610_AO_RTC_H__
#define __TK8610_AO_RTC_H__

#include "tk8610_msu1.h"
#include "sysctrl_hal.h"

/**< 唤醒源枚举 */
typedef enum
{
    WAKEUP_SOURCE_NONE     = 0,      /**< 休眠后无唤醒源 */
    WAKEUP_SOURCE_EXTI_B0  = 0X0001, /**< 外部IO B0作为唤醒源 */
    WAKEUP_SOURCE_EXTI_B1  = 0X0002, /**< 外部IO B1作为唤醒源 */
    WAKEUP_SOURCE_EXTI_B2  = 0X0004, /**< 外部IO B2作为唤醒源 */
    WAKEUP_SOURCE_EXTI_B3  = 0X0008, /**< 外部IO B3作为唤醒源 */
    WAKEUP_SOURCE_EXTI_B4  = 0X0010, /**< 外部IO B4作为唤醒源 */
    WAKEUP_SOURCE_EXTI_B5  = 0X0020, /**< 外部IO B5作为唤醒源 */
    WAKEUP_SOURCE_EXTI_B6  = 0X0040, /**< 外部IO B6作为唤醒源 */
    WAKEUP_SOURCE_EXTI_B7  = 0X0080, /**< 外部IO B7作为唤醒源 */
    WAKEUP_SOURCE_TIMER    = 0X0100, /**< 定时器作为唤醒源 */
    WAKEUP_SOURCE_WIRELESS = 0X0200, /**< 空中载波信号作为唤醒源 */
} wakeup_source_e;

/**< 触发电平枚举 */
typedef enum
{
    EXTI_LOW  = 0X00, /**< 低电平触发中断 */
    EXTI_HIGH = 0X01, /**< 高电平触发中断 */
} exti_io_level_e;

/**
 * @brief        读取芯片电压
 * @retval       float : 电压值，单位：V
 */
float ao_rtc_read_sysctrl_vol(void);

/**
 * @brief        设置外部IO唤醒电平
 * @param[in]    type: 唤醒电平类型
 *      @arg EXTI_LOW      低电平触发中断
 *      @arg EXTI_HIGH     高电平触发中断
 * @param[in]    value: 外部IO引脚
 *	    @arg WAKEUP_SOURCE_EXTI_B0       外部IO B0作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B1       外部IO B1作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B2       外部IO B2作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B3       外部IO B3作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B4       外部IO B4作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B5       外部IO B5作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B6       外部IO B6作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B7       外部IO B7作为唤醒源
 * @retval       none
 */
int ao_sleep_exti_io_enable(exti_io_level_e type, wakeup_source_e value);

/**
 * @brief        禁用外部IO唤醒电平
 * @param[in]    value: 外部IO引脚
 *	    @arg WAKEUP_SOURCE_EXTI_B0       外部IO B0作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B1       外部IO B1作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B2       外部IO B2作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B3       外部IO B3作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B4       外部IO B4作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B5       外部IO B5作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B6       外部IO B6作为唤醒源
 *	    @arg WAKEUP_SOURCE_EXTI_B7       外部IO B7作为唤醒源
 * @retval       none
 */
int ao_sleep_exti_io_disable(wakeup_source_e value);

/**
 * @brief        定时唤醒
 * @param[in]    msu_select:
 *      @arg      0     核0和核1都没有定时器唤醒
 *      @arg      1     核1定时唤醒
 *      @arg      2     核0定时唤醒
 *      @arg      3     核0和核1同时定时唤醒
 * @param[in]    value: 定时周期，单位：ms
 */
void ao_sleep_timer_set(uint8_t msu_select, uint32_t value);

/**
 * @brief        休眠设置
 * @param[in]    msu_select:
 *      @arg      1     核1休眠
 *      @arg      2     核0休眠
 *      @arg      3     核0和核1同时休眠
 */
void ao_sleep_set(uint8_t msu_select);

/**
 * @brief        retention数据存储
 * @param[in]    data:
 * @param[in]    bytes:最大4 byte
 */
int ao_retention_set(uint8_t *data, uint8_t bytes);

/**
 * @brief        retention数据获取
 * @param[in]    data:
 * @param[in]    bytes:最大4 byte
 */
int ao_retention_get(uint8_t *data, uint8_t bytes);

/**
 * @brief        设置gpio掉电后的状态
 * @param[in]    gpio0: GPIO输入输出配置。
 *                      [31:16] GPIO input enable control in sleep mode, active high
 *                      [15:0]  GPIO output data in sleep mode
 * @param[in]    gpio1: GPIO上拉下拉配置
 *                      [31:16] GPIO pull enable control in sleep mode, active low
 *                      [15:0]  GPIO output enable control in sleep mode, active low
 */
int ao_gpio_set(uint32_t gpio0, uint32_t gpio1);

#endif /* RTC */
