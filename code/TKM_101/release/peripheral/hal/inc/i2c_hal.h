/**
 * @file         i2c_hal.h
 * @brief        I2C
 * @version      v1.0
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2022-10-21
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author <th>Description
 * <tr><td>2022-10-21 <td>1.0     <td>liping <td>第一版
 * </table>
 */

#ifndef __TK8610_I2C_H__
#define __TK8610_I2C_H__
#include "tk8610_msu1.h"

#define I2C_WRITE				(0x00) /*!< I2C写控制 */
#define I2C_READ				(0x01) /*!< I2C读控制 */

#define I2C_CMD_IACK			(0x01)
#define I2C_CMD_ACK				(0x00)
#define I2C_CMD_NACK			(0x08)
#define I2C_CMD_WRITE			(0x10)
#define I2C_CMD_READ			(0x20)
#define I2C_CMD_STOP			(0x40)
#define I2C_CMD_START			(0x80)

#define I2C_STATUS_IF			(0x01)
#define I2C_STATUS_TIP			(0x02)
#define I2C_STATUS_AL			(0x20)
#define I2C_STATUS_BUSY			(0x40)
#define I2C_STATUS_RXACK		(0x80)

/* Exported macros -----------------------------------------------------------*/
/* i2c使能 */
#define i2c_enable(__HANDLE__)	((__HANDLE__)->CTR |= I2C_CR_EN)
/* i2c失能 */
#define i2c_disable(__HANDLE__) ((__HANDLE__)->CTR &= ~I2C_CR_EN)

/**
 * @brief        I2C初始化
 * @param[in]    i2c: I2C外设
 *               只能选择以下一个参数：
 *      @arg      I2C0
 *      @arg      I2C1
 * @param[in]    bps: 速率，单位：Hz
 * @retval       none
 */
void i2c_init(I2C_TypeDef *i2c, uint32_t bps);

/**
 * @brief        I2C复位
 * @param[in]    i2c: I2C外设
 *               只能选择以下一个参数：
 *      @arg      I2C0
 *      @arg      I2C1
 * @retval       none
 */
void i2c_deinit(I2C_TypeDef *i2c);

/**
 * @brief        在I2C总线上生成起始位
 * @param[in]    i2c: I2C外设
 *               只能选择以下一个参数：
 *      @arg      I2C0
 *      @arg      I2C1
 * @param[in]    device: 从机地址
 * @param[in]    rw: 读写控制
 *      @arg      I2C_WRITE
 *      @arg      I2C_READ
 * @retval       ErrorStatus: SUCCESS or ERROR
 */
ErrorStatus i2c_start(I2C_TypeDef *i2c, uint8_t device, uint8_t rw);

/**
 * @brief        I2C发送一个字节数据
 * @param[in]    i2c: I2C外设
 *               只能选择以下一个参数：
 *      @arg      I2C0
 *      @arg      I2C1
 * @param[in]    byte: 发送的数据
 * @retval       ErrorStatus: SUCCESS or ERROR
 */
ErrorStatus i2c_write_onebyte(I2C_TypeDef *i2c, uint8_t byte);

/**
 * @brief        I2C读取数据
 * @param[in]    i2c: I2C外设
 *               只能选择以下一个参数：
 *      @arg      I2C0
 *      @arg      I2C1
 * @param[in]    buf: 读取数据的地址
 * @param[in]    size: 读取数据的长度
 * @retval       ErrorStatus: SUCCESS or ERROR
 */
ErrorStatus i2c_read(I2C_TypeDef *i2c, uint8_t *buf, uint32_t size);

/**
 * @brief        在I2C总线上生成停止位
 * @param[in]    i2c: I2C(x=0,1)
 *               只能选择以下一个参数：
 *      @arg      I2C0
 *      @arg      I2C1
 * @retval       ErrorStatus: SUCCESS or ERROR
 */
ErrorStatus i2c_stop(I2C_TypeDef *i2c);

#endif
