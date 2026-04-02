/**
 * @file         spi_hal.h
 * @brief        SPI
 * @version      v1.0
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2022-10-23
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author <th>Description
 * <tr><td>2022-10-23 <td>1.0     <td>liping <td>第一版
 * </table>
 */

#ifndef __TK8610_SPI_H__
#define __TK8610_SPI_H__
#include "tk8610_msu1.h"

/* Exported constants --------------------------------------------------------*/

/** SPI_Exported_Constants SPI Exported Constants */

/** SPI_BaudRate_Prescaler SPI BaudRate Prescaler */
#define SPI_BAUDRATEPRESCALER_2	  ((uint32_t)0x00000000U)
#define SPI_BAUDRATEPRESCALER_4	  ((uint32_t)0x00000800U)
#define SPI_BAUDRATEPRESCALER_8	  ((uint32_t)0x00001000U)
#define SPI_BAUDRATEPRESCALER_16  ((uint32_t)0x00001800U)
#define SPI_BAUDRATEPRESCALER_32  ((uint32_t)0x00002000U)
#define SPI_BAUDRATEPRESCALER_64  ((uint32_t)0x00002800U)
#define SPI_BAUDRATEPRESCALER_128 ((uint32_t)0x00003000U)
#define SPI_BAUDRATEPRESCALER_256 ((uint32_t)0x00003800U)

/** SPI_Mode SPI Mode */
#define SPI_MODE_SLAVE			  (SPI_CR1_SLAVE)
#define SPI_MODE_MASTER			  (SPI_CR1_SOD)

/** SPI_Data_Size SPI Data Size */
#define SPI_DATASIZE_4BIT		  ((uint32_t)0x00000003U)
#define SPI_DATASIZE_5BIT		  ((uint32_t)0x00000004U)
#define SPI_DATASIZE_6BIT		  ((uint32_t)0x00000005U)
#define SPI_DATASIZE_7BIT		  ((uint32_t)0x00000006U)
#define SPI_DATASIZE_8BIT		  ((uint32_t)0x00000007U)
#define SPI_DATASIZE_9BIT		  ((uint32_t)0x00000008U)
#define SPI_DATASIZE_10BIT		  ((uint32_t)0x00000009U)
#define SPI_DATASIZE_11BIT		  ((uint32_t)0x0000000AU)
#define SPI_DATASIZE_12BIT		  ((uint32_t)0x0000000BU)
#define SPI_DATASIZE_13BIT		  ((uint32_t)0x0000000CU)
#define SPI_DATASIZE_14BIT		  ((uint32_t)0x0000000DU)
#define SPI_DATASIZE_15BIT		  ((uint32_t)0x0000000EU)
#define SPI_DATASIZE_16BIT		  ((uint32_t)0x0000000FU)

/** SPI_Clock_Polarity SPI Clock Polarity */
#define SPI_POLARITY_LOW		  ((uint32_t)0x00000000U)
#define SPI_POLARITY_HIGH		  SPI_CR0_CPOH

/** SPI_Clock_Phase SPI Clock Phase */
#define SPI_PHASE_1EDGE			  ((uint32_t)0x00000000U)
#define SPI_PHASE_2EDGE			  SPI_CR0_CPH1

#define SPI_FIFO_DEPTH			  64
#define SPI_FIFO_HALF_DEPTH		  32

/** SPI_Error_Code SPI Error Code */
#define SPI_ERROR_NONE			  ((uint32_t)0x00000000U) /*!< No error                               */
#define SPI_ERROR_MODF			  ((uint32_t)0x00000001U) /*!< MODF error                             */
#define SPI_ERROR_CRC			  ((uint32_t)0x00000002U) /*!< CRC error                              */
#define SPI_ERROR_OVR			  ((uint32_t)0x00000004U) /*!< OVR error                              */
#define SPI_ERROR_FRE			  ((uint32_t)0x00000008U) /*!< FRE error                              */
#define SPI_ERROR_DMA			  ((uint32_t)0x00000010U) /*!< DMA transfer error                     */
#define SPI_ERROR_FLAG			  ((uint32_t)0x00000020U) /*!< Error on RXNE/TXE/BSY/FTLVL/FRLVL Flag */
#define SPI_ERROR_ABORT			  ((uint32_t)0x00000040U) /*!< Error during SPI Abort procedure       */

/* Exported macros -----------------------------------------------------------*/
/**< SPI使能 */
#define spi_enable(__HANDLE__)	  ((__HANDLE__)->CR1 |= SPI_CR1_EN)
/**< SPI禁能 */
#define spi_disable(__HANDLE__)	  ((__HANDLE__)->CR1 &= ~SPI_CR1_EN)

/**< SPI参数结构体 */
typedef struct
{
	uint32_t device_mode;	 /*!< 主机或设备模式配置 */
	uint32_t frame_size;	 /*!< 数据帧格式配置 */
	uint32_t clock_polarity; /*!< 时钟极性配置 */
	uint32_t clock_phase;	 /*!< 时钟相位配置 */
	uint32_t prescale;		 /*!< 预分频器配置 */
} spi_param_t;

/**
 * @brief        SPI初始化
 * @param[in]    spi: SPI设备
 *               只能选择以下一个参数：
 *      @arg      SPI0
 *      @arg      SPI1
 * @param[in]    param: SPI初始化参数结构体
 * @retval       none
 */
void spi_init(SPI_TypeDef *spi, spi_param_t param);

/**
 * @brief        SPI写数据
 * @param[in]    SPIx: SPI设备
 *               只能选择以下一个参数：
 *      @arg      SPI0
 *      @arg      SPI1
 * @param[in]    buf: 写数据的地址
 * @param[in]    size: 写数据的长度
 * @retval       none
 */
void spi_write(SPI_TypeDef *SPIx, uint8_t *buf, uint32_t size);

/**
 * @brief        SPI读取数据
 * @param[in]    SPIx: SPI外设
 *               只能选择以下一个参数：
 *      @arg      SPI0
 *      @arg      SPI1
 * @param[in]    buf: 读取的数据空间地址
 * @param[in]    size: 读取的数据长度
 * @retval       none
 */
void spi_read(SPI_TypeDef *SPIx, uint8_t *buf, uint32_t size);

/**
 * @brief        SPI写一个字节数据的同时读取一个字节数据
 * @param[in]    SPIx: SPI外设
 *               只能选择以下一个参数：
 *      @arg      SPI0
 *      @arg      SPI1
 * @param[in]    byte: 写入的字节
 * @retval       uint8_t: 读取的字节
 */
uint8_t spi_write_read_byte(SPI_TypeDef *SPIx, uint8_t byte);

#endif
