#ifndef __SPI_FLASH_H__
#define __SPI_FLASH_H__
#include "tk8610_msu1.h"
#include "gpio_hal.h"
#include "spi_hal.h"
#include "sysctrl_hal.h"

#define SPI_FLASH               SPI0
/********************************************************************
 * SPI Flash Instructions list                                     *
 ********************************************************************/
/* W25Q40 Instruction Set Table 1 (Erase, Program Instructions) */
#define FLASH_WRITE_ENABLE      0x06 /* Write Enable */
#define FLASH_WRITE_ENABLE_VSR  0x50 /* Write Enable for Volatile Status Register */
#define FLASH_WRITE_DISABLE     0x04 /* Write Disable */
#define FLASH_READ_SR1          0x05 /* Read Status Register-1 */
#define FLASH_READ_SR2          0x35 /* Read Status Register-2 */
#define FLASH_WRITE_SR          0x01 /* Write Status Register */
#define FLASH_PAGE_PROGRAM      0x02 /* Page Program */
#define FLASH_SECTOR_ERASE      0x20 /* Sector Erase */
#define FLASH_BLOCK_ERASE_32KB  0x52 /* 32KB Block Erase */
#define FLASH_BLOCK_ERASE_64KB  0xD8 /* 64KB Block Erase */
#define FLASH_CHIP_ERASE        0xC7 /* Chip Erase (C7h / 60h) */
#define FLASH_EP_SUSPEND        0x75 /* Erase/Program Suspend */
#define FLASH_EP_RESUME         0x7A /* Erase/Program Resume */
#define FLASH_POWER_DOWN        0xB9 /* Power-down */

/* W25Q40 Instruction Set Table 2 (Read Instructions) */
#define FLASH_READ_DATA         0x03 /* Read Data */
#define FLASH_FAST_READ         0x0B /* Fast Read */
#define FLASH_FAST_READ_DO      0x3B /* Fast Read Dual Output */
#define FLASH_FAST_READ_QO      0x6B /* Fast Read Quad Output */
#define FLASH_FAST_READ_DIO     0xBB /* Fast Read Dual I/O */
#define FLASH_FAST_READ_QIO     0xEB /* Fast Read Quad I/O */
#define FLASH_WORD_READ_QIO     0xE7 /* Word Read Quad I/O */
#define FLASH_OCT_WORD_READ_QIO 0xE3 /* Octal Word Read Quad I/O */
#define FLASH_SET_BURST         0x77 /* Set Burst with Wrap */

/* W25Q40 Instruction Set Table 3 (ID, Security Instructions) */
#define FLASH_RELEASE_POWERDOWN 0xAB /* Release Power-down/Device ID */
#define FLASH_READ_DEVICE_ID    0x90 /* Read Manufacturer/Device ID */
#define FLASH_READ_UNIQUE_ID    0x4B /* Read Unique ID Number */
#define FLASH_READ_JEDEC_ID     0x9F /* Read JEDEC ID */
#define FLASH_READ_SFDP_REG     0x5A /* Read SFDP Register */
#define FLASH_ERASE_SEC_REG     0x44 /* Erase Security Registers */
#define FLASH_PROG_SEC_REG      0x42 /* Program Security Registers */
#define FLASH_READ_SEC_REG      0x48 /* Read Security Registers */

/********************************************************************
 * Common marco defines                                            *
 ********************************************************************/
#define FLASH_PAGESIZE          0x100 /* Pagesize = 256bytes */
#define FLASH_WIP_FLAG          0x01  /* Erase/Write In Progress (WIP) flag */
#define FLASH_DUMMY_BYTE        0xA5  /* Dummy byte */

struct spi_flash_params
{
    uint16_t    id;
    uint16_t    page_size;
    uint16_t    pages_per_sector;
    uint16_t    sectors_per_block;
    uint16_t    nr_blocks;
    const char *name;
};

/********************************************************************
 * SPI Flash interface functions                                   *
 ********************************************************************/
void     spi_flash_select(SPI_TypeDef *SPIx, uint8_t gpio);
void     spi_flash_cs_low(void);
void     spi_flash_cs_high(void);
void     spi_flash_probe(void);
void     spi_flash_erase_sector(uint32_t sector_addr);
void     spi_flash_erase_block_32kb(uint32_t block_addr);
void     spi_flash_erase_block_64kb(uint32_t block_addr);
void     spi_flash_erase_chip(void);
void     spi_flash_write_page(uint8_t *src_addr, uint32_t des_addr, uint32_t size);
void     spi_flash_write_buffer(uint8_t *src_addr, uint32_t des_addr, uint32_t size);
void     spi_flash_read_buffer(uint8_t *des_addr, uint32_t src_addr, uint32_t size);
void     spi_flash_power_down(void);
void     spi_flash_release_powerdown(void);
uint16_t spi_flash_read_device_id(void);
uint64_t spi_flash_read_unique_id(void);
uint32_t spi_flash_read_jedec_id(void);
void     spi_flash_start_readsequence(uint32_t src_addr);
uint8_t  spi_flash_read_byte(void);
uint8_t  spi_flash_send_byte(uint8_t byte);
uint16_t spi_flash_send_halfword(uint16_t half_word);
void     spi_flash_write_enable(void);
void     spi_flash_write_enable_vsr(void);
void     spi_flash_write_disable(void);
void     spi_flash_write_sr(uint8_t s1, uint8_t s2);
void     spi_flash_write_vsr(uint8_t s1, uint8_t s2);
void     spi_flash_wait_write_end(void);

#endif
