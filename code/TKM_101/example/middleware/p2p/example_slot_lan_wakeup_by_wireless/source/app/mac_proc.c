/**
 * @file mac_proc.c
 * @brief MAC层通用驱动
 * 本驱动实现MAC层入网、数据发送、数据接收等状态机维护，对外接口5个。
 * 1、mac_driver_init：         执行MAC即RF的初始化
 * 2、mac_driver_joinnet：      执行入网动作
 * 3、mac_driver_get_rx_packet：执行读取数据当做
 * 4、mac_driver_set_tx_packet：执行发送数据动作
 * 5、mac_driver_process：      执行MAC层状态机维护
 * @author jeff (jeff.liu@taolink-tech.com)
 * @version 1.0
 * @date 2023-03-22
 * 
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2023-03-22 <td>1.0     <td>jeff     <td>内容
 * </table>
 */
#include "mac_proc.h"
#include "tk_delay.h"
#include "tk_printf.h"
#include "uart_drv.h"



static packet_t packet_tx, packet_rx;
static p2p_quality_t g_mac_quality;
static mac_state_e mac_state = MAC_IDLE;
static mac_driver_t mac_driver;

static void mac_receive_data_callback(p2p_message_t *message, p2p_quality_t *quality);
static void mac_status_callback(p2p_status_e p2p_status);

static mid_callback_u usr_mid_callback = {
    .p2p_callback.receive_callback = mac_receive_data_callback,
    .p2p_callback.status_callback  = mac_status_callback,

};


/**
 * @brief MAC层数据接收回调函数
 * @param  message
 * @param  quality
 */
static void mac_receive_data_callback(p2p_message_t *message, p2p_quality_t *quality)
{
	APP_DBG("RECEIVE DATA IN CALLBACK\r\n");
	if (message == NULL)return;
	if (message->len > BUFFER_SIZE)
	{
		packet_rx.size = BUFFER_SIZE;
	}
	else
	{
		packet_rx.size = message->len;
	}

	memcpy(packet_rx.buffer, message->data, packet_rx.size);

	if (quality != NULL)
	{
		g_mac_quality.rssi = quality->rssi;
		g_mac_quality.snr = quality->snr;
	}
	mac_state = MAC_RX_DONE;

}


/**
 * @brief MAC层状态回调函数
 * @param  p2p_status
 */
static void mac_status_callback(p2p_status_e p2p_status)
{
	mac_state = MAC_TX_DONE;
}

/**
 * @brief 入网
 */
void mac_driver_joinnet(void)
{
    mac_state = MAC_SEARCH_START;
}

/**
 * @brief MAC状态轮询函数
 * 本函数实现MAC层基本状态机维护功能
 * @return device_state_e 
 */
device_state_e mac_driver_process(void)
{
    uint8_t result = DEVICE_OFFLINE, scan_type = 1;;
    mid_ret_e    ret;
    mid_info_u   info;
    mid_mode_e   mode;
    mid_config_u config;

    switch (mac_state)
    {
        case MAC_SEARCH_START:
            ret = tk86xx_control(P2P_NET_SEARCH, &scan_type, NULL);
            if (MID_SUCCESS != ret)
            {
                mac_state = MAC_SEARCH_START;
            }
            else
            {
                mac_state = MAC_SEARCHING;
                APP_DBG("MAC_SEARCH_START OK\r\n");
            }
            result = DEVICE_BUSY;
            break;
        case MAC_SEARCHING:
            ret = tk86xx_config_get(&mode, &config, &info);
            if (info.p2p_info.nwk_status.link_status == 1)        //无线已同步到BCN。
            {
                mac_state = MAC_JOINING;
                APP_DBG("MAC_SEARCHING OK\r\n");
            }
            else if (info.p2p_info.nwk_status.link_status == 0)  //无线未同步到BCN。
            {
                mac_state = MAC_SEARCHING;
            }
            else
            {
                mac_state = MAC_SEARCHING;
            }
            result = DEVICE_BUSY;

            break;

        case MAC_JOINING:
            ret = tk86xx_config_get(&mode, &config, &info);
            if (info.p2p_info.nwk_status.link_status == 1)
            {
                mac_state = MAC_JOINING;
                result = DEVICE_ONLINE;
            }
            else
            {
                mac_state = MAC_JOINING;
                result = DEVICE_OFFLINE;
            }

            break;
        case MAC_TX:
            {
                mid_message_u msg;
                msg.p2p_message.data = packet_tx.buffer;                    //数据地址
                msg.p2p_message.len = packet_tx.size;                       //数据长度
                msg.p2p_message.dest_addr = 0;

                ret = tk86xx_data_transmit(&msg);                           //通过无线发送数据

                mac_state = MAC_TXING;
                result = DEVICE_BUSY;
                if (ret != MID_SUCCESS)
                {
                    mac_state = MAC_JOINING;
                }
                APP_DBG("MAC_TX:%d\r\n",ret);
            }
            break;
        case MAC_TXING:

            mac_state = MAC_TXING;
            result = DEVICE_BUSY;
            break;
        case MAC_TX_DONE:
            mac_state = MAC_JOINING;
            result = DEVICE_TX_DONE;
            APP_DBG("MAC_TX_DONE OK\r\n");

            break;
        case MAC_TX_FAILD:
        	mac_state = MAC_JOINING;
        	result = DEVICE_TX_FAILED;
        	APP_DBG("MAC_TX_FAILD OK\r\n");

            break;
        case MAC_RX_DONE:
        	mac_state = MAC_JOINING;
        	result = DEVICE_RX_DONE;
        	APP_DBG("MAC_RX_DONE OK\r\n");

        	break;
        default:
        	mac_state = MAC_JOINING;
            result = DEVICE_BUSY;
            break;
    }
    return result;
}

/**
 * @brief 设置发送数据
 * @param  buffer           
 * @param  size             
 */
void mac_driver_set_tx_packet(uint8_t *buffer, uint16_t size)
{
	if (buffer == NULL)return;
	if (size > BUFFER_SIZE)size = BUFFER_SIZE;

	packet_tx.size = size;
	memcpy(packet_tx.buffer, buffer, packet_tx.size);
	mac_state = MAC_TX;
}

/**
 * @brief 获取接收到的数据
 * @param  buffer           
 * @param  size             
 * @param  quality          
 */
void mac_driver_get_rx_packet(uint8_t *buffer, uint16_t *size, p2p_quality_t *quality)
{
	if (buffer == NULL || size == NULL)return;

	*size = packet_rx.size;
	memcpy(buffer, packet_rx.buffer, packet_rx.size);

	if (quality != NULL)
	{
		quality->rssi = g_mac_quality.rssi;
		quality->snr = g_mac_quality.snr;
	}
}

/**
 * @brief 射频参数初始化
 * 重点参数讲解：
 * 1、gw_chan_num终端预置信道个数，此值和gw_chan_list网关信道列表配合使用，指的是gw_chan_list中有效网关信道个数。
 * 2、gw_chan_list终端信道列表，最多允许8个信道，这个信道列表和网关工作信道相匹配。工作时，终端会根据此列表搜索，搜索完成后选出最佳信道，并在此信道工作。
 * 3、bcn_id BCN的ID。取值范围：0~7。此值要和终端对接的大网关相匹配，否则会无法入网。
 * 4、relay_chan_num终端预置中继信道个数，此值和relay_chan_list中继信道列表配合使用，指的是relay_chan_list中有效中继信道个数。不使用中继时此值置零。
 * 5、relay_chan_list终端预置的中继信道列表，这个信道列表和中继的工作信道相匹配。工作时，终端会根据此列表搜索，搜索完成后选出最佳信道，并在此信道工作。
 */
void mac_driver_init(void)
{
	int ret;
    /*参数配置*/
    static mid_config_u mid_config = {
        /*工作模式设置*/
    	.p2p_config.work_mode                     = SYS_RF_WORK_MODE,        // LAN时隙模式,此模式带轻量级协议，采用星形拓扑，实现终端到网关通信
        /*共用参数设置*/
		.p2p_config.common_config.tx_rate_mode    = SYS_RF_RATE_UPLINK,     // 速率模式
		.p2p_config.common_config.rx_rate_mode    = SYS_RF_RATE_DOWNLINK,   // 速率模式
		.p2p_config.common_config.bcn_mode	      = P2P_BCN_AUTO,           // BCN模式选择
		.p2p_config.common_config.bcn_id	      = 0,                      // BCN的ID
		.p2p_config.common_config.tx_bcn_freq     = SYS_RF_FREQ_UPLINK,     // BCN频率
		.p2p_config.common_config.tx_data_freq    = SYS_RF_FREQ_UPLINK,     // BCN频率
		.p2p_config.common_config.rx_bcn_freq     = SYS_RF_FREQ_DOWNLINK,   // 发送频率
		.p2p_config.common_config.rx_data_freq    = SYS_RF_FREQ_DOWNLINK,   // 接收频率
		.p2p_config.common_config.tx_power        = SYS_RF_PWR,             // 发送功率
        /*时隙模式参数设置*/
        .p2p_config.slot_config.dev_addr          = SYS_LOCAL_DEV_ADDR,     // 本地地址 启用地址过滤时使用
        .p2p_config.slot_config.gw_chan_num       = 1,
        .p2p_config.slot_config.gw_chan_list      = {473200000},
        .p2p_config.slot_config.relay_chan_num    = 0,
        .p2p_config.slot_config.relay_chan_list   = {0,0,0,0,0},
    };

    /*射频参数初始化*/
    ret = tk86xx_init(P2P_MODE, &mid_config, &usr_mid_callback);
    tk_printf("\n%s\n", ret == 0 ? "init success" : "init fail");
#if SYS_INFO
    tk_printf("\n******rf parameter******\n");
    tk_printf("\ndevice_mode:\t%d\n", mid_config.p2p_config.work_mode);
    tk_printf("tx rate_mode:\t%d\n", mid_config.p2p_config.common_config.tx_rate_mode);
    tk_printf("rx rate_mode:\t%d\n", mid_config.p2p_config.common_config.rx_rate_mode);
    tk_printf("tx_power:\t%d\n", mid_config.p2p_config.common_config.tx_power);
    tk_printf("local dev_addr:\t%x\n", mid_config.p2p_config.slot_config.dev_addr);
    tk_printf("gw_chan_list[0]:\t%d\n", mid_config.p2p_config.slot_config.gw_chan_list[0]);
#endif

}

/**
 * @brief 初始化MAC层回调函数
 * @return mac_driver_t*
 */
mac_driver_t *mac_radio_driver_init(void)
{
    /*MAC初始化*/
	mac_driver.init = mac_driver_init;
    /*MAC入网*/
	mac_driver.join = mac_driver_joinnet;
    /*获取接收到的数据*/
	mac_driver.rx_packet_get = mac_driver_get_rx_packet;
    /*设置发送数据*/
	mac_driver.tx_packet_set = mac_driver_set_tx_packet;
    /*MAC状态轮询*/
	mac_driver.process = mac_driver_process;

	return &mac_driver;
}



