/**
 * @file sleep_drv.c
 * @brief 
 * @author jeff (jeff.liu@taolink-tech.com)
 * @version 1.0
 * @date 2023-03-07
 * 
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2023-03-07 <td>1.0     <td>jeff     <td>内容
 * </table>
 */

#include "sleep_drv.h"

void sleep_io_init(void)
{
    /* 通过B0低电平唤醒，故BO初始化时为输入带上拉 */
    sysctrl_gpiomux_set(GPIO_B0, IO_GPIO);
    gpio_init(GPIO_B0);
    gpio_dir_set(GPIO_B0, GPIO_PIN_IN);
    gpio_pin_write(GPIO_B0, GPIO_PIN_SET);
    gpio_pulldirection_set(GPIO_B0, GPIO_PIN_PULLUP);
}

void sleep_config(void)
{
	mid_config_u mid_config;

    /* 通过B0低电平唤醒 */
    mid_config.p2p_config.wakeup_config.wakeup_source = P2P_WAKEUP_TIMER;
    mid_config.p2p_config.wakeup_config.wakeup_timing = 10000;
    /* 通过B0低电平唤醒，故BO初始化时为输入带上拉 */
    gpio_pulldirection_set(GPIO_B0, GPIO_PIN_PULLUP);
    tk86xx_config_update(&mid_config, P2P_WAKEUP_SRC | P2P_WAKEUP_TIMING);
    tk86xx_control(P2P_SLEEP, NULL, NULL);
}

