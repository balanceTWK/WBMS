/**
 * @file usr_proc.c
 * @brief 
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

#include "usr_proc.h"
#include "uart_drv.h"
#include "timer_drv.h"


static uint32_t sleep_time_ref = 0;
static uint8_t ack_flag = 0, ack_finish = 0;

static void usr_proc_receive_data_deal(p2p_message_t *message, p2p_quality_t *quality);
static void usr_proc_status_callback(p2p_status_e status);
void sleep_time_ref_refresh(void);

/*回调函数不要置为空（NULL）*/
static mid_callback_u usr_mid_callback = {
    .p2p_callback.receive_callback = usr_proc_receive_data_deal,
    .p2p_callback.status_callback  = usr_proc_status_callback,
};

/**
 * @brief 
 * @return mid_callback_u* 
 */
mid_callback_u *usr_mid_callback_get(void)
{
    return &usr_mid_callback;
}

/**
 * @brief 
 * @param  message          
 * @param  quality          
 */
static void usr_proc_receive_data_deal(p2p_message_t *message, p2p_quality_t *quality)
{

	tk_printf("RSSI:%d, SNR:%d", quality->rssi, quality->snr);
	tk_printf("  RECEIVE DATA: ");
	for (int32_t i = 0; i < message->len; i++)
	{
		tk_printf("%02x", message->data[i]);
	}

    if (message->data[0] == 0x68)
    {
    	ack_flag = 1;
    }
    sleep_time_ref_refresh();
}

static void usr_proc_status_callback(p2p_status_e status)
{
	APP_DBG("SEND FINISH\n");
	ack_finish = 1;
}

/**
 * @brief 刷新休眠基准时间
 */
void sleep_time_ref_refresh(void)
{
    sleep_time_ref = current_time_get();
}

/**
 * @brief 获取休眠基准时间
 * @return uint32_t 
 */
uint32_t sleep_time_ref_get(void)
{
    return sleep_time_ref;
}

/**
 * @brief 
 */
void usr_proc_rf_uplink_deal(void)
{
    mid_message_u msg;
    static uint8_t mid_send_buffer[30] = {0x66,1,2,3,4,5,6,7,8,9};


    /*透传数据上报*/
	if (uart1_receivedata.rxdoneflag == 1)
	{       
		sleep_time_ref_refresh();

		uart1_receivedata.rxdoneflag = 0;
        /* 发送数据 */
        msg.p2p_message.data = (uint8_t *)uart1_receivedata.buff;
        msg.p2p_message.len = uart1_receivedata.packetlen;
        msg.p2p_message.dest_addr = 0xffffffff;

        /* 发送数据 */
        tk86xx_data_transmit(&msg);

        APP_DBG("SEND DATA:");
        for (uint16_t i = 0; i < uart1_receivedata.packetlen; i++)
        {
        	APP_DBG("%02x", uart1_receivedata.buff[i]);
        }
        APP_DBG("\r\n");
        uart1_receivedata.packetlen = 0;
	}

    /*终端发送应答数据*/
    if (ack_flag)
    {
    	ack_flag = 0;

        msg.p2p_message.data = mid_send_buffer;         //数据地址
        msg.p2p_message.len = 10;                       //数据长度
        msg.p2p_message.dest_addr = 0xffffffff;          //目的地址，当目的地址为0xffffffff时，为广播地址，不启用地址过滤

        /* 通过无线发送数据 */
        tk86xx_data_transmit(&msg);
        APP_DBG("\nACK DATA:");
        for (uint16_t i = 0; i < 10; i++)
        {
        	APP_DBG("%02x", mid_send_buffer[i]);
        }
        APP_DBG("\r\n");
    }
}

/**
 * @brief 
 */
void usr_proc_sleep_deal(void)
{
    if ((current_time_get() >= (sleep_time_ref_get() + 3000)) || ack_finish)
    {
    	sleep_time_ref_refresh();
    	APP_DBG("SLEEP ONGOING\r\n");
        sleep_config();
    }
}


/**
 * @brief 
 */
void usr_proc_poll(void)
{
	/* 上行数据处理 */
	usr_proc_rf_uplink_deal();
    /* 休眠 */
    usr_proc_sleep_deal();
}
