/**
 * @file         uart_hal.h
 * @brief        UART
 * @version      v1.0
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2022-10-24
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author <th>Description
 * <tr><td>2022-10-24 <td>1.0     <td>liping <td>第一版
 * </table>
 */

#ifndef __TK8610_UART_H__
#define __TK8610_UART_H__
#include "tk8610_msu1.h"

/*
uart0和uart2使用同一种uart ip核，外设结构体为UART_TypeDef。
uart1的ip核与uart0，uart2不同，外设结构体为UART1_TypeDef。
*/

/* clang-format off */
#define UART0_TX_INT_ENABLE(uart)     do{SET_BIT(uart->IMSC, UART0_IMSC_TXIM_EN);}while(0)
#define UART0_TX_INT_DISABLE(uart)    do{CLEAR_BIT(uart->IMSC, UART0_IMSC_TXIM_EN);}while(0)

#define UART0_RX_INT_ENABLE(uart)     do{SET_BIT(uart->IMSC, UART0_IMSC_RXIM_EN);}while(0)
#define UART0_RX_INT_DISABLE(uart)    do{CLEAR_BIT(uart->IMSC, UART0_IMSC_RXIM_EN);}while(0)

#define UART1_TX_INT_ENABLE(uart)     do{SET_BIT(uart->IER_DLM, UART1_IER_ETI_EN);}while(0)
#define UART1_TX_INT_DISABLE(uart)    do{CLEAR_BIT(uart->IER_DLM, UART1_IER_ETI_EN);}while(0)

#define UART1_RX_INT_ENABLE(uart)     do{SET_BIT(uart->IER_DLM, UART1_IER_ERDI_EN);}while(0)
#define UART1_RX_INT_DISABLE(uart)    do{CLEAR_BIT(uart->IER_DLM, UART1_IER_ERDI_EN);}while(0)
/* clang-format on */

#define BAUD_RATE_2400	  (2400)	/*!< 2400Bd/s */
#define BAUD_RATE_4800	  (4800)	/*!< 4800Bd/s */
#define BAUD_RATE_9600	  (9600)	/*!< 9600Bd/s */
#define BAUD_RATE_19200	  (19200)	/*!< 19200Bd/s */
#define BAUD_RATE_38400	  (38400)	/*!< 38400Bd/s */
#define BAUD_RATE_57600	  (57600)	/*!< 57600Bd/s */
#define BAUD_RATE_115200  (115200)	/*!< 115200Bd/s */
#define BAUD_RATE_230400  (230400)	/*!< 230400Bd/s */
#define BAUD_RATE_460800  (460800)	/*!< 460800Bd/s */
#define BAUD_RATE_921600  (921600)	/*!< 921600Bd/s */
#define BAUD_RATE_1000000 (1000000) /*!< 1000000Bd/s */
#define BAUD_RATE_2000000 (2000000) /*!< 2000000Bd/s */

#define DATA_BITS_6		  (6)
#define DATA_BITS_7		  (7)
#define DATA_BITS_8		  (8)
#define DATA_BITS_9		  (9)

#define STOP_BITS_1		  (0) /*!< 1bit */
#define STOP_BITS_2		  (1) /*!< 2bit */

#define PARITY_NONE		  (0) /*!< 无校验 */
#define PARITY_ODD		  (1) /*!< 奇校验 */
#define PARITY_EVEN		  (2) /*!< 偶校验 */

typedef void (*uart_isr_callback)(uint8_t status);

/**
 * @brief  UART Configuration Structure definition
 */
typedef struct
{
	uint32_t baud_rate;				/*!< 波特率 */
	uint32_t word_length;			/*!< 数据位 */
	uint32_t stop_bits;				/*!< 停止位 */
	uint32_t parity;				/*!< 奇偶校验位 */
	uint32_t hardware_flow_control; /*!< 流控制 */
} uart_config_t;

/// UART environment structure
struct uart_txrx_tag
{
	uart_isr_callback callback; /**< 中断回调函数 */
	uint32_t		  size;		/**< 数据长度 */
	uint8_t			 *bufptr;	/**< 数据空间地址 */
};

struct uart_env_tag
{
	struct uart_txrx_tag tx;
	struct uart_txrx_tag rx;
};

/**
 * @brief        UART初始化
 * @param[in]    uartx: UART设备
 *               只能选择以下一个参数：
 *      @arg      UART0
 *      @arg      UART1
 * @param[in]    config: 配置结构体
 * @return       none
 */
int32_t uart_init(void *uartx, uart_config_t config);

/**
 * @brief        UART发送数据
 * @param[in]    uartx: UART设备
 *               只能选择以下一个参数：
 *      @arg      UART0
 *      @arg      UART1
 * @param[in]    buf: 发送数据地址
 * @param[in]    size: 发送数据长度
 * @retval       0: 正常发送完成; -1:设备名称限制  -2:写入数据为空  -3: 写入超时
 */
int32_t uart_write(void *uartx, uint8_t *buf, uint32_t size);

/**
 * @brief        UART接收数据
 * @param[in]    uartx: UART设备
 *               只能选择以下一个参数：
 *      @arg      UART0
 *      @arg      UART1
 * @param[in]    buf: 接收数据地址
 * @param[in]    size: 接收数据长度
 * @retval       0: 正常接收完成; -1:设备名称限制  -2:接收空间为空  -3: 接收超时
 */
int32_t uart_read(void *uartx, uint8_t *buf, uint32_t size);

/**
 * @brief        中断方式发送数据
 * @param[in]    uartx: UART设备
 *                只能选择以下一个参数：
 *      @arg      UART0
 *      @arg      UART1
 * @param[in]    buf: 发送数据地址
 * @param[in]    len: 发送数据长度
 * @param[in]    callback: 发送完成中断回调函数
 * @retval       0: 正常发送完成; -1:设备名称限制  -2:发送数据空间为空
 */
int32_t uart_write_int(void *uartx, uint8_t *buf, uint32_t len, uart_isr_callback callback);

/**
 * @brief        UART中断方式接收数据
 * @param[in]    uartx: UART设备
 *                只能选择以下一个参数：
 *      @arg      UART0
 *      @arg      UART1
 * @param[in]    buf: 接收数据地址
 * @param[in]    len:  接收数据长度
 * @param[in]    callback: 接收完成中断回调函数
 * @retval       none
 */
int32_t uart_read_int(void *uartx, uint8_t *buf, uint32_t len, uart_isr_callback callback);

#endif
