/**
 * @file         sysctrl_hal.h
 * @brief        SYSCTRL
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

#ifndef __TK8610_SYSCTRL_H__
#define __TK8610_SYSCTRL_H__
#include "tk8610_msu1.h"
#include "sysctrl_hal_loc.h"

/**
 * @brief        GPIO功能配置
 * @param[in]    gpio: 引脚编号
 * @param[in]    func: 引脚功能
 *               只能选择以下一个参数：
 *      @arg       IO_GPIO
 *      @arg       IO_UART0_TXD
 *      @arg       IO_UART0_RXD
 *      @arg       IO_UART1_TXD
 *      @arg       IO_UART1_RXD
 *      @arg       IO_I2C0_SCL
 *      @arg       IO_I2C0_SDA
 *      @arg       IO_I2C1_SCL
 *      @arg       IO_I2C1_SDA
 *      @arg       IO_SPI0_CLK
 *      @arg       IO_SPI0_RXD
 *      @arg       IO_SPI0_TXD
 *      @arg       IO_SPI0_CS
 *      @arg       IO_SPI1_CLK
 *      @arg       IO_SPI1_RXD
 *      @arg       IO_SPI1_TXD
 *      @arg       IO_SPI1_CS
 *      @arg       IO_PWM0
 *      @arg       IO_PWM1
 *      @arg       IO_PWM2
 *      @arg       IO_PWM3
 *      @arg       IO_B_EXTINT
 * @retval       none
 */
void sysctrl_gpiomux_set(uint8_t gpio, uint8_t func);

/**
 * @brief        GPIO引脚功能获取
 * @param[in]    gpio: GPIO引脚
 * @retval       uint8_t: 引脚功能类型
 */
uint8_t sysctrl_gpiomux_get(uint8_t gpio);

/**
 * @brief        set pin function, prevent duplication function
 * @param[in]    gpio: GPIO_Ax(0..7), GPIO_Bx(0..7)
 * @param[in]    func: refer to the parameters of sysctrl_gpiomux_set
 * @return       none
 */
void sysctrl_gpiomux_exclusive_set(uint8_t gpio, uint8_t func);

/**
 * @brief        系统时钟源选择
 * @param[in]    sysclk_source: 时钟源
 *               只能选择以下一个参数：
 *      @arg     SYSCLK_OSC32M: 外部32MHz时钟
 *      @arg     SYSCLK_PLL: 内部PLL时钟
 * @retval       none
 */
void sysctrl_sysclk_select(uint8_t sysclk_source);

/**
 * @brief        获取外设时钟
 * @param[in]    module: 外设
 * @retval       none
 */
uint32_t sysctrl_clk_calculate(void *module);

/**
 * @brief        系统PLL时钟配置
 * @param[in]    pll_table_index:
 *               只能选择以下一个参数：
 *      @arg     PLL_60M: PLL 60M
 *      @arg     PLL_48M: PLL 48M
 *      @arg     PLL_40M: PLL 40M
 *      @arg     PLL_30M: PLL 30M
 * @retval       none
 */
int sysctrl_pll_set(enum pll_clk pll_table_index);

/**
 * @brief        重启外设
 * @param[in]    dev: 外设
 * @retval       none
 */
void sysctrl_reset_peripheral(void *dev);

/**
 * @brief        MSU0重启
 * @retval       none
 */
void sysctrl_reset_msu0(void);

#endif
