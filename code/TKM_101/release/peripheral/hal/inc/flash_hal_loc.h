/**
 * @file         flash_hal_loc.h
 * @brief        FLASH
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

#ifndef __FLASH_LOC_PARAM_H__
#define __FLASH_LOC_PARAM_H__

#include <stdint.h>

#define USER_FLASH_CHECK_ADDR(addr, len)          \
	do                                            \
	{                                             \
		if ((addr + len) >= CUSTOMER_ZONE_LENGTH) \
		{                                         \
			return -1;                            \
		}                                         \
	} while (0)

#define CUSTOMER_ZONE_START_ADDR (0X6C000) /*!< flash用户区域起始地址 */
#define CUSTOMER_ZONE_LENGTH	 (0X13000) /*!< flash用户区域长度 */

/**
 * @brief        读取flash设备ID
 * @retval       uint16_t: 设备ID
 */
uint16_t flash_read_id(void);

/**
 * @brief        4KB 分区擦除
 * @param[in]    sector_addr: 擦写分区地址
 * @retval       none
 */
void flash_sector_erase(uint32_t sector_addr);

/**
 * @brief        64KB 块擦除
 * @param[in]    block_addr: 擦写块地址
 * @retval       none
 */
void flash_block_erase(uint32_t block_addr);

/**
 * @brief        读flash空间数据
 * @param[in]    addr: flash空间地址
 * @param[in]    buf: 读取的数据保存地址
 * @param[in]    len: 读取的数据长度
 * @retval       int: 成功读取的数据长度
 */
int flash_sys_read(uint32_t addr, uint8_t *buf, uint32_t len);

/**
 * @brief        写数据到flash空间
 * @param[in]    addr: flash空间地址
 * @param[in]    buf: 数据空间地址
 * @param[in]    len: 数据空间长度
 * @retval       int: 成功读取的数据长度
 */
int flash_sys_write(uint32_t addr, uint8_t *buf, uint32_t len);

#endif
