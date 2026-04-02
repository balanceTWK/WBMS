/**
 * @file 		tk86xx_phy.h
 * @brief 		TK86xx PHY API
 * @author 		sean (sean.hu@taolink-tech.com)
 * @version 	2.0
 * @date 		2023-02-05
 *
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 */

#ifndef __TK86XX_PHY_H__
#define __TK86XX_PHY_H__

#include <stdint.h>
#include "ao_hal.h"

#define MAX_TX_BUF_SIZE                 608 // 数据发送缓存的最大值

// 返回值定义如下：
#define PHY_SUCCESS                     (0)          // 成功
#define PHY_WAKEUP_SUCCESS              (1)          // 预唤醒处理成功
#define PHY_PRESEND_SUCCESS             (2)
#define PHY_FAIL                        (-50)        // 失败
#define PHY_PARAM_ERR                   (-51)        // 参数错误
#define PHY_PARAM_LEN_ERR               (-52)        // 参数长度错误
#define PHY_TIMEOUT                     (-53)        // 超时
#define PHY_PARAM_WAKEUP_MODE_ERR       (-54)        // 唤醒模式错误
#define PHY_PARAM_WAKEUP_IO_LEVEL_ERR   (-55)        // IO唤醒电平错误
#define PHY_PARAM_WAKEUP_TIMER_TIME_ERR (-56)        // 定时唤醒时间错误
#define PHY_PARAM_WAKEUP_ID_ERR         (-57)        // 空中信号唤醒ID错误
#define PHY_PARAM_WAKEUP_FREQ_ERR       (-58)        // 空中信号唤醒频率错误
#define PHY_PARAM_WAKEUP_CAD_PERIOD_ERR (-59)        // 空中信号唤醒周期错误
#define PHY_PARAM_WAKEUP_MS_MODE_ERR    (-60)        // 空中信号唤醒主从模式错误

#define FRAME_CONTINUOUS                (0xFFFFFFFF) // 帧的数量，无限帧

/**
 * @brief 		时隙工作类型
 */
typedef enum
{
    SLOT_WORK_IDLE = 6,     // 6，空闲时隙
    SLOT_WORK_TX_DATA,      // 7，发送数据时隙
    SLOT_WORK_RX_DATA,      // 8，接收数据时隙
    SLOT_WORK_GW_TX_DATA,   // 9，大网关发送数据时隙
    SLOT_WORK_TX_DATA_LOOP, // 10，回环发送数据时隙
    SLOT_WORK_TX_BCN,       // 11，发送BCN时隙
    SLOT_WORK_RX_BCN,       // 12，接收BCN时隙
    SLOT_WORK_SCAN_BCN,     // 13，SCAN BCN时隙
    SLOT_WORK_TX_BCN_LOOP,  // 14，回环发送BCN时隙
    SLOT_WORK_TX_TONE,      // 15，发送载波信号时隙
    SLOT_WORK_MAX,
} slot_work_type_e;

/**
 * @brief		时隙中继类型
 *
 */
typedef enum
{
    SLOT_INTR_NONE,            // 0,
    SLOT_INTR_IDLE_DONE,       // 1，IDLE 时隙完成
    SLOT_INTR_TX_BCN_DONE,     // 2，TX BCN 时隙完成
    SLOT_INTR_RX_BCN_DONE,     // 3，RX BCN 时隙完成
    SLOT_INTR_TX_DATA_DONE,    // 4，TX DATA 时隙完成
    SLOT_INTR_RX_DATA_DONE,    // 5，RX DATA 时隙完成
    SLOT_INTR_TX_BCN_ONGOING,  // 6，TX BCN 时隙进行中
    SLOT_INTR_RX_BCN_ONGOING,  // 7，RX BCN 时隙进行中
    SLOT_INTR_TX_DATA_ONGOING, // 8，TX DATA 时隙进行中
    SLOT_INTR_RX_DATA_ONGOING, // 9，RX DATA 时隙进行中
    SLOT_INTR_TX_TONE_DONE,    // 10， 单 TONE 发送完成
    SLOT_INTR_MAX
} slot_intr_type_e;

typedef enum
{
    INTR_OPERATION_SUCCESS, // 时隙处理成功
    INTR_OPERATION_FAILED   // 时隙处理失败
} slot_intr_status_e;

/**
 * @brief 		速率模式
 */
typedef enum
{
    RATE_MODE_7  = 7,  // 理论速率202bps，P2P模式使用
    RATE_MODE_8  = 8,  // 理论速率404bps，P2P模式使用
    RATE_MODE_9  = 9,  // 理论速率808bps，P2P模式使用
    RATE_MODE_10 = 10, // 理论速率1762bps，P2P模式使用
    RATE_MODE_11 = 11, // 理论速率3523bps，P2P模式使用
    RATE_MODE_12 = 12, // 理论速率7047bps，P2P模式使用
    RATE_MODE_13 = 13, // 理论速率2578bps，P2P模式使用
    RATE_MODE_14 = 14, // 理论速率5156bps，P2P模式使用
    RATE_MODE_15 = 15, // 理论速率10313bps，P2P模式使用
    RATE_MODE_16 = 16, // 理论速率20625bps，P2P模式使用
    RATE_MODE_17 = 17, // 理论速率41250bps，P2P模式使用
    RATE_MODE_18 = 18, // 理论速率82500bps，P2P模式使用
    RATE_MODE_19 = 19, // 对接大网关使用
    RATE_MODE_20 = 20, // 对接大网关使用
    RATE_MODE_21 = 21, // 对接大网关使用
    RATE_MODE_22 = 22, // 对接大网关使用
    RATE_MODE_23 = 23, // 对接大网关使用
    RATE_MODE_24 = 24, // 对接大网关使用
    RATE_MODE_25 = 25, // 对接大网关使用
    RATE_MODE_26 = 26, // 对接大网关使用
} rate_mode_e;

/**
 * @brief 		发送功率
 */
typedef enum
{
    PWR_N32DBM = -32, // 发送功率：-32dbm
    PWR_N30DBM = -30, // 发送功率：-30dbm
    PWR_N28DBM = -28, // 发送功率：-28dbm
    PWR_N26DBM = -26, // 发送功率：-26dbm
    PWR_N24DBM = -24, // 发送功率：-24dbm
    PWR_N22DBM = -22, // 发送功率：-22dbm
    PWR_N20DBM = -20, // 发送功率：-20dbm
    PWR_N16DBM = -16, // 发送功率：-16dbm
    PWR_N10DBM = -10, // 发送功率：-10dbm
    PWR_N6DBM  = -6,  // 发送功率：-6dbm
    PWR_N4DBM  = -4,  // 发送功率：-4dbm
    PWR_N2DBM  = -2,  // 发送功率：-2dbm
    PWR_0DBM   = 0,   // 发送功率：0dbm
    PWR_P2DBM  = 2,   // 发送功率：2dbm
    PWR_P6DBM  = 6,   // 发送功率：6dbm
    PWR_P8DBM  = 8,   // 发送功率：8dbm
    PWR_P10DBM = 10,  // 发送功率：10dbm
    PWR_P12DBM = 12,  // 发送功率：12dbm
    PWR_P15DBM = 15,  // 发送功率：15dbm
    PWR_P17DBM = 17,  // 发送功率：17dbm
    PWR_P18DBM = 18,  // 发送功率：18dbm
    PWR_P20DBM = 20,  // 发送功率：20dbm
} rf_pwr_e;

/**
 * @brief 		工作模式
 */
typedef enum
{
    WORK_MODE_P2P_SLOT    = 11, // P2P时隙模式
    WORK_MODE_TKG800_MAC1 = 31, // 网关模式1.0
    WORK_MODE_TKG800_MAC2 = 32, // 网关模式2.0
} work_mode_e;

/**
 * @brief 		时隙长度的类型
 */
typedef enum
{
    SLOT_LEN_TIME, // 时隙长度按时间计算（us）
    SLOT_LEN_BYTE, // 时隙长度按字节计算
} slot_len_type_e;

/**
 * @brief        BCN模式
 *
 */
typedef enum
{
    BCN_MODE_DEFAULT,
    BCN_1_0_MODE_1 = 11,
    BCN_1_0_MODE_2 = 12,
    BCN_1_0_MODE_3 = 13,
    BCN_1_0_MODE_4 = 14,
    BCN_1_0_MODE_5 = 15,
    BCN_1_0_MODE_6 = 16,
    BCN_1_0_MODE_7 = 17,
    BCN_2_0_MODE_1 = 21,
    BCN_2_0_MODE_2 = 22,
    BCN_2_0_MODE_3 = 23,
    BCN_2_0_MODE_4 = 24,
    BCN_2_0_MODE_5 = 25,
    BCN_2_0_MODE_6 = 26,
} bcn_mode_e;

/**
 * @brief		发送时隙状态控制
 *
 */
typedef enum
{
    TX_SLOT_STATE_DYNAMIC,
    TX_SLOT_STATE_FIXED,
} tx_slot_state_e;

/**
 * @brief 		射频模式
 */
typedef enum
{
    RF_OFF, // 射频关闭模式
    RF_ON,  // 射频开启模式
} rf_mode_e;

/**
 * @brief 		射频状态
 */
typedef enum
{
    RF_IDLE,   // 射频处于空闲状态
    RF_ONGOING // 射频处于发送状态
} rf_status_e;

/**
 * @brief 		侦听的带宽
 */
typedef enum
{
    LISTEN_BW_0, // 理论采样时间2ms 理论检测边界-106dbm
    LISTEN_BW_1, // 理论采样时间2ms 理论检测边界-109dbm
    LISTEN_BW_2, // 理论采样时间2ms 理论检测边界-112dbm
    LISTEN_BW_3, // 理论采样时间4ms 理论检测边界-115dbm
    LISTEN_BW_4, // 理论采样时间7ms 理论检测边界-118dbm
    LISTEN_BW_5, // 理论采样时间13ms 理论检测边界-121dbm
    LISTEN_BW_6, // 理论采样时间25ms 理论检测边界-124dbm
    LISTEN_BW_7, // 理论采样时间49ms 理论检测边界-127dbm
} listen_bw_e;

/**
 * @brief 		空中信号唤醒主从模式
 */
typedef enum
{
    WAKEUP_MASTER = 0X00, // 主模式（唤醒端）
    WAKEUP_SLAVE  = 0X01, // 从模式（被唤醒端）
} wakeup_master_slave_e;

/**
 * @brief 		导频模式
 */
typedef enum
{
    PILOT_DISABLE, // 关闭导频
    PILOT_ENABLE,  // 开启导频
} pilot_mode_e;

/**
 * @brief 		时隙属性
 */
typedef struct
{
    slot_work_type_e work_type; // 时隙工作类型
    uint32_t         slot_len;  // 时隙长度，字节数长度或者时间长度（us）
    rate_mode_e      rate_mode; // 速率（带宽）
    uint32_t         freq;      // 频点（Hz）
    rf_pwr_e         rf_pwr;    // 发送功率（dbm）
} slot_attr_t;

/**
 * @brief 		时隙模式配置
 */
typedef struct
{
    uint8_t         slot_num;     // 时隙个数，最大值100
    slot_len_type_e len_type;     // 时隙长度的类型，字节数长度或者时间长度
    bcn_mode_e      bcn_mode;     // BCN 模式
    tx_slot_state_e tx_slot_ctrl; // 发送时隙状态控制
    uint32_t        frame_cnt;    // 帧的数量。0xFFFFFFFF表示无限帧，适用于时隙模式
    uint16_t        user_id;      // [0:2] 是 BCN 的 ID，[3:5] 是层级，[9] 是 RXGW_ENABLE，[10] 是 turmass version
    slot_attr_t    *attr;         // 时隙属性
} slot_config_t;

/**
 * @brief 		射频配置
 */
typedef struct
{
    work_mode_e   mode;   // 工作模式
    slot_config_t config; // 工作配置
} rf_config_t;

/**
 * @brief 		时隙序号信息
 */
typedef struct
{
    uint32_t           frame_index;      // 帧序号
    uint8_t            slot_index;       // 时隙序号
    slot_work_type_e   slot_work_type;   // 时隙工作类型
    slot_intr_type_e   slot_intr_type;   // 时隙中断类型
    slot_intr_status_e slot_intr_status; // 时隙中断状态
} slot_index_info_t;

/**
 * @brief 		信号质量信息
 */
typedef struct
{
    int16_t data_rssi; // 接收的信号强度指示
    int16_t bcn_rssi;  // 接收的BCN强度指示
    int16_t snr;       // 信噪比
    int16_t cfo;       // 载波频偏
    uint8_t layer;     // 层级
} quality_info_t;

/**
 * @brief 		唤醒配置
 */
typedef struct
{
    wakeup_source_e       wakeup_source;     // 休眠类型，复合唤醒模式只支持定时器唤醒与外部IO唤醒复合，空中信号唤醒与外部IO唤醒复合两种模式
    wakeup_master_slave_e master_slave_mode; // 空中信号唤醒-主从端模式
    uint32_t              wakeup_id;         // 空中信号唤醒-唤醒信号ID，取值范围：0~720
    uint32_t              freq;              // 空中信号唤醒-唤醒信号中心频率，取值范围：151Mhz~959Mhz
    uint32_t              cad_period;        // 空中信号唤醒-唤醒监听周期（unit ms）
    uint32_t              timer_time;        // 定时器唤醒-定时时间（unit ms）
    exti_io_level_e       io_level;          // 外部IO唤醒-唤醒电平
} wakeup_config_t;

/**************API***********************/
/**
 * @brief 		初始化函数用于设置工作模式及相应配置
 * @retval 		PHY_SUCCESS，PHY_FAIL，PHY_PARAM_ERR，PHY_TIMEOUT
 */
int tk86xx_phy_init(rf_config_t *config);

/**
 * @brief 		版本查询函数用于查询版本号
 * @retval		PHY_SUCCESS，PHY_TIMEOUT
 */
int tk86xx_phy_version(char *version);

/**
 * @brief 		射频开关函数用于控制射频开关
 * @retval 		PHY_SUCCESS，PHY_FAIL
 */
int tk86xx_phy_rf_switch(rf_mode_e mode);

/**
 * @brief 		射频状态查询用于查询射频状态
 * @retval 		rf_status_e
 */
rf_status_e tk86xx_phy_rf_status(void);

/**
 * @brief        射频系统轮询函数用于射频状态机轮询，需要在主循环调用执行
 *
 * @param[in]    irq_flag: 射频系统每执行完一个时隙，会产生一次中断；1 表示中断产生，可读取并使用 info 内容
 * @param[in]    info: 包含当前帧序号、时隙序号、时隙工作类型、时隙中断类型以及时隙中断状态
 */
void tk86xx_phy_rf_poll(uint8_t *irq_flag, slot_index_info_t *info);

/**
 * @brief 		时隙参数设置函数用于设置相应序号时隙的参数
 * @retval 		PHY_SUCCESS，PHY_PARAM_ERR，PHY_TIMEOUT
 */
int tk86xx_phy_slot_set(slot_attr_t *attr, uint8_t slot_index);

/**
 * @brief 		时隙参数查询函数用于查询相应序号时隙的参数
 * @retval 		成功返回时隙个数，失败返回PHY_FAIL，PHY_PARAM_ERR
 */
int tk86xx_phy_slot_get(slot_attr_t *attr, uint8_t slot_index);

/**
 * @brief 		数据接收函数用于接收数据，其中buffer是接收数据的缓存，buffer_len是接收数据的缓存大小，data_len是接收数据的实际大小
 * @retval 		PHY_SUCCESS，PHY_FAIL，PHY_PARAM_ERR
 */
int tk86xx_phy_data_receive(uint8_t *buffer, uint16_t buffer_len, uint16_t *data_len);

/**
 * @brief 		数据发送函数用于发送数据，其中tx_slot_index是发送的时隙序号，data是数据，len是数据长度
 * @retval 		PHY_SUCCESS，PHY_FAIL，PHY_PARAM_LEN_ERR
 */
int tk86xx_phy_data_transmit(uint32_t tx_slot_index, uint8_t *data, uint16_t len);

/**
 * @brief 		信号质量查询函数用于查询接收端信号质量
 */
void tk86xx_phy_quality_get(quality_info_t *info);

/**
 * @brief 		信道侦听函数用于侦听信道，其中center_freq是中心频点，bw是侦听带宽，rssi是侦听结果
 * @retval 		PHY_SUCCESS
 */
int tk86xx_phy_channel_listen(uint32_t center_freq, listen_bw_e bw, int16_t *rssi);

/**
 * @brief 		唤醒源设置函数用于设置休眠后的唤醒源
 * @retval 		PHY_SUCCESS，PHY_PARAM_WAKEUP_MODE_ERR，PHY_PARAM_WAKEUP_IO_LEVEL_ERR，PHY_PARAM_WAKEUP_TIMER_TIME_ERR，PHY_PARAM_WAKEUP_ID_ERR，
 *              PHY_PARAM_WAKEUP_FREQ_ERR，PHY_PARAM_WAKEUP_CAD_PERIOD_ERR，PHY_PARAM_WAKEUP_MS_MODE_ERR
 */
int tk86xx_phy_wakeup_set(wakeup_config_t *config);

/**
 * @brief 		导频控制函数用于控制在指定序号的时隙上是否发送导频
 * @retval 		PHY_SUCCESS，PHY_PARAM_ERR
 */
int tk86xx_phy_pilot_control(uint8_t slot_index, pilot_mode_e mode);

/**
 * @brief 		单tone发送函数用于发射功率测试
 * @retval 		PHY_SUCCESS
 */
int tk86xx_phy_single_tone(uint32_t freq);

/**
 * @brief        射频校准函数用于校准射频
 *
 * @param[in]    freq:
 * @return       int
 */
int tk86xx_phy_rf_calibration(uint32_t freq);

/**
 * @brief        发射功率校准函数用于校准发射功率
 *
 * @param[in]    txp_offset:
 * @return       int
 */
int tk86xx_phy_txp_calibration(int8_t txp_offset);

/**
 * @brief        频率校准函数用于校准频率
 *
 * @param[in]    freq_offset:
 * @return       int
 */
int tk86xx_phy_freq_calibration(int32_t freq_offset);

#endif
