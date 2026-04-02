/**
 * @file         pwm_hal.h
 * @brief        PWM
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

#ifndef __TK8610_PWM_H__
#define __TK8610_PWM_H__
#include "tk8610_msu1.h"

/**
 * @brief        PWM初始化
 * @param[in]    pwm: PWM外设
 *               只能选择以下一个参数：
 *      @arg      PWM0
 *      @arg      PWM1
 *      @arg      PWM2
 *      @arg      PWM3
 * @param[in]    frequency: 频率, 单位:Hz
 * @param[in]    high_duty: 占空比, 单位:%，范围：0~99
 * @retval       none
 */
void pwm_init(PWM_TypeDef *pwm, uint32_t frequency, uint32_t high_duty);

/**
 * @brief        更新PWM参数
 * @param[in]    pwm: PWM外设
 *               只能选择以下一个参数：
 *      @arg      PWM0
 *      @arg      PWM1
 *      @arg      PWM2
 *      @arg      PWM3
 * @param[in]    frequency: 频率, 单位:Hz
 * @param[in]    high_duty: 占空比, 单位:%，范围：0~99
 * @retval       none
 */
void pwm_update(PWM_TypeDef *pwm, uint32_t frequency, uint32_t high_duty);

/**
 * @brief        使能PWM
 * @param[in]    pwm: PWM外设
 *               只能选择以下一个参数：
 *      @arg      PWM0
 *      @arg      PWM1
 *      @arg      PWM2
 *      @arg      PWM3
 * @return       none
 */
void pwm_enable(PWM_TypeDef *pwm);

/**
 * @brief        禁能PWM
 * @param[in]    pwm: PWM外设
 *               只能选择以下一个参数：
 *      @arg      PWM0
 *      @arg      PWM1
 *      @arg      PWM2
 *      @arg      PWM3
 * @return       none
 */
void pwm_disable(PWM_TypeDef *pwm);

#endif
