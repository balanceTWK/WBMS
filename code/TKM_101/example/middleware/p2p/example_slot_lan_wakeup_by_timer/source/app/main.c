/**
 * @file main.c
 * @brief 本例程采用时隙LAN工作模式，终端直接挂接在网关下面，睡眠后周期醒来上报数据功能。
 * 主机10秒周期上报数据，通过UART1打印LOG。
 * 时隙LAN工作模式带有轻量级协议，采用星形拓扑，也可以通过指定中继进行路由，实现终端到网关的数据通信。
 * @author jeff (jeff.liu@taolink-tech.com)
 * @version 1.0
 * @date 2023-02-27
 * 
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2023-02-27 <td>1.0     <td>jeff     <td>内容
 * </table>
 */

#include <stdio.h>
#include "uart_drv.h"
#include "tk86xx_mid.h"
#include "timer_drv.h"
#include "sleep_drv.h"
#include "tk_printf.h"
#include "sysctrl_hal.h"
#include "mac_proc.h"

mac_driver_t *turmass_mac = NULL;
static uint8_t send_finished = 1;

/**
 * @brief
 * @return int
 */
int main(void)
{
	/*系统时钟初始化*/
	sysctrl_sysclk_select(SYSCLK_OSC32M);
	/*唤醒IO口初始化*/
    sleep_io_init();
    /*调试串口初始化*/
	uart1_drv_init(BAUD_RATE_115200);
	/*射频初始化*/
	turmass_mac = mac_radio_driver_init();
	turmass_mac->init();
	/*入网*/
	turmass_mac->join();
	/*例程信息打印*/
	tk_printf("****** example slot lan wakeup by timer ******\r\n");
	tk_printf("****** Compiled: %s %s ******\n\r", __DATE__, __TIME__);
	while (1)
	{
		/* TurMass系统轮询，用到RF硬件资源，必须在主循环调用此接口，且主循环不能有阻塞延时 */
		tk86xx_poll();
		/*MAC层状态轮询*/
		switch(turmass_mac->process())
		{
		case DEVICE_OFFLINE:
			APP_DBG("DEVICE_OFFLINE\r\n");
			turmass_mac->join();
			break;
		case DEVICE_ONLINE:
			{
				static uint32_t count = 0;
				static uint32_t send_cnt = 0;
				uint8_t mid_send_buffer[30] = {0x68,0,0,0,0,5,6,7,8,9};

				count++;
				if (count % 188000 == 0 && send_finished == 1)
				{
					send_finished = 0;
					send_cnt++;
					mid_send_buffer[1] = send_cnt;
					mid_send_buffer[2] = send_cnt >> 8;
					mid_send_buffer[3] = send_cnt >> 16;
					mid_send_buffer[4] = send_cnt >> 24;
					turmass_mac->tx_packet_set(mid_send_buffer, 10);
					APP_DBG("SEND DATA:");
					for (uint16_t i = 0; i < 10; i++)
					{
						APP_DBG("%02x", mid_send_buffer[i]);
					}
					APP_DBG("\r\n");
				}

			}
			break;
		case DEVICE_TX_DONE:
			APP_DBG("DEVICE_TX_DONE\r\n");
			APP_DBG("SLEEP ONGOING\r\n");
	        sleep_config();					//终端休眠
			break;
		case DEVICE_TX_FAILED:
			break;
		case DEVICE_RX_DONE:
			{
				uint8_t receive_buffer[100];
				uint16_t buffer_len = 0;

				turmass_mac->rx_packet_get(receive_buffer, &buffer_len, NULL);
				APP_DBG("RECEIVE DATA:");
				for (uint16_t i = 0; i < buffer_len; i++)
				{
					APP_DBG("0x%02x ", receive_buffer[i]);
				}
				APP_DBG("\r\n");

			}
			break;
		default:
			break;
		}
		/* 需要轮询的函数 */
		//usr_proc_poll();
	}
}
