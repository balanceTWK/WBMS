/**
 * @file main.c
 * @brief 本例程采用时隙LAN的工作模式，实现数据收发以及休眠功能，休眠后通过无线信号唤醒终端。
 * 终端被唤醒后，如果收到以68开头的数据包，会给出以68开头应答数据包，发送完成后立即进入无线唤醒的休眠模式。
 * @author jeff (jeff.liu@taolink-tech.com)
 * @version 1.0
 * @date 2023-06-12
 * 
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2023-06-12 <td>1.0     <td>jeff     <td>内容
 * </table>
 */

#include <stdio.h>
#include "uart_drv.h"
#include "tk86xx_mid.h"
#include "timer_drv.h"
#include "usr_proc.h"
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
	tk_printf("****** example slot lan wakeup by wireless ******\r\n");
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
				static uint32_t loop_timeout = 0;
				loop_timeout++;
				if (loop_timeout > 1888000 * 3)
				{
					APP_DBG("SLEEP ONGOING\r\n");
			        sleep_config();					//终端休眠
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


				static uint32_t send_cnt = 0;
				uint8_t mid_send_buffer[30] = {0x68,0,0,0,0,5,6,7,8,9};


				if (send_finished == 1)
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
		default:
			break;
		}
		/* 需要轮询的函数 */
		//usr_proc_poll();
	}
}
