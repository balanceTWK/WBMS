/**
 * @file         sysctrl_hal_loc.h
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

#ifndef __TK8610_SYSCTRL_LOC_H__
#define __TK8610_SYSCTRL_LOC_H__
#include "tk8610_msu1.h"

#define OSC_32IN_CLK 32000
#define OSC_IN_CLK

#define LSE_OSC_CLK 32768
#define HSE_OSC_CLK 32000000

#define LSI_CLK		32000
#define MSI_CLK		2000000
#define HSI_CLK		32000000

#define DPLL_CLOCK	480000000

enum pll_clk
{
	PLL_60M = 0, /*!< PLL 60M */
	PLL_48M,	 /*!< PLL 48M */
	PLL_40M,	 /*!< PLL 40M */
	PLL_30M,	 /*!< PLL 30M */
	PLL_TABLE_LEN,
};
#define PLL_REG_GENERATE(od, n, m) \
	(m << SYSCTRL_PLLCTRL_M_POS | n << SYSCTRL_PLLCTRL_N_POS | od << SYSCTRL_PLLCTRL_OD_POS)
#define PLL_CLK_GENERATE(clk, od, n, m) ((clk * (m / n)) >> od)

#define RTC_WEN							0x3c
#define RTC_PMU							0x80
#define RTC_PMU_DPLL					0xa4
#define RTC_WEN_WORD					0X5A5A5A5A
// RTC_DPLL
#define DPLL_DIV_MASK					0x7f00
#define DPLL_DIV_POS					0x08

typedef void (*ipc_callback_t)(void);

enum
{
	SYSCLK_OSC32M, /*!< 外部32MHz */
	SYSCLK_LP,
	SYSCLK_PLL, /*!< 内部PLL时钟 */
};

enum
{
	OUTCLK_CKOA_DIVIDER,
	OUTCLK_PLL_DIVIDER,
	OUTCLK_OSC32M,
	OUTCLK_DISABLE,
};

void sysctrl_rtc_write(uint16_t addr, uint32_t value);

uint32_t sysctrl_rtc_read(uint16_t addr);

/**
 * @brief        获取flash控制权
 * @retval       none
 */
void sysctrl_take_flash(void);

/**
 * @brief        释放flash控制器
 * @retval       none
 */
void sysctrl_release_flash(void);

void ipc_register_callback(ipc_callback_t callback);

#endif
