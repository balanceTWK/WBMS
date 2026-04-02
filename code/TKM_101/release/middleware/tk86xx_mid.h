/**
 * @file 		tk86xx_mid.h
 * @brief 		TK8610 Middleware API
 * @author 		sean (sean.hu@taolink-tech.com)
 * @version 	2.0
 * @date 		2023-02-05
 *
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 */

#ifndef __TK86XX_MID_H__
#define __TK86XX_MID_H__

#include <stdint.h>

#ifdef MID_P2P
#include "p2p.h"
#endif
#ifdef MID_MAC
#include "mac.h"
#endif
/**
 * @brief 		 中间件接口返回值.其中-50~-99表示PHY层的返回状态，-100~-149表示MAC返回状态，-150~-199表示P2P返回状态
 */
typedef enum
{
    MID_SUCCESS  = 0,                          // 接口调用成功
    MID_FAILED   = -1,                         // 接口调用失败
    MID_TIMEOUT  = -2,                         // 接口调用超时
    MID_PARM_ERR = -3,                         // 接口调用参数错误

    MID_PHY_SUCCESS                     = 0,   // 成功
    MID_PHY_FAIL                        = -50, // 失败
    MID_PHY_PARAM_ERR                   = -51, // 参数错误
    MID_PHY_PARAM_LEN_ERR               = -52, // 参数长度错误
    MID_PHY_TIMEOUT                     = -53, // 超时
    MID_PHY_PARAM_WAKEUP_MODE_ERR       = -54, // 唤醒模式错误
    MID_PHY_PARAM_WAKEUP_IO_LEVEL_ERR   = -55, // IO唤醒电平错误
    MID_PHY_PARAM_WAKEUP_TIMER_TIME_ERR = -56, // 定时唤醒时间错误
    MID_PHY_PARAM_WAKEUP_ID_ERR         = -57, // 空中信号唤醒ID错误
    MID_PHY_PARAM_WAKEUP_FREQ_ERR       = -58, // 空中信号唤醒频率错误
    MID_PHY_PARAM_WAKEUP_CAD_PERIOD_ERR = -59, // 空中信号唤醒周期错误
    MID_PHY_PARAM_WAKEUP_MS_MODE_ERR    = -60, // 空中信号唤醒主从模式错误

    MID_MAC_SUCCESS    = 0,                    // 成功
    MID_MAC_FAIL       = -100,                 // 失败
    MID_MAC_BUSY       = -101,                 // MAC协议栈忙
    MID_MAC_LEN_ERR    = -102,                 // 数据长度错误
    MID_MAC_OFF_LINE   = -103,                 // 网络离线(无网络信号)
    MID_MAC_PARAM_ERR  = -104,                 // MAC参数错误
    MID_MAC_NO_NETWORK = -105,                 // 未加入网络

    MID_P2P_SUCCESS     = 0,
    MID_P2P_FAIL        = -150,
    MID_P2P_ERR_INIT    = -151, // P2P初始化失败
    MID_P2P_RF_BUSY     = -152, // 射频非空闲状态
    MID_P2P_PARAM_ERR   = -153, // 参数错误
    MID_P2P_DATALEN_ERR = -154, // 发送数据过长
    MID_P2P_OFF_LINE    = -155, // 网络离线(无网络信号)
} mid_ret_e;

/**
 * @brief 		 中间件的模式
 */
typedef enum
{
    P2P_MODE, // P2P模式
    MAC_MODE, // MAC模式
} mid_mode_e;

/**
 * @brief 		 中间件的配置
 */
typedef union
{
#ifdef MID_P2P
    p2p_config_t p2p_config; // P2P模块的配置
#endif
#ifdef MID_MAC
    mac_config_t mac_config; // MAC模块的配置
#endif
} mid_config_u;

/**
 * @brief 		 中间件的只读信息
 */
typedef union
{
#ifdef MID_P2P
    p2p_info_t p2p_info; // P2P模块的只读信息
#endif
#ifdef MID_MAC
    mac_info_t mac_info; // MAC模块的只读信息
#endif
} mid_info_u;

typedef union
{
#ifdef MID_P2P
    p2p_callback_t p2p_callback; // P2P模块的回调
#endif
#ifdef MID_MAC
    mac_callback_t mac_callback; // MAC模块的回调
#endif
} mid_callback_u;

/**
 * @brief 		 中间件的消息
 */
typedef union
{
#ifdef MID_P2P
    p2p_message_t p2p_message; // P2P模块的消息
#endif
#ifdef MID_MAC
    mac_message_t mac_message; // MAC模块的消息
#endif
} mid_message_u;

/**
 * @brief 		 中间件的消息
 */
typedef union
{
#ifdef MID_P2P
    p2p_quality_t p2p_quality; // P2P模块的消息
#endif
#ifdef MID_MAC
    mac_quality_t mac_quality; // MAC模块的消息
#endif
} mid_quality_u;

typedef union
{
#ifdef MID_P2P
    p2p_status_e p2p_status; //
#endif
#ifdef MID_MAC
    mac_status_e mac_status;
#endif
} mid_status_u;

/**************API***********************/

/**
 * @brief        初始化函数用于设置模块类型、模块配置、状态回调函数及数据接收的回调函数，不支持中断调用
 * @param[in]    mode: 模块类型
 * @param[in]    config: 模块配置
 * @param[in]    callback: 回调函数
 * @return       函数执行状态
 * @retval          0   : 执行成功
 * @retval          !0  : 执行失败，参考@mid_ret_e介绍
 */
mid_ret_e tk86xx_init(mid_mode_e mode, mid_config_u *config, mid_callback_u *callback);

/**
 * @brief        状态机轮询函数，处理耗时操作，需要在主循环调用执行
 * @param        none
 * @return       none
 */
void tk86xx_poll(void);

/**
 * @brief        配置更新函数用于更新一个、多个或全部的配置项。不支持中断调用
 * @param[in]    config: 模块配置
 * @param[in]    option: 多个更新项标志位的“或”运算。例如更新MAC模块的速率及调频开关，
 *                       option = P2P_BCN_MODE | P2P_BCN_ID.
 * @return       函数执行状态
 * @retval          0   : 执行成功
 * @retval          !0  : 执行失败，参考@mid_ret_e介绍
 */
mid_ret_e tk86xx_config_update(mid_config_u *config, uint32_t option);

/**
 * @brief        配置查询函数用于查询模块类型及模块配置
 * @param[out]   mode 模块类型
 * @param[out]   config: 模块配置
 * @param[out]   info: 模块信息
 * @return       函数执行状态
 * @retval          0   : 执行成功
 */
mid_ret_e tk86xx_config_get(mid_mode_e *mode, mid_config_u *config, mid_info_u *info);

/**
 * @brief        数据消息函数用于发送数据消息，不支持中断调用
 * @param[in]    message: 数据消息
 * @return       函数执行状态
 * @retval          0   : 执行成功
 * @retval          !0  : 执行失败，参考@mid_ret_e介绍
 */
mid_ret_e tk86xx_data_transmit(mid_message_u *message);

/**
 * @brief        功能控制函数用于功能控制
 * @param[in]    cmd: 功能项的标志位.可选参数：
 * @param[in]    arg_in: 功能项的输入参数
 * @param[out]   arg_out: 功能项的输出参数
 * @return       函数执行状态
 * @retval          0   : 执行成功
 * @retval          !0  : 执行失败，参考@mid_ret_e介绍
 */
mid_ret_e tk86xx_control(uint32_t cmd, void *arg_in, void *arg_out);

#endif
