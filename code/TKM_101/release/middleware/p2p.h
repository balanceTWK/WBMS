/**
 * @file 		p2p.h
 * @brief 		TK8610 P2P API
 * @author 		ping.li (ping.li@taolink-tech.com)
 * @version 	2.0
 * @date 		2023-02-07
 *
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * Change Logs:
 * Date           Author          Notes
 * 2023-03-15     ping.li         first implementation
 */
#ifndef __P2P_H__
#define __P2P_H__

#include <stdint.h>

// P2P模块的配置项标志位定义如下：
#define P2P_DEV_ADDR          0x00000001 // P2P模块的设备地址标志位
#define P2P_FILTER_FLAG       0x00000002 // P2P模块的地址过滤标志位
#define P2P_WORK_MODE         0x00000004 // P2P模块的工作模式标志位
#define P2P_TX_RATE_MODE      0x00000008 // P2P模块的发送速率模式标志位
#define P2P_RX_RATE_MODE      0x00000010 // P2P模块的接收速率模式标志位
#define P2P_BCN_MODE          0x00000020 // P2P模块的BCN模式标志位
#define P2P_BCN_ID            0x00000040 // P2P模块的BCN的ID标志位
#define P2P_TX_BCN_FREQ       0x00000080 // P2P模块的BCN发送频率标志位
#define P2P_RX_BCN_FREQ       0x00000100 // P2P模块的BCN接收频率标志位
#define P2P_TX_DATA_FREQ      0x00000200 // P2P模块的数据发送频率标志位
#define P2P_RX_DATA_FREQ      0x00000400 // P2P模块的数据接收频率标志位
#define P2P_TX_POWER          0x00000800 // P2P模块的发射功率标志位
#define P2P_TX_LEN_MAX        0x00001000 // P2P模块发送最长字节数标志位
#define P2P_GW_CHAN_NUM       0x00002000 // P2P模块的搜索网关的信道个数标志位
#define P2P_GW_CHAN_LIST      0x00004000 // P2P模块的搜索网关的信道列表标志位
#define P2P_RELAY_CHAN_NUM    0x00008000 // P2P模块的搜索中继的信道个数标志位
#define P2P_RELAY_CHAN_LIST   0x00010000 // P2P模块的搜索中继的信道列表标志位
#define P2P_UNFIXED_LEN_TYPE  0x00020000 // P2P模块的任意时隙长度的类型标志位
#define P2P_UNFIXED_ATTR      0x00040000 // P2P模块的任意时隙属性标志位
#define P2P_WAKEUP_SRC        0x00080000 // P2P模块的唤醒源标志位
#define P2P_WAKEUP_ID         0x00100000 // P2P模块的唤醒ID标志位
#define P2P_WAKEUP_FREQ       0x00200000 // P2P模块的唤醒信号载波频率标志位
#define P2P_WAKEUP_TIMING     0x00400000 // P2P模块的定时唤醒周期标志位
#define P2P_WAKEUP_LEVEL      0x00800000 // P2P模块的IO唤醒电平标志位
#define P2P_WAKEUP_CAD_PERIOD 0x01000000 // P2P模块的唤醒监听周期标志位
#define P2P_ALL_OPTION        0xFFFFFFFF // 所有配置标志位

#define P2P_SLEEP             1001 // P2P模块的休眠控制标志位
#define P2P_LISTEN            1002 // P2P模块的信道监听标志位
#define P2P_SINGLE_TONE       1003 // P2P模块的单TONE测试标志位
#define P2P_RF_SWITCH         1004 // P2P模块的射频开关标志位
#define P2P_NET_SEARCH        1005 // P2P模块的网络搜索控制标志位

/**
 * @brief 		 中间件的状态
 */
typedef enum
{
    P2P_SEND_FINISH = 1001, // P2P发送完成
} p2p_status_e;

typedef enum
{
    P2P_SLOT_MASTER      = 11, // 时隙主机模式
    P2P_SLOT_SLAVE       = 12, // 时隙从机模式
    P2P_SLOT_TKG300      = 13, // TKG300时隙模式
    P2P_SLOT_LAN_UNFIXED = 14, // LAN任意时隙模式
    P2P_SLOT_LAN_6       = 15, // LAN6时隙模式
    P2P_SLOT_LAN_60      = 16, // LAN60时隙模式
    P2P_BURST_NORMAL     = 21, // 突发模式
    P2P_BURST_LAN        = 22, // LAN突发模式
    P2P_RX_SENSI         = 72, // 灵敏度测试模式
} p2p_work_mode_e;

typedef enum
{
    P2P_RATE_7  = 7,  // 理论速率202bps
    P2P_RATE_8  = 8,  // 理论速率404bps
    P2P_RATE_9  = 9,  // 理论速率808bps
    P2P_RATE_10 = 10, // 理论速率1762bps
    P2P_RATE_11 = 11, // 理论速率3523bps
    P2P_RATE_12 = 12, // 理论速率7047bps
    P2P_RATE_13 = 13, // 理论速率2578bps
    P2P_RATE_14 = 14, // 理论速率5156bps
    P2P_RATE_15 = 15, // 理论速率10313bps
    P2P_RATE_16 = 16, // 理论速率20625bps
    P2P_RATE_17 = 17, // 理论速率41250bps
    P2P_RATE_18 = 18, // 理论速率82500bps
} p2p_rate_mode_e;

typedef enum
{
    P2P_BCN_AUTO = 0,  // 自动配置，按速率映射
    P2P_BCN_11   = 11, // BCN1.0的模式1
    P2P_BCN_12   = 12, // BCN1.0的模式2
    P2P_BCN_13   = 13, // BCN1.0的模式3
    P2P_BCN_14   = 14, // BCN1.0的模式4
    P2P_BCN_15   = 15, // BCN1.0的模式5
    P2P_BCN_16   = 16, // BCN1.0的模式6
    P2P_BCN_17   = 17, // BCN1.0的模式7
    P2P_BCN_21   = 21, // BCN2.0的模式1
    P2P_BCN_22   = 22, // BCN2.0的模式2
    P2P_BCN_23   = 23, // BCN2.0的模式3
    P2P_BCN_24   = 24, // BCN2.0的模式4
    P2P_BCN_25   = 25, // BCN2.0的模式5
    P2P_BCN_26   = 26, // BCN2.0的模式6
} p2p_bcn_mode_e;

typedef enum
{
    TX_POWER_0,  // 发送功率-20dbm
    TX_POWER_1,  // 发送功率-16dbm
    TX_POWER_2,  // 发送功率-10dbm
    TX_POWER_3,  // 发送功率-6dbm
    TX_POWER_4,  // 发送功率-4dbm
    TX_POWER_5,  // 发送功率-2dbm
    TX_POWER_6,  // 发送功率0dbm
    TX_POWER_7,  // 发送功率2dbm
    TX_POWER_8,  // 发送功率6dbm
    TX_POWER_9,  // 发送功率8dbm
    TX_POWER_10, // 发送功率10dbm
    TX_POWER_11, // 发送功率12dbm
    TX_POWER_12, // 发送功率15dbm
    TX_POWER_13, // 发送功率17dbm
    TX_POWER_14, // 发送功率17dbm
    TX_POWER_15, // 发送功率17dbm
} tx_power_e;

typedef enum
{
    P2P_FILTER_OFF = 0, // 不进行地址过滤
    P2P_FILTER_ON  = 1, // 进行地址过滤
} p2p_filter_flag_e;

typedef enum
{
    P2P_WAKEUP_NONE     = 0,      // 休眠后无唤醒源
    P2P_WAKEUP_EXTI_B0  = 0X0001, // 外部IO B0作为唤醒源
    P2P_WAKEUP_EXTI_B1  = 0X0002, // 外部IO B1作为唤醒源
    P2P_WAKEUP_EXTI_B2  = 0X0004, // 外部IO B2作为唤醒源
    P2P_WAKEUP_EXTI_B3  = 0X0008, // 外部IO B3作为唤醒源
    P2P_WAKEUP_EXTI_B4  = 0X0010, // 外部IO B4作为唤醒源
    P2P_WAKEUP_EXTI_B5  = 0X0020, // 外部IO B5作为唤醒源
    P2P_WAKEUP_EXTI_B6  = 0X0040, // 外部IO B6作为唤醒源
    P2P_WAKEUP_EXTI_B7  = 0X0080, // 外部IO B7作为唤醒源
    P2P_WAKEUP_TIMER    = 0X0100, // 定时器作为唤醒源
    P2P_WAKEUP_WIRELESS = 0X0200, // 空中载波信号作为唤醒源
} p2p_wakeup_src_e;

typedef enum
{
    P2P_EXTI_LOW  = 0X00, // 低电平触发中断
    P2P_EXTI_HIGH = 0X01, // 高电平触发中断
} p2p_exti_level_e;

typedef enum
{
    P2P_UNFIXED_LEN_TIME, // 时隙长度按时间计算（us）
    P2P_UNFIXED_LEN_BYTE, // 时隙长度按字节计算
} p2p_unfixed_len_type_e;

typedef enum
{
    P2P_UNFIXED_WORK_IDLE    = 6, // 6，空闲时隙
    P2P_UNFIXED_WORK_TX_DATA = 7, // 7，发送数据时隙
    P2P_UNFIXED_WORK_RX_DATA = 8, // 8，接收数据时隙
} p2p_unfixed_work_type_e;

typedef struct
{
    p2p_unfixed_work_type_e work_type; // 时隙工作类型
    uint32_t                slot_len;  // 时隙长度，字节数长度或者时间长度（us）
} p2p_unfixed_attr_t;

typedef struct
{
    p2p_rate_mode_e tx_rate_mode; // 发送速率模式
    p2p_rate_mode_e rx_rate_mode; // 接收速率模式
    p2p_bcn_mode_e  bcn_mode;     // BCN模式
    uint8_t         bcn_id;       // BCN的ID。取值范围：0~7
    uint32_t        tx_bcn_freq;  // BCN发送频率，470000000~510000000Hz
    uint32_t        rx_bcn_freq;  // BCN接收频率，470000000~510000000Hz
    uint32_t        tx_data_freq; // 数据发送频率，470000000~510000000Hz
    uint32_t        rx_data_freq; // 数据接收频率，470000000~510000000Hz
    tx_power_e      tx_power;     // 发射功率，功率表索引，0-15
} p2p_common_config_t;

typedef struct
{
    uint32_t          dev_addr;    // 本地地址
    p2p_filter_flag_e filter_flag; // 地址过滤
} p2p_burst_config_t;

typedef struct
{
    uint16_t               tx_len_max;          // 配置最大发送字节数，最大600字节
    uint32_t               dev_addr;            // 本地地址
    uint8_t                gw_chan_num;         // 搜索网关的信道个数，最多8个
    uint32_t               gw_chan_list[8];     // 搜索网关的信道列表（Hz）
    uint8_t                relay_chan_num;      // 搜索中继的信道个数，最多16个
    uint32_t               relay_chan_list[16]; // 搜索中继信道列表（Hz）
    p2p_unfixed_len_type_e unfixed_len_type;    // 任意时隙模式的时隙长度的类型，字节数长度或者时间长度
    uint8_t                unfixed_num;         // 任意时隙模式的时隙个数
    p2p_unfixed_attr_t    *unfixed_attr;        // 任意时隙模式的时隙属性
} p2p_slot_config_t;

typedef struct
{
    uint32_t         wakeup_source;     // 唤醒源
    uint16_t         wakeup_id;         // 唤醒ID，取值范围：1~720
    uint32_t         wakeup_freq;       // 唤醒信号载波频率（Hz）
    uint32_t         wakeup_timing;     // 定时唤醒时间间隔，单位ms
    p2p_exti_level_e wakeup_level;      // 电平唤醒触发条件
    uint32_t         wakeup_cad_period; // 唤醒监听周期，单位ms
} p2p_wakeup_config_t;

/**
 * @brief 		 P2P模块的配置
 */
typedef struct
{
    p2p_work_mode_e     work_mode;     // 工作模式
    p2p_common_config_t common_config; // 公共配置，任何模式均需配置
    p2p_burst_config_t  burst_config;  // 突发模式的特定配置
    p2p_slot_config_t   slot_config;   // 时隙模式的特定配置
    p2p_wakeup_config_t wakeup_config; // 休眠唤醒配置
} p2p_config_t;

/**
 * @brief 		 P2P模块网络状态信息
 */
typedef struct
{
    uint8_t  link_status;  // 无线链路状态。0-没有同步到BCN；1-已同步到BCN
    uint8_t  channel_type; // 当前选定信道类型。0-网关信道；1-中继信道
    uint32_t channel_freq; // 当前选定信道频点。单位:HZ
} p2p_nwk_status_t;

typedef struct
{
    p2p_nwk_status_t nwk_status;  // 网络状态
    uint8_t          version[32]; // 版本号
    uint8_t          layer;       // 层级
    uint16_t         frame_cnt;   // 帧号
    uint16_t         wakeup_id;   // 唤醒ID，取值范围：1~720
} p2p_info_t;

/**
 * @brief 		 P2P模块的消息
 */
typedef struct
{
    uint8_t *data;      // 数据
    uint16_t len;       // 数据的长度
    uint32_t dest_addr; // 突发模式的目的地址；时隙模式的时隙相对序号，接收时是RX时隙相对序号，发送时是TX时隙相对序号，且TX时隙0表示立即发送
} p2p_message_t;

/**
 * @brief 		 信号质量
 */
typedef struct
{
    int16_t rssi; // 接收的信号强度指示
    int16_t snr;  // 信噪比
} p2p_quality_t;

/**
 * @brief 		 数据接收的回调函数
 * @param        message: 消息内容
 * @param        quality: 消息质量，包括信噪比、信号强度
 */
typedef void (*p2p_data_receive_callback_t)(p2p_message_t *message, p2p_quality_t *quality);

/**
 * @brief 		 状态的回调函数
 */
typedef void (*p2p_status_callback_t)(p2p_status_e status);

/**
 * @brief       模块回调函数结构体
 */
typedef struct
{
    p2p_data_receive_callback_t receive_callback; // 数据接收回调
    p2p_status_callback_t       status_callback;  // 状态处理回调
} p2p_callback_t;

/***********************************API***********************************/
/**
 * @brief        初始化函数用于设置模块类型、模块配置、状态回调函数及数据接收的回调函数
 * @param[in]    config: 模块配置
 * @param[in]    receive_callback: 接收数据的回调函数
 * @param[in]    status_callback: 状态的回调函数，有发送数据成功和发送数据失败状态
 * @return       函数执行状态
 * @retval          0   : 执行成功
 * @retval          !0  : 执行失败，参考@mid_ret_e介绍
 */
int32_t p2p_init(p2p_config_t *config, p2p_callback_t *callback);

/**
 * @brief        状态机轮询函数，处理耗时操作，需要在主循环调用执行
 * @param        none
 * @return       none
 */
void p2p_poll(void);

/**
 * @brief        配置更新函数用于更新一个、多个或全部的配置项
 * @param[in]    config: 模块配置
 * @param[in]    option: 多个更新项标志位的“或”运算。例如更新MAC模块的速率及调频开关，
 *                       option = P2P_BCN_MODE | P2P_BCN_ID。如下参数组合：
 *                   @arg P2P_DEV_ADDR           P2P模块的设备地址标志位
 *                   @arg P2P_FILTER_FLAG        P2P模块的地址过滤标志位
 *                   @arg P2P_WORK_MODE          P2P模块的工作模式标志位
 *                   @arg P2P_RATE_MODE          P2P模块的速率模式标志位
 *                   @arg P2P_BCN_MODE           P2P模块的BCN模式标志位
 *                   @arg P2P_BCN_ID             P2P模块的BCN的ID标志位
 *                   @arg P2P_BCN_FREQ           P2P模块的BCN频率标志位
 *                   @arg P2P_TX_FREQ            P2P模块的发送频率标志位
 *                   @arg P2P_RX_FREQ            P2P模块的接收频率标志位
 *                   @arg P2P_TX_POWER           P2P模块的发射功率标志位
 *                   @arg P2P_TX_LEN_MAX         P2P模块发送最长字节数标志位
 *                   @arg P2P_WAKEUP_SRC         P2P模块的唤醒源标志位
 *                   @arg P2P_WAKEUP_ID          P2P模块的唤醒ID标志位
 *                   @arg P2P_WAKEUP_FREQ        P2P模块的唤醒信号载波频率标志位
 *                   @arg P2P_WAKEUP_TIMING      P2P模块的定时唤醒周期标志位
 *                   @arg P2P_WAKEUP_LEVEL       P2P模块的IO唤醒电平标志位
 *                   @arg P2P_WAKEUP_CAD_PERIOD  P2P模块的唤醒监听周期标志位
 *                   @arg P2P_ALL_OPTION         所有配置标志位
 * @return       函数执行状态
 * @retval          0   : 执行成功
 * @retval          !0  : 执行失败，参考@mid_ret_e介绍
 */
int32_t p2p_config_update(p2p_config_t *config, uint32_t option);

/**
 * @brief        配置查询函数用于查询模块类型及模块配置
 * @param[out]   config: 模块配置
 * @param[out]   info: 模块信息
 * @return       函数执行状态
 * @retval          0   : 执行成功
 */
int32_t p2p_config_get(p2p_config_t *config, p2p_info_t *info);

/**
 * @brief        数据发送函数用于发送数据
 * @param[in]    message: 发送数据结构体，包含数据、数据长度和目的终端地址
 * @return       函数执行状态
 * @retval          0   : 执行成功
 * @retval          !0  : 执行失败，参考@mid_ret_e介绍
 */
int32_t p2p_data_transmit(p2p_message_t *message);

/**
 * @brief        功能控制函数用于功能控制
 * @param[in]    cmd: 功能项的标志位.可选参数：
 *                  P2P_SLEEP   : 休眠控制
 *                  P2P_LISTEN  : 载波侦听
 *                  P2P_SINGLE_TONE : 单Tone控制
 * @param[in]    arg_in:
 *                  P2P_SLEEP时，arg_in为NULL
 *                  P2P_LISTEN时，arg_in为uint32_t *freq; 监听频率
 *                  P2P_SINGLE_TONE时，arg_in为uint32_t *single_tone_freq， 单tone频率
 * @param[out]   arg_out:
 *                  P2P_SLEEP时，arg_out为NULL
 *                  P2P_LISTEN时，arg_out为int16_t *rssi; 监听结果
 *                  P2P_SINGLE_TONE时，arg_out为NULL
 * @return       函数执行状态
 * @retval          0   : 执行成功
 * @retval          !0  : 执行失败，参考@mid_ret_e介绍
 */
int32_t p2p_control(uint32_t cmd, void *arg_in, void *arg_out);
#endif