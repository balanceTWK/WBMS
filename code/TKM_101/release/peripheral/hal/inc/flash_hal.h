/**
 * @file         flash_hal.h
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

#ifndef __FLASH_PARAM_H__
#define __FLASH_PARAM_H__

#include <stdint.h>
#include "flash_hal_loc.h"

/**
 * @brief        读取flash唯一ID,UID长度为16个字节
 * @param[in]    id: 唯一ID保存空间地址
 * @param[in]    len: 保存空间的长度
 * @retval       0: 成功
 * @retval       -1: 失败
 */
int flash_read_UID(char *id, int len);

/**
 * @brief        擦除flash空间的用户区域数据
 * @param[in]    sector_addr: flash空间的用户区地址
 * @retval       0 : 成功
 * @retval       -1 : 失败
 */
int flash_user_sector_erase(uint32_t sector_addr);

/**
 * @brief        读flash空间的用户区域数据
 * @param[in]    addr: 读用户区域空间地址,范围：0~64k
 * @param[in]    buf: 读取的数据保存地址
 * @param[in]    len: 读取的数据长度
 * @retval       -1 : 地址范围错误
 * @retval       >0 : 读取的数据长度
 */
int flash_user_read(uint32_t addr, uint8_t *buf, uint32_t len);

/**
 * @brief        写数据到flash空间的用户区
 * @param[in]    addr: 写用户区域空间地址,范围：0~64k
 * @param[in]    buf: 写数据地址
 * @param[in]    len: 写数据长度
 * @retval       -1 : 地址范围错误
 * @retval       >0 : 读取的数据长度
 */
int flash_user_write(uint32_t addr, uint8_t *buf, uint32_t len);

#endif
