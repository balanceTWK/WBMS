/**
 * @file mac_proc.h
 * @brief 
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

#ifndef _MAC_PROC_H_
#define _MAC_PROC_H_
#include "tk86xx_mid.h"
//#include "usr_proc.h"
#include "stddef.h"
#include "string.h"

#define SYS_RF_WORK_MODE	           P2P_SLOT_LAN_6
#define SYS_RF_FREQ_UPLINK			   (473200000)
#define SYS_RF_FREQ_DOWNLINK		   (473200000)
#define SYS_RF_PWR			           13
#define SYS_RF_RATE_UPLINK			   P2P_RATE_13
#define SYS_RF_RATE_DOWNLINK		   P2P_RATE_13
#define SYS_RF_MAXBYTE                 30
#define SYS_DEST_DEV_ADDR              (0x00000001)
#define SYS_LOCAL_DEV_ADDR             (0x00000002)

#define SYS_RF_WAKEUP_ID	   100
#define SYS_RF_WAKEUP_PERIOD   1000
#define SYS_RF_TIMER_WAKEUP_PERIOD   10000

#define SYS_INFO                1              //配置信息打印控制宏定义
#define BUFFER_SIZE			    100

typedef enum
{
    DEVICE_OFFLINE = 0,  // 离线
    DEVICE_ONLINE,       // 在线
    DEVICE_TX_DONE,		 //数据发送完成
	DEVICE_TX_FAILED,	 //数据发送失败
    DEVICE_RX_DONE,		 //数据接收完成
    DEVICE_BUSY,		 //忙状态
} device_state_e;


typedef enum
{
    MAC_SEARCH_START = 0,  // 
    MAC_SEARCHING,       // 
    MAC_JOIN_START,
    MAC_JOINING,
	MAC_TX,
    MAC_TXING,
    MAC_TX_DONE,
	MAC_TX_FAILD,
    MAC_RX_DONE,
    MAC_IDLE,
} mac_state_e;

typedef struct
{
	uint8_t buffer[BUFFER_SIZE];
	uint16_t size;
} packet_t;


typedef struct
{
    void ( *init )( void );
    void ( *join )( void );
    void ( *rx_packet_get )( uint8_t *buffer, uint16_t *size, p2p_quality_t *quality);
    void ( *tx_packet_set )( uint8_t *buffer, uint16_t size );
    device_state_e ( *process )( void );
}mac_driver_t;

mac_driver_t *mac_radio_driver_init(void);

#endif
