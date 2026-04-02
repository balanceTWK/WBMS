/**
 * @file         gpio_hal.h
 * @brief        GPIO
 * @version      v1.0
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2022-10-21
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author <th>Description
 * <tr><td>2022-10-21 <td>1.0     <td>liping <td>第一版
 * </table>
 */

#ifndef __TK8610_GPIO_H__
#define __TK8610_GPIO_H__

#include "tk8610_msu1.h"

enum gpio_pin
{
	GPIO_PIN_A0 = 0, /*!< PA0索引为0 */
	GPIO_PIN_A1,	 /*!< PA1索引为1 */
	GPIO_PIN_A2,	 /*!< PA2索引为2 */
	GPIO_PIN_A3,	 /*!< PA3索引为3 */
	GPIO_PIN_A4,	 /*!< PA4索引为4 */
	GPIO_PIN_A5,	 /*!< PA5索引为5 */
	GPIO_PIN_A6,	 /*!< PA6索引为6 */
	GPIO_PIN_A7,	 /*!< PA7索引为7 */
	GPIO_PIN_B0,	 /*!< PB0索引为8 */
	GPIO_PIN_B1,	 /*!< PB1索引为9 */
	GPIO_PIN_B2,	 /*!< PB2索引为10 */
	GPIO_PIN_B3,	 /*!< PB3索引为11 */
	GPIO_PIN_B4,	 /*!< PB4索引为12 */
	GPIO_PIN_B5,	 /*!< PB5索引为13 */
	GPIO_PIN_B6,	 /*!< PB6索引为14 */
	GPIO_PIN_B7,	 /*!< PB7索引为15 */
	GPIO_PIN_MAX	 /*!< GPIO索引最大值 */
};

typedef enum
{
	GPIO_PIN_RESET = 0, /*!< 引脚低电平 */
	GPIO_PIN_SET		/*!< 引脚高电平 */
} GPIO_PinState;

typedef enum
{
	GPIO_PIN_IN = 0, /*!< 引脚输入模式 */
	GPIO_PIN_OUT	 /*!< 引脚输出模式 */
} GPIO_PinDirState;

typedef enum
{
	GPIO_PIN_PULLUP = 0, /*!< 引脚上拉模式 */
	GPIO_PIN_PULLDOWN	 /*!< 引脚下拉模式 */
} GPIO_PullDir;

/**
 * @brief        GPIO引脚初始化
 * @param[in]    gpio: GPIO引脚号，类型 enum gpio_pin
 * @retval       none
 */
void gpio_init(enum gpio_pin gpio);

/**
 * @brief        GPIO引脚复位
 * @param[in]    gpio: GPIO引脚号，类型 enum gpio_pin
 * @retval       none
 */
void gpio_deinit(enum gpio_pin gpio);

/**
 * @brief        GPIO引脚方向设置
 * @param[in]    gpio: GPIO引脚号，类型 enum gpio_pin
 * @retval       GPIO_PinDirState: GPIO_PIN_IN or GPIO_PIN_OUT
 */
GPIO_PinDirState gpio_dir_get(enum gpio_pin gpio);

/**
 * @brief        设置GPIO引脚方向
 * @param[in]    gpio: GPIO引脚号，类型 enum gpio_pin
 * @param[in]    GPIO_Dir: GPIO引脚方向值
 *               只能选择以下一个参数：
 *    @arg        GPIO_PIN_OUT: 输出模式
 *    @arg        GPIO_PIN_IN: 输入模式
 * @retval       none
 */
void gpio_dir_set(enum gpio_pin gpio, GPIO_PinDirState dir);

/**
 * @brief        读取引脚的输入值
 * @param[in]    gpio: GPIO引脚号，类型 enum gpio_pin
 * @retval       GPIO_PinState: GPIO_PIN_RESET or GPIO_PIN_SET
 */
GPIO_PinState gpio_pin_read(enum gpio_pin gpio);

/**
 * @brief        将特定的值写入引脚
 * @param[in]    gpio: GPIO引脚号，类型 enum gpio_pin
 * @param[in]    PinState: 引脚状态值
 *               只能选择以下一个参数：
 *    @arg       GPIO_PIN_RESET: 引脚低电平
 *    @arg       GPIO_PIN_SET: 引脚高电平
 * @retval       none
 */
void gpio_pin_write(enum gpio_pin gpio, GPIO_PinState state);

/**
 * @brief        GPIO引脚设置上拉模式
 * @param[in]    gpio: GPIO引脚号，类型 enum gpio_pin
 * @param[in]    status: GPIO模式
 *                只能选择以下一个参数：
 *    @arg        GPIO_PIN_PULLUP: 上拉模式
 *    @arg        GPIO_PIN_PULLDOWN:  下拉模式
 * @retval       none
 */
void gpio_pulldirection_set(enum gpio_pin gpio, GPIO_PullDir status);

#endif
