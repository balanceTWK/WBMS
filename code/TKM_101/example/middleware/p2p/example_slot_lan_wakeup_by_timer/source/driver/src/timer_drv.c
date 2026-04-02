/**
 * @file timer_drv.c
 * @brief
 * @author jeff (jeff.liu@taolink-tech.com)
 * @version 1.0
 * @date 2022-11-03
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2022-11-03 <td>1.0     <td>jeff     <td>内容
 * </table>
 */

#include "timer_drv.h"
#include "uart_drv.h"

static uint32_t tick_ms = 0;

/**
 * @brief 定时器中断回调函数
 */
static void timer3_callback(void)
{
	//timer_clockadd_isr();
	tick_ms++;
	uart0_overtime_refresh_isr();
	uart1_overtime_refresh_isr();
}

/**
 * @brief 获取当前时间
 * @return uint32_t 单位:ms
 */
uint32_t current_time_get(void)
{
	return (tick_ms * 5);
}

/**
 * @brief TIMER3初始化
 */
void timer3_drv_init()
{
	/*定时器初始化*/
	timer_init(TIMER3, 5000, CNTMODE_WRAPPING);
	timer_register_callback(TIMER3, timer3_callback);
	timer_enable(TIMER3);

	/*开启定时器中断*/
	eclic_priority_group_set(ECLIC_PRIGROUP_LEVEL0_PRIO3);
	eclic_irq_enable(TIMER3_IRQn, 0, 0);
	eclic_global_interrupt_enable();
}
